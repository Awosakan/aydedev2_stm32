#include "main.h"
#include "stm32f4xx_it.h"

// Dışarıdan Alınan Çevre Birimleri
extern UART_HandleTypeDef huart1;
extern UART_HandleTypeDef huart2;
extern DMA_HandleTypeDef hdma_usart1_rx;
extern TIM_HandleTypeDef htim3;

// FreeRTOS zamanlayıcı fonksiyonları
extern void xPortSysTickHandler(void);
extern int xTaskGetSchedulerState(void);
#define taskSCHEDULER_NOT_STARTED 0

/******************************************************************************/
/*           Cortex-M4 İşlemci Hata ve Sistem Kesme Servis Rutinleri          */
/******************************************************************************/

void NMI_Handler(void) {
    while (1) {}
}

void HardFault_Handler(void) {
    // Motorları anında kilitli modda kapat
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 1500);
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, 1500);
    while (1) {}
}

void MemManage_Handler(void) {
    while (1) {}
}

void BusFault_Handler(void) {
    while (1) {}
}

void UsageFault_Handler(void) {
    while (1) {}
}

void DebugMon_Handler(void) {
}

// Not: SVC_Handler ve PendSV_Handler rutinleri, FreeRTOS port.c 
// dosyası tarafından doğrudan tanımlanmaktadır (Assembly seviyesinde).
// Makefile veya IDE'de çakışma olmaması için burada tanımlanmamıştır.

void SysTick_Handler(void) {
    HAL_IncTick(); // HAL Zamanlayıcısını Güncelle (1 ms)
    
    // Eğer FreeRTOS zamanlayıcısı başladıysa FreeRTOS tick'ini de ilerlet
    if (xTaskGetSchedulerState() != taskSCHEDULER_NOT_STARTED) {
        xPortSysTickHandler();
    }
}

/******************************************************************************/
/*                 STM32F405 Çevre Birimi Kesme Servis Rutinleri              */
/******************************************************************************/

// USART1 RX DMA2 Stream 5 Kesmesi
void DMA2_Stream5_IRQHandler(void) {
    HAL_DMA_IRQHandler(&hdma_usart1_rx);
}

// USART1 Global Kesmesi (Telefon Haberleşmesi)
void USART1_IRQHandler(void) {
    HAL_UART_IRQHandler(&huart1);
}

// USART2 Global Kesmesi (GPS Haberleşmesi)
void USART2_IRQHandler(void) {
    HAL_UART_IRQHandler(&huart2);
}

// EXTI15_10 (PC13 Acil Durdurma Butonu)
void EXTI15_10_IRQHandler(void) {
    HAL_GPIO_IRQHandler(EMERGENCY_STOP_PIN);
}
