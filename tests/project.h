#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <assert.h>
typedef uint8_t uint8;typedef uint32_t uint32;typedef int32_t int32;typedef uint16_t uint16;typedef int16_t int16;
#define CY_ISR(x) void x(void)
#define CyGlobalIntEnable (void)0
#define CYDEV_BCLK__SYSCLK__MHZ 24
#define Timer_1_INTR_MASK_TC 1
#define nop(...) ((void)0)
#define CyDelay nop
#define CyDelayUs nop
#define Timer_1_ClearInterrupt nop
#define Timer_1_WriteCounter nop
#define Timer_1_WritePeriod nop
#define Timer_1_SetInterruptMode nop
#define Timer_1_Init nop
#define Timer_1_Enable nop
#define Clock_1_Start nop
#define isr_Timer_StartEx nop
#define isr_Button_StartEx nop
#define Pin_Button_ClearInterrupt() 1
#define Pin_Main_Write nop
#define Pin_ISR_Read() pin
static unsigned pin, led;
#define Pin_ISR_Write(x) (pin=(x))
#define Pin_LED_Write(x) (led=(x))
#define Pin_LED_R_Write nop
#define Pin_LED_G_Write nop
#define Pin_LED_B_Write nop
#define CySysTickStart nop
#define CySysTickSetCallback nop
#define CySoftwareReset nop
#define UART_1_Start nop
#define UART_1_SpiUartGetRxBufferSize() 0
#define UART_1_SpiUartReadRxData() 0
static char out[16000];
static void printstr(const char *s){strcat(out,s);}
static void emit(uint8 c){char buf[2]={c,0};printstr(buf);}
#define UART_1_UartPutString printstr
#define UART_1_UartPutChar emit
#define SW_Tx_UART_PutString printstr
#define SW_Tx_UART_PutChar emit
#define SW_Tx_UART_Start nop
#define I2C_Start nop
#define I2C_Stop nop
#define Pin_Mark_Write nop
#define I2C_I2C_MSTAT_ERR_XFER 4
#define I2C_I2C_MSTAT_ERR_ADDR_NAK 8
#define I2C_I2C_MSTAT_ERR_MASK 12
#define I2C_I2C_MSTAT_WR_CMPLT 1
#define I2C_I2C_MSTAT_RD_CMPLT 2
#define I2C_I2C_MODE_COMPLETE_XFER 0
#define I2C_I2C_MODE_NO_STOP 1
#define I2C_I2C_MODE_REPEAT_START 2
#define I2C_I2C_MSTR_NO_ERROR 0
#define I2C_I2C_WRITE_XFER_MODE 0
#define I2C_I2C_MSTR_ERR_LB_NAK 1
#define I2C_I2C_MSTR_ERR_TIMEOUT 2
static int probeFault;
static int probe(int a){
    if(probeFault) return probeFault;
    return !(a==0x6a || a==0x1c || a==0x76 || a==0x24);
}
#define I2C_I2CMasterSendStart(a,b,c) probe(a)
#define I2C_I2CMasterSendStop(x) 0
#define I2C_I2CMasterClearStatus() 0
static int statusValue=3,reg,reads,readyFlag=1,polls,lsmId=0x6a;
#define I2C_I2CMasterStatus() statusValue
static int profile,modeXL,lsmBurst,lisBurst,bmpBurst;
static uint32 I2C_I2CMasterWriteBuf(uint8 a,uint8 *d,uint32 n,uint32 m){
    reg=d[0];
    if(a==0x6a && reg==0x10 && n==2) modeXL=d[1];
    return 0;
}
static uint32 I2C_I2CMasterReadBuf(uint8 a,uint8 *d,uint32 n,uint32 m){
    memset(d,0,n);
    if(a==0x6a && reg==0x1e){polls++;d[0]=readyFlag;}
    if(a==0x6a && reg==0x0f)d[0]=lsmId;
    if(a==0x1c && reg==0x0f)d[0]=0x3d;
    if(a==0x76 && reg==0xd0)d[0]=0x58;
    if(a==0x6a && reg==0x20 && n==14){lsmBurst++;d[13]=64;}
    if(a==0x1c && reg==0xa8 && n==8){lisBurst++;d[0]=0xba;d[1]=0x1a;d[6]=8;}
    if(a==0x76 && reg==0x88 && n==6){
        const uint8 cal[]={0x70,0x6b,0x43,0x67,0x18,0xfc};
        memcpy(d,cal,6);
    }
    if(a==0x76 && reg==0xf7 && n==6){
        bmpBurst++;d[3]=0x7e;d[4]=0xed;
    }
    if(a==0x6a && reg==0x2c && n==2){
        int z=16384+reads%64;
        if(profile){
            int amplitude=modeXL==0x10?4:(modeXL==0x40?12:32);
            z=-16384+((reads%2)?amplitude:-amplitude);
        }
        reads++;d[0]=(uint8)z;d[1]=(uint8)((uint16)z>>8);
    }
    return 0;
}
