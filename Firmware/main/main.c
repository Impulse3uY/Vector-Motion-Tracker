#include <stdio.h>
#include "driver/i2c_master.h"
#include "esp_adc/adc_oneshot.h"
#include "esp_timer.h"
#include "esp_err.h"
#include "esp_log.h"
#include "Fusion.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/event_groups.h"
#include "esp_wifi.h"
#include "esp_event.h"
#include "nvs_flash.h"
#include "esp_system.h"

#include "lwip/err.h"
#include "lwip/sys.h"

#define WIFI_SSID               "MotionTracker"
#define WIFI_PASSWORD           "123456789"
#define MAX_RETRY               5

static EventGroupHandle_t      s_wifi_event_group;

#define WIFI_CONNECTED_BIT      BIT0
#define WIFI_FAIL_BIT           BIT1

static const char*              TAG = "Wifi Station";
static int                      s_retry_num=0;


i2c_master_bus_handle_t         magnetometer_handle;
i2c_master_dev_handle_t         magnetometer_dev;

i2c_master_bus_handle_t         imu_handle;
i2c_master_dev_handle_t         imu_dev;

adc_oneshot_unit_handle_t       adc_handle;
adc_cali_handle_t               adc_cali_handle;

static const uint8_t s_addr_imu = 0x22;
static const uint8_t s_addr_mag= 0x68;


static void event_handler(void* arg, esp_event_base_t event_base,
                                int32_t event_id, void* event_data)
{
    if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_START) 
    {
        esp_wifi_connect();
    } 
    else if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_DISCONNECTED) 
    {
        if (s_retry_num < MAX_RETRY) {
            esp_wifi_connect();
            s_retry_num++;
            ESP_LOGI(TAG, "retry to connect to the AP");
        } else {
            xEventGroupSetBits(s_wifi_event_group, WIFI_FAIL_BIT);
        }
        ESP_LOGI(TAG,"connect to the AP fail");
    } 
    else if (event_base == IP_EVENT && event_id == IP_EVENT_STA_GOT_IP) 
    {
        ip_event_got_ip_t* event = (ip_event_got_ip_t*) event_data;
        ESP_LOGI(TAG, "got ip:" IPSTR, IP2STR(&event->ip_info.ip));
        s_retry_num = 0;
        xEventGroupSetBits(s_wifi_event_group, WIFI_CONNECTED_BIT);
    }
}

void wifi_init_sta(void)
{
    s_wifi_event_group = xEventGroupCreate();

    ESP_ERROR_CHECK(esp_netif_init());

    ESP_ERROR_CHECK(esp_event_loop_create_default());
    esp_netif_create_default_wifi_sta();

    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(esp_wifi_init(&cfg));

    esp_event_handler_instance_t instance_any_id;
    esp_event_handler_instance_t instance_got_ip;
    ESP_ERROR_CHECK(esp_event_handler_instance_register(WIFI_EVENT,
                                                        ESP_EVENT_ANY_ID,
                                                        &event_handler,
                                                        NULL,
                                                        &instance_any_id));
    ESP_ERROR_CHECK(esp_event_handler_instance_register(IP_EVENT,
                                                        IP_EVENT_STA_GOT_IP,
                                                        &event_handler,
                                                        NULL,
                                                        &instance_got_ip));

    wifi_config_t wifi_config = {
        .sta = {
            .ssid = WIFI_SSID,
            .password = WIFI_PASSWORD,
            /* Authmode threshold resets to WPA2 as default if auth mode threshold equals WIFI_AUTH_OPEN
             * and password matches WPA2 standards (password len => 8).
             * If you want to connect the device to deprecated WEP/WPA networks, Please set the threshold value
             * to WIFI_AUTH_WEP/WIFI_AUTH_WPA_PSK and set the password with length and format matching to
             * WIFI_AUTH_WEP/WIFI_AUTH_WPA_PSK standards.
             */
            .threshold.authmode = WIFI_AUTH_WPA2_PSK,       // Any encryption greater than WPA2 is accepted
            .sae_pwe_h2e =  WPA3_SAE_PWE_BOTH,
            .sae_h2e_identifier ="",
#ifdef CONFIG_ESP_WIFI_WPA3_COMPATIBLE_SUPPORT
            .disable_wpa3_compatible_mode = 0,
#endif
        },
    };
    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA) );
    ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_STA, &wifi_config) );
    ESP_ERROR_CHECK(esp_wifi_start() );

    ESP_LOGI(TAG, "wifi_init_sta finished.");

    /* Waiting until either the connection is established (WIFI_CONNECTED_BIT) or connection failed for the maximum
     * number of re-tries (WIFI_FAIL_BIT). The bits are set by event_handler() (see above) */
    EventBits_t bits = xEventGroupWaitBits(s_wifi_event_group,
            WIFI_CONNECTED_BIT | WIFI_FAIL_BIT,
            pdFALSE,
            pdFALSE,
            portMAX_DELAY);

    /* xEventGroupWaitBits() returns the bits before the call returned, hence we can test which event actually
     * happened. */
    if (bits & WIFI_CONNECTED_BIT) 
    {
        ESP_LOGI(TAG, "connected to ap SSID:%s password:%s",
                 WIFI_SSID, WIFI_PASSWORD);
    } 
    else if (bits & WIFI_FAIL_BIT) 
    {
        ESP_LOGI(TAG, "Failed to connect to SSID:%s, password:%s",
                WIFI_SSID,  WIFI_PASSWORD);
    } 
    else 
    {
        ESP_LOGE(TAG, "UNEXPECTED EVENT");
    }
}


static void i2cInit()
{
    i2c_master_bus_config_t mag_config=
    {
        .clk_source=I2C_CLK_SRC_DEFAULT,                    
        .i2c_port=I2C_NUM_0,
        .scl_io_num=GPIO_NUM_39,
        .sda_io_num=GPIO_NUM_38,
        .glitch_ignore_cnt=7,
        .flags.enable_internal_pullup=false,
    };

    ESP_ERROR_CHECK(i2c_new_master_bus(&mag_config,&magnetometer_handle));

    i2c_device_config_t magnetometer_device =
    {
        .scl_speed_hz=100000,
        .dev_addr_length=I2C_ADDR_BIT_7,
        .device_address=0x1E,       //0011110
    };

    ESP_ERROR_CHECK(i2c_master_bus_add_device(magnetometer_handle,&magnetometer_device,magnetometer_dev));


    i2c_master_bus_config_t imu_config=
    {
        .clk_source=I2C_CLK_SRC_DEFAULT,
        .i2c_port=I2C_NUM_1,
        .scl_io_num= GPIO_NUM_1,
        .sda_io_num=GPIO_NUM_2,
        .glitch_ignore_cnt=7,
        .flags.enable_internal_pullup=false,
    };
    ESP_ERROR_CHECK(i2c_new_master_bus(&imu_config,&imu_handle));

    i2c_device_config_t imu_device=
    {
        .dev_addr_length=I2C_ADDR_BIT_7,
        .device_address=0x6B,   //1101011
        .scl_speed_hz=100000,
    };

    ESP_ERROR_CHECK(i2c_master_bus_add_device(imu_handle,&imu_device,&imu_dev));
}

static void getMagnetometerReadings(float* data)           
{
    uint8_t data_raw[6]={0}; 

    i2c_master_transmit_receive(magnetometer_dev,&s_addr_mag,1,data_raw,6,-1);
    int16_t raw_x=(data_raw[1]<<8) | data_raw[0];    // The info sent is 16bits so it is divided into two registers OUT_L and OUT_H we can then combine both to get the 16bit number 
    int16_t raw_y=(data_raw[3]<<8) | data_raw[2];
    int16_t raw_z=(data_raw[5]<<8) | data_raw[4];

    // scale the data (using default values)
    data[0]= raw_x *0.15f;                  //Scale in uT per LSB(Gives the magnetic field in uT)
    data[1]= raw_y *0.15f;                  // the values for magnetometer can be sent in ANY calibrated units(to the AHRS algorithm)
    data[2]= raw_z *0.15f;
}

static void getImuReadings(float* gyro_data,float* accel_data)
{
    uint8_t data_raw[12]={0};  // first 6 are the gyro _L and _H bytes the next 6 are accel _L and _H bits of  X Y Z axis

    i2c_master_transmit_receive(imu_dev, &s_addr_imu,1,data_raw,12,-1);
    int16_t raw_x=(data_raw[1]<<8) | data_raw[0];
    int16_t raw_y=(data_raw[3]<<8) | data_raw[2];
    int16_t raw_z=(data_raw[5]<<8) | data_raw[4];

    //scale the gyro data
    gyro_data[0]=raw_x *(245/65535);        // gyro data must be sent in dps and default is 245dps
    gyro_data[1]=raw_y *(245/65535);
    gyro_data[2]=raw_z *(245/65535);

    raw_x= (data_raw[7]<<8) | data_raw[6];
    raw_y= (data_raw[9]<<8) | data_raw[8];
    raw_z= (data_raw[11]<<8) | data_raw[10];

    //scale the accelerometer data
    accel_data[0]=raw_x*(2/65535);          //Accelerometer data must be sent in g and default is 2g
    accel_data[1]=raw_y*(2/65535);
    accel_data[2]=raw_z*(2/65535);
}

static void analogInit()
{

    adc_oneshot_unit_init_cfg_t battery =
    {
        .unit_id=ADC_UNIT_1,
        .ulp_mode=ADC_ULP_MODE_DISABLE,
    };

    ESP_ERROR_CHECK(adc_oneshot_new_unit(&battery,&adc_handle));

    adc_oneshot_chan_cfg_t channel =
    {
        .atten= ADC_ATTEN_DB_12,
        .bitwidth=ADC_BITWIDTH_12,
    };
    ESP_ERROR_CHECK(adc_oneshot_config_channel(adc_handle,ADC_CHANNEL_8,&channel));

}

static int batteryReadings()
{
    int raw_reading=-1;
    int batteryVoltage=-2;
    ESP_ERROR_CHECK(adc_oneshot_read(adc_handle,ADC_CHANNEL_8,&raw_reading));
    ESP_ERROR_CHECK(adc_cali_raw_to_voltage(adc_cali_handle,raw_reading,&batteryVoltage));      // give the voltage of the battery
    return batteryVoltage;
}





static void dataProcessTask()           // The task that takes the data from the sensors and gives out the angles wrt earth
{

    // Sample rate will be determined later using 2 timestamps (at the beginning and at the end) depending on those values I can determine the sameplerate
    // Magnetometer caps out at 100Hz-150Hz
    //Gryo and accelerometer have an ODR of 208Hz at normal mode
    const float sampleRate=100.0f;

    // WILL HAVE TO BE DETERMINED WITH ACTUAL CALIBRATION DATA

    const FusionMatrix gyroscopeMisalignment = {1.0f,0.0f,0.0f,0.0f,1.0f,0.0f,0.0f,0.0f,1.0f};  //Assumes no misalignment(Identity matrix)
    const FusionVector gyroscopeSensitivity={1.0f,1.0f,1.0f};
    const FusionVector gyroscopeOffset={0.0f,0.0f,0.0f}; // will be determined experimentally

    const FusionMatrix accelerometerMisalignment={1.0f,0.0f,0.0f,0.0f,1.0f,0.0f,0.0f,0.0f,1.0f};//Assumes no misalignment(Identity matrix)
    const FusionVector accelerometerSensitivity ={1.0f,1.0f,1.0f};
    const FusionVector accelerometerOffset ={0.0f,0.0f,0.0f}; // will be determined experimentally

    const FusionMatrix softIronMatrix ={1.0f,0.0f,0.0f,0.0f,1.0f,0.0f,0.0f,0.0f,1.0f}; // will be determined experimentally
    const FusionVector hardIronOffset ={0.0f,0.0f,0.0f}; // Not necessary since hard iron offset will be removed via hardware

    FusionAhrs ahrs;
    FusionAhrsInitialise(&ahrs);

    const FusionAhrsSettings settings=
    {
        .sampleRate=sampleRate,
        .convention=FusionConventionNwu,
        .gain=0.5f,
        .gyroscopeRange=245.0f, //default for the gyro I am using
        .accelerationRejection=10.0f,
        .magneticRejection=10.0f,
        .rejectionTimeout=5.0f,
    };

    FusionAhrsSetSettings(&ahrs, &settings);

    //The bias algorithm initialization

    FusionBias bias;
    FusionBiasInitialise(&bias);
    FusionBiasSettings biasSettings=fusionBiasDefaultSettings;
    biasSettings.sampleRate=sampleRate;
    FusionBiasSetSettings(&bias,&biasSettings);

    while(1)
    {
        int64_t timestamp_1=esp_timer_get_time();       // gives time in us
        int16_t gyro_data[3];
        int16_t accel_data[3];
        int16_t mag_data[3];
        getMagnetometerReadings(mag_data);
        getImuReadings(gyro_data,accel_data);

        FusionVector gyroscope =
        {
            .axis={.x=gyro_data[0],.y=gyro_data[1],.z=gyro_data[2]},
        };
        FusionVector accelerometer = 
        {
            .axis={.x=accel_data[0],.y=accel_data[1],.z=accel_data[2]},
        };
        FusionVector magnetometer =
        {
            .axis={.x=mag_data[0],.y=mag_data[1],.z=mag_data[2]},
        };

        // Apply calibration
        gyroscope = FusionModelInertial(gyroscope, gyroscopeMisalignment, gyroscopeSensitivity, gyroscopeOffset);

        accelerometer = FusionModelInertial(accelerometer, accelerometerMisalignment, accelerometerSensitivity, accelerometerOffset);

        magnetometer = FusionModelMagnetic(magnetometer, softIronMatrix, hardIronOffset);

        // Apply the bias algorithm
        gyroscope = FusionBiasUpdate(&bias, gyroscope);

        static int64_t timestamp_2=0;
        
        const float deltaTime = (timestamp_1-timestamp_2)/1000000.0f; // Apparently for gyroscope clock errors (should be in s)
        timestamp_2=timestamp_1;

        FusionAhrsSetSamplePeriod(&ahrs,deltaTime);

        FusionAhrsUpdate(&ahrs,gyroscope,accelerometer,magnetometer);

        const FusionVector earth = FusionAhrsGetEarthAcceleration(&ahrs);   // angles wrt to earth
    }
}



void app_main(void)
{
    esp_err_t ret=nvs_flash_init();

    if(ret==ESP_ERR_NVS_NO_FREE_PAGES || ret== ESP_ERR_NVS_NEW_VERSION_FOUND)
    {
        ESP_ERROR_CHECK(nvs_flash_erase());
        ret=nvs_flash_init();
    }
    ESP_ERROR_CHECK(ret);

    ESP_LOGI(TAG,"Wifi Initializing");
    wifi_init_sta();

    ESP_LOGI("I2C","I2C Initializing");
    i2cInit();

    ESP_LOGI("ADC","ADC Initializing");
    analogInit();
}
