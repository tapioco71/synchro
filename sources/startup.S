/* -*- mode: asm; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*- */
/* startup.S */
/*
 *
 * Copyright 2022-2026 Angelo Rossi <angelo.rossi.homelab@gmail.com>
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 *
 * 1. Redistributions of source code must retain the above copyright notice,
 *    this list of conditions and the following disclaimer.
 *
 * 2. Redistributions in binary form must reproduce the above copyright notice,
 *    this list of conditions and the following disclaimer in the documentation
 *    and/or other materials provided with the distribution.
 *
 * 3. Neither the name of the copyright holder nor the names of its contributors
 *    may be used to endorse or promote products derived from this software
 *    without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE
 * LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
 * SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
 * INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
 * CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
 * ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 */

/*
 * STM32H7 exceptions vectors
 */

        .nolist
        .syntax unified
        .cpu cortex-m7
        .fpu fpv5-d16
        .thumb

	.type Default_Handler, %function
	.type Reset_Hander, %function

        .global g_pfnVectors
        .global Default_Handler
	/* .global exitRun0Mode */

        /* start address for the initialization values of the .data section.
           defined in linker script */
        .word _sidata

        /* start address for the .data section. defined in linker script */
        .word _sdata

        /* end address for the .data section. defined in linker script */
        .word _edata

        /* start address for the .bss section. defined in linker script */
        .word _sbss

        /* end address for the .bss section. defined in linker script */
        .word _ebss

/*
 * This is the code that gets called when the processor first
 * starts execution following a reset event. Only the absolutely
 * necessary set is performed, after which the application
 * supplied main() routine is called.
*/

        .section .text.Reset_Handler
        .weak Reset_Handler
        .thumb_set Reset_Handler,Default_Handler

/*
 * This is the code that gets called when the processor receives an
 * unexpected interrupt.  This simply enters an infinite loop, preserving
 * the system state for examination by a debugger.
 */

        .section .text.Default_Handler, "ax", %progbits

Default_Handler:
Infinite_Loop:
        b Infinite_Loop

        .size Default_Handler, .-Default_Handler

        /******************************************************************************
        *
        * The minimal vector table for a Cortex M3. Note that the proper constructs
        * must be placed on this to ensure that it ends up at physical address
        * 0x0000.0000.
        *
        *******************************************************************************/

        .section .isr_vector, "a", %progbits
        .type g_pfnVectors, %object
        .size g_pfnVectors, .-g_pfnVectors

g_pfnVectors:
        .word _estack                           /* Reserved, pointer to CPU initial stack */
        .word Reset_Handler                     /* Reset                        */
        .word NMI_Handler                       /* Non maskable interrupt. The HSE clock security system (CSS) is linked to the NMI vector */
        .word HardFault_Handler                 /* All class of fault           */
        .word MemManage_Handler                 /* Memory management            */
        .word BusFault_Handler                  /* Prefetch fault, memory access fault  */
	.word UsageFault_Handler                /* Undefined instruction or illegal state       */
	.word 0
	.word 0
	.word 0
	.word 0
	.word SVCall_Handler                    /* System service call via SWI instruction   */
	.word DebugMonitor_Handler              /* Debug Monitor        */
	.word 0
	.word PendSV_Handler                    /* Pendable request for system service  */
	.word SysTick_Handler                   /* System Tick timer    */

	/* External Interrupts */
	.word WWDG1_IRQHandler                  /* Window WatchDog                 */
	.word PVD_PVM_IRQHandler                /* PVD through EXTI Line detection */
	.word RTC_TAMP_STAMP_CSS_LSE_IRQHandler /* Tamper and TimeStamps through the EXTI line */
	.word RTC_WKUP_IRQHandler               /* RTC Wakeup through the EXTI line */
	.word FLASH_IRQHandler                  /* FLASH                          */
	.word RCC_IRQHandler                    /* RCC                            */
	.word EXTI0_IRQHandler                  /* EXTI Line0                     */
	.word EXTI1_IRQHandler                  /* EXTI Line1                     */
	.word EXTI2_IRQHandler                  /* EXTI Line2                     */
	.word EXTI3_IRQHandler                  /* EXTI Line3                     */
	.word EXTI4_IRQHandler                  /* EXTI Line4                     */
	.word DMA1_STR0_IRQHandler              /* DMA1 Stream 0                  */
	.word DMA1_STR1_IRQHandler              /* DMA1 Stream 1                  */
	.word DMA1_STR2_IRQHandler              /* DMA1 Stream 2                  */
	.word DMA1_STR3_IRQHandler              /* DMA1 Stream 3                  */
	.word DMA1_STR4_IRQHandler              /* DMA1 Stream 4                  */
	.word DMA1_STR5_IRQHandler              /* DMA1 Stream 5                  */
	.word DMA1_STR6_IRQHandler              /* DMA1 Stream 6                  */
	.word ADC1_2_IRQHandler                 /* ADC1 and ADC2 global interrupt */
	.word FDCAN1_IT0_IRQHandler             /* FDCAN1 interrupt line 0        */
	.word FDCAN2_IT0_IRQHandler             /* FDCAN2 interrupt line 0        */
	.word FDCAN1_IT1_IRQHandler             /* FDCAN1 interrupt line 1        */
	.word FDCAN2_IT1_IRQHandler             /* FDCAN2 interrupt line 1        */
	.word EXTI9_5_IRQHandler                /* EXTI Line[9:5] interrupts      */
	.word TIM1_BRK_IRQHandler               /* TIM1 break interrupt           */
	.word TIM1_UP_IRQHandler                /* TIM1 update interrupt          */
	.word TIM1_TRG_COM_IRQHandler           /* TIM1 trigger and commutation interrupts */
	.word TIM1_CC_IRQHandler                /* TIM1 capture/compare interrupt */
	.word TIM2_IRQHandler                   /* TIM2 global interrupt          */
	.word TIM3_IRQHandler                   /* TIM3 global interrupt          */
	.word TIM4_IRQHandler                   /* TIM4 global interrupt          */
	.word I2C1_EV_IRQHandler                /* I2C1 event interrupt           */
	.word I2C1_ER_IRQHandler                /* I2C1 global error interrupt    */
	.word I2C2_EV_IRQHandler                /* I2C2 event interrupt           */
	.word I2C2_ER_IRQHandler                /* I2C2 global error interrupt    */
	.word SPI1_IRQHandler                   /* SPI1 global interrupt          */
	.word SPI2_IRQHandler                   /* SPI2 global interrupt          */
	.word USART1_IRQHandler                 /* USART1 global interrupt        */
	.word USART2_IRQHandler                 /* USART2 global interrupt        */
	.word USART3_IRQHandler                 /* USART3 global interrupt        */
	.word EXTI15_10_IRQHandler              /* EXTI Line[15:10] interrupts    */
	.word RTC_ALARM_IRQHandler              /* RTC alarms (A and B) through EXTI lines */
	.word 0
	.word TIM8_BRK_TIM12_IRQHandler         /* TIM8 Break interrupt and TIM12 global interrupt */
	.word TIM8_UP_TIM13_IRQHandler          /* TIM8 Update interrupt and TIM13 global interrupt */
	.word TIM8_TRG_COM_TIM14_IRQHandler     /* TIM8 trigger/commutation interrupt and TIM14 global interrupt */
	.word TIM8_CC_IRQHandler                /* TIM8 capture/compare interrupt */
	.word DMA1_STR7_IRQHandler              /* DMA1 stream 7 global interrupt */
	.word FMC_IRQHandler                    /* FMC global interrupt           */
	.word SDMMC1_IRQHandler                 /* SDMMC1 global interrupt        */
	.word TIM5_IRQHandler                   /* TIM5 global interrupt          */
	.word SPI3_IRQHandler                   /* SPI3 global interrupt          */
	.word UART4_IRQHandler                  /* UART4 global interrupt         */
	.word UART5_IRQHandler                  /* UART5 global interrupt         */
	.word TIM6_DAC_IRQHandler               /* TIM6 global interrupt and DAC1 and DAC2 interrupts */
	.word TIM7_IRQHandler                   /* TIM7 global interrupt          */
	.word DMA2_STR0_IRQHandler              /* DMA2 Stream 0 global interrupt */
	.word DMA2_STR1_IRQHandler              /* DMA2 Stream 1 global interrupt */
	.word DMA2_STR2_IRQHandler              /* DMA2 Stream 2 global interrupt */
	.word DMA2_STR3_IRQHandler              /* DMA2 Stream 3 global interrupt */
	.word DMA2_STR4_IRQHandler              /* DMA2 Stream 4 global interrupt */
	.word ETH_IRQHandler                    /* Ethernet interrupt             */
	.word ETH_WKUP_IRQHandler               /* ETHERNET wakeup interrupt through EXTI line */
	.word FDCAN_CAL_IRQHandler              /* FDCAN calibration interrupt    */
	.word 0
	.word 0
	.word 0
	.word 0
	.word DMA2_STR5_IRQHandler              /* DMA2 Stream 5 global interrupt */
	.word DMA2_STR6_IRQHandler              /* DMA2 Stream 6 global interrupt */
	.word DMA2_STR7_IRQHandler              /* DMA2 Stream 7 global interrupt */
	.word USART6_IRQHandler                 /* USART6 global interrupt        */
	.word I2C3_EV_IRQHandler                /* I2C3 event interrupt           */
	.word I2C3_ER_IRQHandler                /* I2C3 error interrupt           */
	.word OTG_HS_EP1_OUT_IRQHandler         /* USB OTG_HS OUT endpoint1 global interrupt */
	.word OTG_HS_EP1_IN_IRQHandler          /* USB OTG_HS IN endpoint1 global interrupt */
	.word OTG_HS_WKUP_IRQHandler            /* USB OTG_HS wakeup interrupt through EXTI line */
	.word OTG_HS_IRQHandler                 /* USB OTG_HS global interrupt    */
	.word DCMI_PSSI_IRQHandler              /* DCMI/PSSI global interrupt     */
	.word CRYP_IRQHandler                   /* CRYP global interrupt          */
	.word HASH_RNG_IRQHandler               /* HASH OR RNG interrupt          */
	.word FPU_IRQHandler                    /* CPU FPU global interrupt       */
        .word UART7_IRQHandler                  /* UART7 global interrupt         */
        .word UART8_IRQHandler                  /* UART8 global interrupt         */
        .word SPI4_IRQHandler                   /* SPI4 global interrupt          */
        .word SPI5_IRQHandler                   /* SPI5 global interrupt          */
        .word SPI6_IRQHandler                   /* SPI6 global interrupt          */
        .word SAI1_IRQHandler                   /* SAI1 global interrupt          */
        .word LTDC_IRQHandler                   /* LCD-TFT global interrupt       */
        .word LTDC_ERR_IRQHandler               /* LCD-TFT global Error interrupt */
        .word DMA2D_IRQHandler                  /* DMA2D global interrupt         */
        .word 0
        .word OCTOSPI1_IRQHandler               /* OCTOSPI1 global interrupt      */
        .word LPTIM1_IRQHandler                 /* LPTIM1 global interrupt        */
        .word CEC_IRQHandler                    /* HDMI-CEC global interrupt      */
        .word I2C4_EV_IRQHandler                /* I2C4 event interrupt           */
        .word I2C4_ER_IRQHandler                /* I2C4 error interrupt           */
        .word SPDIF_IRQHandler                  /* SPDIFRX global interrupt       */
        .word 0
        .word 0
        .word 0
        .word 0
        .word DMAMUX1_OVR_IRQHandler            /* DMAMUX overrun interrupt       */
        .word 0
        .word 0
        .word 0
        .word 0
        .word 0
        .word 0
        .word 0
        .word DFSDM1_FLT0_IRQHandler            /* DFSDM1 filter 0 interrupt      */
        .word DFSDM1_FLT1_IRQHandler            /* DFSDM1 filter 1 interrupt      */
        .word DFSDM1_FLT2_IRQHandler            /* DFSDM1 filter 2 interrupt      */
        .word DFSDM1_FLT3_IRQHandler            /* DFSDM1 filter 3 interrupt      */
        .word 0
        .word SWPMI1_IRQHandler                 /* SWPMI global interrupt OR Slave Resume asynchronous interrupt */
        .word TIM15_IRQHandler                  /* TIM15 global interrupt         */
        .word TIM16_IRQHandler                  /* TIM16 global interrupt         */
        .word TIM17_IRQHandler                  /* TIM17 global interrupt         */
        .word MDIOS_WKUP_IRQHandler             /* MDIOS wakeup interrupt through EXTI line */
        .word MDIOS_IRQHandler                  /* MDIO global interrupt          */
        .word 0
        .word MDMA_IRQHandler                   /* MDMA global interrupt        */
        .word 0
        .word SDMMC2_IRQHandler                 /* SDMMC2 global interrupt        */
        .word HSEM0_IRQHandler                  /* HSEM global interrupt 1        */
        .word 0
        .word ADC3_IRQHandler                   /* ADC3 global interrupt          */
        .word DMAMUX2_OVR_IRQHandler            /* DMAMUX2 overrun interrupt      */
        .word BDMA_CH0_IRQHandler               /* BDMA channel 0 interrupt       */
        .word BDMA_CH1_IRQHandler               /* BDMA channel 1 interrupt       */
        .word BDMA_CH2_IRQHandler               /* BDMA channel 2 interrupt       */
        .word BDMA_CH3_IRQHandler               /* BDMA channel 3 interrupt       */
        .word BDMA_CH4_IRQHandler               /* BDMA channel 4 interrupt       */
        .word BDMA_CH5_IRQHandler               /* BDMA channel 5 interrupt       */
        .word BDMA_CH6_IRQHandler               /* BDMA channel 6 interrupt       */
        .word BDMA_CH7_IRQHandler               /* BDMA channel 7 interrupt       */
        .word COMP_IRQHandler                   /* COMP1 and COMP2 global interrupt */
        .word LPTIM2_IRQHandler                 /* LPTIM2 global interrupt        */
        .word LPTIM3_IRQHandler                 /* LPTIM3 global interrupt        */
        .word LPTIM4_IRQHandler                 /* LPTIM4 global interrupt        */
        .word LPTIM5_IRQHandler                 /* LPTIM5 global interrupt        */
        .word LPUART_IRQHandler                 /* LPUART1 global interrupt       */
        .word 0
        .word CRS_IRQHandler                    /* Clock recovery global interrupt */
        .word ECC_DIAG_IT_IRQHandler            /* ECC diagnostic global interrupt */
        .word SAI4_IRQHandler                   /* SAI4 global interrupt          */
        .word TEMP_IT_IRQHandler                /* Temperature sensor global interrupt */
        .word 0
        .word WKUP_IRQHandler                   /* Interrupt for 4 wakeups pins (1, 2, 4, 6) through EXTI line */
        .word OCTOSPI2_IRQHandler               /* OCTOSPI2 global interrupt      */
        .word OTFDEC1_IRQHandler                /* OTFDEC1 interrupt              */
        .word OTFDEC2_IRQHandler                /* OTFDEC2 interrupt              */
        .word FMAC_IRQHandler                   /* FMAC interrupt                 */
        .word CORDIC_IT_IRQHandler              /* CORDIC interrupt               */
        .word UART9_IRQHandler                  /* UART9 interrupt                */
        .word USART10_IRQHandler                /* USART10 interrupt              */
        .word I2C5_EV_IRQHandler                /* I2C5 event interrupt           */
        .word I2C5_ER_IRQHandler                /* I2C5 error interrupt           */
        .word FDCAN3_IT0_IRQHandler             /* FDCAN3 interrupt line 0        */
        .word FDCAN3_IT1_IRQHandler             /* FDCAN3 interrupt line 1        */
        .word TIM23_IRQHandler                  /* TIM23 global interrupt         */
        .word TIM24_IRQHandler                  /* TIM24 global interrupt         */

	/*******************************************************************************
	*
	* Provide weak aliases for each Exception handler to the Default_Handler.
	* As they are weak aliases, any function with the same name will override
	* this definition.
	*
	*******************************************************************************/

        .weak      Reset_Handler
        .thumb_set Reset_Handler,Default_Handler

	.weak      NMI_Handler
	.thumb_set NMI_Handler,Default_Handler

	.weak      HardFault_Handler
	.thumb_set HardFault_Handler,Default_Handler

	.weak      MemManage_Handler
	.thumb_set MemManage_Handler,Default_Handler

	.weak      BusFault_Handler
	.thumb_set BusFault_Handler,Default_Handler

	.weak      UsageFault_Handler
	.thumb_set UsageFault_Handler,Default_Handler

	.weak      SVCall_Handler
	.thumb_set SVCall_Handler,Default_Handler

	.weak      DebugMonitor_Handler
	.thumb_set DebugMonitor_Handler,Default_Handler

	.weak      PendSV_Handler
	.thumb_set PendSV_Handler,Default_Handler

	.weak      SysTick_Handler
	.thumb_set SysTick_Handler,Default_Handler

        .weak      WWDG1_IRQHandler
	.thumb_set WWDG1_IRQHandler,Default_Handler

	.weak      PVD_PVM_IRQHandler
	.thumb_set PVD_PVM_IRQHandler,Default_Handler

	.weak      RTC_TAMP_STAMP_CSS_LSE_IRQHandler
	.thumb_set RTC_TAMP_STAMP_CSS_LSE_IRQHandler,Default_Handler

	.weak      RTC_WKUP_IRQHandler
	.thumb_set RTC_WKUP_IRQHandler,Default_Handler

	.weak      FLASH_IRQHandler
	.thumb_set FLASH_IRQHandler,Default_Handler

	.weak      RCC_IRQHandler
	.thumb_set RCC_IRQHandler,Default_Handler

	.weak      EXTI0_IRQHandler
	.thumb_set EXTI0_IRQHandler,Default_Handler

	.weak      EXTI1_IRQHandler
	.thumb_set EXTI1_IRQHandler,Default_Handler

	.weak      EXTI2_IRQHandler
	.thumb_set EXTI2_IRQHandler,Default_Handler

	.weak      EXTI3_IRQHandler
	.thumb_set EXTI3_IRQHandler,Default_Handler

	.weak      EXTI4_IRQHandler
	.thumb_set EXTI4_IRQHandler,Default_Handler

	.weak      DMA1_STR0_IRQHandler
	.thumb_set DMA1_STR0_IRQHandler,Default_Handler

	.weak      DMA1_STR1_IRQHandler
	.thumb_set DMA1_STR1_IRQHandler,Default_Handler

	.weak      DMA1_STR2_IRQHandler
	.thumb_set DMA1_STR2_IRQHandler,Default_Handler

	.weak      DMA1_STR3_IRQHandler
	.thumb_set DMA1_STR3_IRQHandler,Default_Handler

	.weak      DMA1_STR4_IRQHandler
	.thumb_set DMA1_STR4_IRQHandler,Default_Handler

	.weak      DMA1_STR5_IRQHandler
	.thumb_set DMA1_STR5_IRQHandler,Default_Handler

	.weak      DMA1_STR6_IRQHandler
	.thumb_set DMA1_STR6_IRQHandler,Default_Handler

	.weak      ADC1_2_IRQHandler
	.thumb_set ADC_IRQHandler,Default_Handler

	.weak      FDCAN1_IT0_IRQHandler
	.thumb_set FDCAN1_IT0_IRQHandler,Default_Handler

	.weak      FDCAN2_IT0_IRQHandler
	.thumb_set FDCAN2_IT0_IRQHandler,Default_Handler

	.weak      FDCAN1_IT1_IRQHandler
	.thumb_set FDCAN1_IT1_IRQHandler,Default_Handler

	.weak      FDCAN2_IT1_IRQHandler
	.thumb_set FDCAN2_IT1_IRQHandler,Default_Handler

	.weak      EXTI9_5_IRQHandler
	.thumb_set EXTI9_5_IRQHandler,Default_Handler

	.weak      TIM1_BRK_IRQHandler
	.thumb_set TIM1_BRK_IRQHandler,Default_Handler

	.weak      TIM1_UP_IRQHandler
	.thumb_set TIM1_UP_IRQHandler,Default_Handler

	.weak      TIM1_TRG_COM_IRQHandler
	.thumb_set TIM1_TRG_COM_IRQHandler,Default_Handler

	.weak      TIM1_CC_IRQHandler
	.thumb_set TIM1_CC_IRQHandler,Default_Handler

	.weak      TIM2_IRQHandler
	.thumb_set TIM2_IRQHandler,Default_Handler

	.weak      TIM3_IRQHandler
	.thumb_set TIM3_IRQHandler,Default_Handler

	.weak      TIM4_IRQHandler
	.thumb_set TIM4_IRQHandler,Default_Handler

	.weak      I2C1_EV_IRQHandler
	.thumb_set I2C1_EV_IRQHandler,Default_Handler

	.weak      I2C1_ER_IRQHandler
	.thumb_set I2C1_ER_IRQHandler,Default_Handler

	.weak      I2C2_EV_IRQHandler
	.thumb_set I2C2_EV_IRQHandler,Default_Handler

	.weak      I2C2_ER_IRQHandler
	.thumb_set I2C2_ER_IRQHandler,Default_Handler

	.weak      SPI1_IRQHandler
	.thumb_set SPI1_IRQHandler,Default_Handler

	.weak      SPI2_IRQHandler
	.thumb_set SPI2_IRQHandler,Default_Handler

	.weak      USART1_IRQHandler
	.thumb_set USART1_IRQHandler,Default_Handler

	.weak      USART2_IRQHandler
	.thumb_set USART2_IRQHandler,Default_Handler

	.weak      USART3_IRQHandler
	.thumb_set USART3_IRQHandler,Default_Handler

	.weak      EXTI15_10_IRQHandler
	.thumb_set EXTI15_10_IRQHandler,Default_Handler

	.weak      RTC_ALARM_IRQHandler
	.thumb_set RTC_ALARM_IRQHandler,Default_Handler

	.weak      TIM8_BRK_TIM12_IRQHandler
	.thumb_set TIM8_BRK_TIM12_IRQHandler,Default_Handler

	.weak      TIM8_UP_TIM13_IRQHandler
	.thumb_set TIM8_UP_TIM13_IRQHandler,Default_Handler

	.weak      TIM8_TRG_COM_TIM14_IRQHandler
	.thumb_set TIM8_TRG_COM_TIM14_IRQHandler,Default_Handler

	.weak      TIM8_CC_IRQHandler
	.thumb_set TIM8_CC_IRQHandler,Default_Handler

	.weak      DMA1_STR7_IRQHandler
	.thumb_set DMA1_STR7_IRQHandler,Default_Handler

	.weak      FMC_IRQHandler
	.thumb_set FMC_IRQHandler,Default_Handler

	.weak      SDMMC1_IRQHandler
	.thumb_set SDMMC1_IRQHandler,Default_Handler

	.weak      TIM5_IRQHandler
	.thumb_set TIM5_IRQHandler,Default_Handler

	.weak      SPI3_IRQHandler
	.thumb_set SPI3_IRQHandler,Default_Handler

	.weak      UART4_IRQHandler
	.thumb_set UART4_IRQHandler,Default_Handler

	.weak      UART5_IRQHandler
	.thumb_set UART5_IRQHandler,Default_Handler

	.weak      TIM6_DAC_IRQHandler
	.thumb_set TIM6_DAC_IRQHandler,Default_Handler

	.weak      TIM7_IRQHandler
	.thumb_set TIM7_IRQHandler,Default_Handler

	.weak      DMA2_STR0_IRQHandler
	.thumb_set DMA2_STR0_IRQHandler,Default_Handler

	.weak      DMA2_STR1_IRQHandler
	.thumb_set DMA2_STR1_IRQHandler,Default_Handler

	.weak      DMA2_STR2_IRQHandler
	.thumb_set DMA2_STR2_IRQHandler,Default_Handler

	.weak      DMA2_STR3_IRQHandler
	.thumb_set DMA2_STR3_IRQHandler,Default_Handler

	.weak      DMA2_STR4_IRQHandler
	.thumb_set DMA2_STR4_IRQHandler,Default_Handler

	.weak      ETH_IRQHandler
	.thumb_set ETH_IRQHandler,Default_Handler

	.weak      ETH_WKUP_IRQHandler
	.thumb_set ETH_WKUP_IRQHandler,Default_Handler

	.weak      FDCAN_CAL_IRQHandler
	.thumb_set FDCAN_CAL_IRQHandler,Default_Handler

	.weak      DMA2_STR5_IRQHandler
	.thumb_set DMA2_STR5_IRQHandler,Default_Handler

	.weak      DMA2_STR6_IRQHandler
	.thumb_set DMA2_STR6_IRQHandler,Default_Handler

	.weak      DMA2_STR7_IRQHandler
	.thumb_set DMA2_STR7_IRQHandler,Default_Handler

	.weak      USART6_IRQHandler
	.thumb_set USART6_IRQHandler,Default_Handler

	.weak      I2C3_EV_IRQHandler
	.thumb_set I2C3_EV_IRQHandler,Default_Handler

	.weak      I2C3_ER_IRQHandler
	.thumb_set I2C3_ER_IRQHandler,Default_Handler

	.weak      OTG_HS_EP1_OUT_IRQHandler
	.thumb_set OTG_HS_EP1_OUT_IRQHandler,Default_Handler

	.weak      OTG_HS_EP1_IN_IRQHandler
	.thumb_set OTG_HS_EP1_IN_IRQHandler,Default_Handler

	.weak      OTG_HS_WKUP_IRQHandler
	.thumb_set OTG_HS_WKUP_IRQHandler,Default_Handler

	.weak      OTG_HS_IRQHandler
	.thumb_set OTG_HS_IRQHandler,Default_Handler

	.weak      DCMI_PSSI_IRQHandler
	.thumb_set DCMI_PSSI_IRQHandler,Default_Handler

	.weak      CRYP_IRQHandler
	.thumb_set CRYP_IRQHandler,Default_Handler

	.weak      HASH_RNG_IRQHandler
	.thumb_set HASH_RNG_IRQHandler,Default_Handler

	.weak      FPU_IRQHandler
	.thumb_set FPU_IRQHandler,Default_Handler

        .weak      UART7_IRQHandler
        .thumb_set UART7_IRQHandler,Default_Handler

        .weak      UART8_IRQHandler
        .thumb_set UART8_IRQHandler,Default_Handler

        .weak      SPI4_IRQHandler
        .thumb_set SPI4_IRQHandler,Default_Handler

        .weak      SPI5_IRQHandler
        .thumb_set SPI5_IRQHandler,Default_Handler

        .weak      SPI6_IRQHandler
        .thumb_set SPI6_IRQHandler,Default_Handler

        .weak      SAI1_IRQHandler
        .thumb_set SAI1_IRQHandler,Default_Handler

        .weak      LTDC_IRQHandler
        .thumb_set LTDC_IRQHandler,Default_Handler

        .weak      LTDC_ERR_IRQHandler
        .thumb_set LTDC_ERR_IRQHandler,Default_Handler

        .weak      DMA2D_IRQHandler
        .thumb_set DMA2D_IRQHandler,Default_Handler

        .weak      OCTOSPI1_IRQHandler
        .thumb_set OCTOSPI1_IRQHandler,Default_Handler

        .weak      LPTIM1_IRQHandler
        .thumb_set LPTIM1_IRQHandler,Default_Handler

        .weak      CEC_IRQHandler
        .thumb_set CEC_IRQHandler,Default_Handler

        .weak      I2C4_EV_IRQHandler
        .thumb_set I2C4_EV_IRQHandler,Default_Handler

        .weak      I2C4_ER_IRQHandler
        .thumb_set I2C4_ER_IRQHandler,Default_Handler

        .weak      SPDIF_IRQHandler
        .thumb_set SPDIF_IRQHandler,Default_Handler

        .weak      DMAMUX1_OVR_IRQHandler
        .thumb_set DMAMUX1_OVR_IRQHandler,Default_Handler

        .weak      DFSDM1_FLT0_IRQHandler
        .thumb_set DFSDM1_FLT0_IRQHandler,Default_Handler

        .weak      DFSDM1_FLT1_IRQHandler
        .thumb_set DFSDM1_FLT1_IRQHandler,Default_Handler

        .weak      DFSDM1_FLT2_IRQHandler
        .thumb_set DFSDM1_FLT2_IRQHandler,Default_Handler

        .weak      DFSDM1_FLT3_IRQHandler
        .thumb_set DFSDM1_FLT3_IRQHandler,Default_Handler

        .weak      SWPMI1_IRQHandler
        .thumb_set SWPMI1_IRQHandler,Default_Handler

        .weak      TIM15_IRQHandler
        .thumb_set TIM15_IRQHandler,Default_Handler

        .weak      TIM16_IRQHandler
        .thumb_set TIM16_IRQHandler,Default_Handler

        .weak      TIM17_IRQHandler
        .thumb_set TIM17_IRQHandler,Default_Handler

        .weak      MDIOS_WKUP_IRQHandler
        .thumb_set MDIOS_WKUP_IRQHandler,Default_Handler

        .weak      MDIOS_IRQHandler
        .thumb_set MDIOS_IRQHandler,Default_Handler

        .weak      MDMA_IRQHandler
        .thumb_set MDMA_IRQHandler,Default_Handler

        .weak      SDMMC2_IRQHandler
        .thumb_set SDMMC2_IRQHandler,Default_Handler

        .weak      HSEM0_IRQHandler
        .thumb_set HSEM0_IRQHandler,Default_Handler

        .weak      ADC3_IRQHandler
        .thumb_set ADC3_IRQHandler,Default_Handler

        .weak      DMAMUX2_OVR_IRQHandler
        .thumb_set DMAMUX2_OVR_IRQHandler,Default_Handler

        .weak      BDMA_CH0_IRQHandler
        .thumb_set BDMA_CH0_IRQHandler,Default_Handler

        .weak      BDMA_CH1_IRQHandler
        .thumb_set BDMA_CH1_IRQHandler,Default_Handler

        .weak      BDMA_CH2_IRQHandler
        .thumb_set BDMA_CH2_IRQHandler,Default_Handler

        .weak      BDMA_CH3_IRQHandler
        .thumb_set BDMA_CH3_IRQHandler,Default_Handler

        .weak      BDMA_CH4_IRQHandler
        .thumb_set BDMA_CH4_IRQHandler,Default_Handler

        .weak      BDMA_CH5_IRQHandler
        .thumb_set BDMA_CH5_IRQHandler,Default_Handler

        .weak      BDMA_CH6_IRQHandler
        .thumb_set BDMA_CH6_IRQHandler,Default_Handler

        .weak      BDMA_CH7_IRQHandler
        .thumb_set BDMA_CH7_IRQHandler,Default_Handler

        .weak      COMP_IRQHandler
        .thumb_set COMP_IRQHandler,Default_Handler

        .weak      LPTIM2_IRQHandler
        .thumb_set LPTIM2_IRQHandler,Default_Handler

        .weak      LPTIM3_IRQHandler
        .thumb_set LPTIM3_IRQHandler,Default_Handler

        .weak      LPTIM4_IRQHandler
        .thumb_set LPTIM4_IRQHandler,Default_Handler

        .weak      LPTIM5_IRQHandler
        .thumb_set LPTIM5_IRQHandler,Default_Handler

        .weak      LPUART_IRQHandler
        .thumb_set LPUART_IRQHandler,Default_Handler

        .weak      CRS_IRQHandler
        .thumb_set CRS_IRQHandler,Default_Handler

        .weak      ECC_DIAG_IT_IRQHandler
        .thumb_set ECC_DIAG_IT_IRQHandler,Default_Handler

        .weak      SAI4_IRQHandler
        .thumb_set SAI4_IRQHandler,Default_Handler

        .weak      TEMP_IT_IRQHandler
        .thumb_set TEMP_IT_IRQHandler,Default_Handler

        .weak      WKUP_IRQHandler
        .thumb_set WKUP_IRQHandler,Default_Handler

        .weak      OCTOSPI2_IRQHandler
        .thumb_set OCTOSPI2_IRQHandler,Default_Handler

        .weak      OTFDEC1_IRQHandler
        .thumb_set OTFDEC1_IRQHandler,Default_Handler

        .weak      OTFDEC2_IRQHandler
        .thumb_set OTFDEC2_IRQHandler,Default_Handler

        .weak      FMAC_IRQHandler
        .thumb_set FMAC_IRQHandler,Default_Handler

        .weak      CORDIC_IT_IRQHandler
        .thumb_set CORDIC_IT_IRQHandler,Default_Handler

        .weak      UART9_IRQHandler
        .thumb_set UART9_IRQHandler,Default_Handler

        .weak      USART10_IRQHandler
        .thumb_set USART10_IRQHandler,Default_Handler

        .weak      I2C5_EV_IRQHandler
        .thumb_set I2C5_EV_IRQHandler,Default_Handler

        .weak      I2C5_ER_IRQHandler
        .thumb_set I2C5_ER_IRQHandler,Default_Handler

        .weak      FDCAN3_IT0_IRQHandler
        .thumb_set FDCAN3_IT0_IRQHandler,Default_Handler

        .weak      FDCAN3_IT1_IRQHandler
        .thumb_set FDCAN3_IT1_IRQHandler,Default_Handler

        .weak      TIM23_IRQHandler
        .thumb_set TIM23_IRQHandler,Default_Handler

        .weak      TIM24_IRQHandler
        .thumb_set TIM24_IRQHandler,Default_Handler

        .end

/*
 * end of startup.S file.
 */
