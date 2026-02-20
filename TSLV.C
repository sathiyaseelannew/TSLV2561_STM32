//#include <stdint.h>
//#include"stm32f4xx.h"
//#include<stdio.h>
//#include"math.h"
//#define SYSCLK_HZ 16000000
//#define SCB_CPACR (*(volatile uint32_t*)0xE000ED88)
//void dwt_delay_init(void)
//{
//    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
//    DWT->CYCCNT = 0;
//    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
//}
//void delay_us(uint32_t us)
//{
//    uint32_t cycles = us * (SYSCLK_HZ / 1000000);
//    uint32_t start = DWT->CYCCNT;
//    while ((DWT->CYCCNT - start) < cycles);
//}
//void delay_ms(uint32_t ms)
//{
//    while(ms--) delay_us(1000);
//}
//void uart2_init(void)
//{
//    // Enable GPIOA clock
//    RCC->AHB1ENR |= (1<<0);
//
//    // PA2, PA3 → Alternate Function
//    GPIOA->MODER &= ~((3<<(2*2)) | (3<<(3*2)));
//    GPIOA->MODER |=  ((2<<(2*2)) | (2<<(3*2)));
//
//    // AF7 for USART2
//    GPIOA->AFR[0] &= ~((0xF<<(2*4)) | (0xF<<(3*4)));
//    GPIOA->AFR[0] |=  ((7<<(2*4)) | (7<<(3*4)));
//
//    // Enable USART2 clock
//    RCC->APB1ENR |= (1<<17);
//
//    // Baud rate
//    USART2->BRR = 0x0683;  //16MHZ 9600
//
//    USART2->CR1 |= (1<<3);  // TE
//    USART2->CR1 |= (1<<13); // UE
//}
//void uart2_tx_char(char c)
//{
//    while(!(USART2->SR & (1<<7))); // TXE
//    USART2->DR = c;
//}
//void uart2_tx_string(char *s)
//{
//    while(*s)
//        uart2_tx_char(*s++);
//}
//void i2c_initi(){
//	    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOBEN;
//	    RCC->APB1ENR |= RCC_APB1ENR_I2C1EN;
//
//	    GPIOB->MODER &= ~((3<<(8*2)) | (3<<(9*2)));
//	    GPIOB->MODER |=  ((2<<(8*2)) | (2<<(9*2)));
//
//	    GPIOB->AFR[1] |= (4<<((8-8)*4)) | (4<<((9-8)*4));
//
//	    GPIOB->OTYPER |= (1<<8) | (1<<9);
//	    GPIOB->OSPEEDR |= (3<<(8*2)) | (3<<(9*2));
//	    GPIOB->PUPDR |= (1<<(8*2)) | (1<<(9*2));
//
//	    I2C1->CR1 |= I2C_CR1_SWRST;
//	    I2C1->CR1 &= ~I2C_CR1_SWRST;
//
//	    I2C1->CR2 = 16;
//	    I2C1->CCR = 80;
//	    I2C1->TRISE = 17;
//
//	    I2C1->CR1 |= I2C_CR1_PE;
//}
//void tslv_initi(){
//	delay_ms(100);
//	byte_write(0x39,0x00,0x03);//power on and ADC enable
//	delay_ms(100);
//	byte_write(0x39,0x01,0x02);//integration time+gain set
//	delay_ms(1000);
//}
//void byte_write(uint8_t slave_addr,uint8_t reg_addr,uint8_t data)
//{
//    while(I2C1->SR2 & I2C_SR2_BUSY);
//
//    I2C1->CR1 |= I2C_CR1_START;
//    while(!(I2C1->SR1 & I2C_SR1_SB));
//
//    I2C1->DR = slave_addr << 1;
//    while(!(I2C1->SR1 & I2C_SR1_ADDR));
//    (void)I2C1->SR2;
//
//    while(!(I2C1->SR1 & I2C_SR1_TXE));
//
//    I2C1->DR = 0x80 | reg_addr;   // 🔥 IMPORTANT FIX
//
//    while(!(I2C1->SR1 & I2C_SR1_TXE));
//    I2C1->DR = data;
//
//    while(!(I2C1->SR1 & I2C_SR1_BTF));
//    I2C1->CR1 |= I2C_CR1_STOP;
//}
//void I2C_Read(uint8_t slave_addr, uint8_t start_reg,uint8_t *buf,int len)
//	{
//    while(I2C1->SR2 & I2C_SR2_BUSY);
//
//    I2C1->CR1 |= I2C_CR1_START;
//    while(!(I2C1->SR1 & I2C_SR1_SB));
//
//    I2C1->DR = slave_addr << 1;
//    while(!(I2C1->SR1 & I2C_SR1_ADDR));
//    (void)I2C1->SR2;
//
//    while(!(I2C1->SR1 & I2C_SR1_TXE));
//    I2C1->DR = 0x80|start_reg;
//    while(!(I2C1->SR1 & I2C_SR1_BTF));
//
//    I2C1->CR1 |= I2C_CR1_START;
//    while(!(I2C1->SR1 & I2C_SR1_SB));
//
//    I2C1->DR = (slave_addr << 1) | 1;
//    while(!(I2C1->SR1 & I2C_SR1_ADDR));
//    (void)I2C1->SR2;
//
//    I2C1->CR1 |= I2C_CR1_ACK;
//    for(int i=1;i<=len;i++)
//    {
//        if(i == len)
//            {I2C1->CR1 &= ~I2C_CR1_ACK;}
//        while(!(I2C1->SR1 & I2C_SR1_RXNE));
//        *buf++ = I2C1->DR;
//    }
//    I2C1->CR1 |= I2C_CR1_STOP;
//}
//
//float luxCALCULATIONS(uint16_t CH0, uint16_t CH1){
//	float lux;
//	if(CH0==0){
//		lux=0;
//	}
//	else{
//		float ratio=(float)CH1/CH0;
//		if(ratio<=0.50){
//			lux=(0.0304*CH0)-(0.062*CH1*pow(ratio,1.4));
//		}
//		else if(ratio<=0.61){
//					lux=(0.0224*CH0)-(0.031*CH1);
//			}
//		else if(ratio<=0.80){
//					lux=(0.0128*CH0)-(0.0153*CH1);
//			}
//		else if(ratio<=1.30){
//					lux=(0.00146*CH0)-(0.00112*CH1);
//			}
//	}
//	return lux;
//}
//int main(void)
//{
//	SCB_CPACR |=(0xF<<20);
//	uart2_init();
//	dwt_delay_init();
//	i2c_initi();
//	tslv_initi();
//	uint8_t arr[4];
//	uint16_t ch0,ch1;
//	char buf[128];
//	while(1){
//			I2C_Read(0x39,0x0C,arr,4);
//			ch0=(arr[1]<<8)|arr[0];
//			ch1=(arr[3]<<8)|arr[2];
//			float lux=luxCALCULATIONS(ch0,ch1);
//			sprintf(buf,"CH0: %u CH1: %u lux:%.2f\r\n",ch0,ch1,lux);
//			uart2_tx_string(buf);
//			delay_ms(500);
//	}
//	return 0;
//}




#include <stdint.h>
#include "stm32f4xx.h"
#include <stdio.h>
#include <math.h>

#define SYSCLK_HZ 16000000
#define SCB_CPACR (*(volatile uint32_t*)0xE000ED88)
#define TSL_ADDR 0x39

void dwt_delay_init(void)
{
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    DWT->CYCCNT = 0;
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
}

void delay_us(uint32_t us)
{
    uint32_t cycles = us * (SYSCLK_HZ / 1000000);
    uint32_t start = DWT->CYCCNT;
    while ((DWT->CYCCNT - start) < cycles);
}

void delay_ms(uint32_t ms)
{
    while(ms--) delay_us(1000);
}

void uart2_init(void)
{
    RCC->AHB1ENR |= (1<<0); // GPIOA
    GPIOA->MODER &= ~((3<<(2*2)) | (3<<(3*2)));
    GPIOA->MODER |=  ((2<<(2*2)) | (2<<(3*2)));
    GPIOA->AFR[0] &= ~((0xF<<(2*4)) | (0xF<<(3*4)));
    GPIOA->AFR[0] |=  ((7<<(2*4)) | (7<<(3*4)));
    RCC->APB1ENR |= (1<<17); // USART2
    USART2->BRR = 0x0683;  // 16MHz 9600 baud
    USART2->CR1 |= (1<<3) | (1<<13); // TE + UE
}

void uart2_tx_char(char c)
{
    while(!(USART2->SR & (1<<7)));
    USART2->DR = c;
}

void uart2_tx_string(char *s)
{
    while(*s)
        uart2_tx_char(*s++);
}

void i2c_initi()
{
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOBEN;
    RCC->APB1ENR |= RCC_APB1ENR_I2C1EN;

    GPIOB->MODER &= ~((3<<(8*2)) | (3<<(9*2)));
    GPIOB->MODER |=  ((2<<(8*2)) | (2<<(9*2)));
    GPIOB->AFR[1] |= (4<<((8-8)*4)) | (4<<((9-8)*4));
    GPIOB->OTYPER |= (1<<8) | (1<<9);
    GPIOB->OSPEEDR |= (3<<(8*2)) | (3<<(9*2));
    GPIOB->PUPDR |= (1<<(8*2)) | (1<<(9*2));

    I2C1->CR1 |= I2C_CR1_SWRST;
    I2C1->CR1 &= ~I2C_CR1_SWRST;

    I2C1->CR2 = 16;
    I2C1->CCR = 80;
    I2C1->TRISE = 17;
    I2C1->CR1 |= I2C_CR1_PE;
}

void byte_write(uint8_t slave_addr,uint8_t reg_addr,uint8_t data)
{
    while(I2C1->SR2 & I2C_SR2_BUSY);
    I2C1->CR1 |= I2C_CR1_START;
    while(!(I2C1->SR1 & I2C_SR1_SB));
    I2C1->DR = slave_addr << 1;
    while(!(I2C1->SR1 & I2C_SR1_ADDR));
    (void)I2C1->SR2;
    while(!(I2C1->SR1 & I2C_SR1_TXE));
    I2C1->DR = 0x80 | reg_addr; // command bit
    while(!(I2C1->SR1 & I2C_SR1_TXE));
    I2C1->DR = data;
    while(!(I2C1->SR1 & I2C_SR1_BTF));
    I2C1->CR1 |= I2C_CR1_STOP;
}

void I2C_Read(uint8_t slave_addr, uint8_t start_reg,uint8_t *buf,int len)
{
    while(I2C1->SR2 & I2C_SR2_BUSY);
    I2C1->CR1 |= I2C_CR1_START;
    while(!(I2C1->SR1 & I2C_SR1_SB));
    I2C1->DR = slave_addr << 1;
    while(!(I2C1->SR1 & I2C_SR1_ADDR));
    (void)I2C1->SR2;
    while(!(I2C1->SR1 & I2C_SR1_TXE));
    I2C1->DR = 0x80|start_reg;
    while(!(I2C1->SR1 & I2C_SR1_BTF));

    I2C1->CR1 |= I2C_CR1_START;
    while(!(I2C1->SR1 & I2C_SR1_SB));
    I2C1->DR = (slave_addr << 1) | 1;
    while(!(I2C1->SR1 & I2C_SR1_ADDR));
    (void)I2C1->SR2;
    I2C1->CR1 |= I2C_CR1_ACK;

    for(int i=1;i<=len;i++)
    {
        if(i==len) I2C1->CR1 &= ~I2C_CR1_ACK;
        while(!(I2C1->SR1 & I2C_SR1_RXNE));
        *buf++ = I2C1->DR;
    }
    I2C1->CR1 |= I2C_CR1_STOP;
}

void tslv_set_timing(uint8_t gain)
{
    // 402ms integration time + gain
    byte_write(TSL_ADDR, 0x01, 0x02 | gain);
}

void tslv_initi()
{
    delay_ms(100);
    byte_write(TSL_ADDR, 0x00, 0x03); // Power ON + ADC enable
    tslv_set_timing(0x10); // Start with 16x gain
    delay_ms(1000);
}

void tslv_read_channels(uint16_t *ch0,uint16_t *ch1)
{
    uint8_t arr[4];
    uint16_t tmp_ch0,tmp_ch1;
    uint8_t gain = 0x10; // start with 16x

    tslv_set_timing(gain);
    delay_ms(500);
    I2C_Read(TSL_ADDR, 0x0C, arr, 4);
    tmp_ch0 = (arr[1]<<8)|arr[0];
    tmp_ch1 = (arr[3]<<8)|arr[2];

    // Auto-gain logic
    if(tmp_ch0 > 60000 && gain==0x10) // too bright
    {
        gain = 0x00; // switch to 1x
        tslv_set_timing(gain);
        delay_ms(500);
        I2C_Read(TSL_ADDR, 0x0C, arr, 4);
        tmp_ch0 = (arr[1]<<8)|arr[0];
        tmp_ch1 = (arr[3]<<8)|arr[2];
    }
    else if(tmp_ch0 < 100 && gain==0x00) // too dark
    {
        gain = 0x10; // switch to 16x
        tslv_set_timing(gain);
        delay_ms(500);
        I2C_Read(TSL_ADDR, 0x0C, arr, 4);
        tmp_ch0 = (arr[1]<<8)|arr[0];
        tmp_ch1 = (arr[3]<<8)|arr[2];
    }

    *ch0 = tmp_ch0;
    *ch1 = tmp_ch1;
}

float luxCALCULATIONS(uint16_t CH0,uint16_t CH1)
{
    float lux;
    if(CH0==0) return 0;
    float ratio = (float)CH1 / CH0;
    if(ratio <= 0.50) lux = 0.0304*CH0 - 0.062*CH1*pow(ratio,1.4);
    else if(ratio <= 0.61) lux = 0.0224*CH0 - 0.031*CH1;
    else if(ratio <= 0.80) lux = 0.0128*CH0 - 0.0153*CH1;
    else if(ratio <= 1.30) lux = 0.00146*CH0 - 0.00112*CH1;
    else lux = 0;
    return lux;
}

int main(void)
{
    SCB_CPACR |= (0xF<<20);
    uart2_init();
    dwt_delay_init();
    i2c_initi();
    tslv_initi();

    uint16_t ch0,ch1;
    char buf[128];

    while(1)
    {
        tslv_read_channels(&ch0,&ch1);
        float lux = luxCALCULATIONS(ch0,ch1);
        sprintf(buf,"CH0:%u  CH1:%u  Lux:%.2f\r\n",ch0,ch1,lux);
        uart2_tx_string(buf);
        delay_ms(500);
    }
}
