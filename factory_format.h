#ifndef FACTORY_FORMAT_H
#define FACTORY_FORMAT_H

#include <QtGlobal>
// #include <cstdint>

#define MAJOR_VERSION  0 // 0 debug 1 release
#define MINOR_VERSION  1
#define BUILD_VERSION  0

typedef enum{
    E_NONE     = 0,
    E_PASS     = 1,
    E_NG
}TEST_RESULT;

typedef enum{
    E_MANUAL,
    E_AUTO
}TEST_WAY;

typedef enum
{
    E_OP_NONE          = 0x00,
    E_OP_DISPLAY       = 0x01,
    E_OP_MICROPHONE    = 0x02,
    E_OP_SD_CHECK      = 0x03,
    E_OP_USB_CHECK     = 0x04,
    E_OP_SET_RTC       = 0x05,
    E_OP_GPS_TEST      = 0x06,
    E_OP_GET_GSENSOR   = 0x07,
    E_OP_4G_CONNECTION = 0x08,
    E_OP_GET_SPD_RPM   = 0x09,
    E_OP_CAN_TEST      = 0x0A,
    E_OP_TRIGGER_TEST  = 0x0B,
    E_OP_GET_BTN_STAT  = 0x0C,
    E_OP_SET_LED       = 0x0D,
    E_OP_IPC_LAN_TEST  = 0x0E,
    E_OP_GET_VOLTAGE   = 0x0F,
    E_OP_GET_MCUVER    = 0x10,
    E_OP_GET_RS232     = 0x11,
    E_OP_GET_FAC_FWVER = 0x12,
    E_OP_GET_DC_FWVER  = 0x13,
    E_OP_SET_ID        = 0x14,
    E_OP_GET_ID        = 0x15,
    E_OP_SET_DEV_PWR   = 0x16,
    E_OP_GET_RTC       = 0x17,
    E_OP_GET_VOLTAGE_OC= 0x18,
    E_OP_GET_UBOOT_VER = 0x19,
    E_OP_GET_LOGO_VER  = 0x1A,
    E_OP_SET_IR_SW     = 0x1B,
    E_OP_IR_RSP        = 0x1C,
    E_OP_GET_MAC       = 0x1D,
    E_OP_SYS_SET       = 0x1E,
    E_OP_SYS_GET       = 0x1F,
    E_OP_MAX
} E_OP_CMD;

#pragma pack(push)
#pragma pack(1)

typedef struct S_UART_HEAD {
    char    startCode[2];
    char    opCode;
    char    ack;
    char    length;
    char    checksum;
}UART_HEAD;

typedef struct S_UART_RSP {
    UART_HEAD   head;
    char        data[0];
}UART_RSP;

typedef struct S_DISPLAY_CMD {
    char        viewSwitch;    // 0:live view 1 :decoding view
    char        chNum;
}DISPLAY_CMD;

typedef struct S_MICROPHONE_CMD {
    char        micNumber;    //
    char        volume;       //  0~15 0:means audio mute
}MICROPHONE_CMD;

typedef struct S_SDCHECK_CMD {
    char        sdNumber;    //
}SDCHECK_CMD;

typedef struct S_USBCHECK_CMD {
    char        init;    //
}USBCHECK_CMD;

typedef struct S_SETRTC_CMD {
    char    utcTime[4];
}SETRTC_CMD;

// GPS
// G-sensor
typedef struct S_GSENSOR_RSP {
    uint8_t    x[2];
    uint8_t    y[2];
    uint8_t    z[2];
}GSENSOR_RSP;

// 4G Connection
typedef struct S_CONN4G_RSP {
    uint8_t    sigQuality;
}CONN4G_RSP;

// Get Speed/RPM
typedef struct S_SPDRPM_RSP {
    uint8_t    speed[2];
    uint8_t    speedPD[4];
    uint8_t    rpm[2];
    uint8_t    rpmPD[4];
}SPDRPM_RSP;

// CAN
typedef struct S_CAN_RSP {
    uint8_t    engTemp[2];
    uint8_t    engRpm[2];
    uint8_t    speed[2];
}CAN_RSP;

// Trigger
typedef struct S_TRIGGER_RSP {
    uint8_t    trgStatus[2];
}TRIGGER_RSP;

typedef struct S_GETBTN_CMD {
    char    resetStatus;
}GETBTN_CMD;

typedef struct S_GETBTN_RSP {
    char    buttonStatus;
}GETBTN_RSP;

typedef struct S_SETLED_CMD {
    uint8_t  ledStatus[1];
}SETLED_CMD;

typedef struct S_IPCLAN_CMD {
    char  ip[4];
}IPCLAN;

// Voltage
typedef struct S_VOLTAGE_RSP{
    uint8_t  vdet[2];
}VOLTAGE_RSP;

// MCU_VER
typedef struct S_MCU_VER_RSP{
    char  ver[3];
}MCU_VER_RSP;

// FAC_VER
typedef struct S_FAC_VER_RSP{
    unsigned char ver[4];
}FAC_VER_RSP;

// FAC_VER
typedef struct S_DC_VER_RSP{
    char    pVer;
}DC_VER_RSP;

// FAC_VER
typedef struct S_SETID_CMD{
    //uint8_t len[2]; // 不需傳長度
    char    ID[8];  // 固定長度 8 碼
}SETID_CMD, SETID_RSP;

typedef struct S_GETID_CMD{
    //uint8_t len[2]; // 不需傳長度
    char    ID[8];  // 固定長度 8 碼
}GETID_RSP;

// SET DEVICE POWER
typedef struct S_SET_DEV_PWR_CMD{
    char    DevID;  // 0x00:IP Camera 0x01:Camera   0x02:GPS(IU)  0x03:USB  0x04:4G
    char    OnOff;  // 0x00:Power off 0x01:Power on
}SET_DEV_PWR_CMD;

typedef struct S_GETRTC_CMD{
    char    utcTime[4];
}GETRTC_RSP;

typedef struct S_SYS_SET_CMD {
    char    sysVideoMode;
    char    language;
    char    timeZone;
}SYS_SET_CMD;

#pragma pack(pop)

#endif // FACTORY_FORMAT_H