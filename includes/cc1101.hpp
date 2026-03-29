//-*- mode: c++; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// cc1101.hpp
//
// Copyright 2022-2024 Angelo Rossi <angelo.rossi.homelab@gmail.com>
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

#ifndef __CC1101_HPP
#define __CC1101_HPP

#include <cstdint>
#include <cinttypes>

namespace cc1101 {

  enum tagBasesAddresses {
    SINGLE_BYTE_WRITE = 0x00,
    BURST_WRITE = 0x40,
    SINGLE_BYTE_READ = 0x80,
    BURST_READ = 0xc0
  };

  typedef enum tagBasesAddresses tBasesAddresses;

  enum tagRegistersAddresses {
    // Configuration Registers.
    IOCFG2 = 0x00,
    IOCFG1,
    IOCFG0,
    FIFOTHR,
    SYNC1,
    SYNC0,
    PKTLEN,
    PKTCTRL1,
    PKTCTRL0,
    ADDR,
    CHANNR,
    FSCTRL1,
    FSCTRL0,
    FREQ2,
    FREQ1,
    FREQ0,
    MDMCFG4,
    MDMCFG3,
    MDMCFG2,
    MDMCFG1,
    MDMCFG0,
    DEVIATN,
    MCSM2,
    MCSM1,
    MCSM0,
    FOCCFG,
    BSCFG,
    AGCCTRL2,
    AGCCTRL1,
    AFCCTRL0,
    WOREVT0,
    WORCTRL,
    FREND1,
    FREND0,
    FSCAL3,
    FSCAL2,
    FSCAL1,
    FSCAL0,
    RCCTRL1,
    RCCTRL0,
    FSTEST,
    PTEST,
    AGCTEST,
    TEST2,
    TEST1,
    TEST0,
    // Command Strobes Registers.
    SRES = 0x30,
    SFSTXON,
    SXOFF,
    SCAL,
    SRX,
    STX,
    SIDLE,
    SWOR,
    SPWD,
    SFRX,
    SFTX,
    SWORRST,
    SNOP,
    // Status Registers.
    PARTNUM = 0x30,
    VERSION,
    FREQEST,
    LQI,
    RSSI,
    MARCSTATE,
    WORTIME1,
    WORTIME0,
    PKTSATUS,
    VCO_VC_DAC,
    TXBYTES,
    RXBYTES,
    RCCTRL1_STATUS,
    RCCTRL0_STATUS
  };

  typedef enum tagRegistersAddresses tRegistersAddresses;

  // Chip Status register.
  union tagSTATUS {
    uintr8_t STATUS;
    struct {
      uint8_t FIFO_BYTES_AVAILABLE : 4;
      uint8_t STATE : 3;
      uint8_t CHIP_RDY : 1;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef union tagSTATUS tSTATUS;

  // IOCFG2 register.
  union tagIOCFG2 {
    uint8_t IOCFG2;
    struct {
      uint8_t GDO2_CFG : 6;
      uint8_t GDO2_INV : 1;
      uint8_t : 1;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef union tagIOCFG2 tIOCFG2;

  // IOCFG1 register.
  union tagIOCFG1 {
    uint8_t IOCFG1;
    struct {
      uint8_t GDO1_CFG : 6;
      uint8_t GDO1_INV : 1;
      uint8_t GDO_DS : 1;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef union tgaIOCFG1 tIOCFG1;

  // IOCFG0 register.
  union tagIOCFG0 {
    uint8_t IOCFG0;
    struct {
      uint8_t GDO0_CFG : 6;
      uint8_t GDO0_INV : 1;
      uint8_t TEMP_SENSOR_ENABLE : 1;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef union tagIOCFG0 tIOCFG0;

  // FIFOTHR register.
  union tagFIFOTHR {
    uin8_t FIFOTHR;
    struct {
      uint8_t FIFO_THR : 4;
      uint8_t CLOSE_IN_RX : 2;
      uint8_t ADC_RETENTION : 1;
      uint8_t : 1;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef union tagFIFOTHR tFIFOTHR;

  // SYNC1 register.
  union tagSYNC1 {
    uint8_t SYNC1;
    uint8_t SYNC : 8;
  } __attribute__ ((packed));

  typedef union tagSYNC1 tSYNC1;

  // SYNC0 register.
  union tagSYNC0 {
    uint8_t SYNC0;
    uint8_t SYNC : 8;
  } __attribute__ ((packed));

  typedef union tagSYNC0 tSYNC0;

  // SYNC register.
  union tagSYNC {
    uint16_t SYNC;
    struct {
      uint16_t SYNCL : 8;
      uint16_t SYNCH : 8;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef union tagSYNC tSYNC;

  // PKTLEN register.
  union tagPKTLEN {
    uint8_t PKTLEN;
    uint8_t PACKET_LENGTH : 8;
  } __attribute__ ((packed));

  typedef union tagPKTLEN tPKTLEN;

  // PKTCTRL1 register.
  union tagPKTCTRL1 {
    uint8_t PKTCTRL1;
    struct {
      uint8_t ADR_CHK : 2;
      uint8_t APPEND_STATUS : 1;
      uint8_t CRC_AUTOFLUSH : 1;
      uint8_t : 1;
      uint8_t PQT : 3;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef union tagPKTCTRL1 tPKTCTRL1;

  // PKTCTRL0 register.
  union tagPKTCTRL0 {
    uint8_t PKTCTRL0;
    struct {
      uint8_t LENGTH_CONFIG : 2;
      uint8_t CRC_EN : 1;
      uint8_t : 1;
      uint8_t PKT_FORMAT : 2;
      uint8_t WHITE_DATA : 1;
      uint8_t : 1;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef union tagPKTCTRL0 tPKTCTRL0;

  // ADDR register.
  union tagADDR {
    uint8_t ADDR;
    uint8_t DEVICE_ADDR : 8;
  } __attribute__ ((packed));

  typedef union tagADDR tADDR;

  // CHANNR register.
  union tagCHANNR {
    uint8_t CHANNR;
    uint8_t CHAN : 8;
  } __attribute__ ((packed));

  typedef union tagCHANNR tCHANNR;

  // FSCTRL1 register.
  union tagFSCTRL1 {
    uint8_t FSCTRL1;
    struct {
      uint8_t FREQ_IF : 5;
      uint8_t : 3;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef union tagFSCTRL1 tFSCTRL1;

  // FSCTRL0 register.
  union tagFSCTRL0 {
    uint8_t FSCTRL0;
    uint8_t FREQOFF : 8;
  } __attribute__ ((packed));

  typedef union tagFSCTRL0 tFSCTRL0;

  // FREQ2 register.
  union tagFREQ2 {
    uint8_t FREQ2;
    struct {
      uint8_t FREQ : 6;
      uint8_t : 2;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef union tagFREQ2 tFREQ2;

  // FREQ1 register.
  union tagFREQ1 {
    uint8_t FREQ1;
    uint8_t FREQ : 8;
  } __attribute__ ((packed));

  typedef union tagFREQ1 tFREQ1;

  // FREQ0 register.
  union tagFREQ0 {
    uint8_t FREQ0;
    uint8_t FREQ : 8;
  } __attribute__ ((packed));

  typedef union tagFREQ0 tFREQ0;

  // FREQ registrer.
  union tagFREQ {
    uint32_t FREQ : 24;
    struct {
      uint32_t FREQ : 22;
      uint32_t : 2;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef union tagFREQ tFREQ;

  // MDMCFG4 register.
  union tagMDMCFG4 {
    uint8_t MDMCFG4;
    struct {
      uint8_t DRATE_E : 4;
      uint8_t CHANBW_M : 2;
      uint8_t CHANBW_E : 2;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef union tagMDMCFG4 tMDMCFG4;

  // MDMCFG3 register.
  union tagMDMCFG3 {
    uint8_t MDMCFG3;
    uint8_t DRATE_M : 8;
  } __attribute__ ((packed));

  typedef union tagMDMCFG3 tMDMCFG3;

  // MDMCFG2 register.
  union tagMDMCFG2 {
    uint8_t MDMCFG2;
    struct {
      uint8_t SYNC_MODE : 3;
      uint8_t MANCHESTER_EN : 1;
      uint8_t MOD_FORMAT : 3;
      uint8_t DEM_DCFILT_OFF : 1;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef union tagMDMCFG2 tMDMCFG2;

  // MDMCFG1 register.
  union tagMDMCFG1 {
    uint8_t MDMCFG1;
    struct {
      uint8_t CHANSPC_E : 2;
      uint8_t : 2;
      uint8_t NUM_PREAMBLE : 3;
      uint8_t FEC_EN : 1;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef union tagMDMCFG1 tMDMCFG1;

  // MDMCFG0 register.
  union tagMDMCFG0 {
    uint8_t MDMCFG0;
    uint8_t CHANSPC_M : 8;
  } __attribute__ ((packed));

  typedef union tagMDMCFG0 tMDMCFG0;

  // DEVIATN register.
  union tagDEVIATN {
    uint8_t DEVIATN;
    struct {
      uint8_t DEVIATION_M : 3;
      uint8_t : 1;
      uint8_t DEVIATION_E : 3;
      uint8_t : 1;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef union tagDEVIATN tDEVIATN;

  // MCSM2 register.
  union tagMCSM2 {
    uint8_t MCSM2;
    struct {
      uint8_t RX_TIME : 3;
      uint8_t RX_TIME_QUAL : 1;
      uint8_t RX_TIME_RSSI : 1;
      uint8_t : 3;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef union tagMCSM2 tMCSM2;

  // MCSM1 register.
  union tagMCSM1 {
    uint8_t MCSM1;
    struct {
      uint8_t TXOFF_MODE : 2;
      uint8_t RXOFF_MODE : 2;
      uint8_t CCA_MODE : 2;
      uint8_t : 2;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef union tagMCSM1 tMCSM1;

  // MCSM0 register.
  union tagMCSM0 {
    uint8_t MCSM0;
    struct {
      uint8_t XOSC_FORCE_ON : 1;
      uint8_t PIN_CTRL_EN : 1;
      uint8_t PO_TIMEOUT : 2;
      uint8_t FS_AUTOCAL : 2;
      uint8_t : 2;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef union tagMCSM0 tMCSM0;

  // FOCCFG register.
  union tagFOCCFG {
    uint8_t FOCCFG;
    struct {
      uint8_t FOC_LIMIT : 2;
      uint8_t FOC_POST_K : 1;
      uint8_t FOC_PRE_K : 2;
      uint8_t FOC_BS_CS_GATE : 1;
      uint8_t : 2;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef union tagFOCCFG tFOCCFG;

  // BSCFG register.
  union tagBSCFG {
    uint8_t BSCFG;
    struct {
      uint8_t BS_LIMIT : 2;
      uint8_t BS_POST_KP : 1;
      uint8_t BS_POST_KI : 1;
      uint8_t BS_PRE_KP : 2;
      uint8_t BS_PRE_KI : 2;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef union tagBSCFG tBSCFG;

  // AGCCTRL2 register.
  union tagAGCCTRL2 {
    uint8_t AGCCTRL2;
    struct {
      uint8_t MAGN_TARGET : 3;
      uint8_t MAX_LNA_GAIN : 3;
      uint8_t MAX_DVGA_GAIN : 2;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef union tagAGCCTRL2 tAGCCTRL2;

  // AGCCTRL1 register.
  union tagACGCTRL1 {
    uint8_t AGCCTRL1;
    struct {
      uint8_t CARRIER_SENSE_ABS_THR : 4;
      uint8_t CARRIER_SENSE_REL_THR : 2;
      uint8_t CARRIER_AGC_LNA_PRIORITY : 1;
      uint8_t : 1;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef union tagAGCCTRL1 tAGCCTRL1;

  // AGCCTRL0 register.
  union tagAGCCTRL0 {
    uint8_t AGCCTRL0;
    struct {
      uint8_t FILTER_LENGTH : 2;
      uint8_t AGC_FREEZE : 2;
      uint8_t WAIT_TIME : 2;
      uint8_t HYST_LEVEL : 2;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef union tagAGCCTRL0 tAGCCTRL0;

  // WOREVT1 register.
  union tagWOREVT1 {
    uint8_t WOREVT1;
    uint8_t EVENT0 : 8;
  } __attribute__ ((packed));

  typedef union tagWOREVT1 tWOREVT1;

  // WOREVT0 register.
  union tagWOREVT0 {
    uint8_t WOREVT0;
    uint8_t EVENT0 : 8;
  } __attribute__ ((packed));

  typedef union tagWOREVT0 tWOREVT0;

  // WOREVT register.
  union tagWOREVT {
    uint16_t WOREVT;
    uint16_t EVENT0 : 16;
  } __attribute__ ((packed));

  typedef union tagWOREVT tWOREVT;

  // WORCTRL register.
  union tagWORCTRL {
    uint8_t WORCTRL;
    struct {
      uint8_t WOR_RES : 2;
      uint8_t : 1;
      uint8_t RC_CAL : 1;
      uint8_t EVENT : 3;
      uint8_t RC_PD : 1;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef union tagWORCTRL tWORCTRL;

  // FREND1 register.
  union tagFREND1 {
    uint8_t FREND1;
    struct {
      uint8_t MIX_CURRENT : 2;
      uint8_t LODIV_BUF_CURRENT_RX : 2;
      uint8_t LNA2MIX_CURRENT : 2;
      uint8_t LNA_CURRENT : 2;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef union tagFREND1 tFREND1;

  // FREND0 register.
  union tagFREND0 {
    uint8_t FREND0;
    struct {
      uint8_t PA_POWER : 3;
      uint8_t : 1;
      uint8_t LODIV_BUFFER_CURRENT_TX : 2;
      uint8_t : 2;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef union tagFREND0 tFREND0;

  // FSCAL3 register.
  union tagFSCAL3 {
    uint8_t FSCAL3;
    struct {
      uint8_t FSCALRES : 4;
      uint8_t CHP_CURR_CAL_EN : 2;
      uint8_t FSCALCONF : 2;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef union tagFSCAL3 tFSCAL3;

  // FSCAL2 register.
  union tagFSCAL2 {
    uint8_t FSCAL2;
    struct {
      uint8_t FSCALRES : 6;
      uint8_t : 2;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef union tagFSCAL2 tFSCAL2;

  // FSCAL1 register.
  union tagFSCAL1 {
    uint8_t FSCAL1;
    struct {
      uint8_t FSCALRES : 6;
      uint8_t : 2;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef union tagFSCAL1 tFSCAL1;

  // FSCAL0 register.
  union tagFSCAL0 {
    uint8_t FSCAL0;
    struct {
      uint8_t FSCALCNTR : 7;
      uint8_t : 1;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef union tagFSCAL0 tFSCAL0;

  // RCCTRL1 register.
  union tagRCCTRL1 {
    uint8_t RCCTRL1;
    struct {
      uint8_t RCCTRL : 7;
      uint8_t : 1;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef union tagRCCTRL1 tRCCTRL1;

  // RCCTRL0 register.
  union tagRCCTRL0 {
    uint8_t RCCTRL0;
    struct {
      uint8_t RCCTRL : 7;
      uint8_t : 1;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef union tagRCCTRL0 tRCCTRL0;

  // LQI register.
  union tagLQI {
    uint8_t LQI;
    struct {
      uint8_t LQI_EST : 7;
      uint8_t CRC_OK : 1;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef union tagLQI tLQI;

  // MARCSTATE register.
  union tagMARCSTATE {
    uint8_t MARCSTATE;
    struct {
      uint8_t MARC_STATE : 5;
      uint8_t : 3;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef union tagMARCSTATE tMARCSTATE;

  // WORTIME1 register.
  union tagWORTIME1 {
    uint8_t WORTIME1;
    uint8_t TIME : 8;
  } __attribute__ ((packed));

  typedef union tagWORTIME1 tWORTIME1;

  // WORTIME0 register.
  union tagWORTIME0 {
    uint8_t WORTIME0;
    uint8_t TIME : 8;
  } __attribute__ ((packed));

  typedef union tagWORTIME0 tWORTIME0;

  // WORTIME register.
  union tagWORTIME {
    uint16_t WORTIME;
    uint16_t TIME : 16;
  } __attribute__ ((packed));

  typedef union tagWORTIME tWORTIME;

  // PKTSTATUS register.
  union tagPKTSTATUS {
    uint8_t PKTSTATUS;
    struct {
      uint8_t GDO0 : 1;
      uint8_t : 1;
      uint8_t GDO2 : 1;
      uint8_t SFD : 1;
      uint8_t CCA : 1;
      uint8_t PQT_REACHED : 1;
      uint8_t CS : 1;
      uint8_t CRC_OK : 1;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef union tagPKTSTATUS tPKTSTATUS;

  // RCCTRL1 register.
  union tagRCCTRL1 {
    uint8_t RCCTRL1;
    struct {
      uint8_t RCCTRL1_STATUS : 7;
      uint8_t : 1;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef union tagRCCTRL1 tRCCTRL1;

  // RCCTRL0 register.
  union tagRCCTRL0 {
    uint8_t RCCTRL0;
    struct {
      uint8_t RCCTRL0_STATUS : 7;
      uint8_t : 1;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef union tagRCCTRL0 tRCCTRL0;

  // Constants.
  enum tagMachinStateModes {
    STATE_IDLE = 0x00,
    STATE_RX,
    STATE_TX,
    STATE_FSTXON,
    STATE_CALIBRATE,
    STATE_SETTLING,
    STATE_RXFIFO_OVERFLOW,
    STATE_TXFIFO_UNDERFLOW
  };

  typedef enum tagMachinStateModes tMachinStateModes;

  enum tagFIFOThresholds {
    FIFO_TX61_RX4 = 0x00,
    FIFO_TX57_RX8,
    FIFO_TX53_RX12,
    FIFO_TX49_RX16,
    FIFO_TX45_RX20,
    FIFO_TX41_RX24,
    FIFO_TX37_RX28,
    FIFO_TX33_RX32,
    FIFO_TX29_RX36,
    FIFO_TX25_RX40,
    FIFO_TX21_RX44,
    FIFO_TX17_RX48,
    FIFO_TX13_RX52,
    FIFO_TX9_RX_56,
    FIFO_TX5_RX60,
    FIFO_TX1_RX64
  };

  typedef enum tagFIFOThresholds tFIFOThresholds;

  enum tagRXAttenuations {
    RXATT_0DB = 0x00,
    RXATT_6DB,
    RXATT_12DB,
    RXATT_18DB
  };

  typedef enum tagRXAttenuations tRXAttenuations;

  enum tagAddressCheckConfigurations {
    NO_ADDRESS_CHECK = 0x00,
    NO_BROADCAST,
    ZERO_BROADCAST,
    ZERO_AND_FF_BROADCAST
  };

  typedef enum tagAddressCheckConfigurations tAddressCheckConfigurations;

  enum tagPacketLengthConfigurations {
    FIXED_PACKET_LENGTH_MODE = 0x00,
    VARIABLE_PACKET_LENGTH_MODE,
    INFINITE_PACKET_LENGTH_MODE,
  };

  typedef enum tagPacketLengthConfigurations tPacketLengthConfigurations;

  enum tagPacketFormats {
    NORMAL_MODE = 0x00,
    SYNCHRONOUS_SERIAL_MODE,
    RANDOM_TX_MODE,
    ASYNCHRONOUS_SERIAL_MODE
  };

  typedef enum tagPacketFormats tPacketFormats;

  enum tagCombinedSyncWordQualifierModes {
    NO_PREAMBLE = 0x00,
    SYNC_WORD_15_16_BITS,
    SYNC_WORD_16_16_BITS,
    SYNC_WORD_32_30_BITS,
    SYNC_CARRIER_SENSE_ABOVE_THRESHOLD,
    CARRIER_SENSE_15_16_THRESHOLD,
    CARRIER_SENSE_16_16_THRESHOLD,
    CARRIER_SENSE_30_32_THRESHOLD
  };

  typedef enum tagCombinedSyncWordQualifierModes tCombinedSyncWordQualifierModes;

  enum tagModulationFormats {
    MOD_2FSK = 0x00,
    MOD_GFSK,
    MOD_RESERVED1,
    MOD_ASK_OOK,
    MOD_4FSK,
    MOD_RESERVED2,
    MOD_RESERVED3,
    MOD_MSK
  };

  typedef enum tagModulationFormats tModulationFormats;

  enum tagNumberOfPreambleBytes {
    PREAMBLE_2 = 0x00,
    PREAMBLE_3,
    PREAMBLE_4,
    PREAMBLE_6,
    PREAMBLE_8,
    PREAMBLE_12,
    PREAMBLE_16,
    PREAMBLE_24
  };

  typedef enum tagNumberOfPreambleBytes tNumberOfPreambleBytes;

  enum tagTransmissionNextStates {
    TX_IDLE = 0x00,
    TX_FSTXON,
    TX_STAY,
    TX_RX
  };

  typedef enum tagTransmissionNextStates tTransmissionNextStates;

  enum tagReceptionNextStates {
    RX_IDLE = 0x00,
    RX_FSTXON,
    RX_TX,
    RX_STAY
  };

  typedef enum tagReceptionNextStates tReceptionNextStates;

  enum tagCCAIndications {
    CCA_ALWAYS = 0x00,
    CCA_RSSI_BELOW_THRESHOLD,
    CCA_CURRENTLY_RECEIVING,
    CCA_RSSI_BELOW_THRESHOLD_CURRENTLY_RECEIVING
  };

  typedef enum tagCCAIndications tCCAIndications;

  enum tagExpireCounts {
    XOSC_START_1 = 0x00,
    XOSC_START_16,
    XOSC_START_64,
    XOSC_START_256
  };

  typedef enum tagExpireCounts tExpireCounts;

  enum tagAutomaticCalibrations {
    CALIBRATION_NEVER = 0x00,
    CALIBRATION_FROM_IDLE_TO_RX_TX,
    CALIBRATION_FROM_RX_TX_TO_IDLE,
    CALIBRATION_AUTOMATICALLY
  };

  typedef enum tagAutomaticCalibrations tAutomaticCalibrations;

  enum tagSaturationPoints {
    SATURATION_0 = 0x00,
    SATURATION_BW_8,
    SATURATION_BW_4,
    SATURATION_BW_2
  };

  typedef enum tagSaturationPoints tSaturationPoints;

  enum tagCompensationLoopGains {
    FOC_PRE_K = 0x00,
    FOC_PRE_2K,
    FOC_PRE_3K,
    FOC_PRE_4K
  };

  typedef enum tagCompensationLoopGains tCompensationLoopGains;

  enum tagChannelFilterSamples {
    FILTER_LENGTH_8 = 0x00,
    FILTER_LENGTH_16,
    FILTER_LENGTH_32,
    FILTER_LENGTH_64
  };

  typedef enum tagChannelFilterSamples tChannelFilterSamples;

  enum tagControlAGCFrozenStates {
    AGC_FREEZE_NORMAL_OPERATION = 0x00,
    AGC_FREEZE_FROZEN_AFTER_SYNC_WORD,
    AGC_FREEZE_ANALOG,
    AGC_FREEZE_ANALOG_AND_DIGITAL
  };

  typedef enum tagControlAGCFrozenStates tControlAGCFrozenStates;

  enum tagWaitTimes {
    WAIT_TIME_8 = 0x00,
    WAIT_TIME_16,
    WAIT_TIME_24,
    WAIT_TIME_32
  };

  tpyedef enum tagWaitTimes tWaitTimes;

  enum tagHysteresisLevels {
    HYST_LEVEL_NO_HYSTERESIS = 0x00,
    HYST_LEVEL_LOW_HYSTERESIS,
    HYST_LEVEL_MEDIUM_HYSTERESIS,
    HYST_LEVEL_LARGE_HYSTERESIS
  };

  typedef enum tagHysteresisLevels tHysteresisLevels;

  enum tagTimeoutResolutions {
    WOR_RES_1_PERIOD = 0x00,
    WOR_RES_32_PERIODS,
    WOR_RES_1024_PERIODS,
    WOR_RES_32768_PERIODS
  };

  typedef enum tagTimeoutResolutions tTimeoutResolutions;

  enum tagTimeoutSettings {
    EVENT_4 = 0x00,
    EVENT_6,
    EVENT_8,
    EVENT_12,
    EVENT_16,
    EVENT_24,
    EVENT_32,
    EVENT_48
  };

  typedef enum tagTimeoutSettings tTimeoutSettings;

  enum tagMainRadioControlFSMStates {
    MS_SLEEP = 0x00,
    MS_IDLE,
    MS_XOFF,
    MS_VCOON_MC,
    MS_REGON_MC,
    MS_MANCAL,
    MS_VCOON,
    MS_REGON,
    MS_STARTCAL,
    MS_BWBOOST,
    MS_FS_LOCK,
    MS_IFADCON,
    MS_ENDCAL,
    MS_RX,
    MS_RX_END,
    MS_RX_RST,
    MS_TXRX_SWITCH,
    MS_RXFIFO_OVERFLOW,
    MS_FSTXON,
    MS_TX,
    MS_TX_END,
    MS_RXTX_SWITCH,
    MS_TXFIFO_UNDERFLOW
  };

  typedef enum tagMainRadioControlFSMStates tMainRadioControlFSMStates;

#endif // __CC1101_HPP

// end of cc1101.hpp file.
