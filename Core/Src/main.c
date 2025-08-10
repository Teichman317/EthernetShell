/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "lwip.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "lwip.h"
#include <string.h>        // Initializes the LwIP stack, enabling IP networking.
#include "lwip/udp.h"       // Provides UDP protocol handling, including packet receive/bind/send.
#include "lwip/ip_addr.h"   // Structures and helper functions for working with IP addresses.
#include "lwip/pbuf.h"      // Defines packet buffer structures used to hold network data.
#include "lwip/netif.h"     // Functions to manage network interfaces, including gnetif.
#include "lwip/dhcp.h"      // DHCP client functionality to acquire dynamic IPs.
#include "ethernetif.h"     // ST's Ethernet driver glue layer for linking with LwIP.
#include <stdbool.h>
#include "lwip/ip_addr.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define PACKET_ID    0x03  // Response packet
#define PACKET_KEY  0xAA  // Protocol key
#define RESPONSE_SIZE       28    // Fixed packet size
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
extern struct netif gnetif;// Global handle to the network interface for IP, MAC, link status, etc.
static ip_addr_t last_ip = {0};// Tracks previously assigned IP for change detection.
static struct udp_handle *udp_handle = NULL;// UDP protocol control block for managing a UDP session.
static uint8_t response[RESPONSE_SIZE];  // Global response buffer
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */
void udp_receive_callback(void *arg, struct udp_handle *pcb, struct pbuf *p, const ip_addr_t *addr, u16_t port);
void service_network_events(void);
//void service_user_button(void);
//void send_output_response(void);
void build_output_response(void);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_USART3_UART_Init();
  printf("Hello from UART3\r\n");

  MX_LWIP_Init();
  /* USER CODE BEGIN 2 */
  HAL_Delay(100);
   printf("Hello");
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */
	  service_network_events();
    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure LSE Drive Capability
  */
  HAL_PWR_EnableBkUpAccess();

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_BYPASS;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 4;
  RCC_OscInitStruct.PLL.PLLN = 216;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 9;
  RCC_OscInitStruct.PLL.PLLR = 2;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Activate the Over-Drive mode
  */
  if (HAL_PWREx_EnableOverDrive() != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_7) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */
#pragma message("✅ Using custom _write()")

int _write(int file, char *data, int len)
{
    HAL_UART_Transmit(&huart3, (uint8_t*)data, len, HAL_MAX_DELAY);
    return len;
}

void udp_receive_callback(void *arg, struct udp_handle *pcb, struct pbuf *p,
                          const ip_addr_t *addr, u16_t port)
{
    if (p != NULL) {
        printf("📥 Packet from %s:%u\r\n", ipaddr_ntoa(addr), port);

        for (uint16_t i = 0; i < p->len; ++i) {
            printf("%02X ", ((uint8_t*)p->payload)[i]);
        }
        printf("\r\n");

        if (p->len == 4 &&
            ((uint8_t*)p->payload)[0] == 0x02 &&
            ((uint8_t*)p->payload)[1] == 0xAA) {

             // Optional: build and send response
            struct pbuf *out = pbuf_alloc(PBUF_TRANSPORT, RESPONSE_SIZE, PBUF_RAM);
            if (out && udp_handle) {
                memcpy(out->payload, response, RESPONSE_SIZE);
                udp_sendto(pcb, out, addr, port);
                pbuf_free(out);
                printf("📤 Output response sent\n");
            } else {
                printf("🚨 Failed to allocate response pbuf\n");
            }
        }

        pbuf_free(p);
    }
}



void service_network_events(void) {
    if (!ip_addr_isany(&gnetif.ip_addr) &&
        !ip_addr_cmp(&gnetif.ip_addr, &last_ip) &&
        udp_handle == NULL) {

        printf("New IP: %s\r\n", ipaddr_ntoa(&gnetif.ip_addr));
       // HAL_Delay(1000);// Optional delay to allow stack stabilization

        static uint32_t ip_change_time = 0;
        // Optional delay to allow stack stabilization
        if (udp_handle == NULL &&
            !ip_addr_isany(&gnetif.ip_addr) &&
            !ip_addr_cmp(&gnetif.ip_addr, &last_ip)) {

            printf("New IP: %s\r\n", ipaddr_ntoa(&gnetif.ip_addr));
            ip_change_time = HAL_GetTick();
            ip_addr_set(&last_ip, &gnetif.ip_addr);
        }

        if (udp_handle == NULL && HAL_GetTick() - ip_change_time > 250) {
            udp_handle = udp_new();
            // Bind + setup continues...
        }
        if (udp_handle != NULL) {
            udp_remove(udp_handle);  // Clean up old handle
            udp_handle = NULL;
        }

        udp_handle = udp_new();
        if (udp_handle != NULL) {
            err_t err = udp_bind(udp_handle, IP_ADDR_ANY, 5005);
            if (err == ERR_OK) {
                udp_recv(udp_handle, udp_receive_callback, NULL);
                printf("UDP listener bound to port 5005\r\n");
                ip_addr_set(&last_ip, &gnetif.ip_addr);
            } else {
                printf("UDP bind failed: %d\r\n", err);
                udp_remove(udp_handle);
                udp_handle = NULL;
            }
        } else {
            printf("UDP allocation failed!\r\n");
        }
    }
    MX_LWIP_Process();  // Service the network stack
}




/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
