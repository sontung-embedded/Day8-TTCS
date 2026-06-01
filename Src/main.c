#include "stm32f401re_rcc.h"
#include "stm32f401re_gpio.h"
#include "stm32f401re_usart.h"
#include "misc.h"

// ================= GPIO =================
#define GPIO_PIN_LED        GPIO_Pin_5
#define GPIO_PIN_BUTTON     GPIO_Pin_13

// ================= USART6 TX (PC6) =================
#define USART6_TX           GPIO_Pin_6
#define USART6_GPIO         GPIOC

// ================= USART1 RX (PA10) =================
#define USART1_RX           GPIO_Pin_10
#define USART1_GPIO         GPIOA

#define USARTx_Baud         9600
#define Check_Data          0x25 // thay đổi dữ liệu gửi chạy xung

// ================= Prototype =================
static void AppInitCommon(void);
static void Button_Init(void);
static void Led_Init(void);
static void USART1_Init(void);
static void USART6_Init(void);
static void Control_led_ReceiveData(void);
static void Delay_ms(uint32_t ms);

// ================= Global =================
volatile uint8_t Data_Receive = 0;

// ================= MAIN =================
int main(void)
{
    AppInitCommon();

    while(1)
    {
        Control_led_ReceiveData();
    }
}

// ================= INIT =================
static void AppInitCommon(void)
{
    SystemCoreClockUpdate();

    Button_Init();
    Led_Init();
    USART6_Init();
    USART1_Init();
}

// ================= CONTROL =================
static void Control_led_ReceiveData(void)
{
    // Nhấn nút → gửi dữ liệu
    if (GPIO_ReadInputDataBit(GPIOC, GPIO_PIN_BUTTON) == 0)
    {
        USART_SendData(USART6, Check_Data);

        // ⭐ CHỜ GỬI XONG THẬT
        while (USART_GetFlagStatus(USART6, USART_FLAG_TC) == RESET);

        Delay_ms(200); // chống dội nút
    }

    // Nhận đúng → nháy LED
    if (Data_Receive == Check_Data)
    {
        for (int i = 0; i < 5; i++)
        {
            GPIO_SetBits(GPIOA, GPIO_PIN_LED);
            Delay_ms(300);

            GPIO_ResetBits(GPIOA, GPIO_PIN_LED);
            Delay_ms(300);
        }
        Data_Receive = 0;
    }
}

// ================= LED =================
static void Led_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE);

    GPIO_InitStructure.GPIO_Pin = GPIO_PIN_LED;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_High;   // ⭐ FIX
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;

    GPIO_Init(GPIOA, &GPIO_InitStructure);
}

// ================= BUTTON =================
static void Button_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC, ENABLE);

    GPIO_InitStructure.GPIO_Pin = GPIO_PIN_BUTTON;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_High;   // ⭐ FIX
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;

    GPIO_Init(GPIOC, &GPIO_InitStructure);
}

// ================= DELAY =================
static void Delay_ms(uint32_t ms)
{
    for (uint32_t i = 0; i < ms; i++)
        for (uint32_t j = 0; j < 5000; j++);
}

// ================= USART6 TX =================
static void USART6_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    USART_InitTypeDef USART_InitStructure;

    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART6, ENABLE);

    GPIO_InitStructure.GPIO_Pin = USART6_TX;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_High;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;   // ⭐ FIX

    GPIO_Init(USART6_GPIO, &GPIO_InitStructure);

    // ⭐ FIX AF
    GPIO_PinAFConfig(GPIOC, GPIO_PinSource6, 8);

    USART_InitStructure.USART_BaudRate = USARTx_Baud;
    USART_InitStructure.USART_WordLength = USART_WordLength_8b;
    USART_InitStructure.USART_StopBits = USART_StopBits_1;
    USART_InitStructure.USART_Parity = USART_Parity_No;
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStructure.USART_Mode = USART_Mode_Tx;

    USART_Init(USART6, &USART_InitStructure);
    USART_Cmd(USART6, ENABLE);
}

// ================= USART1 RX =================
static void USART1_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    USART_InitTypeDef USART_InitStructure;
    NVIC_InitTypeDef NVIC_InitStructure;

    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1, ENABLE);

    GPIO_InitStructure.GPIO_Pin = USART1_RX;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_High;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;

    GPIO_Init(USART1_GPIO, &GPIO_InitStructure);

    // ⭐ FIX AF
    GPIO_PinAFConfig(GPIOA, GPIO_PinSource10, 7);

    USART_InitStructure.USART_BaudRate = USARTx_Baud;
    USART_InitStructure.USART_WordLength = USART_WordLength_8b;
    USART_InitStructure.USART_StopBits = USART_StopBits_1;
    USART_InitStructure.USART_Parity = USART_Parity_No;
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStructure.USART_Mode = USART_Mode_Rx;

    USART_Init(USART1, &USART_InitStructure);

    USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);
    USART_Cmd(USART1, ENABLE);

    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);

    NVIC_InitStructure.NVIC_IRQChannel = USART1_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;

    NVIC_Init(&NVIC_InitStructure);
}

// ================= IRQ =================
void USART1_IRQHandler(void)
{
    if (USART_GetITStatus(USART1, USART_IT_RXNE) == SET)
    {
        Data_Receive = (uint8_t)USART_ReceiveData(USART1);
        USART_ClearITPendingBit(USART1, USART_IT_RXNE);
    }
}
