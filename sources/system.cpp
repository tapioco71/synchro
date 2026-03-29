//-*- mode: c++; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// system.cpp
//
// Copyright 2022-2026 Angelo Rossi <angelo.rossi.homelab@gmail.com>
//
// Redistribution and use in source and binary forms, with or without
// modification, are permitted provided that the following conditions are met:
//
// 1. Redistributions of source code must retain the above copyright notice,
//    this list of conditions and the following disclaimer.
//
// 2. Redistributions in binary form must reproduce the above copyright notice,
//    this list of conditions and the following disclaimer in the documentation
//    and/or other materials provided with the distribution.
//
// 3. Neither the name of the copyright holder nor the names of its contributors
//    may be used to endorse or promote products derived from this software
//    without specific prior written permission.
//
// THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
// AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
// IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
// ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE
// LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
// CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
// SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
// INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
// CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
// ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
// POSSIBILITY OF SUCH DAMAGE.

#include "system.hpp"

#ifdef __cplusplus
extern "C" {
#endif

  // Core devices.
  extern CORE::SCB sSCB_Device;
  extern CORE::NVIC sNVIC_Device;
  extern CORE::SYSTICK sSYSTICK_Device;
  extern CORE::FPU sFPU_Device;
  extern CORE::MPU sMPU_Device;

  // Devices.
  extern RCC::RCC sRCC_Device;
  extern CRS::CRS sCRS_Device;
  extern SYSCFG::SYSCFG sSYSCFG_Device;
  extern PWR::PWR sPWR_Device;
  extern FLASH::FLASH sFLASH_Device;
  extern RTC::RTC sRTC_Device;

  // Objects.
  extern uint32_t nLocalTime;
  extern LOG::log< LOG_QUEUE_DEPTH > sSystemLogs;
  extern QUEUE::queue< tTask, TASKS_QUEUE_DEPTH > sTasks;

  // Devices.
  GPIO::GPIO sPORTC_Device('c'); // for MCO2 usage.

  // Handlers.
  extern void HardFault_Handler(void);

  int setSystemClock(void)
  {
    int nReturnValue = -1;

    // Turn off PLLs.
    sRCC_Device.setPLLState(RCC::PLL1, DISABLE);
    sRCC_Device.setPLLState(RCC::PLL2, DISABLE);
    sRCC_Device.setPLLState(RCC::PLL3, DISABLE);

    // Enable HSE clock.
    if(sRCC_Device.setSourceClockState(RCC::HSE_CLOCK, ENABLE)) {
      while(!sRCC_Device.isSourceClockReady(RCC::HSE_CLOCK))
	;
      sRCC_Device.setHSEBypass(ENABLE);

      // Turn off other sources.
      sRCC_Device.setSourceClockState(RCC::CSI_CLOCK, DISABLE);
      sRCC_Device.setSourceClockState(RCC::HSI48_CLOCK, DISABLE);
      sRCC_Device.setSourceClockState(RCC::HSI_CLOCK, DISABLE);

      // PLLs configuration.

#if (RCC_PLL1_MODE == 0)

      sRCC_Device.setPLLInputPrescaler(RCC::PLL1, 5);
      sRCC_Device.setPLLsSource(RCC::PLLSRC_HSE_CK);
      sRCC_Device.setPLLConfiguration(RCC::PLL1,			\
				      RCC::PLLVCOSEL_VCO_192_TO_836_MHZ, \
				      RCC::PLLRGE_4_TO_8_MHZ,		\
				      DISABLE,				\
				      ENABLE,				\
				      ENABLE,				\
				      ENABLE,				\
				      110,				\
				      0,				\
				      1,				\
				      1);

#else

      sRCC_Device.setPLLInputPrescaler(RCC::PLL1, 4);
      sRCC_Device.setPLLsSource(RCC::PLLSRC_HSE_CK);
      sRCC_Device.setPLLConfiguration(RCC::PLL1,                      \
				      RCC::PLLVCOSEL_VCO_192_TO_836_MHZ, \
				      RCC::PLLRGE_8_TO_16_MHZ,        \
				      ENABLE,                         \
				      ENABLE,                         \
				      ENABLE,                         \
				      ENABLE,                         \
				      34,                             \
				      1,                              \
				      2,                              \
				      2,			      \
				      3072);

#endif

      //
      sRCC_Device.setD1ClockPrescaler(RCC::D1CPRE_SYS_CK_NO_DIV);
      sRCC_Device.setAHBPrescaler(RCC::HPRE_D1_CK_DIV2);
      sRCC_Device.setAPB3Prescaler(RCC::D1PPRE_HCLK3_NO_DIV);
      sRCC_Device.setAPB1Prescaler(RCC::D2PPRE1_HCLK1_NO_DIV);
      sRCC_Device.setAPB2Prescaler(RCC::D2PPRE2_HCLK1_NO_DIV);
      sRCC_Device.setAPB4Prescaler(RCC::D3PPRE_HCLK4_NO_DIV);
      //
      sRCC_Device.setPLLState(RCC::PLL1, ENABLE);
      while(!sRCC_Device.isPLLReady(RCC::PLL1))
	;
      //
      sRCC_Device.setSystemClockSource(RCC::SW_PLL1_P_CK);
      while(!sRCC_Device.isSystemClockUpdated())
	;

      // Enable HSI 48 MHz enable.
      sRCC_Device.setSourceClockState(RCC::HSI48_CLOCK, ENABLE);
      while(!sRCC_Device.isSourceClockReady(RCC::HSI48_CLOCK))
	;
      sRCC_Device.setUSBOTG1ClockSource(RCC::RCC_USBOTG1_HSI48_CLOCK);

      // Enable PLL3 clock.
      sRCC_Device.setPLLInputPrescaler(RCC::PLL3, 5);
      sRCC_Device.setPLLConfiguration(RCC::PLL3,			\
				      RCC::PLLVCOSEL_VCO_192_TO_836_MHZ, \
				      RCC::PLLRGE_4_TO_8_MHZ,		\
				      DISABLE,				\
				      ENABLE,				\
				      ENABLE,				\
				      ENABLE,				\
				      160,				\
				      2,				\
				      2,				\
				      83);
      sRCC_Device.setPLLState(RCC::PLL3, ENABLE);
      while(!sRCC_Device.isPLLReady(RCC::PLL3))
	;

      // PWR clock enable.

      nReturnValue = 0;
    }
    return nReturnValue;
  }

  int systemPower(void)
  {
    int nReturnValue = -1;
    uint16_t nTimeout;
    //
    nTimeout = 0;
    while(!sPWR_Device.isVcoreVoltageReady() && (nTimeout < 0xffff))
      nTimeout++;
    if(nTimeout < 0xffff) {
      if(sPWR_Device.setSupplyConfiguration(PWR::PWR_DIRECT_SMPS_SUPPLY)) {
	sPWR_Device.setPerformanceModeVoltageScaling(PWR::PWR_VOS_SCALE_0);
	nTimeout = 0;
	while(!sPWR_Device.isVOSApplied() && (nTimeout < 0xffff))
	  nTimeout++;
	if(nTimeout < 0xffff)
	  nReturnValue = 0;
      }
    }
    return nReturnValue;
  }

  int systemInit(void)
  {
    int nReturnValue = -1;
    uint8_t prediv_a;
    uint16_t prediv_s;
    uint32_t nSYSTCKCLK_Frequency;
    RCC::tClocks sRCC_Clocks;
    struct tm sTime = { 0, 30, 15, 2, 5, 22, };
    //
    // Enable FPU at Privileged and Unprivileged mode.
    sFPU_Device.setCoprocessorsMode(FPU_COPROCESSORS_BOTH, FPU_COPROCESSOR_FULL_ACCESS);

    // Enable MPU.
    sMPU_Device.getCTRL() -> CTRL |= (1 << 2);
    sMPU_Device.enable();

    //#ifdef DATA_IN_ExtSRAM

    //      systemInit_ExtMemCtl();

    //#endif

    // PWR configuration.
    // Select "Scale 0 mode" for PWR device.
    if(systemPower() >= 0) {

      // Flash configurations for stm32h723: 3WS VOS0 range ]210 MHz; 275 MHz] with
      // 1.26 V - 1.40 V). WRHIGHFREQ = 11
      sFLASH_Device.setConfig(FLASH::LATENCY_3_WS,		\
			      FLASH::WRHIGHFREQ_DELAY_3);

      // Configure the CPU for the maximum frequency possible.
      sFLASH_Device.setCPUBoostMode(ENABLE);

	// Reset cycle for SYSCFG peripheral.
      sRCC_Device.setPeripheralResetState(RCC::APB4_BUS,		\
					  RCC::APB4RSTR_SYSCFGRST,	\
					  ENABLE);
      sRCC_Device.setPeripheralResetState(RCC::APB4_BUS,		\
					  RCC::APB4RSTR_SYSCFGRST,	\
					  DISABLE);

      // Enable SYSCFG clock.
      sRCC_Device.setPeripheralClockState(RCC::APB4_BUS,		\
					  RCC::APB4ENR_SYSCFGEN,	\
					  ENABLE);

      if(!sSYSCFG_Device.isCPUFrequencyBoostEnabled())
	throw(error("::systemInit",				\
		    "CPU frequency boost not enabled",		\
		    nullptr,					\
		    ERROR_IO_DEVICE,				\
		    nLocalTime,					\
		    nullptr));

      // Configure the system clock.
      setSystemClock();

#ifdef DEBUG

      sRCC_Device.setPeripheralClockState(RCC::AHB4_BUS,          \
					  RCC::AHB4ENR_GPIOCEN,   \
					  ENABLE);
      sRCC_Device.setPeripheralResetState(RCC::AHB4_BUS,              \
					  RCC::AHB4RSTR_GPIOCRST,     \
					  ENABLE);
      sRCC_Device.setPeripheralResetState(RCC::AHB4_BUS,      \
					  RCC::AHB4RSTR_GPIOCRST,     \
					  DISABLE);
      sPORTC_Device.init((GPIO::tPortNames) GPIO::GPIO_PORT9,	\
			 GPIO::GPIO_ALTERNATE_FUNCTION_MODE,	\
			 GPIO::GPIO_AF0_SYSTEM,			\
			 GPIO::GPIO_PUSH_PULL,			\
			 GPIO::GPIO_NO_PULL_UP_PULL_DOWN,	\
			 GPIO::GPIO_VERY_HIGH_SPEED);
      sRCC_Device.setMCOClockSource(RCC::MCO2,			\
				    RCC::MCO2_SYS_CK_SOURCE);
      sRCC_Device.setMCOPrescaler(RCC::MCO2, 4);

#endif

#ifdef VECT_TAB_SRAM

      sNVIC_Device.setVectorTable(NVIC_VectTab_RAM, 0);

#else

      sNVIC_Device.setVectorTable(NVIC_VectTab_FLASH, 0);

#endif

      sRCC_Device.getClocksFrequencies(&sRCC_Clocks);

      // SystTick configuration: an interrupt every 1ms
      if(sSYSTICK_Device.setClockSourceConfig(CORE::SYSTICK_SOURCE_EXTERNAL)) {
	if (sSYSTICK_Device.getClockSourceConfig() == CORE::SYSTICK_SOURCE_CPU)
	  nSYSTCKCLK_Frequency = sRCC_Clocks.m_nSystemClock;
	else
	  nSYSTCKCLK_Frequency = sRCC_Clocks.m_nSystemClock >> 3;
	sSYSTICK_Device.reload(nSYSTCKCLK_Frequency / 1000 - 1);

	// Update the SysTick IRQ priority should be higher than the Ethernet IRQ
	// The Localtime should be updated during the Ethernet packets processing
	sNVIC_Device.setPriority(SysTick_IRQn, 1);
	sNVIC_Device.setPriority(PendSV_IRQn, 15);
	sSYSTICK_Device.enableInterrupt();
	sSYSTICK_Device.enable();
      }

      // Enable USART1.
#ifdef USE_USART1
      sRCC_Device.APB2PeriphResetCommand(RCC::RCC_APB2Periph_USART1, ENABLE);
      sRCC_Device.APB2PeriphResetCommand(RCC::RCC_APB2Periph_USART1, DISABLE);
      sRCC_Device.APB2PeriphClockCommand(RCC::RCC_APB2Periph_USART1, ENABLE);
#endif

      // Enable RTC
      sPWR_Device.setBackupDomainAccessState(ENABLE);
      sRCC_Device.setBackupDomainResetState(ENABLE);
      sRCC_Device.setBackupDomainResetState(DISABLE);
      sRCC_Device.setSourceClockState(RCC::LSE_CLOCK, ENABLE);
      while(!sRCC_Device.isSourceClockReady(RCC::LSE_CLOCK))
	;
      sRCC_Device.setRTCClockSource(RCC::LSE_CLOCK);
      sRCC_Device.setRTCClockState(ENABLE);

      //RTC_Device.writeProtectionCommand(DISABLE);

      // f[CK_APRE] = f[RTCCLK]/(PREDIV_A+1)
      // f[CK_SPRE] = f[RTCCLK]/((PREDIV_S+1)*(PREDIV_A+1))
      //
      // With HSE clock = 8 MHz, f[CK_SPRE] = 1 Hz, we can write:
      // (PREDIV_S+1)*(PREDIV_A+1)=f[HSECLK]/(32*f[CK_SPRE])=
      // = 8000000/(32*1) = 250000
      // Now if we set PREDIV_A = 124, we have:
      // PREDIV_S = 250000/(PREDIV_A+1)-1=250000/(124+1)-1 = 1999
      sRTC_Device.startConfig(0);
      prediv_a = 127;
      prediv_s = 255;
      sRTC_Device.setPrescaler(prediv_a, prediv_s);
      if (!sRTC_Device.setCalendarConfig(sTime, true))
	throw(error("::systemInit",	      \
		    "RTC not configured",     \
		    nullptr,                  \
		    ERROR_IO_DEVICE,          \
		    nLocalTime,               \
		    nullptr));
      sRTC_Device.endConfig();

      // Reenable the registers protection.
      sPWR_Device.setBackupDomainAccessState(DISABLE);

      // Enable 3.3V USN regulator.
      if(sPWR_Device.setUSBRegulatorState(ENABLE))
	if(sPWR_Device.setUSBVoltageDetectorState(ENABLE))
	  nReturnValue = 0;
    }
    return nReturnValue;
  }

#ifdef __cplusplus
}
#endif

// end of system.cpp file.
