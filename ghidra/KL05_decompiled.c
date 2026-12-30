// ===== RESET_ENTRY @ 8e5e

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Reset/cold start: SP=$2EFF, INIT_1 regs, clear RAM $0020-$01FF and ext RAM $2C00-$2FFF (watchdog
   kicks), set SELFTEST_RESET_MARKER_2CF5=A5 if $0000-$001F hold AA55 pattern, KAM check, ADC/mux
   init, INIT_05..INIT_13, clear TFLG1/2, fall into MAIN_LOOP_START [confirmed] */

void RESET_ENTRY(void)

{
  code *pcVar1;
  char cVar2;
  ushort uVar3;
  ushort uVar4;
  byte bVar5;
  byte bVar6;
  undefined2 uVar7;
  undefined2 *puVar8;
  char *pcVar9;
  short sVar10;
  word *pwVar11;
  short sVar12;
  short sVar13;
  
  sVar12 = LoadStack(0x2eff);
  *(undefined2 *)(sVar12 + -2) = 0x8e64;
  INIT_1();
  *(undefined2 *)(sVar12 + -2) = 0x8e67;
  WATCHDOG_KICK_PIA_PB7();
  puVar8 = &DAT_0020;
  do {
    *puVar8 = 0;
    puVar8 = puVar8 + 1;
  } while (puVar8 != (undefined2 *)0x200);
  *(undefined2 *)(sVar12 + -2) = 0x8e85;
  WATCHDOG_KICK_PIA_PB7();
  uVar7 = 0;
  puVar8 = (undefined2 *)&SPARK_ADVANCE_TARGET_2C00;
  do {
    *puVar8 = uVar7;
    _TMP_Y_SAVE_24 = puVar8;
    if (((char)puVar8 == '\0') && (((ushort)puVar8 & 0x100) != 0)) {
      *(undefined2 *)(sVar12 + -2) = 0x8e9d;
      WATCHDOG_KICK_PIA_PB7();
    }
    puVar8 = _TMP_Y_SAVE_24 + 1;
  } while (puVar8 != (undefined2 *)0x3000);
  SELFTEST_RESET_MARKER_2CF5 = 0;
  if (_KAM_MAGIC_5AA5_0000 == -0x55ab) {
    pcVar9 = (char *)0x0;
    do {
      if ((*pcVar9 != -0x56) || (pcVar9[1] != 'U')) goto LAB_8ece;
      pcVar9 = pcVar9 + 2;
    } while (pcVar9 < &DAT_0020);
    SELFTEST_RESET_MARKER_2CF5 = 0xa5;
  }
LAB_8ece:
  *(undefined2 *)(sVar12 + -2) = 0x8ed1;
  CHECK_KEEP_ALIVE_RAM_96A4();
  *(undefined2 *)(sVar12 + -2) = 0x8ed4;
  WATCHDOG_KICK_PIA_PB7();
  *(undefined2 *)(sVar12 + -2) = 0x8ed7;
  INIT_ADC_MUX_SCAN();
  *(undefined2 *)(sVar12 + -2) = 0x8eda;
  INIT_05();
  *(undefined2 *)(sVar12 + -2) = 0x8edd;
  UPDATE_TPS_9E4F();
  *(undefined2 *)(sVar12 + -2) = 0x8ee0;
  INIT_07();
  *(undefined2 *)(sVar12 + -2) = 0x8ee3;
  INIT_08();
  *(undefined2 *)(sVar12 + -2) = 0x8ee6;
  INIT_09();
  *(undefined2 *)(sVar12 + -2) = 0x8ee9;
  INIT_10_PURGE_INIT();
  *(undefined2 *)(sVar12 + -2) = 0x8eec;
  INIT_11_EGR_INIT();
  *(undefined2 *)(sVar12 + -2) = 0x8eef;
  INIT_12_AC_DIAG_INIT();
  *(undefined2 *)(sVar12 + -2) = 0x8ef2;
  INIT_13_ACTUATOR_CIRCUIT_TEST();
  *(undefined2 *)(sVar12 + -2) = 0x8ef5;
  WATCHDOG_KICK_PIA_PB7();
  MCU_TFLG1_1023 = 0xff;
  MCU_TFLG2_1025 = 0xff;
  do {
    sVar13 = LoadStack(0x2eff);
    MAIN_LOOP_ALIVE_CNT_8F = 0;
    *(undefined2 *)(sVar13 + -2) = 0x8f06;
    SERVICE_COP_AND_VERIFY_REGS_955A();
    *(undefined2 *)(sVar13 + -2) = 0x8f0c;
    CHECK_KEEP_ALIVE_RAM_96A4();
    if ((TASK_FLAGS_39 & 4) != 0) {
      TASK_FLAGS_39 = TASK_FLAGS_39 & 0xfb;
      *(undefined2 *)(sVar13 + -2) = 0x8f18;
      SELECT_SPARK_MODE_6F();
      *(undefined2 *)(sVar13 + -2) = 0x8f1b;
      CALC_DWELL_TIME_START_2C3F();
      *(undefined2 *)(sVar13 + -2) = 0x8f1e;
      CALC_SPARK_SURGE_RETARD_2C29();
      *(undefined2 *)(sVar13 + -2) = 0x8f21;
      CALC_IDLE_SPEED_SPARK_CORR_2C0F();
      *(undefined2 *)(sVar13 + -2) = 0x8f24;
      UPDATE_SHIFT_RETARD_2C0E();
      *(undefined2 *)(sVar13 + -2) = 0x8f27;
      CALC_SPARK_ACCEL_RETARD_2C11();
      *(undefined2 *)(sVar13 + -2) = 0x8f2a;
      UPDATE_FUELCUT_RECOVERY_RETARD_2C10();
      *(undefined2 *)(sVar13 + -2) = 0x8f2d;
      CALC_SPARK_ADVANCE_LIMIT_2C09();
      *(undefined2 *)(sVar13 + -2) = 0x8f30;
      CALC_SPARK_ADVANCE_TARGET_2C00();
    }
    if ((TASK_FLAGS_39 & 2) != 0) {
      TASK_FLAGS_39 = TASK_FLAGS_39 & 0xfd;
      *(undefined2 *)(sVar13 + -2) = 0x8f3c;
      CALC_DWELL_TIME_RUN_2C3F();
    }
    *(undefined2 *)(sVar13 + -2) = 0x8f40;
    DISPATCH_RTI_TIMED_TASKS_91EB();
    if ((TASK_FLAGS_39 & 0x80) != 0) {
      TASK_FLAGS_39 = TASK_FLAGS_39 & 0x7f;
      *(undefined2 *)(sVar13 + -2) = 0x8f4c;
      DECAY_AFTERSTART_ENRICH();
      *(undefined2 *)(sVar13 + -2) = 0x8f4f;
      DECAY_ISC_IDLE_ENTRY_REDUCTION_2C96();
      *(undefined2 *)(sVar13 + -2) = 0x8f52;
      DECAY_ACCEL_COLD_GAIN();
      *(undefined2 *)(sVar13 + -2) = 0x8f55;
      DECAY_EVENT_ENRICH();
    }
    if (((TASK_FLAGS_39 & 0x40) != 0) &&
       (TASK_FLAGS_39 = TASK_FLAGS_39 & 0xbf, (SYS_FLAGS_38 & 2) != 0)) {
      *(undefined2 *)(sVar13 + -2) = 0x8f66;
      UPDATE_RPM_THRESHOLD_FLAGS_43_47();
    }
    if ((TASK_FLAGS_39 & 0x20) != 0) {
      TASK_FLAGS_39 = TASK_FLAGS_39 & 0xdf;
      *(undefined2 *)(sVar13 + -2) = 0x8f73;
      CALC_ENGINE_SPEED_SCALE_FROM_PERIOD_A09E();
      *(undefined2 *)(sVar13 + -2) = 0x8f76;
      UPDATE_LOAD_FLAGS_A940();
      if ((~SYS_FLAGS_38 & 2) == 0) {
        *(undefined2 *)(sVar13 + -2) = 0x8f7d;
        UPDATE_RPM_THRESHOLD_FLAGS_43_47();
      }
    }
    bVar5 = 0xff;
    bVar6 = 0xff;
    SYS_FLAGS_38 = 0xff;
    if ((undefined *)0xe34 < ENGINE_PERIOD_CURRENT_E9) {
      if ((undefined *)0xfa0 < ENGINE_PERIOD_CURRENT_E9) {
        if ((undefined *)0x115c < ENGINE_PERIOD_CURRENT_E9) {
          if ((undefined *)0x1388 < ENGINE_PERIOD_CURRENT_E9) {
            if ((undefined *)0x1652 < ENGINE_PERIOD_CURRENT_E9) {
              if ((undefined *)0x1a0b < ENGINE_PERIOD_CURRENT_E9) {
                if ((undefined *)0x1f40 < ENGINE_PERIOD_CURRENT_E9) {
                  if (&UNK_2710 < ENGINE_PERIOD_CURRENT_E9) {
                    bVar5 = 0;
                  }
                  bVar5 = bVar5 & 0xfd;
                }
                bVar5 = bVar5 & 0xfb;
              }
              bVar5 = bVar5 & 0xf7;
            }
            bVar5 = bVar5 & 0xef;
          }
          bVar5 = bVar5 & 0xdf;
        }
        bVar6 = bVar5 & 0xbf;
      }
      SYS_FLAGS_38 = bVar6 & 0x7f;
    }
    *(undefined2 *)(sVar13 + -2) = 0x8fc1;
    DISPATCH_RTI_TIMED_TASKS_91EB();
    if ((TASK_FLAGS_39 & 8) != 0) {
      TASK_FLAGS_39 = TASK_FLAGS_39 & 0xf7;
      *(undefined2 *)(sVar13 + -2) = 0x8fcd;
      CALC_AIR_CHARGE_9BF7();
      *(undefined2 *)(sVar13 + -2) = 0x8fd0;
      CALC_ENGINE_LOAD_9C2E();
      *(undefined2 *)(sVar13 + -2) = 0x8fd3;
      UPDATE_LOAD_FLAG_4C04();
      if (FACTORY_TEST_MODE_2CF6 != -0x5b) {
        *(undefined2 *)(sVar13 + -2) = 0x8fdd;
        CALC_FINAL_INJ_PULSE_WIDTHS();
      }
      *(undefined2 *)(sVar13 + -2) = 0x8fe0;
      CALC_ACCEL_ENRICH();
      *(undefined2 *)(sVar13 + -2) = 0x8fe3;
      CALC_DECEL_ENLEAN();
      *(undefined2 *)(sVar13 + -2) = 0x8fe6;
      CALC_TOTAL_FUEL_CORRECTIONS();
    }
    if ((TOF_EVENT_FLAG_3A & 0x80) != 0) {
      TOF_EVENT_FLAG_3A = TOF_EVENT_FLAG_3A & 0x7f;
    }
    *(undefined2 *)(sVar13 + -2) = 0x8ff4;
    DISPATCH_RTI_TIMED_TASKS_91EB();
    uVar7 = HC11_TCNT_100E;
    bVar6 = (byte)((ushort)uVar7 >> 8) & 0xf0;
    if (bVar6 != TCNT_SLICE_LAST_85) {
      TCNT_SLICE_LAST_85 = bVar6;
      *(undefined2 *)(sVar13 + -2) = 0x9005;
      UPDATE_START_BLANKING_A449();
      *(undefined2 *)(sVar13 + -2) = 0x9008;
      UPDATE_REV_LIMIT_FLAGS_3F();
      *(undefined2 *)(sVar13 + -2) = 0x900b;
      UPDATE_LOAD_FLAGS_4C01_4C10();
      *(undefined2 *)(sVar13 + -2) = 0x900e;
      UPDATE_IGN_MODE_AND_SYNC_A0EF();
      *(undefined2 *)(sVar13 + -2) = 0x9011;
      UPDATE_TPS_9E4F();
      *(undefined2 *)(sVar13 + -2) = 0x9014;
      READ_DEBOUNCE_SWITCH_INPUTS();
      *(undefined2 *)(sVar13 + -2) = 0x9017;
      UPDATE_AFTER_START_TIMER_019E();
      *(undefined2 *)(sVar13 + -2) = 0x901a;
      UPDATE_IDLE_AND_SWITCH_STATE_FLAGS();
      *(undefined2 *)(sVar13 + -2) = 0x901d;
      LEARN_IDLE_TPS_9EA7();
      *(undefined2 *)(sVar13 + -2) = 0x9020;
      CALC_AIRFLOW_FROM_AFM_9AD7();
      *(undefined2 *)(sVar13 + -2) = 0x9023;
      UPDATE_CRANK_PULSE_METHOD_69B1();
      *(undefined2 *)(sVar13 + -2) = 0x9026;
      UPDATE_PRIME_PULSE_REQUEST();
      *(undefined2 *)(sVar13 + -2) = 0x9029;
      CALC_FUELCUT_RPM_THRESHOLD();
      *(undefined2 *)(sVar13 + -2) = 0x902c;
      ASYNC_INJ_TIPIN_PULSE();
      *(undefined2 *)(sVar13 + -2) = 0x902f;
      UPDATE_FUEL_MODE_67();
      *(undefined2 *)(sVar13 + -2) = 0x9032;
      ASYNC_INJ_PRIME_PULSE();
      *(undefined2 *)(sVar13 + -2) = 0x9035;
      UPDATE_BANK_FUEL_CUT_TEST();
      if ((ENGINE_FUEL_STATE_67 & 1) != 0) {
        *(undefined2 *)(sVar13 + -2) = 0x903c;
        CALC_INJ_DEAD_TIME();
      }
      *(undefined2 *)(sVar13 + -2) = 0x903f;
      DISPATCH_RTI_TIMED_TASKS_91EB();
      *(undefined2 *)(sVar13 + -2) = 0x9042;
      ASYNC_INJ_START_PRIME();
      *(undefined2 *)(sVar13 + -2) = 0x9045;
      ASYNC_INJ_ACCEL_PULSE();
      *(undefined2 *)(sVar13 + -2) = 0x9048;
      UPDATE_EVENT_ENRICH();
      *(undefined2 *)(sVar13 + -2) = 0x904b;
      UPDATE_LOAD_SWITCH_ENRICH();
      *(undefined2 *)(sVar13 + -2) = 0x904e;
      UPDATE_O2_FEEDBACK_ENABLE_FLAGS();
      *(undefined2 *)(sVar13 + -2) = 0x9051;
      CALC_O2_FB_CORR_BDF();
      *(undefined2 *)(sVar13 + -2) = 0x9054;
      UPDATE_O2_FEEDBACK_BANK2_158();
      *(undefined2 *)(sVar13 + -2) = 0x9057;
      UPDATE_O2_FB_HOLD();
      *(undefined2 *)(sVar13 + -2) = 0x905a;
      SET_O2_FB_RESTORE_TIMER_191();
      *(undefined2 *)(sVar13 + -2) = 0x905d;
      TRIGGER_SHIFT_RETARD_WINDOW_2C48();
      *(undefined2 *)(sVar13 + -2) = 0x9060;
      UPDATE_SURGE_RETARD_GAIN_2C1D();
      *(undefined2 *)(sVar13 + -2) = 0x9063;
      TRIGGER_ACCEL_RETARD_2C1E();
      *(undefined2 *)(sVar13 + -2) = 0x9066;
      ARM_VRIS_TIMER_F1D3();
      *(undefined2 *)(sVar13 + -2) = 0x9069;
      STORE_DTC_MEMORY_F56F();
      *(undefined2 *)(sVar13 + -2) = 0x906c;
      DISPATCH_RTI_TIMED_TASKS_91EB();
      cVar2 = HC11_TCNT_100E._0_1_;
      sVar10 = (ushort)(byte)(cVar2 - LOOP_TIME_TCNT_LAST_89) + LOOP_TIME_ACCU_8A;
      LOOP_TIME_COUNT_8C = LOOP_TIME_COUNT_8C + 1;
      LOOP_TIME_ACCU_8A = sVar10;
      if (7 < LOOP_TIME_COUNT_8C) {
        LOOP_TIME_COUNT_8C = 0;
        LOOP_TIME_ACCU_8A = 0;
        _LOOP_TIME_SUM8_8D = sVar10;
      }
      SCHED_TICK_COUNTER_86 = SCHED_TICK_COUNTER_86 + 1;
      uVar3 = (ushort)SCHED_TICK_COUNTER_86;
      pwVar11 = &SCHED_SLOT_TABLE_90A1;
      while (uVar4 = uVar3 & 1, uVar3 = uVar3 >> 1, uVar4 != 0) {
        pwVar11 = pwVar11 + 1;
      }
      pcVar1 = (code *)*pwVar11;
      LOOP_TIME_TCNT_LAST_89 = cVar2;
      *(undefined2 *)(sVar13 + -2) = 0x909b;
      (*pcVar1)();
      *(undefined2 *)(sVar13 + -2) = 0x909e;
      DISPATCH_RTI_TIMED_TASKS_91EB();
    }
  } while( true );
}


// ===== SCHED_SLOT0_16MS_90B3 @ 90b3

/* Scheduler slot 0, every 16.4 ms:
   a755,aa08,aac8,ba72,cc7a,cc87,ce33,ce5c,ce5d,cffe,d00b,d09a,d122,d164,dcaa,dce7,dd00,ee0a,ef1d,efb5
   and f511 unless SPECIAL_MODE_2CF6=A5 [confirmed] */

void SCHED_SLOT0_16MS_90B3(void)

{
  UPDATE_RPM_THRESHOLD_FLAGS_40();
  UPDATE_LOAD_FLAGS_4C20_4C80();
  UPDATE_THROTTLE_FLAGS_4F();
  SELECT_INJ_TIMING_PHASE_RUN();
  CALC_SPARK_LATENCY_VS_RPM_2C41();
  CHECK_IGNITION_STALL_TIMEOUT();
  CALC_SPARK_BASE_MAP_2C13();
  STUB_RTS_CE5C();
  CALC_SPARK_IDLE_BASE_2C12();
  CALC_SURGE_RETARD_LIMIT_2C31();
  FILTER_ENGINE_ACCEL_2C33();
  CALC_SPARK_COOLANT_CORR_2C0B();
  CALC_SPARK_EGR_CORR_2C0C();
  CALC_SPARK_ALTREF_CORR_2C0D();
  UPDATE_ISC_NEAR_TARGET_FLAG();
  SELECT_ISC_BASE_FLOW_2C71();
  CALC_ISC_FLOW_REQUEST_AND_DUTY();
  CALC_EGR_TARGET_EE0A();
  DIAG_EGR_STUCK_EF1D();
  UPDATE_EGR_SERVO_PWM_EFB5();
  if (FACTORY_TEST_MODE_2CF6 != -0x5b) {
    UPDATE_PIA_PB5_OUTPUT_F511();
  }
  return;
}


// ===== SCHED_SLOT1_33MS_90FA @ 90fa

/* Scheduler slot 1, every 32.8 ms: a81d, CALC_LOAD_LIMIT_VS_RPM_9CEC, ac6d..e5b9 and
   f161,f1de,f1e5,f344,f38c unless SPECIAL_MODE_2CF6=A5 [confirmed] */

void SCHED_SLOT1_33MS_90FA(void)

{
  UPDATE_RPM_THRESHOLD_FLAGS_41();
  CALC_LOAD_LIMIT_VS_RPM_9CEC();
  CALC_LOAD_THR_RPM_0100_0101();
  CALC_LOAD_THR_RPM_0102();
  CALC_TPS_THR_RPM_0104();
  CALC_ASYNC_PW_FCUT_RECOVER();
  CALC_ASYNC_ACCEL_INTERVAL();
  CALC_WARMUP_ENRICH();
  CALC_RPM_ENRICH();
  CALC_BANK_TRIMS();
  DETECT_PRC_SOLENOID_OFF_EDGE();
  APPLY_O2_ADAPTIVE_BANK1_15C();
  APPLY_O2_ADAPTIVE_BANK2_15D();
  DEC_SHIFT_RETARD_WINDOW_2C48();
  CALC_KNOCK_RETARD_MAX_2C4F();
  CALC_ISC_DASHPOT_GAIN_VS_RPM();
  if (FACTORY_TEST_MODE_2CF6 != -0x5b) {
    UPDATE_VRIS_F161();
    SET_PIA_PB1_OFF_F1DE();
    UPDATE_AC_RELAY_F1E5();
    UPDATE_PRC_SOLENOID_F344();
    UPDATE_FAN_RELAYS_F38C();
  }
  return;
}


// ===== SCHED_SLOT2_66MS_9141 @ 9141

/* Scheduler slot 2, every 65.5 ms: aeb7 (variant
   coding),a8b5,aa58,a990,ac93,e485,e593,e2d9,ec17,f9bd and f504,f5ba unless SPECIAL_MODE_2CF6=A5
   [confirmed] */

void SCHED_SLOT2_66MS_9141(void)

{
  INIT_VARIANT_CONFIG_FROM_STRAPS();
  UPDATE_IDLE_RPM_FLAGS_42();
  UPDATE_AIRFLOW_FLAGS_4E();
  UPDATE_LOAD_FLAG_4D01();
  CALC_LOAD_THR_RPM_0103();
  UPDATE_ISC_MODE_AND_DECAY_KICKS();
  DECAY_ISC_DASHPOT_2C91();
  UPDATE_ISC_RPM_ADDER_2C5D();
  CALC_PURGE_DUTY_EC17();
  FACTORY_TEST_MODE_F9BD();
  if (FACTORY_TEST_MODE_2CF6 != -0x5b) {
    SET_SPARE_OUTPUTS_OFF_F504();
    UPDATE_MIL_AND_MONITOR_F5BA();
  }
  return;
}


// ===== SCHED_SLOT3_131MS_916D @ 916d

/* Scheduler slot 3, every 131 ms: CHECK_ENGINE_STOPPED_98E7, b4c8, a429, c270, ef7e [confirmed] */

void SCHED_SLOT3_131MS_916D(void)

{
  CHECK_ENGINE_STOPPED_98E7();
  REINIT_FUEL_ON_STALL();
  CHECK_CRANK_SIGNAL_TIMEOUT_A429();
  INIT_AFTERSTART_ENRICH();
  DEC_EGR_STUCK_TIMER_EF7E();
  return;
}


// ===== SCHED_SLOT4_262MS_917D @ 917d

/* Scheduler slot 4, every 262 ms: PROCESS_TEMP_AND_MUX_SENSORS_9D41, CALC_AIR_DENSITY_CORR_9CFB,
   ab92..ac11, CHECK_MUX1_INPUT_RANGE_9E32, bd5f..f157 [confirmed] */

void SCHED_SLOT4_262MS_917D(void)

{
  PROCESS_TEMP_AND_MUX_SENSORS_9D41();
  CALC_AIR_DENSITY_CORR_9CFB();
  UPDATE_IAT_FLAGS_50();
  UPDATE_TEMP_A0_FLAGS_4B();
  UPDATE_BARO_FLAGS_51();
  UPDATE_VEHICLE_SPEED_FLAGS_52();
  CHECK_MUX1_INPUT_RANGE_9E32();
  DEC_DECELCUT_DELAY_190();
  UPDATE_CRANK_PW_FULL_COUNTER();
  CALC_INJ_DEAD_TIME();
  UPDATE_O2_LEARN_DELAY_168();
  CALC_DWELL_VS_BATTERY_2C42();
  UPDATE_IDLE_HOLD_TIMER_2CB5_EAD0();
  CALC_ISC_TARGET_RPM_2CAA();
  CALC_IDLE_RPM_THRESHOLD_2CB2();
  UPDATE_ISC_AFTERSTART_ADDERS();
  UPDATE_ISC_FEEDBACK_AND_LEARNING();
  UPDATE_ISC_OVERSPEED_REDUCTION_2C97();
  UPDATE_PURGE_RAMP_ED4F();
  DEC_AC_LOAD_CUT_F157();
  return;
}


// ===== SCHED_SLOT5_524MS_91BA @ 91ba

/* Scheduler slot 5, every 524 ms: a90e,ac26,ac57,c203,baae,bebe,c02f,c336,ce1b,e35b,e38a,eaab,ef8c
   [confirmed] */

void SCHED_SLOT5_524MS_91BA(void)

{
  UPDATE_COOLANT_TEMP_FLAGS_48_4A();
  CALC_FUEL_CUT_RPM_BY_COOLANT();
  SELECT_REV_LIMIT_RPM();
  CALC_WARMUP_ENRICH_GAINS();
  SET_INJ_TIMING_PHASE_START();
  CALC_CRANK_PULSE_WIDTH();
  CALC_START_PRIME_PW();
  INIT_ACCEL_COLD_GAIN();
  CALC_SPARK_RETARD_IAT_2C15();
  CALC_ISC_IAT_FACTOR_AND_AIR_OFFSET();
  CALC_ISC_BASE_FLOW_TABLES();
  CALC_IDLE_TARGET_VS_COOLANT_EAAB();
  CALC_EGR_COOLANT_FACTOR_EF8C();
  return;
}


// ===== SCHED_SLOT6_EMPTY_91E2 @ 91e2

/* Scheduler slot 6 (every 1.05 s): empty RTS [confirmed] */

void SCHED_SLOT6_EMPTY_91E2(void)

{
  return;
}


// ===== SCHED_SLOT7_EMPTY_91E3 @ 91e3

/* Scheduler slot 7 (every 2.1 s): empty RTS [confirmed] */

void SCHED_SLOT7_EMPTY_91E3(void)

{
  return;
}


// ===== SCHED_SLOT8_2S_91E4 @ 91e4

/* Scheduler slot 8 (every 256 ticks = 2.1 s): CALC_BARO_CORR_FACTOR_9D28, ed70 (baro-based value
   2cd2) [confirmed] */

void SCHED_SLOT8_2S_91E4(void)

{
  CALC_BARO_CORR_FACTOR_9D28();
  CALC_PURGE_BARO_FACTOR_ED70();
  return;
}


// ===== DISPATCH_RTI_TIMED_TASKS_91EB @ 91eb

/* Polled many times per loop: consumes RTI_TASK_FLAGS_3B/3C bits set by ISR_RTI and calls periodic
   tasks (3C.0 8ms: O2 sensors af7a,afcd,b0ae; 3B.0 8ms: ae8a,bcdf,d1df; 3B.1 16ms: d0ea,ce94; 3B.2
   33ms: f14d; 3B.3 66ms: d118,ed45,f5a7; 3B.4 131ms: b219,db22; 3B.5 262ms: bd01,bd0f,f11a,ed66;
   3B.6 524ms: db2e,bd19; 3B.7 1s: none; 3C.1 2s: b29a,f382,bd69) [confirmed] */

void DISPATCH_RTI_TIMED_TASKS_91EB(void)

{
  if ((RTI_TASK_FLAGS_3C & 1) != 0) {
    RTI_TASK_FLAGS_3C = RTI_TASK_FLAGS_3C & 0xfe;
    READ_O2_SENSORS_ADC();
    UPDATE_O2_RICH_LEAN_STATE();
    MONITOR_O2_SWITCHING_ACTIVITY();
  }
  if ((RTI_TASK_FLAGS_3B & 1) != 0) {
    RTI_TASK_FLAGS_3B = RTI_TASK_FLAGS_3B & 0xfe;
    DEC_IDLE_TIMERS_0106_0108();
    UPDATE_FUEL_DELAY_18A_19F();
    UPDATE_LOAD_SWITCH_SPARK_STEPS();
  }
  if ((RTI_TASK_FLAGS_3B & 2) != 0) {
    RTI_TASK_FLAGS_3B = RTI_TASK_FLAGS_3B & 0xfd;
    CALC_SPARK_AFTERSTART_CORR_2C14();
    UPDATE_IDLE_ENTRY_TIMER_2C22();
  }
  if ((RTI_TASK_FLAGS_3B & 4) != 0) {
    RTI_TASK_FLAGS_3B = RTI_TASK_FLAGS_3B & 0xfb;
    DEC_AC_LAUNCH_WINDOW_F14D();
  }
  if ((RTI_TASK_FLAGS_3B & 8) != 0) {
    RTI_TASK_FLAGS_3B = RTI_TASK_FLAGS_3B & 0xf7;
    DEC_AFTERSTART_TIMER_2C1F();
    DEC_PURGE_START_DELAY_ED45();
    DEC_DIAG_LAMP_TIMERS_F5A7();
  }
  if ((RTI_TASK_FLAGS_3B & 0x10) != 0) {
    RTI_TASK_FLAGS_3B = RTI_TASK_FLAGS_3B & 0xef;
    DIAG_O2_SENSOR_TIMERS_B219();
    KNOCK_DEC_SEVERITY_WINDOW_2C20();
  }
  if ((RTI_TASK_FLAGS_3B & 0x20) != 0) {
    RTI_TASK_FLAGS_3B = RTI_TASK_FLAGS_3B & 0xdf;
    DEC_FUEL_DELAY_18F();
    DEC_POSTSTART_DELAY_189();
    DEC_AC_CUT_TIMERS_F11A();
    DEC_PURGE_HOLDOFF_ED66();
  }
  if ((RTI_TASK_FLAGS_3B & 0x40) != 0) {
    RTI_TASK_FLAGS_3B = RTI_TASK_FLAGS_3B & 0xbf;
    UPDATE_OCTANE_MAP_REVERT();
    UPDATE_FUELCUT_REQ_6B4();
  }
  if ((RTI_TASK_FLAGS_3B & 0x80) != 0) {
    RTI_TASK_FLAGS_3B = RTI_TASK_FLAGS_3B & 0x7f;
  }
  if ((RTI_TASK_FLAGS_3C & 2) != 0) {
    RTI_TASK_FLAGS_3C = RTI_TASK_FLAGS_3C & 0xfd;
    DIAG_O2_SENSOR_RESPONSE_B29A();
    DEC_PRC_TIMER_F382();
    DEC_DELAYS_18E_191();
  }
  return;
}


// ===== ISR_TOF_9295 @ 9295

/* Timer overflow ISR (every 65536 x 2us = 131 ms): clears TOF, calls af09 (vehicle speed window:
   every 5 TOF sums VSS pulse counts into VEHICLE_SPEED_PULSES_10A), sets 3A.7 [confirmed] */

undefined2 ISR_TOF_9295(undefined1 param_1)

{
  undefined1 in_stack_00000001;
  
  MCU_TFLG2_1025 = 0x80;
  CALC_VEHICLE_SPEED_COUNT_TOF(0x80);
  TOF_EVENT_FLAG_3A = TOF_EVENT_FLAG_3A | 0x80;
  return CONCAT11(param_1,in_stack_00000001);
}


// ===== ISR_CUSTOM_TIMER_FFD2_92A1 @ 92a1

/* Custom vector FFD2 (TFLG2 bit1, enabled by TMSK2 bit1): handler a3ab counts edges in e8 while
   port 1002 bit7 set and e5=0; if fault 7C.2 set clears e1/e3 and decrements
   ENGINE_SYNC_TIMEOUT_COUNTER_E2, 0 => fault 7C.3 [strong] */

undefined2 ISR_CUSTOM_TIMER_FFD2_92A1(undefined1 param_1)

{
  undefined1 in_stack_00000001;
  
  ISR_ACTIVE_FLAGS_37 = ISR_ACTIVE_FLAGS_37 | 0x40;
  MCU_TFLG2_1025 = 2;
  HANDLE_AUX_PULSE_FFD2_A3AB(2);
  ISR_ACTIVE_FLAGS_37 = ISR_ACTIVE_FLAGS_37 & 0xbf;
  return CONCAT11(param_1,in_stack_00000001);
}


// ===== ISR_CUSTOM_TIMER_FFD4_92B0 @ 92b0

/* Custom vector FFD4 (TFLG2 bit2, enabled by TMSK2 bit2): handler db8f copies MCU_PORT_1031 bit1
   into 73.1 [strong] */

undefined2 ISR_CUSTOM_TIMER_FFD4_92B0(undefined1 param_1)

{
  undefined1 in_stack_00000001;
  
  ISR_ACTIVE_FLAGS_36 = ISR_ACTIVE_FLAGS_36 | 0x40;
  MCU_TFLG2_1025 = 4;
  ISR_FFD4_LATCH_1031_BIT1(4);
  ISR_ACTIVE_FLAGS_36 = ISR_ACTIVE_FLAGS_36 & 0xbf;
  return CONCAT11(param_1,in_stack_00000001);
}


// ===== ISR_TOC5_92BF @ 92bf

/* TI4/O5 vector (PACTL I4/O5=0 so OC5): clears I4/O5F, calls eaf1 which generates a pulse train on
   PA3/OC5 [confirmed] */

undefined2 ISR_TOC5_92BF(undefined1 param_1)

{
  undefined1 in_stack_00000001;
  
  ISR_ACTIVE_FLAGS_36 = ISR_ACTIVE_FLAGS_36 | 0x20;
  MCU_TFLG1_1023 = 8;
  ISR_OC5_IAC_PWM_EAF1(8);
  ISR_ACTIVE_FLAGS_36 = ISR_ACTIVE_FLAGS_36 & 0xdf;
  return CONCAT11(param_1,in_stack_00000001);
}


// ===== ISR_TOC1_IGNITION_92CE @ 92ce

/* TOC1 ISR: clears OC1F; if PA7 (OC1 pin) low calls d7f6 else d9e8,d888,d9a1,d908 (ignition
   dwell/spark scheduling on PA7) [strong] */

undefined2 ISR_TOC1_IGNITION_92CE(undefined1 param_1)

{
  byte bVar1;
  undefined1 in_stack_00000001;
  
  ISR_ACTIVE_FLAGS_36 = ISR_ACTIVE_FLAGS_36 | 2;
  MCU_TFLG1_1023 = 0x80;
  bVar1 = HC11_PORTA_1000;
  if ((~bVar1 & 0x80) == 0) {
    IGN_DWELL_STARTED_HANDLER();
  }
  else {
    KNOCK_UPDATE_RETARD_AND_OCTANE_SWITCH(0x80);
    SCHEDULE_IGT_DWELL_START_AND_FINAL_ADVANCE();
    KNOCK_READ_NOISE_COUNT_AND_TRACK_REF();
    KNOCK_SET_THRESHOLD_AND_OPEN_WINDOW();
  }
  ISR_ACTIVE_FLAGS_36 = ISR_ACTIVE_FLAGS_36 & 0xfd;
  return CONCAT11(param_1,in_stack_00000001);
}


// ===== ISR_TIC3_VSS_92F2 @ 92f2

/* TIC3 ISR (PA0): clears IC3F, calls af38: debounced (>=1.5 ms) vehicle speed pulse counter into
   010D, toggles capture edge [strong] */

undefined2 ISR_TIC3_VSS_92F2(undefined1 param_1)

{
  undefined1 in_stack_00000001;
  
  ISR_ACTIVE_FLAGS_37 = ISR_ACTIVE_FLAGS_37 | 8;
  MCU_TFLG1_1023 = 1;
  COUNT_VSS_EDGES_TIC3(1);
  ISR_ACTIVE_FLAGS_37 = ISR_ACTIVE_FLAGS_37 & 0xf7;
  return CONCAT11(param_1,in_stack_00000001);
}


// ===== ISR_TIC2_9301 @ 9301

/* TIC2 ISR (PA1): clears IC2F, calls a3e1: toggles EDG2 edge, counts edges in e3 (fault 7C.2/7C.6
   if too many without TIC1), decrements e6 (second engine signal, cam/G candidate) [strong] */

undefined2 ISR_TIC2_9301(undefined1 param_1)

{
  undefined1 in_stack_00000001;
  
  ISR_ACTIVE_FLAGS_37 = ISR_ACTIVE_FLAGS_37 | 4;
  MCU_TFLG1_1023 = 2;
  HANDLE_CAM_EDGE_TIC2_A3E1(2);
  ISR_ACTIVE_FLAGS_37 = ISR_ACTIVE_FLAGS_37 & 0xfb;
  return CONCAT11(param_1,in_stack_00000001);
}


// ===== ISR_RTI_9310 @ 9310

/* RTI ISR every 4.096 ms: masks RTI, CLI, ADC/mux scan, event age counters, b792, ed8a, d40b;
   RTI_TICK_87 counter; odd ticks set 3C.0 (and 3C.1 every 488 ticks = 2 s), even ticks set 3B.0
   plus 3B.k for lowest set bit k of counter (3B.k every 2^(k+1) ticks) [confirmed] */

undefined2 ISR_RTI_9310(undefined1 param_1)

{
  byte bVar1;
  undefined1 in_stack_00000001;
  
  ISR_ACTIVE_FLAGS_37 = ISR_ACTIVE_FLAGS_37 | 1;
  MCU_TFLG2_1025 = 0x40;
  bVar1 = MCU_TMSK2_1024;
  MCU_TMSK2_1024 = bVar1 & 0xbf;
  UPDATE_ADC_MUX_SCAN();
  INC_EVENT_AGE_COUNTERS_2CF9();
  UPDATE_CRANK_SPLIT_PULSES_RTI();
  RTI_PURGE_SOFT_PWM_ED8A();
  DEC_KNOCK_TIMERS_2C4B_2C4D();
  RTI_TICK_COUNTER_87 = RTI_TICK_COUNTER_87 + 1;
  if ((RTI_TICK_COUNTER_87 & 1) == 0) {
    if ((RTI_TICK_COUNTER_87 & 2) == 0) {
      if ((RTI_TICK_COUNTER_87 & 4) == 0) {
        if ((RTI_TICK_COUNTER_87 & 8) == 0) {
          if ((RTI_TICK_COUNTER_87 & 0x10) == 0) {
            if ((RTI_TICK_COUNTER_87 & 0x20) == 0) {
              if ((RTI_TICK_COUNTER_87 & 0x40) == 0) {
                if ((RTI_TICK_COUNTER_87 & 0x80) == 0) {
                  bVar1 = 1;
                }
                else {
                  bVar1 = 0x81;
                }
              }
              else {
                bVar1 = 0x41;
              }
            }
            else {
              bVar1 = 0x21;
            }
          }
          else {
            bVar1 = 0x11;
          }
        }
        else {
          bVar1 = 9;
        }
      }
      else {
        bVar1 = 5;
      }
    }
    else {
      bVar1 = 3;
    }
    RTI_TASK_FLAGS_3B = bVar1 | RTI_TASK_FLAGS_3B;
  }
  else {
    bVar1 = 1;
    RTI_2S_COUNTER_88 = RTI_2S_COUNTER_88 + 1;
    if (0xf3 < RTI_2S_COUNTER_88) {
      RTI_2S_COUNTER_88 = 0;
      bVar1 = 3;
    }
    RTI_TASK_FLAGS_3C = bVar1 | RTI_TASK_FLAGS_3C;
  }
  bVar1 = MCU_TMSK2_1024;
  MCU_TMSK2_1024 = bVar1 | 0x40;
  ISR_ACTIVE_FLAGS_37 = ISR_ACTIVE_FLAGS_37 & 0xfe;
  return CONCAT11(param_1,in_stack_00000001);
}


// ===== ISR_TIC1_ENGINE_POS_9397 @ 9397

/* TIC1 ISR (crank/engine position, every edge = 60 deg crank): corrected capture -> F3, sync/phase
   (a19d), period (a014), services pending OC1, injection dispatch b4f2, sets TASK_FLAGS_39 by phase
   (bit7 phase0=720deg, bit6 phase0/6=360deg, bit5 and bit3 even phases=120deg) [confirmed] */

undefined2 ISR_TIC1_ENGINE_POS_9397(undefined1 param_1)

{
  short sVar1;
  short sVar2;
  byte bVar3;
  undefined1 in_stack_00000001;
  
  ISR_ACTIVE_FLAGS_37 = ISR_ACTIVE_FLAGS_37 | 2;
  MCU_TFLG1_1023 = 4;
  INJ_TIMER_DELTA_TMP_2A = MCU_CUSTOM_CAPTURE_52_1052;
  sVar1 = HC11_TCNT_100E;
  sVar2 = MCU_TIC1_1010;
  ENGINE_CAPTURE_DELTA_CORRECTED_F3 = ((sVar1 + -2) - INJ_TIMER_DELTA_TMP_2A) + sVar2;
  bVar3 = HC11_PORTA_1000;
  if ((~bVar3 & 4) == 0) {
    KNOCK_READ_WINDOW_COUNT_AND_SEND_NOISE_REF();
  }
  UPDATE_ENGINE_SYNC_AND_PHASE_A19D();
  UPDATE_ENGINE_PERIOD_FROM_CAPTURE_A014();
  bVar3 = MCU_TFLG1_1023;
  if ((bVar3 & 0x80) != 0) {
    MCU_TFLG1_1023 = 0x80;
    bVar3 = HC11_PORTA_1000;
    if ((~bVar3 & 0x80) == 0) {
      IGN_DWELL_STARTED_HANDLER();
    }
    else {
      KNOCK_UPDATE_RETARD_AND_OCTANE_SWITCH();
      SCHEDULE_IGT_DWELL_START_AND_FINAL_ADVANCE();
      KNOCK_READ_NOISE_COUNT_AND_TRACK_REF();
      KNOCK_SET_THRESHOLD_AND_OPEN_WINDOW();
    }
  }
  if ((ENGINE_SYNC_FLAGS_5A & 0x40) != 0) {
    IGN_EVENT_B_HANDLER();
  }
  if ((ENGINE_SYNC_FLAGS_5A & 0x80) != 0) {
    IGN_EVENT_A_HANDLER();
    DEC_ACCEL_RETARD_COUNTER_2C1E();
  }
  UPDATE_INJ_PHASE_AND_DISPATCH();
  if (ENGINE_PHASE_0_11_E0 == 0) {
    TASK_FLAGS_39 = TASK_FLAGS_39 | 0x80;
LAB_9409:
    TASK_FLAGS_39 = TASK_FLAGS_39 | 0x40;
    OUTPUT_REQUEST_FLAGS_6B = OUTPUT_REQUEST_FLAGS_6B | 1;
  }
  else {
    if (ENGINE_PHASE_0_11_E0 == 6) goto LAB_9409;
    if ((ENGINE_PHASE_0_11_E0 & 1) != 0) goto LAB_9412;
  }
  TASK_FLAGS_39 = TASK_FLAGS_39 | 0x20;
LAB_9412:
  if (((ENGINE_PHASE_0_11_E0 ^ CAL_LOAD_TASK_PHASE_PARITY_805F) & 1) != 1) {
    TASK_FLAGS_39 = TASK_FLAGS_39 | 8;
  }
  if ((ENGINE_SYNC_FLAGS_5A & 0x80) != 0) {
    LATCH_ISC_FILTER_STATES_PER_EVENT();
  }
  ISR_ACTIVE_FLAGS_37 = ISR_ACTIVE_FLAGS_37 & 0xfd;
  return CONCAT11(param_1,in_stack_00000001);
}


// ===== INIT_1 @ 9426

/* Register init after reset: OPTION=A3, INIT=01, HPRIO PSEL=TIC1, PIA (DDRA=00, DDRB=BF, PB preset
   2F), port/DDR setup, timers (TCTL1=03, TCTL2 IC1/IC2 both edges, IC3 opposite of PA0 level), SPI
   master, PWM (ch1/ch2 40 Hz, ch3+4 16-bit 25 Hz), SCI regs, PTM IC7 all 3 timers single-shot ext
   clock outputs enabled [confirmed] */

undefined2 INIT_1(void)

{
  byte bVar1;
  undefined1 uVar2;
  
  MCU_OPTION_1039 = 0xa3;
  MCU_CUSTOM_CFG_58_1058 = 0x22;
  bVar1 = MCU_HPRIO_103C;
  MCU_HPRIO_103C = bVar1 & 0x68 | 8;
  MCU_INIT_103D = 1;
  MCU_CONFIG_103F = 4;
  MCU_OPT2_1038 = 0;
  PIA_CONTROL_B = 4;
  PIA_PORTB_DDRB = 0x2f;
  RAM2402 = 0;
  RAM2400 = 0xbf;
  RAM2402 = 0x404;
  HC11_PORTA_1000 = 0xf8;
  MCU_DDRA_1001 = 0xf8;
  MCU_PORT_1002 = 0xae;
  MCU_PORT_1002_DDR_1003 = 0xfe;
  MCU_PORTD_1008 = 2;
  MCU_DDRD_1009 = 0x3a;
  MCU_PORT_1031 = 0;
  MCU_PORT_1031_DDR_1032 = 2;
  MCU_PORT_1033_PWMPINS_MUXSEL = 0xf;
  MCU_PORT_1033_DDR_1034 = 0xef;
  MCU_TMSK1_1022 = 0;
  MCU_TMSK2_1024 = 0;
  MCU_OC1M_100C = 0;
  MCU_OC1D_100D = 0xf0;
  HC11_TCTL1_1020 = 3;
  bVar1 = HC11_PORTA_1000;
  if ((bVar1 & 1) == 0) {
    uVar2 = 0x3d;
  }
  else {
    uVar2 = 0x3e;
  }
  MCU_TCTL2_1021 = uVar2;
  MCU_PACTL_1026 = 0;
  MCU_SPCR_1028 = 0x50;
  MCU_REG_2D_102D = 0;
  MCU_CUSTOM_CAP_CTL_50_1050 = 0;
  MCU_CUSTOM_CAP_51_1051 = 1;
  MCU_PWPER1_1068 = 0xc3;
  MCU_PWPER2_1069 = 0xc3;
  RAM106a = 20000;
  MCU_PWDTY1_106C = 0xc3;
  MCU_PWDTY2_106D = 0;
  RAM106e = 20000;
  MCU_PWCNT1_1064 = 0;
  MCU_PWCNT2_1065 = 0;
  MCU_PWCNT3_1066 = 0;
  MCU_PWPOL_1061 = 0x39;
  MCU_PWCLK_1060 = 0x82;
  MCU_PWSCAL_1062 = 0x80;
  MCU_PWEN_1063 = 0xb;
  MCU_SCCR1_1072 = 0;
  MCU_SCBDH_1070 = 0x10;
  MCU_SCBDL_1071 = 0x28;
  MCU_SCDRL_1077 = 0xff;
  MCU_REG_79_1079 = 0xff;
  KNOCK_PULSE_COUNT_1075 = 0;
  IC7_PTM_T1_MSB = 0;
  IC7_PTM_T2_MSB = 0;
  IC7_PTM_T3_MSB = 0;
  IC7_PTM_STATUS_CTRL2 = 0xa0;
  IC7_PTM_CTRL13 = 0xa0;
  IC7_PTM_STATUS_CTRL2 = 0xa1;
  IC7_PTM_CTRL13 = 0xa0;
  return 0xa1a0;
}


// ===== SERVICE_COP_AND_VERIFY_REGS_955A @ 955a

/* Every main loop: COP service 55/AA to COPRST, hangs (COP reset) if
   OPTION/INIT/$1058/OPT2/CONFIG/SCBDH/SCBDL changed, re-asserts
   TCTL1/TCTL2/TMSK1=8F/TMSK2=C6/ports/PIA/PWM/PTM config; PWEN=0 when SPECIAL_MODE_2CF6=A5
   [confirmed] */

undefined2 SERVICE_COP_AND_VERIFY_REGS_955A(void)

{
  byte bVar1;
  char cVar2;
  byte bVar3;
  undefined1 uVar4;
  
  MCU_COPRST_103A = 0x55;
  MCU_COPRST_103A = 0xaa;
  cVar2 = MCU_OPTION_1039;
  do {
  } while (cVar2 != -0x5d);
  MCU_OPTION_1039 = 0xa3;
  cVar2 = MCU_INIT_103D;
  do {
  } while (cVar2 != '\x01');
  cVar2 = MCU_CUSTOM_CFG_58_1058;
  do {
  } while (cVar2 != '\"');
  cVar2 = MCU_OPT2_1038;
  do {
  } while (cVar2 != '\0');
  bVar1 = MCU_HPRIO_103C;
  MCU_HPRIO_103C = bVar1 & 0xe8 | 8;
  cVar2 = MCU_CONFIG_103F;
  do {
  } while (cVar2 != '\x04');
  bVar1 = HC11_TCTL1_1020;
  HC11_TCTL1_1020 = bVar1 | 0xfe;
  bVar1 = MCU_TCTL2_1021;
  bVar3 = bVar1 & 0x3f;
  if ((bVar1 & 0x30) == 0) {
    bVar3 = bVar3 | 0x10;
  }
  if ((bVar3 & 0xc) == 0) {
    bVar3 = bVar3 | 8;
  }
  if ((bVar3 & 3) == 0) {
    bVar3 = bVar3 | 2;
  }
  MCU_TCTL2_1021 = bVar3;
  uVar4 = MCU_TMSK1_1022;
  MCU_TMSK1_1022 = 0x8f;
  MCU_TMSK2_1024 = 0xc6;
  bVar1 = MCU_REG_2D_102D;
  MCU_REG_2D_102D = bVar1 & 0x2c | 0x24;
  bVar1 = MCU_CUSTOM_CAP_CTL_50_1050;
  MCU_CUSTOM_CAP_CTL_50_1050 = bVar1 & 0x2c | 0x28;
  MCU_PACTL_1026 = 0;
  MCU_PPAR_102C = 0x10;
  MCU_DDRA_1001 = 0xf8;
  MCU_PORT_1002_DDR_1003 = 0xfe;
  MCU_DDRD_1009 = 0x3a;
  MCU_PORT_1031 = 0;
  MCU_PORT_1031_DDR_1032 = 2;
  if (FACTORY_TEST_MODE_2CF6 != -0x5b) {
    bVar1 = MCU_PORT_1033_PWMPINS_MUXSEL;
    MCU_PORT_1033_PWMPINS_MUXSEL = bVar1 & 0xef | 3;
  }
  MCU_PORT_1033_DDR_1034 = 0xef;
  RAM2402 = 0;
  RAM2400 = 0xbf;
  RAM2402 = 0x404;
  MCU_OC1M_100C = 0x80;
  MCU_CUSTOM_CAP_51_1051 = 1;
  MCU_SPCR_1028 = 0x50;
  MCU_REG_2D_102D = 0;
  MCU_PWCLK_1060 = 0x82;
  MCU_PWPOL_1061 = 0x39;
  cVar2 = MCU_PWSCAL_1062;
  if (cVar2 != -0x80) {
    MCU_PWSCAL_1062 = 0x80;
  }
  MCU_PWPER1_1068 = 0xc3;
  MCU_PWPER2_1069 = 0xc3;
  RAM106a = 20000;
  if (FACTORY_TEST_MODE_2CF6 == -0x5b) {
    uVar4 = 0;
  }
  else {
    uVar4 = 0xb;
  }
  MCU_PWEN_1063 = uVar4;
  cVar2 = MCU_SCBDH_1070;
  do {
  } while (cVar2 != '\x10');
  MCU_SCDRL_1077 = 0xff;
  MCU_REG_79_1079 = 0xff;
  cVar2 = MCU_SCBDL_1071;
  do {
  } while (cVar2 != '(');
  MCU_SCCR1_1072 = 0x80;
  IC7_PTM_STATUS_CTRL2 = 0xa0;
  IC7_PTM_CTRL13 = 0xa0;
  IC7_PTM_STATUS_CTRL2 = 0xa1;
  IC7_PTM_CTRL13 = 0xa0;
  return 0xa1a0;
}


// ===== CHECK_KEEP_ALIVE_RAM_96A4 @ 96a4

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Was INIT_03; validates keep-alive RAM (0x0000=5AA5, complement pairs 0x02-0x19, 0x1A/0x1C pair in
   range 8A5C..8A5A); on failure reloads defaults (learned idle TPS=8E10, trims 0x80, 0x1C=0x0200)
   and sets marker 5AA5; also called every main loop [confirmed] */

void CHECK_KEEP_ALIVE_RAM_96A4(void)

{
  ushort uVar1;
  undefined2 *puVar2;
  
  if (_KAM_MAGIC_5AA5_0000 == 0x5aa5) {
    puVar2 = (undefined2 *)&DAT_0002;
    do {
      if ((byte)~(byte)((ushort)*puVar2 >> 8) != (byte)*puVar2) goto LAB_96d0;
      puVar2 = puVar2 + 1;
    } while (puVar2 < &ISC_LEARNED_FLOW_COMPL_1A);
    uVar1 = CONCAT11(~(byte)((ushort)ISC_LEARNED_FLOW_COMPL_1A >> 8),
                     ~(byte)ISC_LEARNED_FLOW_COMPL_1A);
    if (((uVar1 == KAM_ISC_LEARNED_FLOW_1C) && (uVar1 <= CAL_ISC_LEARN_MAX_8A5A)) &&
       (CAL_ISC_LEARN_MIN_8A5C <= uVar1)) {
      return;
    }
  }
LAB_96d0:
  ISC_LEARN_SAMPLE_CNT_2CB6 = CAL_ISC_LEARN_SAMPLES_8A60;
  ISC_LEARN_SUM_2CA4 = 0;
  O2_LEARN_CORR_BANK_ACE_15D = 0x80;
  O2_LEARN_CORR_BANK_BDF_15C = 0x80;
  KAM_ISC_LEARNED_FLOW_1C = 0x200;
  ISC_LEARNED_FLOW_COMPL_1A = 0xfdff;
  _DTC_MEM_82_INV_18 = 0xff00;
  _DTC_MEM_7E_INV_16 = 0xff00;
  _DTC_MEM_7C_INV_14 = 0xff00;
  _KAM_O2_LEARN_VALID_INV_12 = 0xff00;
  _DAT_0010 = 0xff00;
  _PERSIST_FLAGS_0F_COMPL_0E = 0xff00;
  _KAM_O2_LEARN_AIRFLOW_BANK2_INV_0C = 0xff00;
  _KAM_O2_LEARN_CORR_BANK2_INV_0A = 0x7f80;
  _KAM_O2_LEARN_AIRFLOW_BANK1_INV_08 = 0xff00;
  _KAM_O2_LEARN_CORR_BANK1_INV_06 = 0x7f80;
  DAT_0004 = 0x7e81;
  _DAT_0002 = CONCAT11(~CAL_IDLE_TPS_DEFAULT_8E10,CAL_IDLE_TPS_DEFAULT_8E10);
  _KAM_MAGIC_5AA5_0000 = 0x5aa5;
  return;
}


// ===== DEFAULT_ISR_TRAP @ 9724

/* BRA * endless loop; unused vectors land here (watchdog will reset) [confirmed] */

void DEFAULT_ISR_TRAP(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== INIT_05 @ 9740

/* WARNING: Removing unreachable block (RAM,0x97fc) */
/* Engine/sensor state init: ENGINE_OP_STATE_67=stopped, periods FFFF, phase 0x0B, sync counters
   from 8E12/8E15/8E18, port 1002 bits7/1 set, variant coding (aeb7), IC3 inputs ->
   MODE_FLAGS_53/54, PIA PA/1031.3/PB6 -> DIGITAL_INPUTS_55/56, initial sensor processing (temps,
   airflow, TPS), idle-TPS learn init, initial cal copies [confirmed] */

void INIT_05(void)

{
  byte bVar1;
  char cVar2;
  
  ENGINE_FUEL_STATE_67 = 1;
  CRANK_EVENT_TIMEOUT_DD = 0xff;
  ENGINE_PERIOD_CURRENT_E9 = 0xffff;
  ENGINE_EVENT_A_PERIOD_RAW_EB = 0xffff;
  ENGINE_PERIOD_PREVIOUS_ED = 0xffff;
  ENGINE_EVENT_B_PERIOD_FILTERED_EF = 0xffff;
  ENGINE_EVENT_B_PERIOD_RAW_F1 = 0xffff;
  PREDICTED_ENGINE_PERIOD_F9 = 0xffff;
  ENGINE_EVENT_A_AGE_COUNTER_2CFA = 0xff;
  ENGINE_EVENT_B_AGE_COUNTER_2CFB = 0xff;
  ENGINE_PERIOD_X3_MINUS_500_132 = -1 - CAL_MAX_PW_PERIOD_MARGIN_81DF;
  ENGINE_PHASE_0_11_E0 = 0xb;
  ENGINE_PHASE_PENDING_SYNC_E4 = 0xb;
  ENGINE_SYNC_TIMEOUT_COUNTER_E2 = CAL_SYNC_TIMEOUT_EDGES_8E12;
  START_BLANKING_E5 = CAL_START_BLANKING_8E15;
  CAM_EDGES_AFTER_START_E6 = CAL_CAM_EDGES_AFTER_START_8E18;
  ENGINE_STALL_IDLE_FLAGS_3D = ENGINE_STALL_IDLE_FLAGS_3D | 0x40;
  bVar1 = MCU_PORT_1002;
  MCU_PORT_1002 = bVar1 | 0x80;
  SYNC_FALLBACK_STATE_6E = SYNC_FALLBACK_STATE_6E | 1;
  bVar1 = MCU_PORT_1002;
  MCU_PORT_1002 = bVar1 | 2;
  VSS_PULSE_AGE_2CF9 = 0xff;
  VARIANT_CONFIG_5D = CAL_VARIANT_CONFIG_8030;
  INIT_VARIANT_CONFIG_FROM_STRAPS();
  bVar1 = IC3_INPUT_PORT;
  if ((~VARIANT_CONFIG_5D & 2) == 0) {
    if ((((~VARIANT_CODE_STRAPS_5E & 2) == 0) && ((~VARIANT_CODE_STRAPS_5E & 4) == 0)) &&
       ((~VARIANT_CODE_STRAPS_5E & 8) == 0)) {
      bVar1 = bVar1 ^ 0xfc;
    }
    else {
      bVar1 = bVar1 ^ 0x7c;
    }
  }
  else if ((((~VARIANT_CODE_STRAPS_5E & 2) == 0) && ((~VARIANT_CODE_STRAPS_5E & 4) == 0)) &&
          ((~VARIANT_CODE_STRAPS_5E & 8) == 0)) {
    bVar1 = bVar1 ^ 0xbc;
  }
  else {
    bVar1 = bVar1 ^ 0x3c;
  }
  MODE_FLAGS_53 = bVar1 | 4;
  TMP_Y_SAVE_24 = 0;
  bVar1 = MCU_PORT_1031;
  if ((~bVar1 & 8) == 0) {
    TMP_Y_SAVE_24 = 0x80;
  }
  bVar1 = PIA_PORTB_DDRB;
  if ((~bVar1 & 0x40) == 0) {
    TMP_Y_SAVE_24 = TMP_Y_SAVE_24 | 0x40;
  }
  bVar1 = PIA_PORTA_DDRA;
  bVar1 = bVar1 & 0xf | TMP_Y_SAVE_24;
  if ((VARIANT_CONFIG_5D & 2) == 0) {
    bVar1 = bVar1 ^ 0xc;
  }
  else {
    bVar1 = bVar1 ^ 8;
  }
  SWITCH_INPUTS_55 = bVar1 & 0xfe | 2;
  ENGINE_STALL_IDLE_FLAGS_3D = ENGINE_STALL_IDLE_FLAGS_3D & 0x7f;
  IDLE_TIMER_0106 = 0;
  IDLE_TIMER_0107 = 0;
  IDLE_TIMER_0108 = 0;
  PB6_OFF_DELAY_0109 = 0;
  IC3_INPUT_LAST_SAMPLE_54 = MODE_FLAGS_53;
  SWITCH_INPUTS_LAST_SAMPLE_56 = SWITCH_INPUTS_55;
  UPDATE_IDLE_AND_SWITCH_STATE_FLAGS();
  PROCESS_TEMP_AND_MUX_SENSORS_9D41();
  CALC_AIRFLOW_FROM_AFM_9AD7();
  UPDATE_TPS_9E4F();
  TPS_CLOSED_LEARNED_8BIT_D6 = KAM_TPS_CLOSED_LEARNED_0003 >> 2;
  TPS_8BIT_PREV_D3 = TPS_8BIT_D2;
  TPS_DELTA_D4 = 0x80;
  TPS_DELTA_PREV_D5 = 0x80;
  IDLE_TPS_STEP_DIR_DB = 0x80;
  TPS_RAW10_PREV_D0 = TPS_RAW10_CE;
  IDLE_SWITCH_DEBOUNCE_DC = CAL_IDLE_SW_DEBOUNCE_OFF_8035;
  ENGINE_STALL_IDLE_FLAGS_3D = ENGINE_STALL_IDLE_FLAGS_3D | 0x21;
  IDLE_TPS_SAMPLE_CNT_DA = '\x01';
  cVar2 = CAL_IDLE_TPS_AVG_SHIFT_803C;
  while ((cVar2 != '\0' &&
         (IDLE_TPS_SAMPLE_CNT_DA = IDLE_TPS_SAMPLE_CNT_DA << 1, -1 < IDLE_TPS_SAMPLE_CNT_DA))) {
    cVar2 = cVar2 + -1;
  }
  O2_A_ACTIVITY_COUNT_0118 = CAL_O2_ACTIVITY_WINDOWS_8052;
  O2_B_ACTIVITY_COUNT_0117 = CAL_O2_ACTIVITY_WINDOWS_8052;
  O2_TEST_ENABLE_DELAY_0123 = CAL_O2_TEST_DELAY_8053;
  O2_A_WINDOW_TIMER_0116 = CAL_O2_WINDOW_8051;
  O2_B_WINDOW_TIMER_0115 = CAL_O2_WINDOW_8051;
  O2_A_ACTIVATION_TIMER_0122 = CAL_O2_ACTIVATION_TIME_804F;
  O2_B_ACTIVATION_TIMER_0121 = CAL_O2_ACTIVATION_TIME_804F;
  O2_A_DIAG_FLAGS_62 = O2_A_DIAG_FLAGS_62 | 0x18;
  O2_B_DIAG_FLAGS_60 = O2_B_DIAG_FLAGS_60 | 0x18;
  bVar1 = 0;
  if ((VARIANT_CODE_STRAPS_5E & 1) != 0) {
    bVar1 = 4;
  }
  if ((~MODE_FLAGS_53 & 8) == 0) {
    bVar1 = bVar1 + 2;
  }
  if ((~ENGINE_THROTTLE_STATE_FLAGS_57 & 0x80) == 0) {
    bVar1 = bVar1 + 8;
  }
  O2_B_DELAY_INTEGRATOR_0113 = ~*(byte *)(bVar1 + 0x803f);
  O2_A_DELAY_INTEGRATOR_0114 = O2_B_DELAY_INTEGRATOR_0113;
  CALC_TPS_THR_RPM_0104();
  UPDATE_THROTTLE_FLAGS_4F();
  UPDATE_COOLANT_TEMP_FLAGS_48_4A();
  UPDATE_IAT_FLAGS_50();
  UPDATE_BARO_FLAGS_51();
  UPDATE_TEMP_A0_FLAGS_4B();
  UPDATE_AIRFLOW_FLAGS_4E();
  DAT_018e = CAL_COLD_REVLIMIT_FAULT_TIME_8241;
  SELECT_REV_LIMIT_RPM();
  UPDATE_REV_LIMIT_FLAGS_3F();
  CALC_FUEL_CUT_RPM_BY_COOLANT();
  CALC_LOAD_LIMIT_VS_RPM_9CEC();
  ENGINE_LOAD_BD = (ushort)CAL_LOAD_DEFAULT_STOPPED_8062 << 5;
  AIR_CHARGE_FILT_A_C1 = ENGINE_LOAD_BD;
  AIR_CHARGE_FILT_B_C3 = ENGINE_LOAD_BD;
  ENGINE_LOAD_SLOW_C5 = ENGINE_LOAD_BD;
  UPDATE_LOAD_FLAGS_A940();
  UPDATE_LOAD_FLAG_4C04();
  UPDATE_LOAD_FLAGS_4C01_4C10();
  UPDATE_LOAD_FLAGS_4C20_4C80();
  UPDATE_LOAD_FLAG_4D01();
  CALC_BARO_CORR_FACTOR_9D28();
  CALC_AIR_DENSITY_CORR_9CFB();
  return;
}


// ===== CHECK_ENGINE_STOPPED_98E7 @ 98e7

/* Every 131 ms: increments CRANK_EVENT_TIMEOUT_DD (cleared on each TIC1 period update); if > CAL
   8E19 (12 = 1.57 s) declares engine stopped: ENGINE_OP_STATE_67=1, periods FFFF, speed 0, phase
   reset, sync flags cleared, IC1/IC2 both edges, recompute load chain [confirmed] */

void CHECK_ENGINE_STOPPED_98E7(void)

{
  byte bVar1;
  
  CRANK_EVENT_TIMEOUT_DD = CRANK_EVENT_TIMEOUT_DD + 1;
  if (CRANK_EVENT_TIMEOUT_DD == 0) {
    CRANK_EVENT_TIMEOUT_DD = 0xff;
  }
  if (CAL_ENGINE_STOP_TIMEOUT_8E19 < CRANK_EVENT_TIMEOUT_DD) {
    if ((~ENGINE_STALL_IDLE_FLAGS_3D & 0x40) == 0) {
      CAM_EDGES_SINCE_CRANK_E3 = 0;
    }
    ENGINE_STALL_IDLE_FLAGS_3D = ENGINE_STALL_IDLE_FLAGS_3D | 0x40;
    ENGINE_FUEL_STATE_67 = 1;
    ENGINE_PERIOD_CURRENT_E9 = 0xffff;
    ENGINE_EVENT_A_PERIOD_RAW_EB = 0xffff;
    ENGINE_PERIOD_PREVIOUS_ED = 0xffff;
    ENGINE_EVENT_B_PERIOD_FILTERED_EF = 0xffff;
    ENGINE_EVENT_B_PERIOD_RAW_F1 = 0xffff;
    PREDICTED_ENGINE_PERIOD_F9 = 0xffff;
    ENGINE_EVENT_A_AGE_COUNTER_2CFA = 0xff;
    ENGINE_EVENT_B_AGE_COUNTER_2CFB = 0xff;
    ENGINE_PERIOD_X3_MINUS_500_132 = -1 - CAL_MAX_PW_PERIOD_MARGIN_81DF;
    ENGINE_SPEED_DE = 0;
    KNOCK_SEVERITY_WINDOW_2C20 = 0;
    ENGINE_PHASE_0_11_E0 = 0xb;
    ENGINE_PHASE_PENDING_SYNC_E4 = 0xb;
    ENGINE_SYNC_FLAGS_5A = ENGINE_SYNC_FLAGS_5A & 0xf1;
    SYNC_FALLBACK_STATE_6E = SYNC_FALLBACK_STATE_6E & 0xb7;
    AUX_PULSE_COUNT_E8 = 0;
    CRANK_EDGE_WINDOW_E7 = 0;
    ENGINE_SYNC_TIMEOUT_COUNTER_E2 = CAL_SYNC_TIMEOUT_EDGES_8E12;
    bVar1 = MCU_TCTL2_1021;
    MCU_TCTL2_1021 = bVar1 | 0x30;
    ENGINE_EDGE_INIT_FLAGS_5B = ENGINE_EDGE_INIT_FLAGS_5B & 0x13;
    bVar1 = MCU_TCTL2_1021;
    MCU_TCTL2_1021 = bVar1 | 0xc;
    UPDATE_RPM_THRESHOLD_FLAGS_43_47();
    UPDATE_REV_LIMIT_FLAGS_3F();
    UPDATE_RPM_THRESHOLD_FLAGS_40();
    UPDATE_RPM_THRESHOLD_FLAGS_41();
    UPDATE_IDLE_RPM_FLAGS_42();
    CALC_ENGINE_LOAD_9C2E();
    UPDATE_LOAD_FLAGS_A940();
    UPDATE_LOAD_FLAG_4C04();
  }
  return;
}


// ===== KICK_WATCHDOG_IF_MAIN_LOOP_ALIVE_9983 @ 9983

/* Called from ADC scan (every 8.2 ms): increments MAIN_LOOP_ALIVE_CNT_8F and toggles external
   watchdog only while it is < 12 (main loop cleared it within ~98 ms) [confirmed] */

void KICK_WATCHDOG_IF_MAIN_LOOP_ALIVE_9983(void)

{
  byte bVar1;
  
  bVar1 = MAIN_LOOP_ALIVE_CNT_8F + 1;
  if ((bVar1 != 0) && (MAIN_LOOP_ALIVE_CNT_8F = bVar1, bVar1 < 0xc)) {
    bVar1 = PIA_PORTB_DDRB;
    if ((~bVar1 & 0x80) == 0) {
      bVar1 = PIA_PORTB_DDRB;
      PIA_PORTB_DDRB = bVar1 | 0x80;
    }
    else {
      bVar1 = PIA_PORTB_DDRB;
      PIA_PORTB_DDRB = bVar1 & 0x7f;
    }
  }
  return;
}


// ===== WATCHDOG_KICK_PIA_PB7 @ 998e

/* Toggles IC4 PIA Port B bit7 (PB7 -> R30 -> A20 -> MP611/SE134 reset path): external watchdog
   strobe [strong] */

void WATCHDOG_KICK_PIA_PB7(void)

{
  byte bVar1;
  
  bVar1 = PIA_PORTB_DDRB;
  if ((~bVar1 & 0x80) == 0) {
    bVar1 = PIA_PORTB_DDRB;
    PIA_PORTB_DDRB = bVar1 | 0x80;
  }
  else {
    bVar1 = PIA_PORTB_DDRB;
    PIA_PORTB_DDRB = bVar1 & 0x7f;
  }
  return;
}


// ===== UPDATE_ADC_MUX_SCAN @ 99ac

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Every RTI (4.1 ms), alternating phases: phase A = 8-channel conversion (ADCTL=50) ->
   ADC_RESULT_BUF_0..6 + current mux channel into ADC_MUX_BUF[sel/16] (X7 stored to A9 like X3);
   phase B = extra battery sample (mux X3, ADCTL=07) when engine stopped, then advance mux select
   [confirmed] */

void UPDATE_ADC_MUX_SCAN(void)

{
  undefined1 uVar1;
  undefined2 uVar2;
  byte bVar4;
  ushort uVar3;
  
  ADC_PHASE_FLAGS_59 = ADC_PHASE_FLAGS_59 ^ 0x80;
  if ((ADC_PHASE_FLAGS_59 & 0x80) != 0) {
    MCU_ADCTL_1030 = 0x50;
    do {
      bVar4 = MCU_ADCTL_1030;
    } while ((bVar4 & 0x80) == 0);
    KICK_WATCHDOG_IF_MAIN_LOOP_ALIVE_9983();
    ADC0_AFM_RAW_92 = MCU_ADC16_RES0_1040;
    ADC1_TPS_RAW_94 = MCU_ADC16_RES1_1042;
    _ADC2_SWITCH_RAW_96 = MCU_ADC16_RES2_1044;
    _ADC3_RAW_98 = MCU_ADC16_RES3_1046;
    _ADC4_RAW_9A = MCU_ADC16_RES4_1048;
    ADC5_O2_SENSOR_2_RAW_9C = MCU_ADC16_RES5_104A;
    ADC6_O2_SENSOR_1_RAW_9E = MCU_ADC16_RES6_104C;
    bVar4 = ADC_MUX_SELECT_VALUE_90 >> 4;
    if (bVar4 == 0xe) {
      bVar4 = 6;
    }
    uVar2 = MCU_ADC16_RES_MUX_104E;
    *(undefined2 *)(bVar4 + 0xa3) = uVar2;
    return;
  }
  if ((ENGINE_FUEL_STATE_67 & 1) != 0) {
    bVar4 = MCU_PORT_1033_PWMPINS_MUXSEL;
    MCU_PORT_1033_PWMPINS_MUXSEL = (bVar4 & 0x1f) + 0x60;
    MCU_ADCTL_1030 = 7;
    do {
      bVar4 = MCU_ADCTL_1030;
    } while ((bVar4 & 0x80) == 0);
    _ADC_MUX_X3_X7_BATT_RAW_A9 = MCU_ADC16_RES_MUX_104E;
    BATTERY_VOLTAGE_B8 = (undefined1)((ushort)_ADC_MUX_X3_X7_BATT_RAW_A9 >> 8);
  }
  ADC_MUX_INDEX_A2 = ADC_MUX_INDEX_A2 + 1;
  if (7 < ADC_MUX_INDEX_A2) {
    ADC_MUX_INDEX_A2 = 0;
  }
  ADC_MUX_SELECT_VALUE_90 = (&MUX_SELECT_TABLE_8)[ADC_MUX_INDEX_A2];
  uVar1 = MCU_PORT_1033_PWMPINS_MUXSEL;
  uVar3 = CONCAT11(uVar1,(&MUX_SELECT_TABLE_8)[ADC_MUX_INDEX_A2]) & 0x1fff;
  MCU_PORT_1033_PWMPINS_MUXSEL = (char)(uVar3 >> 8) + (char)uVar3;
  return;
}


// ===== INIT_ADC_MUX_SCAN @ 9a48

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Init: one full conversion of AN0..AN6 and all mux channels X0..X6 into A3..AF, then select X0
   [confirmed] */

void INIT_ADC_MUX_SCAN(void)

{
  byte bVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  ushort uVar4;
  
  bVar1 = MCU_PORT_1033_PWMPINS_MUXSEL;
  MCU_PORT_1033_PWMPINS_MUXSEL = (bVar1 & 0x1f) + MUX_SELECT_TABLE_7;
  ADC_MUX_INDEX_A2 = 0;
  ADC_PHASE_FLAGS_59 = ADC_PHASE_FLAGS_59 & 0x7f;
  MCU_ADCTL_1030 = 0x50;
  do {
    bVar1 = MCU_ADCTL_1030;
  } while ((bVar1 & 0x80) == 0);
  ADC0_AFM_RAW_92 = MCU_ADC16_RES0_1040;
  ADC1_TPS_RAW_94 = MCU_ADC16_RES1_1042;
  _ADC2_SWITCH_RAW_96 = MCU_ADC16_RES2_1044;
  _ADC3_RAW_98 = MCU_ADC16_RES3_1046;
  _ADC4_RAW_9A = MCU_ADC16_RES4_1048;
  ADC5_O2_SENSOR_2_RAW_9C = MCU_ADC16_RES5_104A;
  ADC6_O2_SENSOR_1_RAW_9E = MCU_ADC16_RES6_104C;
  _ADC_MUX_X0_RAW_A3 = MCU_ADC16_RES_MUX_104E;
  while (ADC_MUX_INDEX_A2 = ADC_MUX_INDEX_A2 + 1, ADC_MUX_INDEX_A2 < 7) {
    uVar2 = MCU_PORT_1033_PWMPINS_MUXSEL;
    uVar4 = CONCAT11(uVar2,(&MUX_SELECT_TABLE_7)[ADC_MUX_INDEX_A2]) & 0x1fff;
    MCU_PORT_1033_PWMPINS_MUXSEL = (char)(uVar4 >> 8) + (char)uVar4;
    MCU_ADCTL_1030 = 7;
    do {
      bVar1 = MCU_ADCTL_1030;
    } while ((bVar1 & 0x80) == 0);
    uVar3 = MCU_ADC16_RES_MUX_104E;
    *(undefined2 *)((ushort)ADC_MUX_INDEX_A2 + ADC_MUX_INDEX_A2 + 0xa3) = uVar3;
  }
  ADC_MUX_SELECT_VALUE_90 = 0;
  ADC_MUX_INDEX_A2 = 0;
  bVar1 = MCU_PORT_1033_PWMPINS_MUXSEL;
  MCU_PORT_1033_PWMPINS_MUXSEL = bVar1 & 0x1f;
  return;
}


// ===== CALC_AIRFLOW_FROM_AFM_9AD7 @ 9ad7

/* AFM ADC0 10-bit: <0x29 => fault 7D/7C.7 and limp-home airflow = CAL 8057/8059 x variant factor x
   rpm; else clamp 0x40..0x3FF, inverse-square table 9B75 (mantissa/exponent, jumps into LSRD chain)
   -> AIRFLOW_RATE_BB [strong] */

void CALC_AIRFLOW_FROM_AFM_9AD7(void)

{
  undefined1 extraout_A;
  ushort uVar1;
  short sVar2;
  undefined2 uVar3;
  undefined *puVar4;
  
  AFM_RAW10_B9 = ADC0_AFM_RAW_92 >> 6;
  if (AFM_RAW10_B9 < 0x29) {
    if ((DIAG_FAULT_PENDING_7D & 0x80) != 0) {
      DTC_FLAGS_ENGINE_7C = DTC_FLAGS_ENGINE_7C | 0x80;
    }
    DIAG_FAULT_PENDING_7D = DIAG_FAULT_PENDING_7D | 0x80;
  }
  else {
    DTC_FLAGS_ENGINE_7C = DTC_FLAGS_ENGINE_7C & 0x7f;
    DIAG_FAULT_PENDING_7D = DIAG_FAULT_PENDING_7D & 0x7f;
  }
  if (CAL_AFM_RAW_MAX_8055 <= AFM_RAW10_B9) {
    AFM_RAW10_B9 = CAL_AFM_RAW_MAX_8055;
  }
  if ((DTC_FLAGS_ENGINE_7C & 0x80) != 0) {
    LIB_MUL_X16_A8_SHR8();
    uVar3 = ENGINE_SPEED_DE;
    LIB_MUL_D16_X16();
    TMP_Y_SAVE_24 = extraout_A;
    if ((char)((ushort)uVar3 >> 8) == '\0') {
      uVar1 = CONCAT11((char)uVar3,extraout_A);
    }
    else {
      uVar1 = 0xffff;
    }
    AIRFLOW_RATE_BB = uVar1 >> 2;
    return;
  }
  uVar1 = AFM_RAW10_B9;
  if (AFM_RAW10_B9 < 0x40) {
    uVar1 = 0x40;
  }
  if (0x3ff < uVar1) {
    uVar1 = 0x3ff;
  }
  puVar4 = &AFM_EXPONENT_JUMP_TABLE_9B6D;
  for (sVar2 = uVar1 << 5; (byte)((ushort)sVar2 >> 8) < 0x40; sVar2 = sVar2 << 1) {
    puVar4 = puVar4 + 2;
  }
  LIB_INTERP1D_U16(0x9af5,puVar4);
  return;
}


// ===== CALC_AIR_CHARGE_9BF7 @ 9bf7

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* AIR_CHARGE_RAW_BF = (AIRFLOW_RATE_BB x ENGINE_PERIOD_CURRENT_E9)>>16 x variant factor (5C:
   5.6/7.0/7.58), saturating; run every 120 deg (TASK_FLAGS_39 bit3) [strong] */

void CALC_AIR_CHARGE_9BF7(void)

{
  ushort uVar1;
  ushort uVar2;
  
  uVar2 = AIRFLOW_RATE_BB;
  LIB_MUL_D16_X16();
  _TMP_Y_SAVE_24 = uVar2;
  if ((((~VARIANT_SCALE_SEL_5C & 1) != 0) || ((~VARIANT_SCALE_SEL_5C & 2) != 0)) ||
     ((VARIANT_SCALE_SEL_5C & 4) != 0)) {
    uVar2 = LIB_MUL_X16_A8_SHR8();
    if ((((CARRY2(uVar2,_TMP_Y_SAVE_24)) ||
         (uVar1 = uVar2 + _TMP_Y_SAVE_24 + _TMP_Y_SAVE_24,
         CARRY2(uVar2 + _TMP_Y_SAVE_24,_TMP_Y_SAVE_24))) ||
        ((uVar2 = uVar1, (~VARIANT_SCALE_SEL_5C & 1) == 0 &&
         (uVar2 = uVar1 + _TMP_Y_SAVE_24, CARRY2(uVar1,_TMP_Y_SAVE_24))))) ||
       (AIR_CHARGE_RAW_BF = uVar2 << 1, (short)uVar2 < 0)) {
      AIR_CHARGE_RAW_BF = -1;
    }
  }
  return;
}


// ===== CALC_ENGINE_LOAD_9C2E @ 9c2e

/* Filters AIR_CHARGE_RAW_BF into C1 (coef TBL 8194 vs rpm) and C3 (coef 81A2/81B0 by
   MODE_FLAGS_53.3), ENGINE_LOAD_BD = max(C1,C3) (CAL 8060=0) limited by LOAD_LIMIT_C9 x
   AIR_DENSITY_CORR_CD; C5 slow filter (CAL 8061); C7/C8 = +/- load change x8; engine stopped => CAL
   8062 default [strong] */

void CALC_ENGINE_LOAD_9C2E(void)

{
  byte extraout_A;
  byte extraout_A_00;
  undefined1 extraout_A_01;
  undefined1 extraout_A_02;
  ushort uVar1;
  char cVar2;
  undefined *puVar3;
  
  if ((ENGINE_FUEL_STATE_67 & 1) == 0) {
    GET_DE_NORMALIZED();
    LIB_SCRATCH_30 = (&TBL_CHARGE_FILTER_A_VS_RPM_8194)[extraout_A];
    AIR_CHARGE_FILT_A_C1 = LIB_FILTER16();
  }
  else {
    AIR_CHARGE_FILT_A_C1 = (ushort)CAL_LOAD_DEFAULT_STOPPED_8062 << 5;
  }
  if ((ENGINE_FUEL_STATE_67 & 1) == 0) {
    GET_DE_NORMALIZED();
    puVar3 = &TBL_CHARGE_FILTER_B1_VS_RPM_81A2;
    if ((~MODE_FLAGS_53 & 8) == 0) {
      puVar3 = &TBL_CHARGE_FILTER_B2_VS_RPM_81B0;
    }
    LIB_SCRATCH_30 = puVar3[extraout_A_00];
    AIR_CHARGE_FILT_B_C3 = LIB_FILTER16();
  }
  else {
    AIR_CHARGE_FILT_B_C3 = (ushort)CAL_LOAD_DEFAULT_STOPPED_8062 << 5;
  }
  if ((ENGINE_FUEL_STATE_67 & 1) == 0) {
    uVar1 = LIB_MUL_X_BY_FACTOR_SAT_B();
  }
  else {
    uVar1 = (ushort)CAL_LOAD_DEFAULT_STOPPED_8062 << 5;
  }
  ENGINE_LOAD_BD = uVar1;
  if (((((~ENGINE_FUEL_STATE_67 & 1) == 0) && ((~ENGINE_FUEL_STATE_67 & 0x10) == 0)) &&
      ((~ENGINE_FUEL_STATE_67 & 2) == 0)) && ((~ENGINE_FUEL_STATE_67 & 8) == 0)) {
    LIB_SCRATCH_30 = CAL_LOAD_SLOW_FILTER_8061;
    uVar1 = LIB_FILTER16();
  }
  ENGINE_LOAD_SLOW_C5 = uVar1;
  if (ENGINE_LOAD_BD < uVar1) {
    cVar2 = -(char)(ENGINE_LOAD_BD - uVar1);
    LIB_ASLD3_SAT16(CONCAT11(-(cVar2 != '\0') - (char)(ENGINE_LOAD_BD - uVar1 >> 8),cVar2));
    LOAD_RISE_RATE_C7 = 0;
    LOAD_FALL_RATE_C8 = extraout_A_02;
  }
  else {
    LIB_ASLD3_SAT16();
    LOAD_FALL_RATE_C8 = 0;
    LOAD_RISE_RATE_C7 = extraout_A_01;
  }
  return;
}


// ===== CALC_LOAD_LIMIT_VS_RPM_9CEC @ 9cec

/* LOAD_LIMIT_C9 = TBL 815C[rpm] x 32 (max air charge vs engine speed) [strong] */

void CALC_LOAD_LIMIT_VS_RPM_9CEC(void)

{
  GET_DE_NORMALIZED();
  LIB_INTERP1D_U8(&TBL_LOAD_LIMIT_VS_RPM_815C);
  LOAD_LIMIT_C9 = LIB_LSRD3();
  return;
}


// ===== CALC_AIR_DENSITY_CORR_9CFB @ 9cfb

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* IAT_DENSITY_FACTOR_CB = TBL 8E33[IAT_B5]; AIR_DENSITY_CORR_CD ~= CB x BARO_FACTOR_CC / 128
   (polynomial approx, 0x80 = 1.0) [strong] */

void CALC_AIR_DENSITY_CORR_9CFB(void)

{
  byte extraout_A;
  short sVar1;
  
  LIB_INTERP1D_U8_STEP32();
  IAT_DENSITY_FACTOR_CB = extraout_A;
  TMP_Y_SAVE_24 = (byte)((ushort)extraout_A * (ushort)BARO_CORR_FACTOR_CC >> 10);
  _DAT_0025 = CONCAT11(CARRY1(extraout_A,BARO_CORR_FACTOR_CC),extraout_A + BARO_CORR_FACTOR_CC);
  sVar1 = (byte)((char)((ushort)(_DAT_0025 * 3) >> 3) + TMP_Y_SAVE_24) + 0x10;
  if ((char)((ushort)sVar1 >> 8) != '\0') {
    sVar1 = 0xff;
  }
  AIR_DENSITY_CORR_CD = (char)sVar1;
  return;
}


// ===== CALC_BARO_CORR_FACTOR_9D28 @ 9d28

/* BARO_FACTOR_CC = TBL 8E43[(clamp(BARO_B7,0x6D..0xDD)-0x6D)x16], 0x80 at BARO_B7=0xCD [strong] */

void CALC_BARO_CORR_FACTOR_9D28(void)

{
  byte bVar1;
  byte bVar2;
  undefined1 extraout_A;
  
  bVar1 = BARO_PRESSURE_B7;
  if (0xdd < BARO_PRESSURE_B7) {
    bVar1 = 0xdd;
  }
  bVar2 = bVar1 + 0x93;
  if (bVar1 < 0x6d) {
    bVar2 = 0;
  }
  LIB_INTERP1D_U8((ushort)bVar2 * 0x10,&TBL_BARO_FACTOR_8E43);
  BARO_CORR_FACTOR_CC = extraout_A;
  return;
}


// ===== PROCESS_TEMP_AND_MUX_SENSORS_9D41 @ 9d41

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Range checks + conversion of mux inputs: X4 -> COOLANT_TEMP_B1 (NTC table 9E22, fault 7F.0
   default raw 4C), start latch B4; X5 -> FAN_TEMP_SENSOR_RAW10_B2 (fault 7F.5); X6 -> IAT_B5 (fault
   7F.1 default raw 79), latch B6; X2 -> BARO_B7 (fault 7F.3, default CD); X3 -> BATTERY_VOLTAGE_B8
   [strong] */

void PROCESS_TEMP_AND_MUX_SENSORS_9D41(void)

{
  byte extraout_A;
  byte bVar1;
  undefined1 extraout_A_00;
  ushort uVar2;
  
  if ((ADC_MUX_X4_COOLANT_RAW_AB < 7) || (0xf8 < ADC_MUX_X4_COOLANT_RAW_AB)) {
    if ((SENSOR_FAULT_PENDING_7F & 1) != 0) {
      DTC_FLAGS_SENSOR_7E = DTC_FLAGS_SENSOR_7E | 1;
    }
    SENSOR_FAULT_PENDING_7F = SENSOR_FAULT_PENDING_7F | 1;
  }
  else {
    SENSOR_FAULT_PENDING_7F = SENSOR_FAULT_PENDING_7F & 0xfe;
    DTC_FLAGS_SENSOR_7E = DTC_FLAGS_SENSOR_7E & 0xfe;
  }
  LIB_TABLE1D_U8_HDR();
  COOLANT_TEMP_FOR_CTRL_2CBB = extraout_A;
  if ((SENSOR_FAULT_PENDING_7F & 1) != 0) {
    COOLANT_TEMP_FOR_CTRL_2CBB = CAL_COOLANT_FAILSAFE_8E11;
  }
  if ((ENGINE_FUEL_STATE_67 & 1) != 0) {
    COOLANT_TEMP_AT_START_B4 = extraout_A;
  }
  bVar1 = (byte)(_ADC_MUX_X5_FANTEMP_RAW_AD >> 8);
  if ((extraout_A < 0xa0) || ((~DTC_FLAGS_SENSOR_7E & 1) != 0)) {
    if (0x3a < bVar1) goto LAB_9dab;
  }
  else if ((0x3a < bVar1) && (bVar1 < 0xf9)) {
LAB_9dab:
    SENSOR_FAULT_PENDING_7F = SENSOR_FAULT_PENDING_7F & 0xdf;
    DTC_FLAGS_SENSOR_7E = DTC_FLAGS_SENSOR_7E & 0xdf;
    uVar2 = _ADC_MUX_X5_FANTEMP_RAW_AD;
    goto LAB_9db1;
  }
  if ((SENSOR_FAULT_PENDING_7F & 0x20) != 0) {
    DTC_FLAGS_SENSOR_7E = DTC_FLAGS_SENSOR_7E | 0x20;
  }
  SENSOR_FAULT_PENDING_7F = SENSOR_FAULT_PENDING_7F | 0x20;
  uVar2 = 0x100;
LAB_9db1:
  FAN_TEMP_SENSOR_RAW10_B2 = uVar2 >> 6;
  if ((ADC_MUX_X6_IAT_RAW_AF < 7) || (0xf8 < ADC_MUX_X6_IAT_RAW_AF)) {
    if ((SENSOR_FAULT_PENDING_7F & 2) != 0) {
      DTC_FLAGS_SENSOR_7E = DTC_FLAGS_SENSOR_7E | 2;
    }
    SENSOR_FAULT_PENDING_7F = SENSOR_FAULT_PENDING_7F | 2;
  }
  else {
    SENSOR_FAULT_PENDING_7F = SENSOR_FAULT_PENDING_7F & 0xfd;
    DTC_FLAGS_SENSOR_7E = DTC_FLAGS_SENSOR_7E & 0xfd;
  }
  COOLANT_TEMP_B1 = extraout_A;
  LIB_TABLE1D_U8_HDR();
  INTAKE_AIR_TEMP_B5 = extraout_A_00;
  if ((ENGINE_FUEL_STATE_67 & 1) != 0) {
    IAT_AT_START_B6 = extraout_A_00;
  }
  BARO_PRESSURE_B7 = 0xcd;
  if ((((~VARIANT_CODE_STRAPS_5E & 2) == 0) && ((~VARIANT_CODE_STRAPS_5E & 8) == 0)) &&
     ((ADC_MUX_X2_BARO_RAW_A7 < 0x4d ||
      (BARO_PRESSURE_B7 = ADC_MUX_X2_BARO_RAW_A7, 0xe6 < ADC_MUX_X2_BARO_RAW_A7)))) {
    if ((SENSOR_FAULT_PENDING_7F & 8) != 0) {
      DTC_FLAGS_SENSOR_7E = DTC_FLAGS_SENSOR_7E | 8;
    }
    SENSOR_FAULT_PENDING_7F = SENSOR_FAULT_PENDING_7F | 8;
    BARO_PRESSURE_B7 = 0xcd;
  }
  else {
    SENSOR_FAULT_PENDING_7F = SENSOR_FAULT_PENDING_7F & 0xf7;
    DTC_FLAGS_SENSOR_7E = DTC_FLAGS_SENSOR_7E & 0xf7;
  }
  if (FACTORY_TEST_MODE_2CF6 == 'Z') {
    BARO_PRESSURE_B7 = 0xcd;
  }
  BATTERY_VOLTAGE_B8 = ADC_MUX_X3_X7_BATT_RAW_A9;
  return;
}


// ===== CHECK_MUX1_INPUT_RANGE_9E32 @ 9e32

/* Plausibility of mux X1 (A5): outside 0x40..0xC0 (1.25-3.75 V) twice in a row sets fault 7C.4;
   value not used otherwise [confirmed] */

void CHECK_MUX1_INPUT_RANGE_9E32(void)

{
  if ((ADC_MUX_X1_RAW_A5 < 0x40) || (0xc0 < ADC_MUX_X1_RAW_A5)) {
    if ((DIAG_FAULT_PENDING_7D & 0x10) != 0) {
      DTC_FLAGS_ENGINE_7C = DTC_FLAGS_ENGINE_7C | 0x10;
    }
    DIAG_FAULT_PENDING_7D = DIAG_FAULT_PENDING_7D | 0x10;
  }
  else {
    DIAG_FAULT_PENDING_7D = DIAG_FAULT_PENDING_7D & 0xef;
    DTC_FLAGS_ENGINE_7C = DTC_FLAGS_ENGINE_7C & 0xef;
  }
  return;
}


// ===== UPDATE_TPS_9E4F @ 9e4f

/* Was INIT_06 (also runs every 8 ms in main loop): ADC1 TPS range 5..F4 else fault 7F.2 (forced
   full scale); TPS_RAW10_CE (prev D0), TPS_8BIT_D2 (prev D3), TPS_DELTA_D4 (0x80 = no change, prev
   D5), IDLE_TPS_LEARNED_8BIT_D6 = KAM 0x0003/4 [strong] */

void UPDATE_TPS_9E4F(void)

{
  ushort uVar1;
  byte bVar2;
  ushort uVar3;
  ushort uVar4;
  short sVar5;
  
  TPS_DELTA_PREV_D5 = TPS_DELTA_D4;
  uVar1 = TPS_RAW10_CE;
  bVar2 = (byte)(ADC1_TPS_RAW_94 >> 8);
  if ((bVar2 < 5) || (0xf4 < bVar2)) {
    if ((SENSOR_FAULT_PENDING_7F & 4) != 0) {
      DTC_FLAGS_SENSOR_7E = DTC_FLAGS_SENSOR_7E | 4;
    }
    SENSOR_FAULT_PENDING_7F = SENSOR_FAULT_PENDING_7F | 4;
    uVar3 = 0xff00;
  }
  else {
    SENSOR_FAULT_PENDING_7F = SENSOR_FAULT_PENDING_7F & 0xfb;
    DTC_FLAGS_SENSOR_7E = DTC_FLAGS_SENSOR_7E & 0xfb;
    uVar3 = ADC1_TPS_RAW_94;
  }
  uVar4 = uVar3 >> 6;
  TPS_RAW10_PREV_D0 = TPS_RAW10_CE;
  TPS_RAW10_CE = uVar4;
  TPS_8BIT_PREV_D3 = TPS_8BIT_D2;
  TPS_8BIT_D2 = (char)(uVar3 >> 8);
  TPS_CLOSED_LEARNED_8BIT_D6 = KAM_TPS_CLOSED_LEARNED_0003 >> 2;
  uVar3 = uVar4 - uVar1;
  if (uVar4 < uVar1) {
    TPS_DELTA_D4 = (char)uVar3 + -0x80;
    if (uVar3 < 0xff80) {
      TPS_DELTA_D4 = '\0';
    }
  }
  else {
    sVar5 = uVar3 + 0x80;
    if ((0xff7f < uVar3) || ((char)((ushort)sVar5 >> 8) != '\0')) {
      sVar5 = 0xff;
    }
    TPS_DELTA_D4 = (char)sVar5;
  }
  return;
}


// ===== LEARN_IDLE_TPS_9EA7 @ 9ea7

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Debounces idle switch (55.1 -> 3D.0, counter DC, limits CAL 8034); when idle, rpm<3000, VSS<=CAL
   803E, not cranking and TPS steady (<CAL 8038) averages 2^CAL803C TPS samples, keeps minimum in D7
   and updates KAM 0x0003 (clamped CAL 803A..803B) and step value 0x0005; TEST input 55.7 resets to
   default 8E10 [strong] */

void LEARN_IDLE_TPS_9EA7(void)

{
  bool bVar1;
  undefined1 extraout_A;
  byte bVar2;
  char cVar3;
  short sVar4;
  ushort uVar5;
  byte bVar6;
  
  LIB_SCRATCH_30 = (SWITCH_INPUTS_55 & 2) != 0;
  DAT_0031._0_1_ = (ENGINE_STALL_IDLE_FLAGS_3D & 1) != 0;
  LIB_STEP_LIMIT();
  IDLE_SWITCH_DEBOUNCE_DC = extraout_A;
  bVar1 = (~DAT_0031._0_1_ & 1) != 0;
  if (bVar1) {
    ENGINE_STALL_IDLE_FLAGS_3D = ENGINE_STALL_IDLE_FLAGS_3D | 1;
  }
  else {
    ENGINE_STALL_IDLE_FLAGS_3D = ENGINE_STALL_IDLE_FLAGS_3D & 0xfe;
  }
  if (((((~SYS_FLAGS_38 & 4) != 0) || (!bVar1)) || ((~ENGINE_STATE_FLAGS_58 & 0x80) != 0)) ||
     ((((~SWITCH_INPUTS_55 & 1) != 0 || ((~SWITCH_INPUTS_55 & 0x80) != 0)) ||
      (CAL_IDLE_LEARN_MAX_VSS_803E < VSS_PULSES_3WIN_10A)))) {
LAB_9f02:
    ENGINE_STALL_IDLE_FLAGS_3D = ENGINE_STALL_IDLE_FLAGS_3D & 0xfd;
  }
  else {
    sVar4 = TPS_RAW10_CE - TPS_RAW10_PREV_D0;
    if (TPS_RAW10_CE < TPS_RAW10_PREV_D0) {
      sVar4 = CONCAT11(-((char)-(char)sVar4 != '\0') - (char)((ushort)sVar4 >> 8),-(char)sVar4);
    }
    if (((char)((ushort)sVar4 >> 8) != '\0') || (CAL_IDLE_TPS_STABLE_DELTA_8038 <= (byte)sVar4))
    goto LAB_9f02;
    ENGINE_STALL_IDLE_FLAGS_3D = ENGINE_STALL_IDLE_FLAGS_3D | 2;
  }
  if ((ENGINE_STALL_IDLE_FLAGS_3D & 2) == 0) {
LAB_9f4b:
    ENGINE_STALL_IDLE_FLAGS_3D = ENGINE_STALL_IDLE_FLAGS_3D & 0xfb;
LAB_9f4e:
    IDLE_TPS_SUM_D8 = 0;
    IDLE_TPS_SAMPLE_CNT_DA = '\x01';
    bVar6 = CAL_IDLE_TPS_AVG_SHIFT_803C;
    while ((bVar6 != 0 &&
           (IDLE_TPS_SAMPLE_CNT_DA = IDLE_TPS_SAMPLE_CNT_DA << 1, -1 < IDLE_TPS_SAMPLE_CNT_DA))) {
      bVar6 = bVar6 - 1;
    }
  }
  else {
    uVar5 = IDLE_TPS_SUM_D8 + TPS_RAW10_CE;
    if (CARRY2(IDLE_TPS_SUM_D8,TPS_RAW10_CE)) {
      uVar5 = 0xffff;
    }
    if (IDLE_TPS_SAMPLE_CNT_DA == '\0') goto LAB_9f4b;
    IDLE_TPS_SAMPLE_CNT_DA = IDLE_TPS_SAMPLE_CNT_DA + -1;
    if (IDLE_TPS_SAMPLE_CNT_DA == '\0') {
      TMP_Y_SAVE_24 = CAL_IDLE_TPS_AVG_SHIFT_803C;
      if (7 < CAL_IDLE_TPS_AVG_SHIFT_803C) {
        TMP_Y_SAVE_24 = 7;
      }
      for (; TMP_Y_SAVE_24 != 0; TMP_Y_SAVE_24 = TMP_Y_SAVE_24 - 1) {
        uVar5 = uVar5 >> 1;
      }
      if ((char)(uVar5 >> 8) != '\0') {
        uVar5 = 0xff;
      }
      if (((ENGINE_STALL_IDLE_FLAGS_3D & 4) == 0) || ((byte)uVar5 < IDLE_TPS_AVG_MIN_D7)) {
        ENGINE_STALL_IDLE_FLAGS_3D = ENGINE_STALL_IDLE_FLAGS_3D | 4;
        IDLE_TPS_AVG_MIN_D7 = (byte)uVar5;
      }
      goto LAB_9f4e;
    }
    IDLE_TPS_SUM_D8 = uVar5;
  }
  bVar2 = 0;
  bVar6 = CAL_IDLE_TPS_DEFAULT_8E10;
  if ((~SWITCH_INPUTS_55 & 0x80) == 0) {
    if ((~ENGINE_STALL_IDLE_FLAGS_3D & 4) == 0) {
      if ((((ENGINE_STALL_IDLE_FLAGS_3D & 8) == 0) || ((ENGINE_STALL_IDLE_FLAGS_3D & 0x20) == 0)) ||
         (bVar1 != true)) goto LAB_9ffb;
      bVar6 = CAL_IDLE_TPS_STEP_MAX_803D + 0x80;
      if (0x7f < CAL_IDLE_TPS_STEP_MAX_803D) {
        bVar6 = 0xff;
      }
      cVar3 = (byte)DAT_0004 + IDLE_TPS_STEP_DIR_DB;
      if (CARRY1((byte)DAT_0004,IDLE_TPS_STEP_DIR_DB)) {
        if (-1 < cVar3) goto LAB_9fed;
      }
      else {
        if (-1 < cVar3) {
          cVar3 = -0x80;
        }
LAB_9fed:
        if ((byte)(cVar3 + 0x80U) < bVar6) {
          bVar6 = cVar3 + 0x80U;
        }
      }
      DAT_0004 = CONCAT11(~bVar6,bVar6);
      IDLE_TPS_STEP_DIR_DB = 0x80;
      goto LAB_9ffb;
    }
    bVar6 = KAM_TPS_CLOSED_LEARNED_0003 - IDLE_TPS_AVG_MIN_D7;
    if (KAM_TPS_CLOSED_LEARNED_0003 < IDLE_TPS_AVG_MIN_D7) {
      bVar6 = -bVar6;
    }
    if (CAL_IDLE_TPS_LEARN_DEV_8039 < bVar6) {
      ENGINE_STALL_IDLE_FLAGS_3D = ENGINE_STALL_IDLE_FLAGS_3D | 0x10;
    }
    else {
      ENGINE_STALL_IDLE_FLAGS_3D = ENGINE_STALL_IDLE_FLAGS_3D & 0xef;
    }
    IDLE_TPS_STEP_DIR_DB = 0x81;
    if ((ENGINE_STALL_IDLE_FLAGS_3D & 0x10) != 0) {
      IDLE_TPS_STEP_DIR_DB = 0x7f;
    }
    if ((((ENGINE_STALL_IDLE_FLAGS_3D & 0x10) == 0) || (0x81 < (byte)DAT_0004)) ||
       (IDLE_TPS_STEP_DIR_DB != 0x7f)) goto LAB_9ffb;
    bVar6 = IDLE_TPS_AVG_MIN_D7;
    if (IDLE_TPS_AVG_MIN_D7 < CAL_IDLE_TPS_LEARN_MIN_803A) {
      bVar6 = CAL_IDLE_TPS_LEARN_MIN_803A;
    }
    if (CAL_IDLE_TPS_LEARN_MAX_803B <= bVar6) {
      bVar6 = CAL_IDLE_TPS_LEARN_MAX_803B;
    }
    bVar2 = 1;
  }
  _DAT_0010 = CONCAT11(~bVar2,bVar2);
  DAT_0004 = 0x7f80;
  IDLE_TPS_STEP_DIR_DB = 0x80;
  _DAT_0002 = CONCAT11(~bVar6,bVar6);
LAB_9ffb:
  if ((~ENGINE_STALL_IDLE_FLAGS_3D & 4) == 0) {
    ENGINE_STALL_IDLE_FLAGS_3D = ENGINE_STALL_IDLE_FLAGS_3D & 0xf7;
  }
  else {
    ENGINE_STALL_IDLE_FLAGS_3D = ENGINE_STALL_IDLE_FLAGS_3D | 8;
  }
  if (bVar1 == true) {
    ENGINE_STALL_IDLE_FLAGS_3D = ENGINE_STALL_IDLE_FLAGS_3D & 0xdf;
  }
  else {
    ENGINE_STALL_IDLE_FLAGS_3D = ENGINE_STALL_IDLE_FLAGS_3D | 0x20;
  }
  return;
}


// ===== UPDATE_ENGINE_PERIOD_FROM_CAPTURE_A014 @ a014

/* From corrected TIC1 capture: event A (5A.7) -> ENGINE_PERIOD_CURRENT_E9 = 2 x delta (us per 120
   deg crank; FFFF if age>=24 RTI ticks), optional averaging at >=2000 rpm,
   ENGINE_PERIOD_X3_MINUS_500_132; event B -> EF/F1; clears stop timeout DD and 3D.6, sets 5B.3
   [confirmed] */

ushort UPDATE_ENGINE_PERIOD_FROM_CAPTURE_A014(void)

{
  ushort uVar1;
  short sVar2;
  ushort uVar3;
  ushort uVar4;
  
  if ((~ENGINE_SYNC_FLAGS_5A & 0x80) == 0) {
    sVar2 = ENGINE_CAPTURE_DELTA_CORRECTED_F3 - ENGINE_CAPTURE_LAST_EVENT_B_F7;
    ENGINE_CAPTURE_LAST_EVENT_B_F7 = ENGINE_CAPTURE_DELTA_CORRECTED_F3;
    if ((0x17 < ENGINE_EVENT_B_AGE_COUNTER_2CFB) || (uVar1 = sVar2 * 2, sVar2 < 0)) {
      uVar1 = 0xffff;
    }
    ENGINE_EVENT_B_AGE_COUNTER_2CFB = 0;
    uVar3 = ENGINE_EVENT_B_PERIOD_RAW_F1;
    ENGINE_EVENT_B_PERIOD_FILTERED_EF = uVar1;
    if (((RPM_FLAGS_43 & 8) != 0) && ((SYNC_FALLBACK_STATE_6E & 1) != 0)) {
      uVar4 = ENGINE_EVENT_B_PERIOD_RAW_F1 + uVar1 >> 1;
      ENGINE_EVENT_B_PERIOD_FILTERED_EF =
           CONCAT11((byte)(uVar4 >> 8) | CARRY2(ENGINE_EVENT_B_PERIOD_RAW_F1,uVar1) << 7,(char)uVar4
                   );
      uVar3 = uVar1;
    }
    ENGINE_EVENT_B_PERIOD_RAW_F1 = uVar1;
  }
  else {
    sVar2 = ENGINE_CAPTURE_DELTA_CORRECTED_F3 - ENGINE_CAPTURE_LAST_EVENT_A_F5;
    ENGINE_CAPTURE_LAST_EVENT_A_F5 = ENGINE_CAPTURE_DELTA_CORRECTED_F3;
    if ((0x17 < ENGINE_EVENT_A_AGE_COUNTER_2CFA) || (uVar1 = sVar2 * 2, sVar2 < 0)) {
      uVar1 = 0xffff;
    }
    ENGINE_EVENT_A_AGE_COUNTER_2CFA = 0;
    if (((RPM_FLAGS_43 & 8) == 0) || ((SYNC_FALLBACK_STATE_6E & 1) == 0)) {
      ENGINE_EDGE_INIT_FLAGS_5B = ENGINE_EDGE_INIT_FLAGS_5B & 0xfb;
      uVar4 = uVar1;
    }
    else {
      ENGINE_EDGE_INIT_FLAGS_5B = ENGINE_EDGE_INIT_FLAGS_5B | 4;
      uVar4 = ENGINE_EVENT_A_PERIOD_RAW_EB + uVar1 >> 1;
      uVar4 = CONCAT11((byte)(uVar4 >> 8) | CARRY2(ENGINE_EVENT_A_PERIOD_RAW_EB,uVar1) << 7,
                       (char)uVar4);
    }
    ENGINE_PERIOD_PREVIOUS_ED = ENGINE_PERIOD_CURRENT_E9;
    if (((short)uVar4 < 0) || (sVar2 = uVar4 * 3, CARRY2(uVar4 * 2,uVar4))) {
      sVar2 = -1;
    }
    uVar3 = sVar2 - CAL_MAX_PW_PERIOD_MARGIN_81DF;
    ENGINE_PERIOD_CURRENT_E9 = uVar4;
    ENGINE_EVENT_A_PERIOD_RAW_EB = uVar1;
    ENGINE_PERIOD_X3_MINUS_500_132 = uVar3;
  }
  ENGINE_STALL_IDLE_FLAGS_3D = ENGINE_STALL_IDLE_FLAGS_3D & 0xbf;
  CRANK_EVENT_TIMEOUT_DD = 0;
  ENGINE_EDGE_INIT_FLAGS_5B = ENGINE_EDGE_INIT_FLAGS_5B | 8;
  return uVar3;
}


// ===== CALC_ENGINE_SPEED_SCALE_FROM_PERIOD_A09E @ a09e

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* ENGINE_SPEED_DE = 20480000 / ENGINE_PERIOD_CURRENT_E9 (= rpm x 1.024, 512 = 500 rpm; period
   clamped >= 0x800) via table a0dd (80000/x) and computed LSRD return; every 120 deg [confirmed] */

undefined2 CALC_ENGINE_SPEED_SCALE_FROM_PERIOD_A09E(void)

{
  ushort uVar1;
  short sVar2;
  byte bVar3;
  ushort uVar4;
  char cVar5;
  
  uVar4 = ENGINE_PERIOD_CURRENT_E9;
  if (ENGINE_PERIOD_CURRENT_E9 < 0x800) {
    uVar4 = 0x800;
  }
  for (; bVar3 = (byte)(uVar4 >> 8), 0xf < bVar3; uVar4 = uVar4 >> 1) {
  }
  uVar1 = (ushort)(byte)(bVar3 << 1);
  _PTR_WORK_26 = *(short *)(uVar1 + 0xa0cd);
  uVar1 = _PTR_WORK_26 - *(short *)(uVar1 + 0xa0cf);
  _TMP_Y_SAVE_24 = CONCAT11((char)uVar4,(char)uVar1);
  sVar2 = (((uVar4 & 0xff) * (uVar1 & 0xff) >> 8) + (uVar1 >> 8) * (uVar4 & 0xff)) - _PTR_WORK_26;
  cVar5 = -(char)sVar2;
  return CONCAT11(-(cVar5 != '\0') - (char)((ushort)sVar2 >> 8),cVar5);
}


// ===== UPDATE_IGN_MODE_AND_SYNC_A0EF @ a0ef

/* Every 8 ms: port 1002 bit1 = rpm<500 (RPM_FLAGS_43.4 clear); port 1002 bit7 (ignition
   fail-safe/bypass mode candidate, mirrored in 6E.0) set on low rpm, sync faults 7C.3/7C.6,
   5A.2/5A.4, TEST input or CAL 8032, cleared when synchronised; starter edge (55.0) below 500 rpm
   reloads sync counters and phase [working] */

void UPDATE_IGN_MODE_AND_SYNC_A0EF(void)

{
  byte bVar1;
  
  if ((~RPM_FLAGS_43 & 0x10) == 0) {
    bVar1 = MCU_PORT_1002;
    MCU_PORT_1002 = bVar1 | 2;
  }
  else {
    bVar1 = MCU_PORT_1002;
    MCU_PORT_1002 = bVar1 & 0xfd;
  }
  if (((CAL_SYNC_FALLBACK_SEL_8032 == '\0') && ((~DTC_FLAGS_ENGINE_7C & 0x40) == 0)) &&
     (((~DTC_FLAGS_ENGINE_7C & 4) != 0 ||
      (((((~DTC_FLAGS_ENGINE_7C & 8) == 0 && ((~ENGINE_SYNC_FLAGS_5A & 4) == 0)) &&
        ((~ENGINE_SYNC_FLAGS_5A & 2) == 0)) &&
       (((~SWITCH_INPUTS_55 & 0x80) == 0 && ((RPM_FLAGS_43 & 0x10) != 0)))))))) {
    if ((((~DTC_FLAGS_ENGINE_7C & 4) == 0) &&
        ((((ENGINE_SYNC_FLAGS_5A & 8) == 0 || ((SYNC_FALLBACK_STATE_6E & 8) == 0)) ||
         (CAM_EDGES_AFTER_START_E6 != '\0')))) || (bVar1 = MCU_PORT_1002, (bVar1 & 0x80) == 0))
    goto LAB_a167;
    bVar1 = MCU_PORT_1002;
    MCU_PORT_1002 = bVar1 & 0x7f;
    SYNC_FALLBACK_STATE_6E = SYNC_FALLBACK_STATE_6E & 0xfe;
  }
  else {
    bVar1 = MCU_PORT_1002;
    if ((~bVar1 & 0x80) != 0) goto LAB_a167;
    bVar1 = MCU_PORT_1002;
    MCU_PORT_1002 = bVar1 | 0x80;
    SYNC_FALLBACK_STATE_6E = SYNC_FALLBACK_STATE_6E & 0xf7 | 1;
    CRANK_EDGE_WINDOW_E7 = 0;
    AUX_PULSE_COUNT_E8 = 0;
  }
  CAM_EDGES_SINCE_CRANK_E3 = 0;
  CRANK_EDGE_TIMEOUT_E1 = 0;
  ENGINE_SYNC_TIMEOUT_COUNTER_E2 = CAL_SYNC_TIMEOUT_EDGES_8E12;
LAB_a167:
  if ((((SWITCH_INPUTS_55 & 1) != 0) && ((~ENGINE_STALL_IDLE_FLAGS_3D & 0x80) == 0)) &&
     ((~RPM_FLAGS_43 & 0x10) == 0)) {
    CRANK_EDGE_TIMEOUT_E1 = 0;
    START_BLANKING_E5 = CAL_START_BLANKING_8E15;
    CAM_EDGES_AFTER_START_E6 = CAL_CAM_EDGES_AFTER_START_8E18;
    ENGINE_SYNC_TIMEOUT_COUNTER_E2 = CAL_SYNC_TIMEOUT_EDGES_8E12;
    if ((~SYNC_FALLBACK_STATE_6E & 1) == 0) {
      ENGINE_SYNC_FLAGS_5A = ENGINE_SYNC_FLAGS_5A & 0xf7;
      ENGINE_PHASE_0_11_E0 = 0xb;
    }
  }
  if ((~SWITCH_INPUTS_55 & 1) == 0) {
    ENGINE_STALL_IDLE_FLAGS_3D = ENGINE_STALL_IDLE_FLAGS_3D & 0x7f;
  }
  else {
    ENGINE_STALL_IDLE_FLAGS_3D = ENGINE_STALL_IDLE_FLAGS_3D | 0x80;
  }
  return;
}


// ===== UPDATE_ENGINE_SYNC_AND_PHASE_A19D @ a19d

/* TIC1 (PA2) handler core: toggles IC1 edge (both edges captured), samples IC2/PA1 cam level,
   advances ENGINE_PHASE_0_11_E0 mod 12, acquires sync on cam transitions (cam low->phase 0, cam
   high->phase 6), verifies cam edges at phase 0/6 every cycle, sets sync error bits 5A.2/5A.4,
   reload/decrement sync timeout E2 -> 7C.08 on loss [confirmed] */

void UPDATE_ENGINE_SYNC_AND_PHASE_A19D(void)

{
  bool bVar1;
  bool bVar2;
  byte bVar3;
  byte bVar4;
  
  bVar4 = MCU_TCTL2_1021;
  if ((~ENGINE_EDGE_INIT_FLAGS_5B & 0x40) == 0) {
    ENGINE_EDGE_INIT_FLAGS_5B = ENGINE_EDGE_INIT_FLAGS_5B | 0x40;
    bVar3 = HC11_PORTA_1000;
    if ((bVar3 & 4) == 0) goto LAB_a1ba;
LAB_a1b4:
    bVar4 = bVar4 & 0xef | 0x20;
  }
  else {
    if ((bVar4 & 0x10) != 0) goto LAB_a1b4;
LAB_a1ba:
    bVar4 = bVar4 & 0xdf | 0x10;
  }
  MCU_TCTL2_1021 = bVar4;
  bVar4 = HC11_PORTA_1000;
  bVar1 = (bVar4 & 2) == 0;
  if (bVar1) {
    ENGINE_SYNC_FLAGS_5A = ENGINE_SYNC_FLAGS_5A | 0x10;
  }
  else {
    ENGINE_SYNC_FLAGS_5A = ENGINE_SYNC_FLAGS_5A & 0xef;
  }
  if (CAL_SYNC_FALLBACK_SEL_8032 != '\0') {
    DTC_FLAGS_ENGINE_7C = DTC_FLAGS_ENGINE_7C & 0xfb;
  }
  if ((SYNC_FALLBACK_STATE_6E & 1) == 0) {
    SYNC_FALLBACK_STATE_6E = SYNC_FALLBACK_STATE_6E & 0xfd;
LAB_a220:
    AUX_PULSE_COUNT_E8 = 0;
    CRANK_EDGE_WINDOW_E7 = 0;
  }
  else {
    if ((~SYNC_FALLBACK_STATE_6E & 2) == 0) {
      SYNC_FALLBACK_STATE_6E = SYNC_FALLBACK_STATE_6E & 0xf7 | 2;
      AUX_PULSE_COUNT_E8 = 0;
      CRANK_EDGE_WINDOW_E7 = 0;
    }
    if ((START_BLANKING_E5 != '\0') || ((~SYS_FLAGS_38 & 0x10) != 0)) goto LAB_a220;
    if (CAL_AUX_CHECK_WINDOW_8E16 <= CRANK_EDGE_WINDOW_E7) {
      CRANK_EDGE_WINDOW_E7 = 0;
      AUX_PULSE_COUNT_E8 = 0;
    }
    CRANK_EDGE_WINDOW_E7 = CRANK_EDGE_WINDOW_E7 + 1;
    if (CAL_AUX_CHECK_WINDOW_8E16 <= CRANK_EDGE_WINDOW_E7) {
      if (CAL_AUX_MIN_PULSES_8E17 < AUX_PULSE_COUNT_E8) {
        if ((~SYNC_FALLBACK_STATE_6E & 4) == 0) {
          SYNC_FALLBACK_STATE_6E = SYNC_FALLBACK_STATE_6E | 8;
          goto LAB_a225;
        }
      }
      else {
        SYNC_FALLBACK_STATE_6E = SYNC_FALLBACK_STATE_6E | 4;
      }
      SYNC_FALLBACK_STATE_6E = SYNC_FALLBACK_STATE_6E & 0xf7;
    }
  }
LAB_a225:
  if (CAL_SYNC_FALLBACK_SEL_8032 == '\0') {
    if ((SYNC_FALLBACK_STATE_6E & 4) != 0) {
      DTC_FLAGS_ENGINE_7C = DTC_FLAGS_ENGINE_7C | 0x40;
    }
  }
  else {
    DTC_FLAGS_ENGINE_7C = DTC_FLAGS_ENGINE_7C & 0xbf;
  }
  bVar4 = MCU_TCTL2_1021;
  bVar2 = (~bVar4 & 0x10) != 0;
  if (bVar2) {
    ENGINE_SYNC_FLAGS_5A = ENGINE_SYNC_FLAGS_5A & 0xbf | 0x80;
  }
  else {
    ENGINE_SYNC_FLAGS_5A = ENGINE_SYNC_FLAGS_5A & 0x7f | 0x40;
  }
  if ((~ENGINE_EDGE_INIT_FLAGS_5B & 0x80) == 0) {
    bVar4 = MCU_TCTL2_1021;
    if ((bVar4 & 0x10) != 0) {
      ENGINE_EDGE_INIT_FLAGS_5B = ENGINE_EDGE_INIT_FLAGS_5B | 0x80;
    }
    goto LAB_a39e;
  }
  bVar4 = MCU_TCTL2_1021;
  if ((~bVar4 & 0x10) == 0) {
    TASK_FLAGS_39 = TASK_FLAGS_39 | 2;
  }
  else {
    TASK_FLAGS_39 = TASK_FLAGS_39 | 4;
  }
  if ((((~DTC_FLAGS_ENGINE_7C & 8) == 0) && ((~ENGINE_SYNC_FLAGS_5A & 4) == 0)) &&
     ((~ENGINE_SYNC_FLAGS_5A & 2) == 0)) {
    ENGINE_PHASE_PENDING_SYNC_E4 = 0xb;
    ENGINE_SYNC_FLAGS_5A = ENGINE_SYNC_FLAGS_5A & 0xfe;
LAB_a2fa:
    ENGINE_PHASE_0_11_E0 = ENGINE_PHASE_0_11_E0 + 1;
    if (0xb < ENGINE_PHASE_0_11_E0) {
      ENGINE_PHASE_0_11_E0 = 0;
    }
    if ((~ENGINE_SYNC_FLAGS_5A & 8) == 0) {
      if (((~DTC_FLAGS_ENGINE_7C & 8) == 0) && (bVar2)) {
        if ((bool)(~bVar1 & 1)) {
          if ((~ENGINE_SYNC_FLAGS_5A & 0x20) == 0) {
            ENGINE_PHASE_0_11_E0 = 0;
            goto LAB_a322;
          }
        }
        else if ((ENGINE_SYNC_FLAGS_5A & 0x20) != 0) {
          ENGINE_PHASE_0_11_E0 = 6;
LAB_a322:
          ENGINE_SYNC_FLAGS_5A = ENGINE_SYNC_FLAGS_5A | 8;
          ENGINE_SYNC_TIMEOUT_COUNTER_E2 = CAL_SYNC_TIMEOUT_EDGES_8E12;
        }
      }
    }
    else if (ENGINE_PHASE_0_11_E0 == 6) {
      if ((!(bool)(~bVar1 & 1)) && ((ENGINE_SYNC_FLAGS_5A & 0x20) != 0)) goto LAB_a347;
LAB_a351:
      ENGINE_SYNC_FLAGS_5A = ENGINE_SYNC_FLAGS_5A | 2;
LAB_a367:
      if (((~DTC_FLAGS_ENGINE_7C & 4) == 0) && (bVar4 = MCU_PORT_1002, (~bVar4 & 0x80) == 0)) {
        ENGINE_EDGE_INIT_FLAGS_5B = ENGINE_EDGE_INIT_FLAGS_5B | 0x10;
        bVar4 = MCU_PORT_1002;
        MCU_PORT_1002 = bVar4 | 0x80;
        SYNC_FALLBACK_STATE_6E = SYNC_FALLBACK_STATE_6E & 0xf7 | 1;
        ENGINE_SYNC_TIMEOUT_COUNTER_E2 = CAL_SYNC_TIMEOUT_EDGES_8E12;
      }
    }
    else if (ENGINE_PHASE_0_11_E0 == 0) {
      if ((!bVar1) || ((~ENGINE_SYNC_FLAGS_5A & 0x20) != 0)) goto LAB_a351;
LAB_a347:
      ENGINE_SYNC_FLAGS_5A = ENGINE_SYNC_FLAGS_5A & 0xf9;
      ENGINE_SYNC_TIMEOUT_COUNTER_E2 = CAL_SYNC_TIMEOUT_EDGES_8E12;
    }
    else if (bVar1) {
      if ((~ENGINE_SYNC_FLAGS_5A & 0x20) == 0) goto LAB_a364;
    }
    else if ((ENGINE_SYNC_FLAGS_5A & 0x20) != 0) {
LAB_a364:
      ENGINE_SYNC_FLAGS_5A = ENGINE_SYNC_FLAGS_5A | 4;
      goto LAB_a367;
    }
  }
  else {
    if ((~ENGINE_SYNC_FLAGS_5A & 1) == 0) {
      if ((bool)(~bVar2 & 1)) {
        if ((bool)(~bVar1 & 1)) {
          if ((~ENGINE_SYNC_FLAGS_5A & 0x20) == 0) {
            ENGINE_PHASE_PENDING_SYNC_E4 = 0;
            goto LAB_a29e;
          }
        }
        else if ((ENGINE_SYNC_FLAGS_5A & 0x20) != 0) {
          ENGINE_PHASE_PENDING_SYNC_E4 = 6;
LAB_a29e:
          ENGINE_SYNC_FLAGS_5A = ENGINE_SYNC_FLAGS_5A | 1;
        }
      }
      goto LAB_a2fa;
    }
    ENGINE_PHASE_PENDING_SYNC_E4 = ENGINE_PHASE_PENDING_SYNC_E4 + 1;
    if (ENGINE_PHASE_PENDING_SYNC_E4 == 6) {
      if (((bool)(~bVar1 & 1)) || (bVar4 = 6, (~ENGINE_SYNC_FLAGS_5A & 0x20) == 0)) {
LAB_a2c7:
        ENGINE_SYNC_FLAGS_5A = ENGINE_SYNC_FLAGS_5A & 0xfe;
        goto LAB_a2fa;
      }
    }
    else {
      if (ENGINE_PHASE_PENDING_SYNC_E4 < 0xc) {
        if (bVar1) {
          if ((~ENGINE_SYNC_FLAGS_5A & 0x20) == 0) {
            ENGINE_PHASE_PENDING_SYNC_E4 = 0;
          }
        }
        else if ((ENGINE_SYNC_FLAGS_5A & 0x20) != 0) {
          ENGINE_PHASE_PENDING_SYNC_E4 = 6;
        }
        goto LAB_a2fa;
      }
      ENGINE_PHASE_PENDING_SYNC_E4 = 0;
      if ((!bVar1) || (bVar4 = ENGINE_PHASE_PENDING_SYNC_E4, (~ENGINE_SYNC_FLAGS_5A & 0x20) != 0))
      goto LAB_a2c7;
    }
    ENGINE_PHASE_PENDING_SYNC_E4 = bVar4;
    DTC_FLAGS_ENGINE_7C = DTC_FLAGS_ENGINE_7C & 0xf7;
    ENGINE_SYNC_FLAGS_5A = ENGINE_SYNC_FLAGS_5A & 0xf8 | 8;
    ENGINE_SYNC_TIMEOUT_COUNTER_E2 = CAL_SYNC_TIMEOUT_EDGES_8E12;
    ENGINE_PHASE_0_11_E0 = ENGINE_PHASE_PENDING_SYNC_E4;
    ENGINE_PHASE_PENDING_SYNC_E4 = 0xb;
  }
  CRANK_EDGE_TIMEOUT_E1 = 0;
  CAM_EDGES_SINCE_CRANK_E3 = 0;
  if ((ENGINE_SYNC_TIMEOUT_COUNTER_E2 == '\0') ||
     (ENGINE_SYNC_TIMEOUT_COUNTER_E2 = ENGINE_SYNC_TIMEOUT_COUNTER_E2 + -1,
     ENGINE_SYNC_TIMEOUT_COUNTER_E2 == '\0')) {
    DTC_FLAGS_ENGINE_7C = DTC_FLAGS_ENGINE_7C | 8;
    ENGINE_SYNC_FLAGS_5A = ENGINE_SYNC_FLAGS_5A & 0xf7;
    IGN_KNOCK_FLAGS_71 = IGN_KNOCK_FLAGS_71 & 0xef;
  }
LAB_a39e:
  if ((bool)(~bVar1 & 1)) {
    ENGINE_SYNC_FLAGS_5A = ENGINE_SYNC_FLAGS_5A | 0x20;
  }
  else {
    ENGINE_SYNC_FLAGS_5A = ENGINE_SYNC_FLAGS_5A & 0xdf;
  }
  return;
}


// ===== HANDLE_AUX_PULSE_FFD2_A3AB @ a3ab

/* Called from custom vector FFD2 ISR (TFLG2 bit1): counts pulses in E8 while PORT_1002.7 asserted
   and start blanking E5 expired; if 7C.04 clears E1/E3 and (not synced, engine not stopped, 6E.1
   clear) decrements E2 -> 7C.08 on expiry [strong] */

void HANDLE_AUX_PULSE_FFD2_A3AB(void)

{
  byte bVar1;
  
  bVar1 = MCU_PORT_1002;
  if ((((bVar1 & 0x80) != 0) && (START_BLANKING_E5 == '\0')) &&
     (AUX_PULSE_COUNT_E8 = AUX_PULSE_COUNT_E8 + '\x01', AUX_PULSE_COUNT_E8 == '\0')) {
    AUX_PULSE_COUNT_E8 = -1;
  }
  if ((DTC_FLAGS_ENGINE_7C & 4) != 0) {
    CRANK_EDGE_TIMEOUT_E1 = 0;
    CAM_EDGES_SINCE_CRANK_E3 = 0;
    if ((((~ENGINE_SYNC_FLAGS_5A & 8) == 0) && ((~ENGINE_STALL_IDLE_FLAGS_3D & 0x40) == 0)) &&
       (((~SYNC_FALLBACK_STATE_6E & 1) == 0 &&
        ((ENGINE_SYNC_TIMEOUT_COUNTER_E2 == '\0' ||
         (ENGINE_SYNC_TIMEOUT_COUNTER_E2 = ENGINE_SYNC_TIMEOUT_COUNTER_E2 + -1,
         ENGINE_SYNC_TIMEOUT_COUNTER_E2 == '\0')))))) {
      DTC_FLAGS_ENGINE_7C = DTC_FLAGS_ENGINE_7C | 8;
    }
  }
  return;
}


// ===== HANDLE_CAM_EDGE_TIC2_A3E1 @ a3e1

/* TIC2 (PA1 cam signal) handler: toggles IC2 edge sense (both edges), decrements E6, counts E3 =
   cam edges since last crank edge; E3>=CAL 8E14 (6) => crank signal missing: sets 7C.40 (or 7C.04
   when PORT_1002.7 asserted) [confirmed] */

void HANDLE_CAM_EDGE_TIC2_A3E1(void)

{
  byte bVar1;
  byte bVar2;
  
  bVar2 = MCU_TCTL2_1021;
  if ((~ENGINE_EDGE_INIT_FLAGS_5B & 0x20) == 0) {
    ENGINE_EDGE_INIT_FLAGS_5B = ENGINE_EDGE_INIT_FLAGS_5B | 0x20;
    bVar1 = HC11_PORTA_1000;
    bVar1 = bVar1 & 2;
  }
  else {
    bVar1 = bVar2 & 4;
  }
  if (bVar1 == 0) {
    bVar2 = bVar2 & 0xf7 | 4;
  }
  else {
    bVar2 = bVar2 & 0xfb | 8;
  }
  MCU_TCTL2_1021 = bVar2;
  if (CAM_EDGES_AFTER_START_E6 != '\0') {
    CAM_EDGES_AFTER_START_E6 = CAM_EDGES_AFTER_START_E6 + -1;
  }
  bVar2 = CAM_EDGES_SINCE_CRANK_E3 + 1;
  if ((byte)(CAM_EDGES_SINCE_CRANK_E3 + 1) == 0) {
    bVar2 = CAM_EDGES_SINCE_CRANK_E3;
  }
  CAM_EDGES_SINCE_CRANK_E3 = bVar2;
  if (CAL_CAM_EDGES_NO_CRANK_8E14 <= bVar2) {
    bVar2 = MCU_PORT_1002;
    if ((~bVar2 & 0x80) == 0) {
      DTC_FLAGS_ENGINE_7C = DTC_FLAGS_ENGINE_7C | 0x40;
    }
    else {
      DTC_FLAGS_ENGINE_7C = DTC_FLAGS_ENGINE_7C | 4;
    }
  }
  return;
}


// ===== CHECK_CRANK_SIGNAL_TIMEOUT_A429 @ a429

/* While starter input 55.01 active, counts main-loop ticks without crank edge in E1 (sat at CAL
   8E13=11); at limit sets 7C.04 (if 6E.1) else 7C.40 = no crank signal during cranking [strong] */

void CHECK_CRANK_SIGNAL_TIMEOUT_A429(void)

{
  if (((SWITCH_INPUTS_55 & 1) != 0) &&
     (CRANK_EDGE_TIMEOUT_E1 = CRANK_EDGE_TIMEOUT_E1 + 1,
     CAL_CRANK_TIMEOUT_TICKS_8E13 <= CRANK_EDGE_TIMEOUT_E1)) {
    CRANK_EDGE_TIMEOUT_E1 = CAL_CRANK_TIMEOUT_TICKS_8E13;
    if ((SYNC_FALLBACK_STATE_6E & 1) == 0) {
      DTC_FLAGS_ENGINE_7C = DTC_FLAGS_ENGINE_7C | 0x40;
    }
    else {
      DTC_FLAGS_ENGINE_7C = DTC_FLAGS_ENGINE_7C | 4;
    }
  }
  return;
}


// ===== UPDATE_START_BLANKING_A449 @ a449

/* Decrements start blanking counter E5; while E5!=0 or 6E.1 clear keeps aux-pulse plausibility
   counters E7/E8 at 0 [confirmed] */

void UPDATE_START_BLANKING_A449(void)

{
  if (START_BLANKING_E5 != '\0') {
    START_BLANKING_E5 = START_BLANKING_E5 + -1;
  }
  if ((START_BLANKING_E5 != '\0') || ((~SYNC_FALLBACK_STATE_6E & 1) == 0)) {
    AUX_PULSE_COUNT_E8 = 0;
    CRANK_EDGE_WINDOW_E7 = 0;
  }
  return;
}


// ===== UPDATE_RPM_THRESHOLD_FLAGS_43_47 @ a45e

/* Hysteresis comparators of 8-bit engine speed (ENGINE_SPEED_DE*8>>8, 31.25 rpm/count) against CAL
   pairs 806B..80BA and RAM 2CB2 -> bit flags 43..47 (bit set when rpm>=thr, cleared when
   rpm<thr-hyst); run on crank events at low rpm and on stall [confirmed] */

void UPDATE_RPM_THRESHOLD_FLAGS_43_47(void)

{
  byte extraout_A;
  
  LIB_ASLD3_SAT16();
  TMP_Y_SAVE_24 = extraout_A;
  if (extraout_A < IDLE_RPM_THRESHOLD_2CB2) {
    if (((RPM_FLAGS_43 & 1) != 0) &&
       (CAL_IDLE_RPM_HYST_4301_806B < (byte)(IDLE_RPM_THRESHOLD_2CB2 - extraout_A))) {
      RPM_FLAGS_43 = RPM_FLAGS_43 & 0xfe;
    }
  }
  else {
    RPM_FLAGS_43 = RPM_FLAGS_43 | 1;
  }
  if (extraout_A < CAL_RPM_THR_4308_8071) {
    if (((RPM_FLAGS_43 & 8) != 0) &&
       (CAL_RPM_HYST_4308_8072 < (byte)(CAL_RPM_THR_4308_8071 - extraout_A))) {
      RPM_FLAGS_43 = RPM_FLAGS_43 & 0xf7;
    }
  }
  else {
    RPM_FLAGS_43 = RPM_FLAGS_43 | 8;
  }
  if (extraout_A < CAL_RPM_THR_4310_8073) {
    if (((RPM_FLAGS_43 & 0x10) != 0) &&
       (CAL_RPM_HYST_4310_8074 < (byte)(CAL_RPM_THR_4310_8073 - extraout_A))) {
      RPM_FLAGS_43 = RPM_FLAGS_43 & 0xef;
    }
  }
  else {
    RPM_FLAGS_43 = RPM_FLAGS_43 | 0x10;
  }
  if (extraout_A < CAL_RPM_THR_4320_8075) {
    if (((RPM_FLAGS_43 & 0x20) != 0) &&
       (CAL_RPM_HYST_4320_8076 < (byte)(CAL_RPM_THR_4320_8075 - extraout_A))) {
      RPM_FLAGS_43 = RPM_FLAGS_43 & 0xdf;
    }
  }
  else {
    RPM_FLAGS_43 = RPM_FLAGS_43 | 0x20;
  }
  if (extraout_A < CAL_RPM_THR_4401_807B) {
    if (((RPM_FLAGS_44 & 1) != 0) &&
       (CAL_RPM_HYST_4401_807C < (byte)(CAL_RPM_THR_4401_807B - extraout_A))) {
      RPM_FLAGS_44 = RPM_FLAGS_44 & 0xfe;
    }
  }
  else {
    RPM_FLAGS_44 = RPM_FLAGS_44 | 1;
  }
  if (extraout_A < CAL_RPM_THR_4402_807D) {
    if (((RPM_FLAGS_44 & 2) != 0) &&
       (CAL_RPM_HYST_4402_807E < (byte)(CAL_RPM_THR_4402_807D - extraout_A))) {
      RPM_FLAGS_44 = RPM_FLAGS_44 & 0xfd;
    }
  }
  else {
    RPM_FLAGS_44 = RPM_FLAGS_44 | 2;
  }
  if (extraout_A < CAL_RPM_THR_4408_8087) {
    if (((RPM_FLAGS_44 & 8) != 0) &&
       (CAL_RPM_HYST_4408_8088 < (byte)(CAL_RPM_THR_4408_8087 - extraout_A))) {
      RPM_FLAGS_44 = RPM_FLAGS_44 & 0xf7;
    }
  }
  else {
    RPM_FLAGS_44 = RPM_FLAGS_44 | 8;
  }
  if (extraout_A < CAL_RPM_THR_4410_8089) {
    if (((RPM_FLAGS_44 & 0x10) != 0) &&
       (CAL_RPM_HYST_4410_808A < (byte)(CAL_RPM_THR_4410_8089 - extraout_A))) {
      RPM_FLAGS_44 = RPM_FLAGS_44 & 0xef;
    }
  }
  else {
    RPM_FLAGS_44 = RPM_FLAGS_44 | 0x10;
  }
  if (extraout_A < CAL_RPM_THR_4420_808B) {
    if (((RPM_FLAGS_44 & 0x20) != 0) &&
       (CAL_RPM_HYST_4420_808C < (byte)(CAL_RPM_THR_4420_808B - extraout_A))) {
      RPM_FLAGS_44 = RPM_FLAGS_44 & 0xdf;
    }
  }
  else {
    RPM_FLAGS_44 = RPM_FLAGS_44 | 0x20;
  }
  if (extraout_A < CAL_RPM_THR_4440_808D) {
    if (((RPM_FLAGS_44 & 0x40) != 0) &&
       (CAL_RPM_HYST_4440_808E < (byte)(CAL_RPM_THR_4440_808D - extraout_A))) {
      RPM_FLAGS_44 = RPM_FLAGS_44 & 0xbf;
    }
  }
  else {
    RPM_FLAGS_44 = RPM_FLAGS_44 | 0x40;
  }
  if (extraout_A < CAL_RPM_THR_4480_808F) {
    if (((RPM_FLAGS_44 & 0x80) != 0) &&
       (CAL_RPM_HYST_4480_8090 < (byte)(CAL_RPM_THR_4480_808F - extraout_A))) {
      RPM_FLAGS_44 = RPM_FLAGS_44 & 0x7f;
    }
  }
  else {
    RPM_FLAGS_44 = RPM_FLAGS_44 | 0x80;
  }
  if (extraout_A < CAL_RPM_THR_4501_8091) {
    if (((RPM_FLAGS_45 & 1) != 0) &&
       (CAL_RPM_HYST_4501_8092 < (byte)(CAL_RPM_THR_4501_8091 - extraout_A))) {
      RPM_FLAGS_45 = RPM_FLAGS_45 & 0xfe;
    }
  }
  else {
    RPM_FLAGS_45 = RPM_FLAGS_45 | 1;
  }
  if (extraout_A < CAL_RPM_THR_4502_8093) {
    if (((RPM_FLAGS_45 & 2) != 0) &&
       (CAL_RPM_HYST_4502_8094 < (byte)(CAL_RPM_THR_4502_8093 - extraout_A))) {
      RPM_FLAGS_45 = RPM_FLAGS_45 & 0xfd;
    }
  }
  else {
    RPM_FLAGS_45 = RPM_FLAGS_45 | 2;
  }
  if (extraout_A < CAL_RPM_THR_4504_8095) {
    if (((RPM_FLAGS_45 & 4) != 0) &&
       (CAL_RPM_HYST_4504_8096 < (byte)(CAL_RPM_THR_4504_8095 - extraout_A))) {
      RPM_FLAGS_45 = RPM_FLAGS_45 & 0xfb;
    }
  }
  else {
    RPM_FLAGS_45 = RPM_FLAGS_45 | 4;
  }
  if (extraout_A < CAL_RPM_THR_4508_8097) {
    if (((RPM_FLAGS_45 & 8) != 0) &&
       (CAL_RPM_HYST_4508_8098 < (byte)(CAL_RPM_THR_4508_8097 - extraout_A))) {
      RPM_FLAGS_45 = RPM_FLAGS_45 & 0xf7;
    }
  }
  else {
    RPM_FLAGS_45 = RPM_FLAGS_45 | 8;
  }
  if (extraout_A < CAL_RPM_THR_4510_8099) {
    if (((RPM_FLAGS_45 & 0x10) != 0) &&
       (CAL_RPM_HYST_4510_809A < (byte)(CAL_RPM_THR_4510_8099 - extraout_A))) {
      RPM_FLAGS_45 = RPM_FLAGS_45 & 0xef;
    }
  }
  else {
    RPM_FLAGS_45 = RPM_FLAGS_45 | 0x10;
  }
  if (extraout_A < CAL_RPM_THR_4520_809B) {
    if (((RPM_FLAGS_45 & 0x20) != 0) &&
       (CAL_RPM_HYST_4520_809C < (byte)(CAL_RPM_THR_4520_809B - extraout_A))) {
      RPM_FLAGS_45 = RPM_FLAGS_45 & 0xdf;
    }
  }
  else {
    RPM_FLAGS_45 = RPM_FLAGS_45 | 0x20;
  }
  if (extraout_A < CAL_RPM_THR_4540_809D) {
    if (((RPM_FLAGS_45 & 0x40) != 0) &&
       (CAL_RPM_HYST_4540_809E < (byte)(CAL_RPM_THR_4540_809D - extraout_A))) {
      RPM_FLAGS_45 = RPM_FLAGS_45 & 0xbf;
    }
  }
  else {
    RPM_FLAGS_45 = RPM_FLAGS_45 | 0x40;
  }
  if (extraout_A < CAL_RPM_THR_4580_809F) {
    if (((RPM_FLAGS_45 & 0x80) != 0) &&
       (CAL_RPM_HYST_4580_80A0 < (byte)(CAL_RPM_THR_4580_809F - extraout_A))) {
      RPM_FLAGS_45 = RPM_FLAGS_45 & 0x7f;
    }
  }
  else {
    RPM_FLAGS_45 = RPM_FLAGS_45 | 0x80;
  }
  if (extraout_A < CAL_RPM_THR_4601_80A1) {
    if (((RPM_FLAGS_46 & 1) != 0) &&
       (CAL_RPM_HYST_4601_80A2 < (byte)(CAL_RPM_THR_4601_80A1 - extraout_A))) {
      RPM_FLAGS_46 = RPM_FLAGS_46 & 0xfe;
    }
  }
  else {
    RPM_FLAGS_46 = RPM_FLAGS_46 | 1;
  }
  if (extraout_A < CAL_RPM_THR_4602_80A3) {
    if (((RPM_FLAGS_46 & 2) != 0) &&
       (CAL_RPM_HYST_4602_80A4 < (byte)(CAL_RPM_THR_4602_80A3 - extraout_A))) {
      RPM_FLAGS_46 = RPM_FLAGS_46 & 0xfd;
    }
  }
  else {
    RPM_FLAGS_46 = RPM_FLAGS_46 | 2;
  }
  if (extraout_A < CAL_RPM_THR_4604_80A5) {
    if (((RPM_FLAGS_46 & 4) != 0) &&
       (CAL_RPM_HYST_4604_80A6 < (byte)(CAL_RPM_THR_4604_80A5 - extraout_A))) {
      RPM_FLAGS_46 = RPM_FLAGS_46 & 0xfb;
    }
  }
  else {
    RPM_FLAGS_46 = RPM_FLAGS_46 | 4;
  }
  if (extraout_A < CAL_RPM_THR_4608_80A7) {
    if (((RPM_FLAGS_46 & 8) != 0) &&
       (CAL_RPM_HYST_4608_80A8 < (byte)(CAL_RPM_THR_4608_80A7 - extraout_A))) {
      RPM_FLAGS_46 = RPM_FLAGS_46 & 0xf7;
    }
  }
  else {
    RPM_FLAGS_46 = RPM_FLAGS_46 | 8;
  }
  if (extraout_A < CAL_RPM_THR_4610_80A9) {
    if (((RPM_FLAGS_46 & 0x10) != 0) &&
       (CAL_RPM_HYST_4610_80AA < (byte)(CAL_RPM_THR_4610_80A9 - extraout_A))) {
      RPM_FLAGS_46 = RPM_FLAGS_46 & 0xef;
    }
  }
  else {
    RPM_FLAGS_46 = RPM_FLAGS_46 | 0x10;
  }
  if (extraout_A < CAL_RPM_THR_4620_80AB) {
    if (((RPM_FLAGS_46 & 0x20) != 0) &&
       (CAL_RPM_HYST_4620_80AC < (byte)(CAL_RPM_THR_4620_80AB - extraout_A))) {
      RPM_FLAGS_46 = RPM_FLAGS_46 & 0xdf;
    }
  }
  else {
    RPM_FLAGS_46 = RPM_FLAGS_46 | 0x20;
  }
  if (extraout_A < CAL_RPM_THR_4640_80AD) {
    if (((RPM_FLAGS_46 & 0x40) != 0) &&
       (CAL_RPM_HYST_4640_80AE < (byte)(CAL_RPM_THR_4640_80AD - extraout_A))) {
      RPM_FLAGS_46 = RPM_FLAGS_46 & 0xbf;
    }
  }
  else {
    RPM_FLAGS_46 = RPM_FLAGS_46 | 0x40;
  }
  if (extraout_A < CAL_RPM_THR_4680_80AF) {
    if (((RPM_FLAGS_46 & 0x80) != 0) &&
       (CAL_RPM_HYST_4680_80B0 < (byte)(CAL_RPM_THR_4680_80AF - extraout_A))) {
      RPM_FLAGS_46 = RPM_FLAGS_46 & 0x7f;
    }
  }
  else {
    RPM_FLAGS_46 = RPM_FLAGS_46 | 0x80;
  }
  if (extraout_A < CAL_RPM_THR_4740_80B9) {
    if (((RPM_FLAGS_47 & 0x40) != 0) &&
       (CAL_RPM_HYST_4740_80BA < (byte)(CAL_RPM_THR_4740_80B9 - extraout_A))) {
      RPM_FLAGS_47 = RPM_FLAGS_47 & 0xbf;
    }
  }
  else {
    RPM_FLAGS_47 = RPM_FLAGS_47 | 0x40;
  }
  if (extraout_A < CAL_RPM_THR_4710_8079) {
    if (((RPM_FLAGS_47 & 0x10) != 0) &&
       (CAL_RPM_HYST_4710_807A < (byte)(CAL_RPM_THR_4710_8079 - extraout_A))) {
      RPM_FLAGS_47 = RPM_FLAGS_47 & 0xef;
    }
  }
  else {
    RPM_FLAGS_47 = RPM_FLAGS_47 | 0x10;
  }
  return;
}


// ===== UPDATE_REV_LIMIT_FLAGS_3F @ a71e

/* rpm hysteresis flags: 3F.01 = rpm >= REV_LIMIT_RPM_FF (hyst 0, over-rev fuel cut reason 2 in
   bb7e), 3F.02 = rpm >= CAL 8077 (0x90=4500 rpm, used with vehicle speed limiter) [strong] */

void UPDATE_REV_LIMIT_FLAGS_3F(void)

{
  byte extraout_A;
  
  LIB_ASLD3_SAT16();
  TMP_Y_SAVE_24 = extraout_A;
  if (extraout_A < REV_LIMIT_RPM_FF) {
    if (((REV_LIMIT_FLAGS_3F & 1) != 0) &&
       (CAL_REV_LIMIT_HYST_3F01_8070 < (byte)(REV_LIMIT_RPM_FF - extraout_A))) {
      REV_LIMIT_FLAGS_3F = REV_LIMIT_FLAGS_3F & 0xfe;
    }
  }
  else {
    REV_LIMIT_FLAGS_3F = REV_LIMIT_FLAGS_3F | 1;
  }
  if (extraout_A < CAL_RPM_THR_3F02_8077) {
    if (((REV_LIMIT_FLAGS_3F & 2) != 0) &&
       (CAL_RPM_HYST_3F02_8078 < (byte)(CAL_RPM_THR_3F02_8077 - extraout_A))) {
      REV_LIMIT_FLAGS_3F = REV_LIMIT_FLAGS_3F & 0xfd;
    }
  }
  else {
    REV_LIMIT_FLAGS_3F = REV_LIMIT_FLAGS_3F | 2;
  }
  return;
}


// ===== UPDATE_RPM_THRESHOLD_FLAGS_40 @ a755

/* rpm hysteresis flags 40.01..40.40 (thr 1500,1000,5250,2750,3750,4750,5750 rpm) and 42.04 (>=1000
   rpm) from CAL 807F..80B8 [confirmed] */

void UPDATE_RPM_THRESHOLD_FLAGS_40(void)

{
  byte extraout_A;
  
  LIB_ASLD3_SAT16();
  TMP_Y_SAVE_24 = extraout_A;
  if (extraout_A < CAL_RPM_THR_4001_80B3) {
    if (((RPM_FLAGS_40 & 1) != 0) &&
       (CAL_RPM_HYST_4001_80B4 < (byte)(CAL_RPM_THR_4001_80B3 - extraout_A))) {
      RPM_FLAGS_40 = RPM_FLAGS_40 & 0xfe;
    }
  }
  else {
    RPM_FLAGS_40 = RPM_FLAGS_40 | 1;
  }
  if (extraout_A < CAL_RPM_THR_4002_80B5) {
    if (((RPM_FLAGS_40 & 2) != 0) &&
       (CAL_RPM_HYST_4002_80B6 < (byte)(CAL_RPM_THR_4002_80B5 - extraout_A))) {
      RPM_FLAGS_40 = RPM_FLAGS_40 & 0xfd;
    }
  }
  else {
    RPM_FLAGS_40 = RPM_FLAGS_40 | 2;
  }
  if (extraout_A < CAL_RPM_THR_4004_80B7) {
    if (((RPM_FLAGS_40 & 4) != 0) &&
       (CAL_RPM_HYST_4004_80B8 < (byte)(CAL_RPM_THR_4004_80B7 - extraout_A))) {
      RPM_FLAGS_40 = RPM_FLAGS_40 & 0xfb;
    }
  }
  else {
    RPM_FLAGS_40 = RPM_FLAGS_40 | 4;
  }
  if (extraout_A < CAL_RPM_THR_4008_807F) {
    if (((RPM_FLAGS_40 & 8) != 0) &&
       (CAL_RPM_HYST_4008_8080 < (byte)(CAL_RPM_THR_4008_807F - extraout_A))) {
      RPM_FLAGS_40 = RPM_FLAGS_40 & 0xf7;
    }
  }
  else {
    RPM_FLAGS_40 = RPM_FLAGS_40 | 8;
  }
  if (extraout_A < CAL_RPM_THR_4010_8081) {
    if (((RPM_FLAGS_40 & 0x10) != 0) &&
       (CAL_RPM_HYST_4010_8082 < (byte)(CAL_RPM_THR_4010_8081 - extraout_A))) {
      RPM_FLAGS_40 = RPM_FLAGS_40 & 0xef;
    }
  }
  else {
    RPM_FLAGS_40 = RPM_FLAGS_40 | 0x10;
  }
  if (extraout_A < CAL_RPM_THR_4020_8083) {
    if (((RPM_FLAGS_40 & 0x20) != 0) &&
       (CAL_RPM_HYST_4020_8084 < (byte)(CAL_RPM_THR_4020_8083 - extraout_A))) {
      RPM_FLAGS_40 = RPM_FLAGS_40 & 0xdf;
    }
  }
  else {
    RPM_FLAGS_40 = RPM_FLAGS_40 | 0x20;
  }
  if (extraout_A < CAL_RPM_THR_4040_8085) {
    if (((RPM_FLAGS_40 & 0x40) != 0) &&
       (CAL_RPM_HYST_4040_8086 < (byte)(CAL_RPM_THR_4040_8085 - extraout_A))) {
      RPM_FLAGS_40 = RPM_FLAGS_40 & 0xbf;
    }
  }
  else {
    RPM_FLAGS_40 = RPM_FLAGS_40 | 0x40;
  }
  if (extraout_A < CAL_RPM_THR_4204_80B1) {
    if (((RPM_IDLE_FLAGS_42 & 4) != 0) &&
       (CAL_RPM_HYST_4204_80B2 < (byte)(CAL_RPM_THR_4204_80B1 - extraout_A))) {
      RPM_IDLE_FLAGS_42 = RPM_IDLE_FLAGS_42 & 0xfb;
    }
  }
  else {
    RPM_IDLE_FLAGS_42 = RPM_IDLE_FLAGS_42 | 4;
  }
  return;
}


// ===== UPDATE_RPM_THRESHOLD_FLAGS_41 @ a81d

/* rpm hysteresis flags 41.01..41.20 (thr 500,1875,2687,3250,4250,6250 rpm) from CAL 80BB..80C6; 41
   read as a band set by f161 [confirmed] */

void UPDATE_RPM_THRESHOLD_FLAGS_41(void)

{
  byte extraout_A;
  
  LIB_ASLD3_SAT16();
  TMP_Y_SAVE_24 = extraout_A;
  if (extraout_A < CAL_RPM_THR_4101_80BB) {
    if (((RPM_BAND_FLAGS_41 & 1) != 0) &&
       (CAL_RPM_HYST_4101_80BC < (byte)(CAL_RPM_THR_4101_80BB - extraout_A))) {
      RPM_BAND_FLAGS_41 = RPM_BAND_FLAGS_41 & 0xfe;
    }
  }
  else {
    RPM_BAND_FLAGS_41 = RPM_BAND_FLAGS_41 | 1;
  }
  if (extraout_A < CAL_RPM_THR_4102_80BD) {
    if (((RPM_BAND_FLAGS_41 & 2) != 0) &&
       (CAL_RPM_HYST_4102_80BE < (byte)(CAL_RPM_THR_4102_80BD - extraout_A))) {
      RPM_BAND_FLAGS_41 = RPM_BAND_FLAGS_41 & 0xfd;
    }
  }
  else {
    RPM_BAND_FLAGS_41 = RPM_BAND_FLAGS_41 | 2;
  }
  if (extraout_A < CAL_RPM_THR_4104_80BF) {
    if (((RPM_BAND_FLAGS_41 & 4) != 0) &&
       (CAL_RPM_HYST_4104_80C0 < (byte)(CAL_RPM_THR_4104_80BF - extraout_A))) {
      RPM_BAND_FLAGS_41 = RPM_BAND_FLAGS_41 & 0xfb;
    }
  }
  else {
    RPM_BAND_FLAGS_41 = RPM_BAND_FLAGS_41 | 4;
  }
  if (extraout_A < CAL_RPM_THR_4108_80C1) {
    if (((RPM_BAND_FLAGS_41 & 8) != 0) &&
       (CAL_RPM_HYST_4108_80C2 < (byte)(CAL_RPM_THR_4108_80C1 - extraout_A))) {
      RPM_BAND_FLAGS_41 = RPM_BAND_FLAGS_41 & 0xf7;
    }
  }
  else {
    RPM_BAND_FLAGS_41 = RPM_BAND_FLAGS_41 | 8;
  }
  if (extraout_A < CAL_RPM_THR_4110_80C3) {
    if (((RPM_BAND_FLAGS_41 & 0x10) != 0) &&
       (CAL_RPM_HYST_4110_80C4 < (byte)(CAL_RPM_THR_4110_80C3 - extraout_A))) {
      RPM_BAND_FLAGS_41 = RPM_BAND_FLAGS_41 & 0xef;
    }
  }
  else {
    RPM_BAND_FLAGS_41 = RPM_BAND_FLAGS_41 | 0x10;
  }
  if (extraout_A < CAL_RPM_THR_4120_80C5) {
    if (((RPM_BAND_FLAGS_41 & 0x20) != 0) &&
       (CAL_RPM_HYST_4120_80C6 < (byte)(CAL_RPM_THR_4120_80C5 - extraout_A))) {
      RPM_BAND_FLAGS_41 = RPM_BAND_FLAGS_41 & 0xdf;
    }
  }
  else {
    RPM_BAND_FLAGS_41 = RPM_BAND_FLAGS_41 | 0x20;
  }
  return;
}


// ===== UPDATE_IDLE_RPM_FLAGS_42 @ a8b5

/* 42.01 = rpm >= IDLE_RPM_THRESHOLD_2CB2 (hyst CAL 806A); 42.02 = rpm >= idle target (2CAA/32)+CAL
   806C, cleared only when below and stop-delay 0105 expired (0105 reloaded with CAL 8063 while
   rpm>=CAL 806D) [strong] */

undefined2 UPDATE_IDLE_RPM_FLAGS_42(void)

{
  byte extraout_A;
  byte extraout_A_00;
  char cVar1;
  byte bVar3;
  undefined2 uVar2;
  
  LIB_ASLD3_SAT16();
  TMP_Y_SAVE_24 = extraout_A;
  LIB_ASLD3_SAT16();
  DAT_0025 = extraout_A_00;
  if (TMP_Y_SAVE_24 < IDLE_RPM_THRESHOLD_2CB2) {
    if (((RPM_IDLE_FLAGS_42 & 1) != 0) &&
       (CAL_IDLE_RPM_HYST_4201_806A < (byte)(IDLE_RPM_THRESHOLD_2CB2 - TMP_Y_SAVE_24))) {
      RPM_IDLE_FLAGS_42 = RPM_IDLE_FLAGS_42 & 0xfe;
    }
  }
  else {
    RPM_IDLE_FLAGS_42 = RPM_IDLE_FLAGS_42 | 1;
  }
  cVar1 = CAL_STOP_DELAY_8063;
  if ((TMP_Y_SAVE_24 < CAL_ENGINE_TURNING_RPM_806D) &&
     (cVar1 = ENGINE_STOP_DELAY_0105, ENGINE_STOP_DELAY_0105 != '\0')) {
    cVar1 = ENGINE_STOP_DELAY_0105 + -1;
  }
  ENGINE_STOP_DELAY_0105 = cVar1;
  bVar3 = extraout_A_00 + CAL_IDLE_REACHED_OFFSET_806C;
  if (CARRY1(extraout_A_00,CAL_IDLE_REACHED_OFFSET_806C)) {
    bVar3 = 0xff;
  }
  uVar2 = CONCAT11(cVar1,bVar3 - TMP_Y_SAVE_24);
  if (bVar3 < TMP_Y_SAVE_24 || (byte)(bVar3 - TMP_Y_SAVE_24) == '\0') {
    RPM_IDLE_FLAGS_42 = RPM_IDLE_FLAGS_42 | 2;
  }
  else if (((RPM_IDLE_FLAGS_42 & 2) != 0) && (uVar2 = CONCAT11(cVar1,cVar1), cVar1 == '\0')) {
    RPM_IDLE_FLAGS_42 = RPM_IDLE_FLAGS_42 & 0xfd;
  }
  return uVar2;
}


// ===== UPDATE_COOLANT_TEMP_FLAGS_48_4A @ a90e

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* LIB_HYST_THRESHOLD_BITS on COOLANT_TEMP_B1 with 8 (thr,hyst) pairs each: TBL 80C7 -> 48, TBL 80D7
   -> 49, TBL 80E7 -> 4A [confirmed] */

void UPDATE_COOLANT_TEMP_FLAGS_48_4A(void)

{
  DAT_0031._1_1_ = COOLANT_TEMP_B1;
  _LIB_SCRATCH_30 = &IDLE_TIMER_0108;
  COOLANT_FLAGS_48 =
       LIB_HYST_THRESHOLD_BITS(CONCAT11(1,COOLANT_FLAGS_48),&TBL_COOLANT_BAND_THR_48_80C7);
  _LIB_SCRATCH_30 = &IDLE_TIMER_0108;
  STATE_FLAGS_49 = LIB_HYST_THRESHOLD_BITS(CONCAT11(1,STATE_FLAGS_49),&TBL_COOLANT_BAND_THR_49_80D7)
  ;
  _LIB_SCRATCH_30 = &IDLE_TIMER_0108;
  COOLANT_THRESH_FLAGS_4A =
       LIB_HYST_THRESHOLD_BITS(CONCAT11(1,COOLANT_THRESH_FLAGS_4A),&TBL_COOLANT_BAND_THR_4A_80E7);
  return;
}


// ===== UPDATE_LOAD_FLAGS_A940 @ a940

/* 8-bit load (ENGINE_LOAD_BD>>5) hysteresis flags 4C.02 (>=0x1A), 4C.08 (>=0x32), 4D.02 (>=0xFF,
   effectively disabled); called after each speed recalculation [confirmed] */

void UPDATE_LOAD_FLAGS_A940(void)

{
  TMP_Y_SAVE_24 = LIB_LSRD5_SAT8();
  if (TMP_Y_SAVE_24 < CAL_LOAD_THR_SHIFT_RETARD_4C02_8107) {
    if (((LOAD_FLAGS_4C & 2) != 0) &&
       (CAL_LOAD_HYST_SHIFT_RETARD_4C02_8108 <
        (byte)(CAL_LOAD_THR_SHIFT_RETARD_4C02_8107 - TMP_Y_SAVE_24))) {
      LOAD_FLAGS_4C = LOAD_FLAGS_4C & 0xfd;
    }
  }
  else {
    LOAD_FLAGS_4C = LOAD_FLAGS_4C | 2;
  }
  if (TMP_Y_SAVE_24 < CAL_LOAD_THR_4C08_8103) {
    if (((LOAD_FLAGS_4C & 8) != 0) &&
       (CAL_LOAD_HYST_4C08_8104 < (byte)(CAL_LOAD_THR_4C08_8103 - TMP_Y_SAVE_24))) {
      LOAD_FLAGS_4C = LOAD_FLAGS_4C & 0xf7;
    }
  }
  else {
    LOAD_FLAGS_4C = LOAD_FLAGS_4C | 8;
  }
  if (TMP_Y_SAVE_24 < CAL_LOAD_THR_4D02_8105) {
    if (((LOAD_FLAGS_4D & 2) != 0) &&
       (CAL_LOAD_HYST_4D02_8106 < (byte)(CAL_LOAD_THR_4D02_8105 - TMP_Y_SAVE_24))) {
      LOAD_FLAGS_4D = LOAD_FLAGS_4D & 0xfd;
    }
  }
  else {
    LOAD_FLAGS_4D = LOAD_FLAGS_4D | 2;
  }
  return;
}


// ===== UPDATE_LOAD_FLAG_4D01 @ a990

/* 4D.01 = load8 >= LOAD_THR_RPM_0103 (rpm table 8178), hyst CAL 8102 [confirmed] */

void UPDATE_LOAD_FLAG_4D01(void)

{
  TMP_Y_SAVE_24 = LIB_LSRD5_SAT8();
  if (TMP_Y_SAVE_24 < LOAD_THR_RPM_0103) {
    if (((LOAD_FLAGS_4D & 1) != 0) &&
       (CAL_LOAD_HYST_4D01_8102 < (byte)(LOAD_THR_RPM_0103 - TMP_Y_SAVE_24))) {
      LOAD_FLAGS_4D = LOAD_FLAGS_4D & 0xfe;
    }
  }
  else {
    LOAD_FLAGS_4D = LOAD_FLAGS_4D | 1;
  }
  return;
}


// ===== UPDATE_LOAD_FLAG_4C04 @ a9b0

/* 4C.04 = load8 >= LOAD_THR_RPM_0102 (rpm table 814E), hyst CAL 8100 [confirmed] */

void UPDATE_LOAD_FLAG_4C04(void)

{
  TMP_Y_SAVE_24 = LIB_LSRD5_SAT8();
  if (TMP_Y_SAVE_24 < LOAD_THR_RPM_0102) {
    if (((LOAD_FLAGS_4C & 4) != 0) &&
       (CAL_LOAD_HYST_4C04_8100 < (byte)(LOAD_THR_RPM_0102 - TMP_Y_SAVE_24))) {
      LOAD_FLAGS_4C = LOAD_FLAGS_4C & 0xfb;
    }
  }
  else {
    LOAD_FLAGS_4C = LOAD_FLAGS_4C | 4;
  }
  return;
}


// ===== UPDATE_LOAD_FLAGS_4C01_4C10 @ a9d0

/* 4C.01 = load8 >= LOAD_THR_RPM_0100 (rpm table 8140, hyst 80FF); 4C.10 = load8 >=
   LOAD_THR_RPM_0101 (rpm table 816A, hyst 8101) [confirmed] */

void UPDATE_LOAD_FLAGS_4C01_4C10(void)

{
  TMP_Y_SAVE_24 = LIB_LSRD5_SAT8();
  if (TMP_Y_SAVE_24 < LOAD_THR_RPM_0100) {
    if (((LOAD_FLAGS_4C & 1) != 0) &&
       (CAL_LOAD_THR_HYST_80FF < (byte)(LOAD_THR_RPM_0100 - TMP_Y_SAVE_24))) {
      LOAD_FLAGS_4C = LOAD_FLAGS_4C & 0xfe;
    }
  }
  else {
    LOAD_FLAGS_4C = LOAD_FLAGS_4C | 1;
  }
  if (TMP_Y_SAVE_24 < LOAD_THR_RPM_0101) {
    if (((LOAD_FLAGS_4C & 0x10) != 0) &&
       (CAL_LOAD_HYST_4C10_8101 < (byte)(LOAD_THR_RPM_0101 - TMP_Y_SAVE_24))) {
      LOAD_FLAGS_4C = LOAD_FLAGS_4C & 0xef;
    }
  }
  else {
    LOAD_FLAGS_4C = LOAD_FLAGS_4C | 0x10;
  }
  return;
}


// ===== UPDATE_LOAD_FLAGS_4C20_4C80 @ aa08

/* load8 hysteresis flags 4C.20 (>=0x36), 4C.40 (>=0x19), 4C.80 (>=0x6F) from CAL 8109..810E
   [confirmed] */

void UPDATE_LOAD_FLAGS_4C20_4C80(void)

{
  TMP_Y_SAVE_24 = LIB_LSRD5_SAT8();
  if (TMP_Y_SAVE_24 < CAL_LOAD_THR_EGR_DIAG_4C20_8109) {
    if (((LOAD_FLAGS_4C & 0x20) != 0) &&
       (CAL_LOAD_HYST_EGR_DIAG_4C20_810A < (byte)(CAL_LOAD_THR_EGR_DIAG_4C20_8109 - TMP_Y_SAVE_24)))
    {
      LOAD_FLAGS_4C = LOAD_FLAGS_4C & 0xdf;
    }
  }
  else {
    LOAD_FLAGS_4C = LOAD_FLAGS_4C | 0x20;
  }
  if (TMP_Y_SAVE_24 < CAL_LOAD_THR_EGR_MIN_4C40_810B) {
    if (((LOAD_FLAGS_4C & 0x40) != 0) &&
       (CAL_LOAD_HYST_EGR_MIN_4C40_810C < (byte)(CAL_LOAD_THR_EGR_MIN_4C40_810B - TMP_Y_SAVE_24))) {
      LOAD_FLAGS_4C = LOAD_FLAGS_4C & 0xbf;
    }
  }
  else {
    LOAD_FLAGS_4C = LOAD_FLAGS_4C | 0x40;
  }
  if (TMP_Y_SAVE_24 < CAL_LOAD_THR_EGR_MAX_4C80_810D) {
    if (((LOAD_FLAGS_4C & 0x80) != 0) &&
       (CAL_LOAD_HYST_EGR_MAX_4C80_810E < (byte)(CAL_LOAD_THR_EGR_MAX_4C80_810D - TMP_Y_SAVE_24))) {
      LOAD_FLAGS_4C = LOAD_FLAGS_4C & 0x7f;
    }
  }
  else {
    LOAD_FLAGS_4C = LOAD_FLAGS_4C | 0x80;
  }
  return;
}


// ===== UPDATE_AIRFLOW_FLAGS_4E @ aa58

/* 8-bit airflow (AIRFLOW_BB>>4, sat) hysteresis flags 4E.02 (>=0xA0), 4E.08 (>=0x3C), 4E.10
   (>=0xB4), 4E.40 (>=0x50) from CAL 810F..8116 [confirmed] */

void UPDATE_AIRFLOW_FLAGS_4E(void)

{
  ushort uVar1;
  
  uVar1 = AIRFLOW_RATE_BB;
  if ((AIRFLOW_RATE_BB & 0xf000) != 0) {
    uVar1 = 0xffff;
  }
  DAT_0025 = (byte)((uVar1 << 4) >> 8);
  if (DAT_0025 < CAL_AIRFLOW_THR_810F) {
    if (((AIRFLOW_FLAGS_4E & 2) != 0) &&
       (CAL_AIRFLOW_HYST_4E02_8110 < (byte)(CAL_AIRFLOW_THR_810F - DAT_0025))) {
      AIRFLOW_FLAGS_4E = AIRFLOW_FLAGS_4E & 0xfd;
    }
  }
  else {
    AIRFLOW_FLAGS_4E = AIRFLOW_FLAGS_4E | 2;
  }
  if (DAT_0025 < CAL_AIRFLOW_THR_4E08_8111) {
    if (((AIRFLOW_FLAGS_4E & 8) != 0) &&
       (CAL_AIRFLOW_HYST_4E08_8112 < (byte)(CAL_AIRFLOW_THR_4E08_8111 - DAT_0025))) {
      AIRFLOW_FLAGS_4E = AIRFLOW_FLAGS_4E & 0xf7;
    }
  }
  else {
    AIRFLOW_FLAGS_4E = AIRFLOW_FLAGS_4E | 8;
  }
  if (DAT_0025 < CAL_AIRFLOW_THR_4E10_8113) {
    if (((AIRFLOW_FLAGS_4E & 0x10) != 0) &&
       (CAL_AIRFLOW_HYST_4E10_8114 < (byte)(CAL_AIRFLOW_THR_4E10_8113 - DAT_0025))) {
      AIRFLOW_FLAGS_4E = AIRFLOW_FLAGS_4E & 0xef;
    }
  }
  else {
    AIRFLOW_FLAGS_4E = AIRFLOW_FLAGS_4E | 0x10;
  }
  if (DAT_0025 < CAL_AIRFLOW_THR_4E40_8115) {
    if (((AIRFLOW_FLAGS_4E & 0x40) != 0) &&
       (CAL_AIRFLOW_HYST_4E40_8116 < (byte)(CAL_AIRFLOW_THR_4E40_8115 - DAT_0025))) {
      AIRFLOW_FLAGS_4E = AIRFLOW_FLAGS_4E & 0xbf;
    }
  }
  else {
    AIRFLOW_FLAGS_4E = AIRFLOW_FLAGS_4E | 0x40;
  }
  return;
}


// ===== UPDATE_THROTTLE_FLAGS_4F @ aac8

/* Throttle opening above learned closed position (TPS_8BIT_D2 - TPS_CLOSED_8BIT_D6, >=0) hysteresis
   flags 4F.01 (>=0104=0x85 WOT), 4F.04 (>=0x28), 4F.08 (>=0x99), 4F.10 (>=0x43), 4F.20 (>=0x06
   off-idle), 4F.40 (>=0 always), 4F.80/4F.02 (>=0x85) [strong] */

void UPDATE_THROTTLE_FLAGS_4F(void)

{
  TMP_Y_SAVE_24 = TPS_8BIT_D2 - TPS_CLOSED_LEARNED_8BIT_D6;
  if (TPS_8BIT_D2 < TPS_CLOSED_LEARNED_8BIT_D6) {
    TMP_Y_SAVE_24 = 0;
  }
  if (TMP_Y_SAVE_24 < TPS_WOT_THR_RPM_0104) {
    if (((THROTTLE_FLAGS_4F & 1) != 0) &&
       (CAL_TPS_HYST_4F01_8117 < (byte)(TPS_WOT_THR_RPM_0104 - TMP_Y_SAVE_24))) {
      THROTTLE_FLAGS_4F = THROTTLE_FLAGS_4F & 0xfe;
    }
  }
  else {
    THROTTLE_FLAGS_4F = THROTTLE_FLAGS_4F | 1;
  }
  if (TMP_Y_SAVE_24 < CAL_TPS_THR_4F04_8118) {
    if (((THROTTLE_FLAGS_4F & 4) != 0) &&
       (CAL_TPS_HYST_4F04_8119 < (byte)(CAL_TPS_THR_4F04_8118 - TMP_Y_SAVE_24))) {
      THROTTLE_FLAGS_4F = THROTTLE_FLAGS_4F & 0xfb;
    }
  }
  else {
    THROTTLE_FLAGS_4F = THROTTLE_FLAGS_4F | 4;
  }
  if (TMP_Y_SAVE_24 < CAL_TPS_THR_4F08_811A) {
    if (((THROTTLE_FLAGS_4F & 8) != 0) &&
       (CAL_TPS_HYST_4F08_811B < (byte)(CAL_TPS_THR_4F08_811A - TMP_Y_SAVE_24))) {
      THROTTLE_FLAGS_4F = THROTTLE_FLAGS_4F & 0xf7;
    }
  }
  else {
    THROTTLE_FLAGS_4F = THROTTLE_FLAGS_4F | 8;
  }
  if (TMP_Y_SAVE_24 < CAL_TPS_THR_4F10_811C) {
    if (((THROTTLE_FLAGS_4F & 0x10) != 0) &&
       (CAL_TPS_HYST_4F10_811D < (byte)(CAL_TPS_THR_4F10_811C - TMP_Y_SAVE_24))) {
      THROTTLE_FLAGS_4F = THROTTLE_FLAGS_4F & 0xef;
    }
  }
  else {
    THROTTLE_FLAGS_4F = THROTTLE_FLAGS_4F | 0x10;
  }
  if (TMP_Y_SAVE_24 < CAL_TPS_THR_OFFIDLE_4F20_811E) {
    if (((THROTTLE_FLAGS_4F & 0x20) != 0) &&
       (CAL_TPS_HYST_4F20_811F < (byte)(CAL_TPS_THR_OFFIDLE_4F20_811E - TMP_Y_SAVE_24))) {
      THROTTLE_FLAGS_4F = THROTTLE_FLAGS_4F & 0xdf;
    }
  }
  else {
    THROTTLE_FLAGS_4F = THROTTLE_FLAGS_4F | 0x20;
  }
  if (TMP_Y_SAVE_24 < CAL_TPS_THR_4F40_8120) {
    if (((THROTTLE_FLAGS_4F & 0x40) != 0) &&
       (CAL_TPS_HYST_4F40_8121 < (byte)(CAL_TPS_THR_4F40_8120 - TMP_Y_SAVE_24))) {
      THROTTLE_FLAGS_4F = THROTTLE_FLAGS_4F & 0xbf;
    }
  }
  else {
    THROTTLE_FLAGS_4F = THROTTLE_FLAGS_4F | 0x40;
  }
  if (TMP_Y_SAVE_24 < CAL_TPS_THR_4F80_8122) {
    if (((THROTTLE_FLAGS_4F & 0x80) != 0) &&
       (CAL_TPS_HYST_4F80_8123 < (byte)(CAL_TPS_THR_4F80_8122 - TMP_Y_SAVE_24))) {
      THROTTLE_FLAGS_4F = THROTTLE_FLAGS_4F & 0x7f;
    }
  }
  else {
    THROTTLE_FLAGS_4F = THROTTLE_FLAGS_4F | 0x80;
  }
  if (TMP_Y_SAVE_24 < CAL_TPS_THR_4F02_8124) {
    if (((THROTTLE_FLAGS_4F & 2) != 0) &&
       (CAL_TPS_HYST_4F02_8125 < (byte)(CAL_TPS_THR_4F02_8124 - TMP_Y_SAVE_24))) {
      THROTTLE_FLAGS_4F = THROTTLE_FLAGS_4F & 0xfd;
    }
  }
  else {
    THROTTLE_FLAGS_4F = THROTTLE_FLAGS_4F | 2;
  }
  return;
}


// ===== UPDATE_IAT_FLAGS_50 @ ab92

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* LIB_HYST_THRESHOLD_BITS on INTAKE_AIR_TEMP_B5 with TBL 8126 (4 pairs) -> flags 50.01..50.08
   [confirmed] */

void UPDATE_IAT_FLAGS_50(void)

{
  DAT_0031._1_1_ = INTAKE_AIR_TEMP_B5;
  _LIB_SCRATCH_30 = &TPS_WOT_THR_RPM_0104;
  IAT_FLAGS_50 = LIB_HYST_THRESHOLD_BITS(CONCAT11(1,IAT_FLAGS_50),&TBL_IAT_BAND_THR_8126);
  return;
}


// ===== UPDATE_TEMP_A0_FLAGS_4B @ aba6

/* 8-bit value of TEMP_SENSOR_A0_RAW10_B2 (>>2) vs 4 state-dependent threshold pairs 80F7..80FE:
   4B.0..3 set when value <= thr (low voltage = hot NTC), released above second byte [confirmed] */

void UPDATE_TEMP_A0_FLAGS_4B(void)

{
  byte bVar1;
  byte *pbVar2;
  
  bVar1 = LIB_LSRD2_SAT8();
  pbVar2 = &CAL_TEMP_A0_THR_4B02_80F9;
  if ((TEMP_A0_FLAGS_4B & 2) != 0) {
    pbVar2 = &DAT_80fa;
  }
  if (*pbVar2 < bVar1) {
    TEMP_A0_FLAGS_4B = TEMP_A0_FLAGS_4B & 0xfd;
  }
  else {
    TEMP_A0_FLAGS_4B = TEMP_A0_FLAGS_4B | 2;
  }
  pbVar2 = &TBL_TEMP_A0_THR_80F7;
  if ((TEMP_A0_FLAGS_4B & 1) != 0) {
    pbVar2 = &DAT_80f8;
  }
  if (*pbVar2 < bVar1) {
    TEMP_A0_FLAGS_4B = TEMP_A0_FLAGS_4B & 0xfe;
  }
  else {
    TEMP_A0_FLAGS_4B = TEMP_A0_FLAGS_4B | 1;
  }
  pbVar2 = &CAL_TEMP_A0_THR_4B04_80FB;
  if ((TEMP_A0_FLAGS_4B & 4) != 0) {
    pbVar2 = &DAT_80fc;
  }
  if (*pbVar2 < bVar1) {
    TEMP_A0_FLAGS_4B = TEMP_A0_FLAGS_4B & 0xfb;
  }
  else {
    TEMP_A0_FLAGS_4B = TEMP_A0_FLAGS_4B | 4;
  }
  pbVar2 = &CAL_TEMP_A0_THR_4B08_80FD;
  if ((TEMP_A0_FLAGS_4B & 8) != 0) {
    pbVar2 = &DAT_80fe;
  }
  if (*pbVar2 < bVar1) {
    TEMP_A0_FLAGS_4B = TEMP_A0_FLAGS_4B & 0xf7;
  }
  else {
    TEMP_A0_FLAGS_4B = TEMP_A0_FLAGS_4B | 8;
  }
  return;
}


// ===== UPDATE_BARO_FLAGS_51 @ abfd

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* LIB_HYST_THRESHOLD_BITS on BARO_PRESSURE_B7 with TBL 812E (3 pairs AC/BA/8D, hyst 3) -> flags
   51.01..51.04 (altitude bands) [strong] */

void UPDATE_BARO_FLAGS_51(void)

{
  DAT_0031._1_1_ = BARO_PRESSURE_B7;
  _LIB_SCRATCH_30 = &LOAD_THR_RPM_0103;
  BARO_FLAGS_51 = LIB_HYST_THRESHOLD_BITS(CONCAT11(1,BARO_FLAGS_51),&TBL_BARO_BAND_THR_812E);
  return;
}


// ===== UPDATE_VEHICLE_SPEED_FLAGS_52 @ ac11

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* LIB_HYST_THRESHOLD_BITS on VEHICLE_SPEED_COUNT_010A with TBL 8134 (6 pairs) -> flags
   52.01..52.20; 52.01 (>=0xCB) is the vehicle speed limiter fuel-cut condition in bb7e [strong] */

void UPDATE_VEHICLE_SPEED_FLAGS_52(void)

{
  DAT_0031._1_1_ = VSS_PULSES_3WIN_10A;
  _LIB_SCRATCH_30 = &IDLE_TIMER_0106;
  VEHICLE_SPEED_FLAGS_52 =
       LIB_HYST_THRESHOLD_BITS(CONCAT11(1,VEHICLE_SPEED_FLAGS_52),&TBL_VSS_BAND_THR_8134);
  return;
}


// ===== CALC_FUEL_CUT_RPM_BY_COOLANT @ ac26

/* 8-point coolant tables (LIB_INTERP1D_U8_STEP32 on COOLANT_TEMP_B1): FB from 81BE (53.08 set) or
   81C6, FC from 81CE, FD from 81D6, FE = max(FB, CAL 8064); used by bafc as decel fuel-cut rpm
   thresholds [strong] */

void CALC_FUEL_CUT_RPM_BY_COOLANT(void)

{
  byte extraout_A;
  undefined1 extraout_A_00;
  undefined1 extraout_A_01;
  
  LIB_INTERP1D_U8_STEP32();
  FUEL_CUT_RPM_FB = extraout_A;
  LIB_INTERP1D_U8_STEP32();
  FUEL_CUT_RPM_ALT1_FC = extraout_A_00;
  LIB_INTERP1D_U8_STEP32();
  FUEL_CUT_RPM_ALT2_FD = extraout_A_01;
  FUEL_CUT_RPM_MIN_FE = CAL_FUEL_CUT_RPM_MIN_8064;
  if (CAL_FUEL_CUT_RPM_MIN_8064 < FUEL_CUT_RPM_FB) {
    FUEL_CUT_RPM_MIN_FE = FUEL_CUT_RPM_FB;
  }
  return;
}


// ===== SELECT_REV_LIMIT_RPM @ ac57

/* REV_LIMIT_RPM_FF = CAL 806F (0xF0=7500 rpm) when coolant flag 48.04 set and not (018E!=0 and
   coolant sensor fault 7E.01), else CAL 806E (0xB0=5500 rpm) [strong] */

void SELECT_REV_LIMIT_RPM(void)

{
  REV_LIMIT_RPM_FF = CAL_REV_LIMIT_COLD_806E;
  if (((COOLANT_FLAGS_48 & 4) != 0) && ((DAT_018e == '\0' || ((~DTC_FLAGS_SENSOR_7E & 1) == 0)))) {
    REV_LIMIT_RPM_FF = CAL_REV_LIMIT_WARM_806F;
  }
  return;
}


// ===== CALC_LOAD_THR_RPM_0100_0101 @ ac6d

/* LOAD_THR_RPM_0100 = TBL 8140 (rpm, 14 pt), LOAD_THR_RPM_0101 = TBL 816A (rpm, 14 pt) via
   GET_DE_NORMALIZED + LIB_INTERP1D_U8 [confirmed] */

void CALC_LOAD_THR_RPM_0100_0101(void)

{
  undefined1 extraout_A;
  undefined1 extraout_A_00;
  
  GET_DE_NORMALIZED();
  LIB_INTERP1D_U8(&TBL_LOAD_THR_RPM_8140);
  LOAD_THR_RPM_0100 = extraout_A;
  GET_DE_NORMALIZED();
  LIB_INTERP1D_U8(&TBL_LOAD_THR_RPM_816A);
  LOAD_THR_RPM_0101 = extraout_A_00;
  return;
}


// ===== CALC_LOAD_THR_RPM_0102 @ ac86

/* LOAD_THR_RPM_0102 = TBL 814E over engine speed (14 pt, 500..7000 rpm) [confirmed] */

void CALC_LOAD_THR_RPM_0102(void)

{
  undefined1 extraout_A;
  
  GET_DE_NORMALIZED();
  LIB_INTERP1D_U8(&TBL_LOAD_THR_RPM_814E);
  LOAD_THR_RPM_0102 = extraout_A;
  return;
}


// ===== CALC_LOAD_THR_RPM_0103 @ ac93

/* LOAD_THR_RPM_0103 = TBL 8178 over engine speed (14 pt) [confirmed] */

void CALC_LOAD_THR_RPM_0103(void)

{
  undefined1 extraout_A;
  
  GET_DE_NORMALIZED();
  LIB_INTERP1D_U8(&TBL_LOAD_THR_RPM_8178);
  LOAD_THR_RPM_0103 = extraout_A;
  return;
}


// ===== CALC_TPS_THR_RPM_0104 @ aca0

/* TPS_WOT_THR_RPM_0104 = TBL 8186 over engine speed (14 pt, all 0x85) [confirmed] */

void CALC_TPS_THR_RPM_0104(void)

{
  undefined1 extraout_A;
  
  GET_DE_NORMALIZED();
  LIB_INTERP1D_U8(&TBL_TPS_WOT_THR_RPM_8186);
  TPS_WOT_THR_RPM_0104 = extraout_A;
  return;
}


// ===== READ_DEBOUNCE_SWITCH_INPUTS @ acad

/* Reads IC3 0x2800 (XOR polarity mask by variant 5D/5E) -> 2-sample debounced MODE_FLAGS_53 (raw
   copy 54); builds PIA PA0..3 + PB6 (bit6, inverted) + MCU 1031.3 (bit7, inverted) -> debounced
   SWITCH_INPUTS_55 (bit1 not debounced, raw copy 56) [confirmed] */

void READ_DEBOUNCE_SWITCH_INPUTS(void)

{
  byte bVar1;
  byte bVar2;
  
  bVar1 = IC3_INPUT_PORT;
  if ((~VARIANT_CONFIG_5D & 2) == 0) {
    if ((((~VARIANT_CODE_STRAPS_5E & 2) == 0) && ((~VARIANT_CODE_STRAPS_5E & 4) == 0)) &&
       ((~VARIANT_CODE_STRAPS_5E & 8) == 0)) {
      bVar1 = bVar1 ^ 0xfc;
    }
    else {
      bVar1 = bVar1 ^ 0x7c;
    }
  }
  else if ((((~VARIANT_CODE_STRAPS_5E & 2) == 0) && ((~VARIANT_CODE_STRAPS_5E & 4) == 0)) &&
          ((~VARIANT_CODE_STRAPS_5E & 8) == 0)) {
    bVar1 = bVar1 ^ 0xbc;
  }
  else {
    bVar1 = bVar1 ^ 0x3c;
  }
  MODE_FLAGS_53 =
       (bVar1 ^ IC3_INPUT_LAST_SAMPLE_54) & MODE_FLAGS_53 |
       ~(bVar1 ^ IC3_INPUT_LAST_SAMPLE_54) & bVar1;
  IC3_INPUT_LAST_SAMPLE_54 = bVar1;
  bVar2 = 0;
  bVar1 = MCU_PORT_1031;
  if ((~bVar1 & 8) == 0) {
    bVar2 = 0x80;
  }
  bVar1 = PIA_PORTB_DDRB;
  if ((~bVar1 & 0x40) == 0) {
    bVar2 = bVar2 | 0x40;
  }
  bVar1 = PIA_PORTA_DDRA;
  bVar2 = bVar1 & 0xf | bVar2;
  if ((VARIANT_CONFIG_5D & 2) == 0) {
    TMP_Y_SAVE_24 = bVar2 ^ 0xc;
  }
  else {
    TMP_Y_SAVE_24 = bVar2 ^ 8;
  }
  bVar1 = (TMP_Y_SAVE_24 ^ SWITCH_INPUTS_LAST_SAMPLE_56) & 0xfd;
  DAT_0025 = ~bVar1 & TMP_Y_SAVE_24;
  SWITCH_INPUTS_55 = bVar1 & SWITCH_INPUTS_55 | DAT_0025;
  SWITCH_INPUTS_LAST_SAMPLE_56 = TMP_Y_SAVE_24;
  return;
}


// ===== UPDATE_IDLE_AND_SWITCH_STATE_FLAGS @ ad2d

/* Derives state flags 57/58: TPS closed detection vs learned 0003 (57.10), idle state 57.20 = idle
   switch 55.02 (optionally qualified by TPS), idle-duration timers 0106..0108 -> 57.80/57.40/58.02,
   PB6 off-delay 0109 -> 57.08, ADC2 switch -> 58.04/57.01, 58.80 = 53.08 and not 53.04, 58.40
   running-not-P/N type condition, load requests 57.02/57.04, PA2/PA3 code -> 58.08/58.10/58.20
   [strong] */

void UPDATE_IDLE_AND_SWITCH_STATE_FLAGS(void)

{
  short sVar1;
  bool bVar2;
  byte bVar3;
  char cVar4;
  ushort uVar5;
  
  uVar5 = CONCAT11(CARRY1(KAM_TPS_CLOSED_LEARNED_0003,CAL_TPS_CLOSED_MARGIN_8036),
                   KAM_TPS_CLOSED_LEARNED_0003 + CAL_TPS_CLOSED_MARGIN_8036);
  sVar1 = uVar5 - TPS_RAW10_CE;
  if (uVar5 < TPS_RAW10_CE) {
    ENGINE_THROTTLE_STATE_FLAGS_57 = ENGINE_THROTTLE_STATE_FLAGS_57 & 0xef;
  }
  else if (((~ENGINE_THROTTLE_STATE_FLAGS_57 & 0x10) == 0) &&
          (((char)((ushort)sVar1 >> 8) != '\0' || (CAL_TPS_CLOSED_HYST_8037 <= (byte)sVar1)))) {
    ENGINE_THROTTLE_STATE_FLAGS_57 = ENGINE_THROTTLE_STATE_FLAGS_57 | 0x10;
  }
  if (((((CAL_TPS_IDLE_CHECK_ENABLE_8033 == '\0') || ((~DTC_FLAGS_SENSOR_7E & 4) != 0)) ||
       ((KAM_IDLE_TPS_LEARNED_FLAG_0011 & 1) == 0)) ||
      ((((~SWITCH_INPUTS_55 & 0x80) != 0 || (AFTER_START_TIMER_019E != '\0')) ||
       ((ENGINE_THROTTLE_STATE_FLAGS_57 & 0x10) != 0)))) && ((SWITCH_INPUTS_55 & 2) != 0)) {
    ENGINE_THROTTLE_STATE_FLAGS_57 = ENGINE_THROTTLE_STATE_FLAGS_57 | 0x20;
    bVar2 = true;
  }
  else {
    ENGINE_THROTTLE_STATE_FLAGS_57 = ENGINE_THROTTLE_STATE_FLAGS_57 & 0xdf;
    bVar2 = false;
  }
  if (!(bool)(~bVar2 & 1)) {
    IDLE_TIMER_0106 = CAL_IDLE_TIMER_LONG_805B;
    IDLE_TIMER_0107 = CAL_IDLE_TIMER_MED_805C;
    IDLE_TIMER_0108 = CAL_IDLE_TIMER_SHORT_805D;
  }
  if ((IDLE_TIMER_0106 == '\0') && (bVar2)) {
    ENGINE_THROTTLE_STATE_FLAGS_57 = ENGINE_THROTTLE_STATE_FLAGS_57 | 0x80;
  }
  else {
    ENGINE_THROTTLE_STATE_FLAGS_57 = ENGINE_THROTTLE_STATE_FLAGS_57 & 0x7f;
  }
  if ((IDLE_TIMER_0107 == '\0') && (bVar2)) {
    ENGINE_THROTTLE_STATE_FLAGS_57 = ENGINE_THROTTLE_STATE_FLAGS_57 | 0x40;
  }
  else {
    ENGINE_THROTTLE_STATE_FLAGS_57 = ENGINE_THROTTLE_STATE_FLAGS_57 & 0xbf;
  }
  if ((IDLE_TIMER_0108 == '\0') && (bVar2)) {
    ENGINE_STATE_FLAGS_58 = ENGINE_STATE_FLAGS_58 | 2;
  }
  else {
    ENGINE_STATE_FLAGS_58 = ENGINE_STATE_FLAGS_58 & 0xfd;
  }
  cVar4 = CAL_PB6_OFF_DELAY_805E;
  if (((~SWITCH_INPUTS_55 & 0x40) == 0) && (cVar4 = PB6_OFF_DELAY_0109, PB6_OFF_DELAY_0109 != '\0'))
  {
    cVar4 = PB6_OFF_DELAY_0109 + -1;
  }
  PB6_OFF_DELAY_0109 = cVar4;
  if (cVar4 == '\0') {
    ENGINE_THROTTLE_STATE_FLAGS_57 = ENGINE_THROTTLE_STATE_FLAGS_57 & 0xf7;
  }
  else if ((SWITCH_INPUTS_55 & 0x40) != 0) {
    ENGINE_THROTTLE_STATE_FLAGS_57 = ENGINE_THROTTLE_STATE_FLAGS_57 | 8;
  }
  if (((VARIANT_CONFIG_5D & 1) == 0) || ((short)((ushort)ADC2_SWITCH_RAW_96 << 8) < 0)) {
    ENGINE_STATE_FLAGS_58 = ENGINE_STATE_FLAGS_58 & 0xfb;
    ENGINE_THROTTLE_STATE_FLAGS_57 = ENGINE_THROTTLE_STATE_FLAGS_57 & 0xfe;
  }
  else if ((VARIANT_CODE_STRAPS_5E & 0xe) == 0) {
    ENGINE_STATE_FLAGS_58 = ENGINE_STATE_FLAGS_58 & 0xfb;
    ENGINE_THROTTLE_STATE_FLAGS_57 = ENGINE_THROTTLE_STATE_FLAGS_57 | 1;
  }
  else {
    ENGINE_STATE_FLAGS_58 = ENGINE_STATE_FLAGS_58 | 4;
    ENGINE_THROTTLE_STATE_FLAGS_57 = ENGINE_THROTTLE_STATE_FLAGS_57 & 0xfe;
  }
  if (((MODE_FLAGS_53 & 8) == 0) || ((~MODE_FLAGS_53 & 4) != 0)) {
    ENGINE_STATE_FLAGS_58 = ENGINE_STATE_FLAGS_58 & 0x7f;
  }
  else {
    ENGINE_STATE_FLAGS_58 = ENGINE_STATE_FLAGS_58 | 0x80;
  }
  if (((((~SWITCH_INPUTS_55 & 1) == 0) && ((~MODE_FLAGS_53 & 8) == 0)) &&
      ((~MODE_FLAGS_53 & 4) == 0)) &&
     ((((~SWITCH_INPUTS_55 & 0x80) != 0 || ((~ENGINE_STALL_IDLE_FLAGS_3D & 0x40) == 0)) &&
      (AFTER_START_TIMER_019E == '\0')))) {
    ENGINE_STATE_FLAGS_58 = ENGINE_STATE_FLAGS_58 | 0x40;
  }
  else {
    ENGINE_STATE_FLAGS_58 = ENGINE_STATE_FLAGS_58 & 0xbf;
  }
  if ((((~FAN_FLAGS_7B & 4) == 0) && ((~FAN_FLAGS_7B & 1) == 0)) && ((~FAN_FLAGS_7B & 0x10) == 0)) {
    ENGINE_THROTTLE_STATE_FLAGS_57 = ENGINE_THROTTLE_STATE_FLAGS_57 & 0xfd;
    bVar3 = 0;
  }
  else {
    ENGINE_THROTTLE_STATE_FLAGS_57 = ENGINE_THROTTLE_STATE_FLAGS_57 | 2;
    bVar3 = 1;
  }
  if (((((~MODE_FLAGS_53 & 0x10) != 0) || ((~MODE_FLAGS_53 & 2) != 0)) || ((bool)(~bVar3 & 1))) ||
     ((~MODE_FLAGS_53 & 0x40) != 0)) {
    ENGINE_THROTTLE_STATE_FLAGS_57 = ENGINE_THROTTLE_STATE_FLAGS_57 | 4;
  }
  else {
    ENGINE_THROTTLE_STATE_FLAGS_57 = ENGINE_THROTTLE_STATE_FLAGS_57 & 0xfb;
  }
  if ((SWITCH_INPUTS_55 & 4) == 0) {
    if ((SWITCH_INPUTS_55 & 8) == 0) {
      ENGINE_STATE_FLAGS_58 = ENGINE_STATE_FLAGS_58 & 199;
    }
    else {
      ENGINE_STATE_FLAGS_58 = ENGINE_STATE_FLAGS_58 & 0xd7 | 0x10;
    }
  }
  else if ((~SWITCH_INPUTS_55 & 8) == 0) {
    ENGINE_STATE_FLAGS_58 = ENGINE_STATE_FLAGS_58 & 0xe7 | 0x20;
  }
  else {
    ENGINE_STATE_FLAGS_58 = ENGINE_STATE_FLAGS_58 & 0xcf | 8;
  }
  return;
}


// ===== DEC_IDLE_TIMERS_0106_0108 @ ae8a

/* Decrements idle-duration timers 0106/0107/0108 to 0 (called from 91EB) [confirmed] */

void DEC_IDLE_TIMERS_0106_0108(void)

{
  if (IDLE_TIMER_0106 != '\0') {
    IDLE_TIMER_0106 = IDLE_TIMER_0106 + -1;
  }
  if (IDLE_TIMER_0107 != '\0') {
    IDLE_TIMER_0107 = IDLE_TIMER_0107 + -1;
  }
  if (IDLE_TIMER_0108 != '\0') {
    IDLE_TIMER_0108 = IDLE_TIMER_0108 + -1;
  }
  return;
}


// ===== UPDATE_AFTER_START_TIMER_019E @ aea6

/* AFTER_START_TIMER_019E reloaded with CAL 8E1A while starter input 55.01 active, else counts down
   to 0 [strong] */

void UPDATE_AFTER_START_TIMER_019E(void)

{
  char cVar1;
  
  cVar1 = CAL_AFTER_START_TIME_8E1A;
  if (((~SWITCH_INPUTS_55 & 1) == 0) &&
     (cVar1 = AFTER_START_TIMER_019E, AFTER_START_TIMER_019E != '\0')) {
    cVar1 = AFTER_START_TIMER_019E + -1;
  }
  AFTER_START_TIMER_019E = cVar1;
  return;
}


// ===== INIT_VARIANT_CONFIG_FROM_STRAPS @ aeb7

/* Loads CONFIG_FLAGS_5D from CAL 8030, ENGINE_VARIANT_5C (1/2/4) from CAL 8031, and decodes PIA
   PA5..PA7 coding straps (resistor pull-up/pull-down pairs) into VARIANT_CODE_5E bits 0..4 [strong]
    */

void INIT_VARIANT_CONFIG_FROM_STRAPS(void)

{
  byte bVar1;
  
  VARIANT_CONFIG_5D = CAL_VARIANT_CONFIG_8030;
  VARIANT_SCALE_SEL_5C = 1;
  if ((CAL_VARIANT_SCALE_SEL_8031 != '\x01') &&
     (VARIANT_SCALE_SEL_5C = 2, CAL_VARIANT_SCALE_SEL_8031 != '\x02')) {
    VARIANT_SCALE_SEL_5C = 4;
  }
  bVar1 = PIA_PORTA_DDRA;
  VARIANT_CODE_STRAPS_5E = 0;
  if ((CAL_VARIANT_CONFIG_8030 & 2) == 0) {
    if (((bVar1 & 0x20) != 0) || ((bVar1 & 0x40) == 0)) goto LAB_aee8;
  }
  else if (ADC2_SWITCH_RAW_96 < '\0') goto LAB_aee8;
  VARIANT_CODE_STRAPS_5E = 1;
LAB_aee8:
  if ((bVar1 & 0x20) == 0) {
    if ((bVar1 & 0x80) != 0) {
      VARIANT_CODE_STRAPS_5E = VARIANT_CODE_STRAPS_5E | 0x10;
    }
  }
  else if ((bVar1 & 0x40) == 0) {
    VARIANT_CODE_STRAPS_5E = VARIANT_CODE_STRAPS_5E | 2;
  }
  else if ((bVar1 & 0x80) == 0) {
    VARIANT_CODE_STRAPS_5E = VARIANT_CODE_STRAPS_5E | 4;
  }
  else {
    VARIANT_CODE_STRAPS_5E = VARIANT_CODE_STRAPS_5E | 8;
  }
  return;
}


// ===== CALC_VEHICLE_SPEED_COUNT_TOF @ af09

/* From TOF ISR: every 4th timer overflow (~131 ms if TCNT wraps every 32.8 ms)
   VEHICLE_SPEED_COUNT_010A = sum of the last 3 window counts (010D+010F+0110, sat 0xFF), shifts
   window history [strong] */

void CALC_VEHICLE_SPEED_COUNT_TOF(void)

{
  VSS_WINDOW_TOF_COUNT_010E = VSS_WINDOW_TOF_COUNT_010E + 1;
  if (3 < VSS_WINDOW_TOF_COUNT_010E) {
    VSS_WINDOW_TOF_COUNT_010E = 0;
    if ((CARRY1(VSS_EDGE_COUNT_10D,DAT_010f)) ||
       (VSS_PULSES_3WIN_10A = VSS_EDGE_COUNT_10D + DAT_010f + DAT_0110,
       CARRY1(VSS_EDGE_COUNT_10D + DAT_010f,DAT_0110))) {
      VSS_PULSES_3WIN_10A = -1;
    }
    DAT_0110 = DAT_010f;
    DAT_010f = VSS_EDGE_COUNT_10D;
    VSS_EDGE_COUNT_10D = 0;
  }
  return;
}


// ===== COUNT_VSS_EDGES_TIC3 @ af38

/* TIC3 (PA0) handler: glitch filter (ignores edges within 0x2EE ticks of last unless age counter
   2CF9>=8), counts captured rising edges in VSS_EDGE_COUNT_010D, stores capture time 010B, toggles
   IC3 edge sense [confirmed] */

void COUNT_VSS_EDGES_TIC3(void)

{
  short sVar1;
  byte bVar2;
  
  if ((7 < VSS_PULSE_AGE_2CF9) ||
     (sVar1 = MCU_TIC3_1014, (VSS_LAST_CAPTURE_010B + 0x2ee) - sVar1 < 0)) {
    bVar2 = MCU_TCTL2_1021;
    if (((bVar2 & 1) != 0) && ((char)(VSS_EDGE_COUNT_10D + '\x01') != '\0')) {
      VSS_EDGE_COUNT_10D = VSS_EDGE_COUNT_10D + '\x01';
    }
    VSS_PULSE_AGE_2CF9 = 0;
    VSS_LAST_CAPTURE_010B = MCU_TIC3_1014;
    bVar2 = MCU_TCTL2_1021;
    if ((bVar2 & 1) == 0) {
      bVar2 = bVar2 & 0xfd | 1;
    }
    else {
      bVar2 = bVar2 & 0xfe | 2;
    }
    MCU_TCTL2_1021 = bVar2;
  }
  return;
}


// ===== READ_O2_SENSORS_ADC @ af7a

/* O2 sensor A from ADC_RESULT_BUF_6 and sensor B from ADC_RESULT_BUF_5 (only if 5D.40, else A
   again) -> 8-bit 0..1.25 V (4.9 mV/count) in 0111/0112; flags x.40 >=0x5C (0.45 V), x.80 >=0x71
   (0.55 V) in 61 (A) / 5F (B) [strong] */

void READ_O2_SENSORS_ADC(void)

{
  ushort uVar1;
  
  uVar1 = ADC6_O2_SENSOR_1_RAW_9E;
  if ((ADC6_O2_SENSOR_1_RAW_9E & 0xc000) != 0) {
    uVar1 = 0xffff;
  }
  O2_SENSOR_1_8BIT_111 = (byte)((uVar1 << 2) >> 8);
  if (O2_SENSOR_1_8BIT_111 < 0x5c) {
    O2_A_FLAGS_61 = O2_A_FLAGS_61 & 0xbf;
  }
  else {
    O2_A_FLAGS_61 = O2_A_FLAGS_61 | 0x40;
  }
  if (O2_SENSOR_1_8BIT_111 < 0x71) {
    O2_A_FLAGS_61 = O2_A_FLAGS_61 & 0x7f;
  }
  else {
    O2_A_FLAGS_61 = O2_A_FLAGS_61 | 0x80;
  }
  uVar1 = ADC5_O2_SENSOR_2_RAW_9C;
  if ((~VARIANT_CONFIG_5D & 0x40) == 0) {
    uVar1 = ADC6_O2_SENSOR_1_RAW_9E;
  }
  if ((uVar1 & 0xc000) != 0) {
    uVar1 = 0xffff;
  }
  O2_SENSOR_2_8BIT_112 = (byte)((uVar1 << 2) >> 8);
  if (O2_SENSOR_2_8BIT_112 < 0x5c) {
    O2_B_FLAGS_5F = O2_B_FLAGS_5F & 0xbf;
  }
  else {
    O2_B_FLAGS_5F = O2_B_FLAGS_5F | 0x40;
  }
  if (O2_SENSOR_2_8BIT_112 < 0x71) {
    O2_B_FLAGS_5F = O2_B_FLAGS_5F & 0x7f;
  }
  else {
    O2_B_FLAGS_5F = O2_B_FLAGS_5F | 0x80;
  }
  return;
}


// ===== UPDATE_O2_RICH_LEAN_STATE @ afcd

/* Per sensor: rich/lean delay integrator (LIB_STEP_LIMIT, counters 0114 A / 0113 B, delay pairs
   from TBL 803F indexed by 5E.01, 53.08, 57.80) -> delayed rich state bit0, toggle bit3, activated
   bit4; 2-sample >=0.55 V flags bit1/bit2; switch event latch 62.02/60.02 [strong] */

void UPDATE_O2_RICH_LEAN_STATE(void)

{
  undefined1 extraout_A;
  undefined1 extraout_A_00;
  byte bVar1;
  
  DAT_0031._0_1_ = (O2_A_FLAGS_61 & 1) != 0;
  bVar1 = 0x40;
  if ((~O2_A_FLAGS_61 & 0x10) == 0) {
    bVar1 = 0x80;
  }
  LIB_SCRATCH_30 = (bVar1 & O2_A_FLAGS_61) != 0;
  bVar1 = 0;
  if ((VARIANT_CODE_STRAPS_5E & 1) != 0) {
    bVar1 = 4;
  }
  if ((~MODE_FLAGS_53 & 8) == 0) {
    bVar1 = bVar1 + 2;
  }
  if ((~ENGINE_THROTTLE_STATE_FLAGS_57 & 0x80) == 0) {
    bVar1 = bVar1 + 8;
  }
  LIB_STEP_LIMIT(bVar1 + 0x803f);
  if ((DAT_0031._0_1_ & 1) == 0) {
    bVar1 = O2_A_FLAGS_61 & 0xfe;
  }
  else {
    bVar1 = O2_A_FLAGS_61 | 0x11;
  }
  if ((LIB_SCRATCH_30 & 1) != 0) {
    bVar1 = bVar1 | 8;
  }
  if ((bVar1 & 0x80) == 0) {
    O2_A_FLAGS_61 = bVar1 & 0xfb;
    if (((bVar1 & 4) != 0) || (O2_A_FLAGS_61 = bVar1 & 0xf9, (bVar1 & 2) == 0)) goto LAB_b03b;
  }
  else {
    O2_A_FLAGS_61 = bVar1 | 4;
    if (((bVar1 & 4) == 0) || (O2_A_FLAGS_61 = bVar1 | 6, (bVar1 & 2) != 0)) goto LAB_b03b;
  }
  O2_A_DIAG_FLAGS_62 = O2_A_DIAG_FLAGS_62 | 2;
LAB_b03b:
  DAT_0031._0_1_ = (O2_B_FLAGS_5F & 1) != 0;
  bVar1 = 0x40;
  if ((~O2_B_FLAGS_5F & 0x10) == 0) {
    bVar1 = 0x80;
  }
  LIB_SCRATCH_30 = (bVar1 & O2_B_FLAGS_5F) != 0;
  bVar1 = 0;
  if ((VARIANT_CODE_STRAPS_5E & 1) != 0) {
    bVar1 = 4;
  }
  if ((~MODE_FLAGS_53 & 8) == 0) {
    bVar1 = bVar1 + 2;
  }
  if ((~ENGINE_THROTTLE_STATE_FLAGS_57 & 0x80) == 0) {
    bVar1 = bVar1 + 8;
  }
  O2_A_DELAY_INTEGRATOR_0114 = extraout_A;
  LIB_STEP_LIMIT(bVar1 + 0x803f);
  O2_B_DELAY_INTEGRATOR_0113 = extraout_A_00;
  if ((DAT_0031._0_1_ & 1) == 0) {
    bVar1 = O2_B_FLAGS_5F & 0xfe;
  }
  else {
    bVar1 = O2_B_FLAGS_5F | 0x11;
  }
  if ((LIB_SCRATCH_30 & 1) != 0) {
    bVar1 = bVar1 | 8;
  }
  if ((bVar1 & 0x80) == 0) {
    if ((bVar1 & 4) != 0) {
      O2_B_FLAGS_5F = bVar1 & 0xfb;
      return;
    }
    O2_B_FLAGS_5F = bVar1 & 0xf9;
    if ((bVar1 & 2) == 0) {
      return;
    }
  }
  else {
    if ((bVar1 & 4) == 0) {
      O2_B_FLAGS_5F = bVar1 | 4;
      return;
    }
    O2_B_FLAGS_5F = bVar1 | 6;
    if ((bVar1 & 2) != 0) {
      return;
    }
  }
  O2_B_DIAG_FLAGS_60 = O2_B_DIAG_FLAGS_60 | 2;
  return;
}


// ===== MONITOR_O2_SWITCHING_ACTIVITY @ b0ae

/* When PIA PB4 output on and (6D.80 / 61.20): integrates O2 excursions above (011D/0119) and below
   (011F/011B) 0.55 V per window (0116/0115 = CAL 8051); if no rich or no lean excursion counts down
   0118/0117 (reload CAL 8052) -> 61.20/5F.20 = sensor not switching [strong] */

void MONITOR_O2_SWITCHING_ACTIVITY(void)

{
  byte bVar1;
  ushort uVar2;
  
  bVar1 = PIA_PORTB_DDRB;
  if (((bVar1 & 0x10) == 0) ||
     (((~O2_FB_FLAGS_BANK2_6D & 0x80) == 0 && ((~O2_A_FLAGS_61 & 0x20) == 0)))) {
    O2_A_ACTIVITY_COUNT_0118 = CAL_O2_ACTIVITY_WINDOWS_8052;
LAB_b137:
    O2_A_RICH_INTEGRAL_011D = 0;
    O2_A_LEAN_INTEGRAL_011F = 0;
    O2_A_WINDOW_TIMER_0116 = CAL_O2_WINDOW_8051;
  }
  else {
    bVar1 = O2_SENSOR_1_8BIT_111 + 0x8f;
    if (O2_SENSOR_1_8BIT_111 < 0x71) {
      uVar2 = (byte)-bVar1 + O2_A_LEAN_INTEGRAL_011F;
      if (CARRY2((ushort)(byte)-bVar1,O2_A_LEAN_INTEGRAL_011F)) {
        uVar2 = 0xffff;
      }
      O2_A_LEAN_INTEGRAL_011F = uVar2;
    }
    else {
      uVar2 = bVar1 + O2_A_RICH_INTEGRAL_011D;
      if (CARRY2((ushort)bVar1,O2_A_RICH_INTEGRAL_011D)) {
        uVar2 = 0xffff;
      }
      O2_A_RICH_INTEGRAL_011D = uVar2;
    }
    if (O2_A_WINDOW_TIMER_0116 == '\0') {
      if (O2_A_RICH_INTEGRAL_011D == 0) {
        if ((~O2_A_DIAG_FLAGS_62 & 8) == 0) {
          if (O2_A_ACTIVITY_COUNT_0118 != '\0') {
            O2_A_ACTIVITY_COUNT_0118 = O2_A_ACTIVITY_COUNT_0118 + -1;
          }
        }
        else {
          O2_A_DIAG_FLAGS_62 = O2_A_DIAG_FLAGS_62 & 0xf7;
          O2_A_ACTIVITY_COUNT_0118 = CAL_O2_ACTIVITY_WINDOWS_8052;
        }
      }
      else {
        O2_A_DIAG_FLAGS_62 = O2_A_DIAG_FLAGS_62 | 8;
      }
      if (O2_A_LEAN_INTEGRAL_011F == 0) {
        if ((~O2_A_DIAG_FLAGS_62 & 0x10) == 0) {
          if (O2_A_ACTIVITY_COUNT_0118 != '\0') {
            O2_A_ACTIVITY_COUNT_0118 = O2_A_ACTIVITY_COUNT_0118 + -1;
          }
        }
        else {
          O2_A_DIAG_FLAGS_62 = O2_A_DIAG_FLAGS_62 & 0xef;
          O2_A_ACTIVITY_COUNT_0118 = CAL_O2_ACTIVITY_WINDOWS_8052;
        }
      }
      else {
        O2_A_DIAG_FLAGS_62 = O2_A_DIAG_FLAGS_62 | 0x10;
      }
      goto LAB_b137;
    }
  }
  if (((O2_A_DIAG_FLAGS_62 & 8) != 0) && ((O2_A_DIAG_FLAGS_62 & 0x10) != 0)) {
    O2_A_ACTIVITY_COUNT_0118 = CAL_O2_ACTIVITY_WINDOWS_8052;
  }
  if (O2_A_ACTIVITY_COUNT_0118 == '\0') {
    O2_A_FLAGS_61 = O2_A_FLAGS_61 | 0x20;
  }
  else {
    O2_A_FLAGS_61 = O2_A_FLAGS_61 & 0xdf;
    DTC_FLAGS_O2_82 = DTC_FLAGS_O2_82 & 0xf7;
  }
  bVar1 = PIA_PORTB_DDRB;
  if (((bVar1 & 0x10) == 0) ||
     (((~O2_FB_FLAGS_BANK1_6C & 0x80) == 0 && ((~O2_B_FLAGS_5F & 0x20) == 0)))) {
    O2_B_ACTIVITY_COUNT_0117 = CAL_O2_ACTIVITY_WINDOWS_8052;
  }
  else {
    bVar1 = O2_SENSOR_2_8BIT_112 + 0x8f;
    if (O2_SENSOR_2_8BIT_112 < 0x71) {
      uVar2 = (byte)-bVar1 + O2_B_LEAN_INTEGRAL_011B;
      if (CARRY2((ushort)(byte)-bVar1,O2_B_LEAN_INTEGRAL_011B)) {
        uVar2 = 0xffff;
      }
      O2_B_LEAN_INTEGRAL_011B = uVar2;
    }
    else {
      uVar2 = bVar1 + O2_B_RICH_INTEGRAL_0119;
      if (CARRY2((ushort)bVar1,O2_B_RICH_INTEGRAL_0119)) {
        uVar2 = 0xffff;
      }
      O2_B_RICH_INTEGRAL_0119 = uVar2;
    }
    if (O2_B_WINDOW_TIMER_0115 != '\0') goto LAB_b1fa;
    if (O2_B_RICH_INTEGRAL_0119 == 0) {
      if ((~O2_B_DIAG_FLAGS_60 & 8) == 0) {
        if (O2_B_ACTIVITY_COUNT_0117 != '\0') {
          O2_B_ACTIVITY_COUNT_0117 = O2_B_ACTIVITY_COUNT_0117 + -1;
        }
      }
      else {
        O2_B_DIAG_FLAGS_60 = O2_B_DIAG_FLAGS_60 & 0xf7;
        O2_B_ACTIVITY_COUNT_0117 = CAL_O2_ACTIVITY_WINDOWS_8052;
      }
    }
    else {
      O2_B_DIAG_FLAGS_60 = O2_B_DIAG_FLAGS_60 | 8;
    }
    if (O2_B_LEAN_INTEGRAL_011B == 0) {
      if ((~O2_B_DIAG_FLAGS_60 & 0x10) == 0) {
        if (O2_B_ACTIVITY_COUNT_0117 != '\0') {
          O2_B_ACTIVITY_COUNT_0117 = O2_B_ACTIVITY_COUNT_0117 + -1;
        }
      }
      else {
        O2_B_DIAG_FLAGS_60 = O2_B_DIAG_FLAGS_60 & 0xef;
        O2_B_ACTIVITY_COUNT_0117 = CAL_O2_ACTIVITY_WINDOWS_8052;
      }
    }
    else {
      O2_B_DIAG_FLAGS_60 = O2_B_DIAG_FLAGS_60 | 0x10;
    }
  }
  O2_B_RICH_INTEGRAL_0119 = 0;
  O2_B_LEAN_INTEGRAL_011B = 0;
  O2_B_WINDOW_TIMER_0115 = CAL_O2_WINDOW_8051;
LAB_b1fa:
  if (((O2_B_DIAG_FLAGS_60 & 8) != 0) && ((O2_B_DIAG_FLAGS_60 & 0x10) != 0)) {
    O2_B_ACTIVITY_COUNT_0117 = CAL_O2_ACTIVITY_WINDOWS_8052;
  }
  if (O2_B_ACTIVITY_COUNT_0117 == '\0') {
    O2_B_FLAGS_5F = O2_B_FLAGS_5F | 0x20;
  }
  else {
    O2_B_FLAGS_5F = O2_B_FLAGS_5F & 0xdf;
    DTC_FLAGS_O2_82 = DTC_FLAGS_O2_82 & 0xfd;
  }
  return;
}


// ===== DIAG_O2_SENSOR_TIMERS_B219 @ b219

/* Decrements O2 window timers 0116/0115; sets O2 fault bits in DIAG_O2_FAULT_FLAGS_82 (82.08/82.02
   not switching during response test, 82.04/82.01 never activated after timeout 0122/0121 = CAL
   8050) [strong] */

void DIAG_O2_SENSOR_TIMERS_B219(void)

{
  if (O2_A_WINDOW_TIMER_0116 != '\0') {
    O2_A_WINDOW_TIMER_0116 = O2_A_WINDOW_TIMER_0116 + -1;
  }
  if (O2_B_WINDOW_TIMER_0115 != '\0') {
    O2_B_WINDOW_TIMER_0115 = O2_B_WINDOW_TIMER_0115 + -1;
  }
  if ((O2_A_RESPONSE_TIMER_0125 != '\0') && ((O2_A_FLAGS_61 & 0x20) != 0)) {
    DTC_FLAGS_O2_82 = DTC_FLAGS_O2_82 | 8;
    O2_A_DIAG_FLAGS_62 = O2_A_DIAG_FLAGS_62 & 0xfd;
    O2_A_RESPONSE_TIMER_0125 = '\0';
  }
  if ((O2_B_RESPONSE_TIMER_0124 != '\0') && ((O2_B_FLAGS_5F & 0x20) != 0)) {
    DTC_FLAGS_O2_82 = DTC_FLAGS_O2_82 | 2;
    O2_B_DIAG_FLAGS_60 = O2_B_DIAG_FLAGS_60 & 0xfd;
    O2_B_RESPONSE_TIMER_0124 = '\0';
  }
  if ((~O2_A_FLAGS_61 & 0x10) == 0) {
    if (O2_A_ACTIVATION_TIMER_0122 == '\0') {
      if ((~O2_A_DIAG_FLAGS_62 & 4) == 0) {
        O2_A_DIAG_FLAGS_62 = O2_A_DIAG_FLAGS_62 | 4;
        O2_A_ACTIVATION_TIMER_0122 = CAL_O2_ACTIVATION_RETRY_8050;
      }
      else {
        DTC_FLAGS_O2_82 = DTC_FLAGS_O2_82 | 4;
      }
    }
  }
  else {
    DTC_FLAGS_O2_82 = DTC_FLAGS_O2_82 & 0xfb;
    O2_A_DIAG_FLAGS_62 = O2_A_DIAG_FLAGS_62 & 0xfb;
  }
  if ((~O2_B_FLAGS_5F & 0x10) == 0) {
    if (O2_B_ACTIVATION_TIMER_0121 == '\0') {
      if ((~O2_B_DIAG_FLAGS_60 & 4) == 0) {
        O2_B_DIAG_FLAGS_60 = O2_B_DIAG_FLAGS_60 | 4;
        O2_B_ACTIVATION_TIMER_0121 = CAL_O2_ACTIVATION_RETRY_8050;
      }
      else {
        DTC_FLAGS_O2_82 = DTC_FLAGS_O2_82 | 1;
      }
    }
  }
  else {
    DTC_FLAGS_O2_82 = DTC_FLAGS_O2_82 & 0xfe;
    O2_B_DIAG_FLAGS_60 = O2_B_DIAG_FLAGS_60 & 0xfb;
  }
  return;
}


// ===== DIAG_O2_SENSOR_RESPONSE_B29A @ b29a

/* O2 response test conditions (no AFM fault 7C.80, no 7E.08, 67.80, rpm>=idle threshold 42.01, not
   idle 57.80) with delay 0123 (CAL 8053); manages activation timers 0121/0122 (CAL 804F/8050) by
   coolant 48.01; runs response window 0124/0125 (CAL 8054) -> test active 60.01/62.01 and fault
   bits 82 [working] */

void DIAG_O2_SENSOR_RESPONSE_B29A(void)

{
  if ((O2_A_RESPONSE_TIMER_0125 != '\0') && ((O2_A_FLAGS_61 & 0x20) != 0)) {
    DTC_FLAGS_O2_82 = DTC_FLAGS_O2_82 | 8;
    O2_A_DIAG_FLAGS_62 = O2_A_DIAG_FLAGS_62 & 0xfd;
    O2_A_RESPONSE_TIMER_0125 = '\0';
  }
  if ((O2_B_RESPONSE_TIMER_0124 != '\0') && ((O2_B_FLAGS_5F & 0x20) != 0)) {
    DTC_FLAGS_O2_82 = DTC_FLAGS_O2_82 | 2;
    O2_B_DIAG_FLAGS_60 = O2_B_DIAG_FLAGS_60 & 0xfd;
    O2_B_RESPONSE_TIMER_0124 = '\0';
  }
  if (((((~DTC_FLAGS_ENGINE_7C & 0x80) == 0) && ((~DTC_FLAGS_SENSOR_7E & 8) == 0)) &&
      ((ENGINE_FUEL_STATE_67 & 0x80) != 0)) &&
     (((RPM_IDLE_FLAGS_42 & 1) != 0 && ((~ENGINE_THROTTLE_STATE_FLAGS_57 & 0x80) == 0)))) {
    if (O2_TEST_ENABLE_DELAY_0123 != '\0') {
      O2_TEST_ENABLE_DELAY_0123 = O2_TEST_ENABLE_DELAY_0123 + -1;
    }
    if ((COOLANT_FLAGS_48 & 1) != 0) {
      if (O2_B_ACTIVATION_TIMER_0121 != '\0') {
        O2_B_ACTIVATION_TIMER_0121 = O2_B_ACTIVATION_TIMER_0121 + -1;
      }
      if (O2_A_ACTIVATION_TIMER_0122 != '\0') {
        O2_A_ACTIVATION_TIMER_0122 = O2_A_ACTIVATION_TIMER_0122 + -1;
      }
      goto LAB_b32b;
    }
  }
  else {
    O2_TEST_ENABLE_DELAY_0123 = CAL_O2_TEST_DELAY_8053;
    O2_B_RESPONSE_TIMER_0124 = '\0';
    O2_A_RESPONSE_TIMER_0125 = '\0';
  }
  if ((~O2_B_DIAG_FLAGS_60 & 4) == 0) {
    O2_B_ACTIVATION_TIMER_0121 = CAL_O2_ACTIVATION_TIME_804F;
  }
  else if (O2_B_ACTIVATION_TIMER_0121 != '\0') {
    O2_B_ACTIVATION_TIMER_0121 = CAL_O2_ACTIVATION_RETRY_8050;
  }
  if ((~O2_A_DIAG_FLAGS_62 & 4) == 0) {
    O2_A_ACTIVATION_TIMER_0122 = CAL_O2_ACTIVATION_TIME_804F;
  }
  else if (O2_A_ACTIVATION_TIMER_0122 != '\0') {
    O2_A_ACTIVATION_TIMER_0122 = CAL_O2_ACTIVATION_RETRY_8050;
  }
LAB_b32b:
  TMP_Y_SAVE_24 = '\0';
  if (((O2_TEST_ENABLE_DELAY_0123 == '\0') && ((O2_B_FLAGS_5F & 0x20) != 0)) &&
     ((TMP_Y_SAVE_24 = -1, (O2_B_DIAG_FLAGS_60 & 2) != 0 && ((~O2_B_DIAG_FLAGS_60 & 1) == 0)))) {
    O2_B_RESPONSE_TIMER_0124 = CAL_O2_RESPONSE_WINDOW_8054;
    O2_B_ACTIVITY_COUNT_0117 = CAL_O2_ACTIVITY_WINDOWS_8052;
    O2_B_FLAGS_5F = O2_B_FLAGS_5F & 0xdf;
  }
  else if ((O2_B_RESPONSE_TIMER_0124 != '\0') &&
          (O2_B_RESPONSE_TIMER_0124 = O2_B_RESPONSE_TIMER_0124 + -1,
          O2_B_RESPONSE_TIMER_0124 == '\0')) {
    O2_B_DIAG_FLAGS_60 = O2_B_DIAG_FLAGS_60 & 0xfd;
  }
  if (TMP_Y_SAVE_24 == '\0') {
    O2_B_DIAG_FLAGS_60 = O2_B_DIAG_FLAGS_60 & 0xfe;
  }
  else {
    O2_B_DIAG_FLAGS_60 = O2_B_DIAG_FLAGS_60 | 1;
  }
  TMP_Y_SAVE_24 = '\0';
  if ((((O2_TEST_ENABLE_DELAY_0123 == '\0') && ((O2_A_FLAGS_61 & 0x20) != 0)) &&
      (TMP_Y_SAVE_24 = -1, (O2_A_DIAG_FLAGS_62 & 2) != 0)) && ((~O2_A_DIAG_FLAGS_62 & 1) == 0)) {
    O2_A_RESPONSE_TIMER_0125 = CAL_O2_RESPONSE_WINDOW_8054;
    O2_A_ACTIVITY_COUNT_0118 = CAL_O2_ACTIVITY_WINDOWS_8052;
    O2_A_FLAGS_61 = O2_A_FLAGS_61 & 0xdf;
  }
  else if ((O2_A_RESPONSE_TIMER_0125 != '\0') &&
          (O2_A_RESPONSE_TIMER_0125 = O2_A_RESPONSE_TIMER_0125 + -1,
          O2_A_RESPONSE_TIMER_0125 == '\0')) {
    O2_A_DIAG_FLAGS_62 = O2_A_DIAG_FLAGS_62 & 0xfd;
  }
  if (TMP_Y_SAVE_24 == '\0') {
    O2_A_DIAG_FLAGS_62 = O2_A_DIAG_FLAGS_62 & 0xfe;
  }
  else {
    O2_A_DIAG_FLAGS_62 = O2_A_DIAG_FLAGS_62 | 1;
  }
  return;
}


// ===== INIT_07 @ b3d0

/* Fuel/injection init: sets FUEL_MODE_67=START(0x01), loads start delay counters
   (0189/018A/018E/018F/01A0) from cal, O2 FB 0154/0158/0156/015A=0x400, bank trims 0151/0152=0x20,
   learn 015C/015D=0x80, INJ_CH_LAST_MODE_FLAGS_64=0x7E, ref phase 016E, then computes all start-up
   fuel terms (bafc,bd19,c203,c22e,c270,c336,c143,b824,ba72,baae,bf0c,bebe,be1f,c112,c02f,bf97)
   [confirmed] */

void INIT_07(void)

{
  byte bVar1;
  
  ENGINE_FUEL_STATE_67 = 1;
  POSTSTART_DELAY_189 = CAL_POSTSTART_DELAY_8240;
  FUEL_STATE_DELAY_18A = CAL_DECELCUT_DASHPOT_DELAY_81EC;
  DAT_018e = CAL_COLD_REVLIMIT_FAULT_TIME_8241;
  DAT_01a0 = CAL_FUELCUT_REQ_DELAY_8246;
  DAT_018f = CAL_POWER_ENRICH_DELAY_821F;
  if ((SWITCH_INPUTS_55 & 1) == 0) {
    OUTPUT_STATE_FLAGS_6A = OUTPUT_STATE_FLAGS_6A & 0x3f;
  }
  else {
    OUTPUT_STATE_FLAGS_6A = OUTPUT_STATE_FLAGS_6A | 0xc0;
  }
  if ((ENGINE_THROTTLE_STATE_FLAGS_57 & 0x80) == 0) {
    OUTPUT_STATE_FLAGS_6A = OUTPUT_STATE_FLAGS_6A & 0xd7;
  }
  else {
    OUTPUT_STATE_FLAGS_6A = OUTPUT_STATE_FLAGS_6A | 0x28;
  }
  if ((ENGINE_STATE_FLAGS_58 & 0x40) == 0) {
    OUTPUT_STATE_FLAGS_6A = OUTPUT_STATE_FLAGS_6A & 0xfb;
    INJ_GROUP_MODE_FLAGS_69 = INJ_GROUP_MODE_FLAGS_69 & 0xbf;
  }
  else {
    OUTPUT_STATE_FLAGS_6A = OUTPUT_STATE_FLAGS_6A | 4;
    INJ_GROUP_MODE_FLAGS_69 = INJ_GROUP_MODE_FLAGS_69 | 0x40;
  }
  bVar1 = PIA_PORTB_DDRB;
  if ((~bVar1 & 0x10) == 0) {
    OUTPUT_STATE_FLAGS_6A = OUTPUT_STATE_FLAGS_6A | 2;
  }
  else {
    OUTPUT_STATE_FLAGS_6A = OUTPUT_STATE_FLAGS_6A & 0xfd;
  }
  LOAD_SWITCH_STATE_14E = (STATE_FLAGS_7A & 0x80) != 0;
  if ((MODE_FLAGS_53 & 0x20) != 0) {
    LOAD_SWITCH_STATE_14E = LOAD_SWITCH_STATE_14E | 2;
  }
  if ((~ENGINE_STATE_FLAGS_58 & 0x20) == 0) {
    OUTPUT_REQUEST_FLAGS_6B = OUTPUT_REQUEST_FLAGS_6B & 0xdf;
  }
  else {
    OUTPUT_REQUEST_FLAGS_6B = OUTPUT_REQUEST_FLAGS_6B | 0x20;
  }
  BANK_TRIM_ACE_151 = 0x20;
  BANK_TRIM_BDF_152 = 0x20;
  O2_FB_CORR_BANK_BDF_154 = 0x400;
  O2_FB_CORR_BANK_ACE_158 = 0x400;
  O2_FB_SAVED_BANK_BDF_156 = 0x400;
  O2_FB_SAVED_BANK_ACE_15A = 0x400;
  O2_LEARN_CORR_BANK_BDF_15C = 0x80;
  O2_LEARN_CORR_BANK_ACE_15D = 0x80;
  O2_LEARN_DELAY_COUNTER_168 = CAL_O2_LEARN_DELAY_821B;
  O2_LEARN_SAMPLE_COUNTER_BANK1_169 = CAL_O2_LEARN_SAMPLES_821C;
  O2_LEARN_SAMPLE_COUNTER_BANK2_16A = CAL_O2_LEARN_SAMPLES_821C;
  CALC_FUELCUT_RPM_THRESHOLD();
  UPDATE_FUELCUT_REQ_6B4();
  CALC_WARMUP_ENRICH_GAINS();
  CALC_WARMUP_ENRICH();
  INIT_AFTERSTART_ENRICH();
  INIT_ACCEL_COLD_GAIN();
  CALC_TOTAL_FUEL_CORRECTIONS();
  UPDATE_CRANK_PULSE_METHOD_69B1();
  SELECT_INJ_TIMING_PHASE_RUN();
  INJ_CH_LAST_MODE_FLAGS_64 = 0x7e;
  SET_INJ_TIMING_PHASE_START();
  INJ_REFERENCE_PHASE_16E = INJ_TIMING_PHASE_START_16D;
  if (0xb < INJ_TIMING_PHASE_START_16D) {
    INJ_REFERENCE_PHASE_16E = 0xb;
  }
  CRANK_PW_FULL_COUNTER_18B = CAL_CRANK_PW_FULL_TIME_823E;
  CALC_INJ_DEAD_TIME();
  CALC_CRANK_PULSE_WIDTH();
  CALC_FINAL_INJ_PULSE_WIDTHS();
  CALC_ASYNC_ACCEL_INTERVAL();
  CALC_START_PRIME_PW();
  CALC_ASYNC_PW_FCUT_RECOVER();
  return;
}


// ===== REINIT_FUEL_ON_STALL @ b4c8

/* If ENGINE_STALL_FLAGS_3D bit6 (engine stopped): FUEL_MODE_67=START, 64=0x7E, 65=66=0, then
   recomputes start terms (c270,c336,c2eb,c362,c412,c143,be1f) [confirmed] */

void REINIT_FUEL_ON_STALL(void)

{
  if ((ENGINE_STALL_IDLE_FLAGS_3D & 0x40) != 0) {
    ENGINE_FUEL_STATE_67 = ENGINE_FUEL_STATE_67 | 1;
    INJ_CH_LAST_MODE_FLAGS_64 = 0x7e;
    INJ_CRANK_SPLIT_LOAD_REQ_65 = 0;
    INJ_CRANK_SPLIT_ACTIVE_66 = 0;
    INIT_AFTERSTART_ENRICH();
    INIT_ACCEL_COLD_GAIN();
    CALC_ACCEL_ENRICH();
    CALC_DECEL_ENLEAN();
    DECAY_EVENT_ENRICH();
    CALC_TOTAL_FUEL_CORRECTIONS();
    CALC_FINAL_INJ_PULSE_WIDTHS();
  }
  return;
}


// ===== UPDATE_INJ_PHASE_AND_DISPATCH @ b4f2

/* Called from TIC1 ISR each engine phase step: loads start-injection count 016B from
   TBL_START_INJ_COUNT_825E[ECT] in START mode, chooses reference phase 016E (sync lost: CAL 81E3,
   start/unsynced: 016D, running: 016C), rel phase 0170=(E0-016E) mod 12, then dispatches each even
   rel phase (catch-up up to 6 steps) via DISPATCH_INJ_FOR_REL_PHASE, or all 6 channels at once
   (DISPATCH_ALL_INJ_CHANNELS) when 7C bit3 (phase sync lost); no injection in fuel-cut states
   0x02/0x08/0x10, flood-clear (start+4F.3) or test mode 2CF6=0xA5 [confirmed] */

void UPDATE_INJ_PHASE_AND_DISPATCH(void)

{
  byte bVar1;
  
  if ((ENGINE_FUEL_STATE_67 & 1) == 0) {
    if (INJ_START_EVENT_COUNT_16B != '\0') goto LAB_b517;
    INJ_CH_START_MODE_FLAGS_63 = INJ_CH_START_MODE_FLAGS_63 & 0x7f;
  }
  else {
    bVar1 = COOLANT_TEMP_B1;
    if (0xe0 < COOLANT_TEMP_B1) {
      bVar1 = 0xe0;
    }
    INJ_START_EVENT_COUNT_16B = (&TBL_START_INJ_COUNT_825E)[bVar1 >> 5];
LAB_b517:
    INJ_CH_START_MODE_FLAGS_63 = INJ_CH_START_MODE_FLAGS_63 | 0x80;
  }
  if ((DTC_FLAGS_ENGINE_7C & 8) == 0) {
    if (((ENGINE_SYNC_FLAGS_5A & 8) == 0) || ((INJ_CH_START_MODE_FLAGS_63 & 0x80) != 0)) {
      INJ_REFERENCE_PHASE_16E = INJ_TIMING_PHASE_START_16D;
    }
    else {
      INJ_REFERENCE_PHASE_16E = INJ_TIMING_PHASE_RUN_16C;
    }
  }
  else {
    INJ_REFERENCE_PHASE_16E = CAL_INJ_PHASE_SYNC_LOST_81E3;
  }
  if (0xb < INJ_REFERENCE_PHASE_16E) {
    INJ_REFERENCE_PHASE_16E = 0xb;
  }
  INJ_TARGET_REL_PHASE_170 = ENGINE_PHASE_0_11_E0 - INJ_REFERENCE_PHASE_16E;
  if (ENGINE_PHASE_0_11_E0 < INJ_REFERENCE_PHASE_16E) {
    INJ_TARGET_REL_PHASE_170 = INJ_TARGET_REL_PHASE_170 + 0xc;
  }
  if (0xb < INJ_CURRENT_REL_PHASE_16F) {
    INJ_CURRENT_REL_PHASE_16F = INJ_TARGET_REL_PHASE_170;
  }
  if ((~ENGINE_SYNC_FLAGS_5A & 8) == 0) {
    if ((~DTC_FLAGS_ENGINE_7C & 8) == 0) goto LAB_b5f2;
  }
  else if ((~SYNC_FALLBACK_STATE_6E & 0x40) == 0) {
    SYNC_FALLBACK_STATE_6E = SYNC_FALLBACK_STATE_6E | 0x80;
  }
  if ((((DTC_FLAGS_ENGINE_7C & 4) != 0) &&
      (((~DTC_FLAGS_ENGINE_7C & 0x40) != 0 || ((~DTC_FLAGS_ENGINE_7C & 8) != 0)))) ||
     (((~ENGINE_FUEL_STATE_67 & 0x10) != 0 ||
      (((((~ENGINE_FUEL_STATE_67 & 8) != 0 || ((~ENGINE_FUEL_STATE_67 & 2) != 0)) ||
        (((ENGINE_FUEL_STATE_67 & 1) != 0 &&
         (((THROTTLE_FLAGS_4F & 8) != 0 && ((DTC_FLAGS_SENSOR_7E & 4) == 0)))))) ||
       (FACTORY_TEST_MODE_2CF6 == -0x5b)))))) {
    INJ_CURRENT_REL_PHASE_16F = INJ_TARGET_REL_PHASE_170;
    goto LAB_b5f2;
  }
  if ((SYNC_FALLBACK_STATE_6E & 0x80) == 0) {
    if ((DTC_FLAGS_ENGINE_7C & 8) != 0) {
      INJ_CURRENT_REL_PHASE_16F = INJ_TARGET_REL_PHASE_170;
      if (ENGINE_PHASE_0_11_E0 == INJ_REFERENCE_PHASE_16E) {
        DISPATCH_ALL_INJ_CHANNELS();
      }
      goto LAB_b5f2;
    }
    bVar1 = INJ_TARGET_REL_PHASE_170 - INJ_CURRENT_REL_PHASE_16F;
    if (bVar1 == 0) goto LAB_b5f2;
    if (INJ_TARGET_REL_PHASE_170 < INJ_CURRENT_REL_PHASE_16F) {
      bVar1 = bVar1 + 0xc;
    }
    if (6 < bVar1) goto LAB_b5f2;
  }
  else {
    SYNC_FALLBACK_STATE_6E = SYNC_FALLBACK_STATE_6E & 0x7f;
    INJ_CURRENT_REL_PHASE_16F = INJ_TARGET_REL_PHASE_170 - 1;
    if (INJ_TARGET_REL_PHASE_170 == 0) {
      INJ_CURRENT_REL_PHASE_16F = 0xb;
    }
  }
  do {
    bVar1 = INJ_CURRENT_REL_PHASE_16F + 1;
    if (0xb < (byte)(INJ_CURRENT_REL_PHASE_16F + 1)) {
      if (0xb < INJ_TARGET_REL_PHASE_170) break;
      bVar1 = 0;
    }
    INJ_CURRENT_REL_PHASE_16F = bVar1;
    DISPATCH_INJ_FOR_REL_PHASE();
  } while (INJ_CURRENT_REL_PHASE_16F != INJ_TARGET_REL_PHASE_170);
LAB_b5f2:
  if ((~ENGINE_SYNC_FLAGS_5A & 8) == 0) {
    SYNC_FALLBACK_STATE_6E = SYNC_FALLBACK_STATE_6E & 0xbf;
  }
  else {
    SYNC_FALLBACK_STATE_6E = SYNC_FALLBACK_STATE_6E | 0x40;
  }
  return;
}


// ===== DISPATCH_INJ_FOR_REL_PHASE @ b629

/* A=rel phase 0..11; odd phases ignored; channel k=phase/2 (A..F) record at
   INJ_PHASE_CHANNEL_TABLE_B5FF+7k; sequential mode: PW=INJ_PW_FINAL_ACE_12A (k even, A/C/E) or
   INJ_PW_FINAL_BDF_12C (k odd, B/D/F) with optional per-bank cut (69.3/018C, 69.5/018D); start
   mode: either arms RTI split-pulse (65/66 bits) or schedules
   2*INJ_PW_CRANK_HALF_126+INJ_DEAD_TIME_128 directly (69 bit1) [confirmed] */

void DISPATCH_INJ_FOR_REL_PHASE(ushort param_1)

{
  byte bVar1;
  byte bVar2;
  ushort uVar3;
  short sVar4;
  
  bVar2 = (byte)(param_1 >> 8);
  if ((param_1 & 0x100) != 0) {
    return;
  }
  bVar1 = (bVar2 >> 1) + bVar2 * '\x03';
  INJ_TIMER_DELTA_TMP_2A._0_1_ = bVar2;
  if ((~ENGINE_FUEL_STATE_67 & 1) == 0) {
    if (INJ_START_EVENT_COUNT_16B == '\0') {
      INJ_CH_START_MODE_FLAGS_63 = (&DAT_b603)[bVar1] & INJ_CH_START_MODE_FLAGS_63;
      INJ_CRANK_SPLIT_ACTIVE_66 = (&DAT_b601)[bVar1] & INJ_CRANK_SPLIT_ACTIVE_66;
      if ((bVar2 >> 1 & 1) == 0) {
        if (((INJ_GROUP_MODE_FLAGS_69 & 0x20) != 0) && (INJ_EVEN_GROUP_INHIBIT_18D != '\0')) {
          return;
        }
        sVar4 = INJ_PW_FINAL_ACE_12A;
      }
      else {
        if (((INJ_GROUP_MODE_FLAGS_69 & 8) != 0) && (INJ_ODD_GROUP_INHIBIT_18C != '\0')) {
          return;
        }
        sVar4 = INJ_PW_FINAL_BDF_12C;
      }
      if (sVar4 == 0) {
        return;
      }
      (**(code **)(&DAT_b604 + bVar1))();
      return;
    }
    INJ_START_EVENT_COUNT_16B = INJ_START_EVENT_COUNT_16B + -1;
    if (INJ_START_EVENT_COUNT_16B == '\0') {
      INJ_CH_START_MODE_FLAGS_63 = INJ_CH_START_MODE_FLAGS_63 & 0x7f;
    }
  }
  INJ_CH_START_MODE_FLAGS_63 = (&DAT_b602)[bVar1] | INJ_CH_START_MODE_FLAGS_63;
  if ((~INJ_GROUP_MODE_FLAGS_69 & 2) == 0) {
    INJ_CRANK_SPLIT_LOAD_REQ_65 =
         (byte)((ushort)*(undefined2 *)(&INJ_PHASE_CHANNEL_TABLE_B5FF + bVar1) >> 8) |
         INJ_CRANK_SPLIT_LOAD_REQ_65;
    INJ_CRANK_SPLIT_ACTIVE_66 =
         (byte)*(undefined2 *)(&INJ_PHASE_CHANNEL_TABLE_B5FF + bVar1) | INJ_CRANK_SPLIT_ACTIVE_66;
  }
  else {
    INJ_CRANK_SPLIT_ACTIVE_66 = (&DAT_b601)[bVar1] & INJ_CRANK_SPLIT_ACTIVE_66;
    uVar3 = INJ_PW_CRANK_HALF_126 << 1;
    if (INJ_PW_CRANK_HALF_126 < 0) {
      uVar3 = 0xffff;
    }
    sVar4 = uVar3 + INJ_DEAD_TIME_128;
    if (CARRY2(uVar3,INJ_DEAD_TIME_128)) {
      sVar4 = -1;
    }
    (**(code **)(&DAT_b604 + bVar1))(sVar4);
  }
  return;
}


// ===== DISPATCH_ALL_INJ_CHANNELS @ b6dd

/* Same logic as DISPATCH_INJ_FOR_REL_PHASE but loops over all 6 records of
   INJ_ALL_CHANNEL_TABLE_B6B3 (simultaneous injection of A..F, used once per 720deg when phase sync
   is lost 7C bit3) [confirmed] */

void DISPATCH_ALL_INJ_CHANNELS(void)

{
  byte bVar1;
  ushort uVar2;
  ushort uVar3;
  short sVar4;
  
  uVar2 = 0;
  do {
    if ((~ENGINE_FUEL_STATE_67 & 1) == 0) {
      if (INJ_START_EVENT_COUNT_16B != '\0') {
        INJ_START_EVENT_COUNT_16B = INJ_START_EVENT_COUNT_16B + -1;
        if (INJ_START_EVENT_COUNT_16B == '\0') {
          INJ_CH_START_MODE_FLAGS_63 = INJ_CH_START_MODE_FLAGS_63 & 0x7f;
        }
        goto LAB_b726;
      }
      INJ_CH_START_MODE_FLAGS_63 = (&DAT_b6b7)[uVar2] & INJ_CH_START_MODE_FLAGS_63;
      INJ_CRANK_SPLIT_ACTIVE_66 = (&DAT_b6b5)[uVar2] & INJ_CRANK_SPLIT_ACTIVE_66;
      if ((uVar2 & 1) == 0) {
        if (((INJ_GROUP_MODE_FLAGS_69 & 0x20) == 0) || (INJ_EVEN_GROUP_INHIBIT_18D == '\0')) {
          sVar4 = INJ_PW_FINAL_ACE_12A;
          goto LAB_b715;
        }
      }
      else if (((INJ_GROUP_MODE_FLAGS_69 & 8) == 0) || (INJ_ODD_GROUP_INHIBIT_18C == '\0')) {
        sVar4 = INJ_PW_FINAL_BDF_12C;
LAB_b715:
        if (sVar4 != 0) {
          (**(code **)((short)&DAT_b6b8 + uVar2))();
        }
      }
    }
    else {
LAB_b726:
      INJ_CH_START_MODE_FLAGS_63 = (&DAT_b6b6)[uVar2] | INJ_CH_START_MODE_FLAGS_63;
      if ((~INJ_GROUP_MODE_FLAGS_69 & 2) == 0) {
        INJ_CRANK_SPLIT_LOAD_REQ_65 =
             (byte)((ushort)*(undefined2 *)(&INJ_ALL_CHANNEL_TABLE_B6B3 + uVar2) >> 8) |
             INJ_CRANK_SPLIT_LOAD_REQ_65;
        INJ_CRANK_SPLIT_ACTIVE_66 =
             (byte)*(undefined2 *)(&INJ_ALL_CHANNEL_TABLE_B6B3 + uVar2) | INJ_CRANK_SPLIT_ACTIVE_66;
      }
      else {
        INJ_CRANK_SPLIT_ACTIVE_66 = (&DAT_b6b5)[uVar2] & INJ_CRANK_SPLIT_ACTIVE_66;
        uVar3 = INJ_PW_CRANK_HALF_126 << 1;
        if (INJ_PW_CRANK_HALF_126 < 0) {
          uVar3 = 0xffff;
        }
        sVar4 = uVar3 + INJ_DEAD_TIME_128;
        if (CARRY2(uVar3,INJ_DEAD_TIME_128)) {
          sVar4 = -1;
        }
        (**(code **)((short)&DAT_b6b8 + uVar2))(sVar4);
      }
    }
    bVar1 = (char)uVar2 + 7;
    uVar2 = (ushort)bVar1;
    if (0x29 < bVar1) {
      return;
    }
  } while( true );
}


// ===== UPDATE_CRANK_SPLIT_PULSES_RTI @ b792

/* RTI ISR: for each channel record in INJ_CRANK_SPLIT_TABLE_B762 (8 bytes): on load request (65
   bit) copies INJ_PW_CRANK_HALF_126 into remaining word, then every CAL 823D(=3) RTI ticks issues a
   chunk of max CAL 823B(=2000) -> pulse 2*chunk+INJ_DEAD_TIME_128 via the channel SCHEDULE handler
   (long cranking pulse split into pieces); skipped above RPM band 38.0 when nothing armed
   [confirmed] */

void UPDATE_CRANK_SPLIT_PULSES_RTI(void)

{
  undefined1 *puVar1;
  byte *pbVar2;
  byte bVar3;
  ushort uVar5;
  ushort uVar4;
  short sVar6;
  byte *pbVar7;
  
  if (((SYS_FLAGS_38 & 1) != 0) && (INJ_CRANK_SPLIT_ACTIVE_66 == 0)) {
    return;
  }
  pbVar7 = &INJ_CRANK_SPLIT_TABLE_B762;
  do {
    if ((*pbVar7 & INJ_CRANK_SPLIT_LOAD_REQ_65) == 0) {
      if ((pbVar7[1] & INJ_CRANK_SPLIT_ACTIVE_66) != 0) goto LAB_b7c6;
      puVar1 = *(undefined1 **)(pbVar7 + 2);
      *puVar1 = 0;
      *(undefined2 *)(puVar1 + 1) = 0;
    }
    else {
      INJ_CRANK_SPLIT_LOAD_REQ_65 = ~*pbVar7 & INJ_CRANK_SPLIT_LOAD_REQ_65;
      **(undefined2 **)(pbVar7 + 4) = INJ_PW_CRANK_HALF_126;
LAB_b7c6:
      pbVar2 = *(byte **)(pbVar7 + 2);
      bVar3 = *pbVar2;
      if (bVar3 != 0) {
        if (CAL_CRANK_SPLIT_INTERVAL_823D < bVar3) {
          bVar3 = 0;
        }
        else {
          bVar3 = bVar3 - 1;
        }
      }
      *pbVar2 = bVar3;
      if ((bVar3 == 0) && (uVar5 = *(ushort *)(pbVar2 + 1), uVar5 != 0)) {
        *pbVar2 = CAL_CRANK_SPLIT_INTERVAL_823D;
        if (uVar5 < CAL_CRANK_SPLIT_CHUNK_823B || uVar5 - CAL_CRANK_SPLIT_CHUNK_823B == 0) {
          uVar5 = *(ushort *)(pbVar2 + 1);
          pbVar2[1] = 0;
          pbVar2[2] = 0;
        }
        else {
          *(ushort *)(pbVar2 + 1) = uVar5 - CAL_CRANK_SPLIT_CHUNK_823B;
          uVar5 = CAL_CRANK_SPLIT_CHUNK_823B;
        }
        uVar4 = uVar5 << 1;
        if ((short)uVar5 < 0) {
          uVar4 = 0xffff;
        }
        sVar6 = uVar4 + INJ_DEAD_TIME_128;
        if (CARRY2(uVar4,INJ_DEAD_TIME_128)) {
          sVar6 = -1;
        }
        (**(code **)(pbVar7 + 6))(sVar6);
      }
    }
    pbVar7 = pbVar7 + 8;
    if (&UNK_b791 < pbVar7) {
      return;
    }
  } while( true );
}


// ===== UPDATE_CRANK_PULSE_METHOD_69B1 @ b824

/* Selects cranking pulse method: INJ_GROUP_MODE_FLAGS_69 bit1 = 48 bit5 when below RPM band (38.0
   clear) and (stalled or start flag 55.0 rising); bit1 set => direct 2*126+128 pulse, clear => RTI
   split pulses; mirrors 55.0 into 6A bit7 [strong] */

void UPDATE_CRANK_PULSE_METHOD_69B1(void)

{
  if (((~SYS_FLAGS_38 & 1) == 0) &&
     (((~ENGINE_STALL_IDLE_FLAGS_3D & 0x40) != 0 ||
      (((~OUTPUT_STATE_FLAGS_6A & 0x80) == 0 && ((SWITCH_INPUTS_55 & 1) != 0)))))) {
    if ((COOLANT_FLAGS_48 & 0x20) == 0) {
      INJ_GROUP_MODE_FLAGS_69 = INJ_GROUP_MODE_FLAGS_69 & 0xfd;
    }
    else {
      INJ_GROUP_MODE_FLAGS_69 = INJ_GROUP_MODE_FLAGS_69 | 2;
    }
  }
  if ((SWITCH_INPUTS_55 & 1) == 0) {
    OUTPUT_STATE_FLAGS_6A = OUTPUT_STATE_FLAGS_6A & 0x7f;
  }
  else {
    OUTPUT_STATE_FLAGS_6A = OUTPUT_STATE_FLAGS_6A | 0x80;
  }
  return;
}


// ===== SCHEDULE_INJ_CH_A_HC11_TOC4 @ b84d

/* WARNING: Removing unreachable block (RAM,0xb895) */
/* Channel A pulse on HC11 OC4/PA4 (active low): D=pulse width ticks (<0x0F => no pulse);
   TCTL1.OL4=0, TOC4=TCNT+6 (pin goes low = injector on), if pulse still running (PA4 low and same
   mode 63/64 bit1) adds remaining time (NEXT_TOC4_TIME_183-TOC4); then OL4=1, TOC4=start+width (pin
   goes high = off), stores end in 0183, copies 63 bit1 to 64 [confirmed] */

void SCHEDULE_INJ_CH_A_HC11_TOC4(ushort param_1)

{
  short sVar1;
  byte bVar2;
  ushort uVar3;
  ushort uVar4;
  
  if (0xe < param_1) {
    PORTA_SNAPSHOT_2C = HC11_PORTA_1000;
    bVar2 = HC11_TCTL1_1020;
    HC11_TCTL1_1020 = bVar2 & 0xfb;
    sVar1 = HC11_TCNT_100E;
    HC11_TOC4_101C = sVar1 + 6;
    uVar4 = param_1;
    if ((((INJ_CH_START_MODE_FLAGS_63 ^ INJ_CH_LAST_MODE_FLAGS_64) & 2) == 0) &&
       ((~PORTA_SNAPSHOT_2C & 0x10) == 0)) {
      sVar1 = HC11_TOC4_101C;
      uVar3 = NEXT_TOC4_TIME_183 - sVar1;
      if ((char)(uVar3 >> 8) == -1) {
        uVar3 = 0;
      }
      uVar4 = uVar3 + param_1;
      if (CARRY2(uVar3,param_1)) {
        uVar4 = 0xffff;
      }
    }
    sVar1 = HC11_TOC4_101C;
    NEXT_TOC4_TIME_183 = uVar4 + sVar1;
    bVar2 = HC11_TCTL1_1020;
    HC11_TCTL1_1020 = bVar2 | 4;
    HC11_TOC4_101C = NEXT_TOC4_TIME_183;
    INJ_TIMER_DELTA_TMP_2A = param_1;
    if ((INJ_CH_START_MODE_FLAGS_63 & 2) == 0) {
      INJ_CH_LAST_MODE_FLAGS_64 = INJ_CH_LAST_MODE_FLAGS_64 & 0xfd;
    }
    else {
      INJ_CH_LAST_MODE_FLAGS_64 = INJ_CH_LAST_MODE_FLAGS_64 | 2;
    }
  }
  return;
}


// ===== SCHEDULE_INJ_CH_B_PTM1 @ b8b4

/* WARNING: Removing unreachable block (RAM,0xb8f1) */
/* Channel B pulse on IC7 PTM timer 1 (single-shot, O1 -> IC701:4): writes D to T1 latch (restarts
   one-shot, length D+1 PTM clocks); if T1 still counting (status bit0 clear and count>0x0B) and
   same mode (63/64 bit2) adds remaining count; mirrors 63 bit2 to 64 [confirmed] */

ushort SCHEDULE_INJ_CH_B_PTM1(ushort param_1)

{
  byte bVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar3 = param_1;
  if (0xe < param_1) {
    if ((((INJ_CH_START_MODE_FLAGS_63 ^ INJ_CH_LAST_MODE_FLAGS_64) & 4) == 0) &&
       (bVar1 = IC7_PTM_STATUS_CTRL2, (~bVar1 & 1) == 0)) {
      uVar2 = IC7_PTM_T1_MSB;
      if ((uVar2 < 0xc) || (bVar1 = IC7_PTM_STATUS_CTRL2, (bVar1 & 1) != 0)) {
        uVar2 = 0;
      }
      uVar3 = uVar2 + param_1;
      if (CARRY2(uVar2,param_1)) {
        uVar3 = 0xffff;
      }
    }
    IC7_PTM_T1_MSB = uVar3;
    INJ_TIMER_DELTA_TMP_2A = param_1;
    if ((INJ_CH_START_MODE_FLAGS_63 & 4) == 0) {
      INJ_CH_LAST_MODE_FLAGS_64 = INJ_CH_LAST_MODE_FLAGS_64 & 0xfb;
    }
    else {
      INJ_CH_LAST_MODE_FLAGS_64 = INJ_CH_LAST_MODE_FLAGS_64 | 4;
    }
  }
  return uVar3;
}


// ===== SCHEDULE_INJ_CH_C_HC11_TOC3 @ b904

/* WARNING: Removing unreachable block (RAM,0xb94c) */
/* Channel C pulse on HC11 OC3/PA5 (active low): same algorithm as channel A with TCTL1.OL3 (0x10),
   TOC3, PORTA bit5, end time NEXT_TOC3_TIME_185, mode bit 0x08 [confirmed] */

void SCHEDULE_INJ_CH_C_HC11_TOC3(ushort param_1)

{
  short sVar1;
  byte bVar2;
  ushort uVar3;
  ushort uVar4;
  
  if (0xe < param_1) {
    PORTA_SNAPSHOT_2C = HC11_PORTA_1000;
    bVar2 = HC11_TCTL1_1020;
    HC11_TCTL1_1020 = bVar2 & 0xef;
    sVar1 = HC11_TCNT_100E;
    HC11_TOC3_101A = sVar1 + 6;
    uVar4 = param_1;
    if ((((INJ_CH_START_MODE_FLAGS_63 ^ INJ_CH_LAST_MODE_FLAGS_64) & 8) == 0) &&
       ((~PORTA_SNAPSHOT_2C & 0x20) == 0)) {
      sVar1 = HC11_TOC3_101A;
      uVar3 = NEXT_TOC3_TIME_185 - sVar1;
      if ((char)(uVar3 >> 8) == -1) {
        uVar3 = 0;
      }
      uVar4 = uVar3 + param_1;
      if (CARRY2(uVar3,param_1)) {
        uVar4 = 0xffff;
      }
    }
    sVar1 = HC11_TOC3_101A;
    NEXT_TOC3_TIME_185 = uVar4 + sVar1;
    bVar2 = HC11_TCTL1_1020;
    HC11_TCTL1_1020 = bVar2 | 0x10;
    HC11_TOC3_101A = NEXT_TOC3_TIME_185;
    INJ_TIMER_DELTA_TMP_2A = param_1;
    if ((INJ_CH_START_MODE_FLAGS_63 & 8) == 0) {
      INJ_CH_LAST_MODE_FLAGS_64 = INJ_CH_LAST_MODE_FLAGS_64 & 0xf7;
    }
    else {
      INJ_CH_LAST_MODE_FLAGS_64 = INJ_CH_LAST_MODE_FLAGS_64 | 8;
    }
  }
  return;
}


// ===== SCHEDULE_INJ_CH_D_PTM2 @ b96b

/* WARNING: Removing unreachable block (RAM,0xb9a8) */
/* Channel D pulse on IC7 PTM timer 2 (O2 -> IC701:5): same as channel B with status bit1, T2 at
   $2004, mode bit 0x10 [confirmed] */

ushort SCHEDULE_INJ_CH_D_PTM2(ushort param_1)

{
  byte bVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar3 = param_1;
  if (0xe < param_1) {
    if ((((INJ_CH_START_MODE_FLAGS_63 ^ INJ_CH_LAST_MODE_FLAGS_64) & 0x10) == 0) &&
       (bVar1 = IC7_PTM_STATUS_CTRL2, (~bVar1 & 2) == 0)) {
      uVar2 = IC7_PTM_T2_MSB;
      if ((uVar2 < 0xc) || (bVar1 = IC7_PTM_STATUS_CTRL2, (bVar1 & 2) != 0)) {
        uVar2 = 0;
      }
      uVar3 = uVar2 + param_1;
      if (CARRY2(uVar2,param_1)) {
        uVar3 = 0xffff;
      }
    }
    IC7_PTM_T2_MSB = uVar3;
    INJ_TIMER_DELTA_TMP_2A = param_1;
    if ((INJ_CH_START_MODE_FLAGS_63 & 0x10) == 0) {
      INJ_CH_LAST_MODE_FLAGS_64 = INJ_CH_LAST_MODE_FLAGS_64 & 0xef;
    }
    else {
      INJ_CH_LAST_MODE_FLAGS_64 = INJ_CH_LAST_MODE_FLAGS_64 | 0x10;
    }
  }
  return uVar3;
}


// ===== SCHEDULE_INJ_CH_E_HC11_TOC2 @ b9bb

/* WARNING: Removing unreachable block (RAM,0xba03) */
/* Channel E pulse on HC11 OC2/PA6 (active low): same algorithm as channel A with TCTL1.OL2 (0x40),
   TOC2, PORTA bit6, end time NEXT_TOC2_TIME_187, mode bit 0x20 [confirmed] */

void SCHEDULE_INJ_CH_E_HC11_TOC2(ushort param_1)

{
  short sVar1;
  byte bVar2;
  ushort uVar3;
  ushort uVar4;
  
  if (0xe < param_1) {
    PORTA_SNAPSHOT_2C = HC11_PORTA_1000;
    bVar2 = HC11_TCTL1_1020;
    HC11_TCTL1_1020 = bVar2 & 0xbf;
    sVar1 = HC11_TCNT_100E;
    HC11_TOC2_1018 = sVar1 + 6;
    uVar4 = param_1;
    if ((((INJ_CH_START_MODE_FLAGS_63 ^ INJ_CH_LAST_MODE_FLAGS_64) & 0x20) == 0) &&
       ((~PORTA_SNAPSHOT_2C & 0x40) == 0)) {
      sVar1 = HC11_TOC2_1018;
      uVar3 = NEXT_TOC2_TIME_187 - sVar1;
      if ((char)(uVar3 >> 8) == -1) {
        uVar3 = 0;
      }
      uVar4 = uVar3 + param_1;
      if (CARRY2(uVar3,param_1)) {
        uVar4 = 0xffff;
      }
    }
    sVar1 = HC11_TOC2_1018;
    NEXT_TOC2_TIME_187 = uVar4 + sVar1;
    bVar2 = HC11_TCTL1_1020;
    HC11_TCTL1_1020 = bVar2 | 0x40;
    HC11_TOC2_1018 = NEXT_TOC2_TIME_187;
    INJ_TIMER_DELTA_TMP_2A = param_1;
    if ((INJ_CH_START_MODE_FLAGS_63 & 0x20) == 0) {
      INJ_CH_LAST_MODE_FLAGS_64 = INJ_CH_LAST_MODE_FLAGS_64 & 0xdf;
    }
    else {
      INJ_CH_LAST_MODE_FLAGS_64 = INJ_CH_LAST_MODE_FLAGS_64 | 0x20;
    }
  }
  return;
}


// ===== SCHEDULE_INJ_CH_F_PTM3 @ ba22

/* WARNING: Removing unreachable block (RAM,0xba5f) */
/* Channel F pulse on IC7 PTM timer 3 (O3 -> IC701:6): same as channel B with status bit2, T3 at
   $2006, mode bit 0x40 [confirmed] */

ushort SCHEDULE_INJ_CH_F_PTM3(ushort param_1)

{
  byte bVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar3 = param_1;
  if (0xe < param_1) {
    if ((((INJ_CH_START_MODE_FLAGS_63 ^ INJ_CH_LAST_MODE_FLAGS_64) & 0x40) == 0) &&
       (bVar1 = IC7_PTM_STATUS_CTRL2, (~bVar1 & 4) == 0)) {
      uVar2 = IC7_PTM_T3_MSB;
      if ((uVar2 < 0xc) || (bVar1 = IC7_PTM_STATUS_CTRL2, (bVar1 & 4) != 0)) {
        uVar2 = 0;
      }
      uVar3 = uVar2 + param_1;
      if (CARRY2(uVar2,param_1)) {
        uVar3 = 0xffff;
      }
    }
    IC7_PTM_T3_MSB = uVar3;
    INJ_TIMER_DELTA_TMP_2A = param_1;
    if ((INJ_CH_START_MODE_FLAGS_63 & 0x40) == 0) {
      INJ_CH_LAST_MODE_FLAGS_64 = INJ_CH_LAST_MODE_FLAGS_64 & 0xbf;
    }
    else {
      INJ_CH_LAST_MODE_FLAGS_64 = INJ_CH_LAST_MODE_FLAGS_64 | 0x40;
    }
  }
  return uVar3;
}


// ===== SELECT_INJ_TIMING_PHASE_RUN @ ba72

/* Selects running injection reference phase INJ_TIMING_PHASE_RUN_16C from CAL 81E4..81EB (0..11
   phase steps) depending on flags 4F.0, 48.7, 74.5 and 40 bits3..6 [confirmed] */

void SELECT_INJ_TIMING_PHASE_RUN(void)

{
  if ((~THROTTLE_FLAGS_4F & 1) == 0) {
    if ((COOLANT_FLAGS_48 & 0x80) == 0) {
      INJ_TIMING_PHASE_RUN_16C = CAL_INJ_PHASE_RUN_COLD_81E5;
    }
    else {
      INJ_TIMING_PHASE_RUN_16C = CAL_INJ_PHASE_RUN_IDLE_81E6;
      if ((~ISC_MODE_FLAGS_74 & 0x20) == 0) {
        INJ_TIMING_PHASE_RUN_16C = CAL_INJ_PHASE_RUN_81E4;
      }
    }
  }
  else {
    INJ_TIMING_PHASE_RUN_16C = CAL_INJ_PHASE_WOT_LOW_81E7;
    if (((((RPM_FLAGS_40 & 8) != 0) &&
         (INJ_TIMING_PHASE_RUN_16C = CAL_INJ_PHASE_WOT_2750_81E8, (RPM_FLAGS_40 & 0x10) != 0)) &&
        (INJ_TIMING_PHASE_RUN_16C = CAL_INJ_PHASE_WOT_3750_81E9, (RPM_FLAGS_40 & 0x20) != 0)) &&
       (INJ_TIMING_PHASE_RUN_16C = CAL_INJ_PHASE_WOT_4750_81EA, (RPM_FLAGS_40 & 0x40) != 0)) {
      INJ_TIMING_PHASE_RUN_16C = CAL_INJ_PHASE_WOT_5750_81EB;
    }
  }
  return;
}


// ===== SET_INJ_TIMING_PHASE_START @ baae

/* INJ_TIMING_PHASE_START_16D = CAL 824A (start/unsynchronised injection reference phase, =1)
   [confirmed] */

void SET_INJ_TIMING_PHASE_START(void)

{
  INJ_TIMING_PHASE_START_16D = CAL_INJ_PHASE_START_824A;
  return;
}


// ===== UPDATE_PRIME_PULSE_REQUEST @ bab5

/* Edge detector on flag 58.5: 6B bit5 = previous 58.5, 6B bit6 = rising edge request (consumed by
   ASYNC_INJ_PRIME_PULSE), 6B bit7 = 57.7 && 48.6 && rising 58.5 (cleared when 57.7 clear) [strong]
    */

void UPDATE_PRIME_PULSE_REQUEST(void)

{
  if ((ENGINE_THROTTLE_STATE_FLAGS_57 & 0x80) == 0) {
    OUTPUT_REQUEST_FLAGS_6B = OUTPUT_REQUEST_FLAGS_6B & 0x7f;
  }
  else if ((((COOLANT_FLAGS_48 & 0x40) != 0) && ((ENGINE_STATE_FLAGS_58 & 0x20) != 0)) &&
          ((~OUTPUT_REQUEST_FLAGS_6B & 0x20) == 0)) {
    OUTPUT_REQUEST_FLAGS_6B = OUTPUT_REQUEST_FLAGS_6B | 0x80;
  }
  if ((~ENGINE_STATE_FLAGS_58 & 0x20) == 0) {
    OUTPUT_REQUEST_FLAGS_6B = OUTPUT_REQUEST_FLAGS_6B & 0xdf;
  }
  else if ((~OUTPUT_REQUEST_FLAGS_6B & 0x20) == 0) {
    OUTPUT_REQUEST_FLAGS_6B = OUTPUT_REQUEST_FLAGS_6B | 0x60;
  }
  return;
}


// ===== ASYNC_INJ_PRIME_PULSE @ bae1

/* All-injector asynchronous pulse of fixed width CAL_PRIME_PULSE_PW_8239 (0x08CA ticks) on 6B bit6
   request when 48.6 and 57.7 set and not in decel fuel cut (67 bit4); always clears 6B bit6.
   Renamed from MAYBE_SCHEDULE_ALL_TIMED_OUTPUTS_FIXED (it is an injector pulse) [strong] */

void ASYNC_INJ_PRIME_PULSE(void)

{
  if (((((COOLANT_FLAGS_48 & 0x40) != 0) && ((ENGINE_THROTTLE_STATE_FLAGS_57 & 0x80) != 0)) &&
      ((~ENGINE_FUEL_STATE_67 & 0x10) == 0)) && ((OUTPUT_REQUEST_FLAGS_6B & 0x40) != 0)) {
    SCHEDULE_ALL_INJECTOR_TIMERS(CAL_PRIME_PULSE_PW_8239);
  }
  OUTPUT_REQUEST_FLAGS_6B = OUTPUT_REQUEST_FLAGS_6B & 0xbf;
  return;
}


// ===== CALC_FUELCUT_RPM_THRESHOLD @ bafc

/* Selects fuel-cut RPM threshold FUEL_CUT_RPM_HI_19C from FB/FC/FD/FE (or 8068/8069+FB when 7A.7),
   minus hysteresis 8065..8067 -> FUEL_CUT_RPM_LO_19D; sets 68 bit1 when (ENGINE_SPEED_DE<<3)>>8 >=
   19C (or >=19D while already in decel cut) [strong] */

void CALC_FUELCUT_RPM_THRESHOLD(void)

{
  byte bVar1;
  byte extraout_A;
  
  if ((STATE_FLAGS_7A & 0x80) == 0) {
    if (((~MODE_FLAGS_53 & 8) == 0) &&
       (((ENGINE_STATE_FLAGS_58 & 0x40) == 0 || ((OUTPUT_REQUEST_FLAGS_6B & 0x80) != 0)))) {
      FUEL_CUT_RPM_HI_19C = FUEL_CUT_RPM_MIN_FE;
    }
    else if (((MODE_FLAGS_53 & 1) == 0) || ((ENGINE_STATE_FLAGS_58 & 0x80) == 0)) {
      if (((ENGINE_STATE_FLAGS_58 & 8) == 0) || ((ENGINE_STATE_FLAGS_58 & 0x40) == 0)) {
        FUEL_CUT_RPM_HI_19C = FUEL_CUT_RPM_FB;
      }
      else {
        FUEL_CUT_RPM_HI_19C = FUEL_CUT_RPM_ALT2_FD;
      }
    }
    else {
      FUEL_CUT_RPM_HI_19C = FUEL_CUT_RPM_ALT1_FC;
    }
  }
  else {
    bVar1 = CAL_FUELCUT_RPM_AC_ADD_53_8068;
    if ((~MODE_FLAGS_53 & 8) == 0) {
      bVar1 = CAL_FUELCUT_RPM_AC_ADD_8069;
    }
    FUEL_CUT_RPM_HI_19C = bVar1 + FUEL_CUT_RPM_FB;
    if (CARRY1(bVar1,FUEL_CUT_RPM_FB)) {
      FUEL_CUT_RPM_HI_19C = 0xff;
    }
  }
  bVar1 = CAL_FUELCUT_HYST_8067;
  if (((((MODE_FLAGS_53 & 8) != 0) &&
       (bVar1 = CAL_FUELCUT_HYST_53_8065, (~STATE_FLAGS_7A & 0x80) == 0)) &&
      ((MODE_FLAGS_53 & 1) != 0)) && ((ENGINE_STATE_FLAGS_58 & 0x80) != 0)) {
    bVar1 = CAL_FUELCUT_HYST_53_ALT_8066;
  }
  FUEL_CUT_RPM_LO_19D = FUEL_CUT_RPM_HI_19C - bVar1;
  if (FUEL_CUT_RPM_HI_19C < bVar1) {
    FUEL_CUT_RPM_LO_19D = 0;
  }
  LIB_ASLD3_SAT16();
  if ((extraout_A < FUEL_CUT_RPM_HI_19C) &&
     ((extraout_A < FUEL_CUT_RPM_LO_19D || ((ENGINE_FUEL_STATE_67 & 0x10) == 0)))) {
    FUEL_CUT_COND_FLAGS_68 = FUEL_CUT_COND_FLAGS_68 & 0xfd;
  }
  else {
    FUEL_CUT_COND_FLAGS_68 = FUEL_CUT_COND_FLAGS_68 | 2;
  }
  return;
}


// ===== UPDATE_FUEL_MODE_67 @ bb7e

/* Fuel state machine, writes one-hot FUEL_MODE_67: 0x01 start/stalled, 0x02 and 0x08 fuel-cut
   states (3F/6B.4/4E and 52.0/3F.1/5E.1 conditions), 0x10 decel fuel cut (68.1 rpm above threshold
   & 68.2 & delays 0189/0190 expired), 0x20/0x40 open-loop states, 0x80 normal (closed-loop O2
   feedback enabled); also maintains 68 bit2 and 69 bit6 and reloads delay counters [strong] */

void UPDATE_FUEL_MODE_67(void)

{
  byte bVar1;
  char cVar2;
  byte extraout_A;
  
  cVar2 = '\0';
  if ((((~ENGINE_FUEL_STATE_67 & 0x10) != 0) || ((~ENGINE_FUEL_STATE_67 & 0x20) != 0)) ||
     (cVar2 = CAL_DECELCUT_DASHPOT_DELAY_81EC, CAL_DASHPOT_FUEL_DELAY_THRESH_8A65 < ISC_DASHPOT_2C91
     )) {
    FUEL_STATE_DELAY_18A = cVar2;
  }
  cVar2 = '\0';
  if ((((~RPM_FLAGS_43 & 0x20) == 0) && ((~THROTTLE_FLAGS_4F & 1) == 0)) &&
     (((LOAD_FLAGS_4C & 1) == 0 ||
      ((((OUTPUT_REQUEST_FLAGS_6B & 2) != 0 && ((RPM_FLAGS_44 & 1) != 0)) &&
       ((~RPM_FLAGS_44 & 2) == 0)))))) {
    if (((~RPM_FLAGS_43 & 0x20) == 0) && ((~LOAD_FLAGS_4C & 8) == 0)) {
      cVar2 = CAL_POWER_ENRICH_DELAY_821F;
      goto LAB_bbb9;
    }
  }
  else {
LAB_bbb9:
    DAT_018f = cVar2;
  }
  if ((ENGINE_FUEL_STATE_67 & 1) != 0) {
    DAT_018e = CAL_COLD_REVLIMIT_FAULT_TIME_8241;
  }
  if ((((ENGINE_STATE_FLAGS_58 & 0x40) != 0) && ((~INJ_GROUP_MODE_FLAGS_69 & 0x40) == 0)) &&
     (LIB_ASLD3_SAT16(), FUEL_CUT_RPM_FB <= extraout_A)) {
    DECELCUT_DELAY_190 = CAL_DECELCUT_BLOCK_TIME_81ED;
  }
  if ((~ENGINE_STATE_FLAGS_58 & 0x40) == 0) {
    INJ_GROUP_MODE_FLAGS_69 = INJ_GROUP_MODE_FLAGS_69 & 0xbf;
  }
  else {
    INJ_GROUP_MODE_FLAGS_69 = INJ_GROUP_MODE_FLAGS_69 | 0x40;
  }
  if ((ENGINE_FUEL_STATE_67 & 1) != 0) {
    POSTSTART_DELAY_189 = CAL_POSTSTART_DELAY_8240;
  }
  if ((OUTPUT_INHIBIT_COUNTER_19B == '\0') || ((~RPM_FLAGS_47 & 0x10) != 0)) {
    if (((~ENGINE_STATE_FLAGS_58 & 0x80) != 0) || ((~ENGINE_STATE_FLAGS_58 & 0x40) != 0)) {
      if ((((~LOAD_FLAGS_4C & 0x10) != 0) || (DAT_019f != '\0')) &&
         ((((ENGINE_THROTTLE_STATE_FLAGS_57 & 0x80) == 0 || (FUEL_STATE_DELAY_18A != '\0')) ||
          (((((((MODE_FLAGS_53 & 8) != 0 && ((~STATE_FLAGS_7A & 0x80) == 0)) &&
              ((~MODE_FLAGS_53 & 0x10) == 0)) &&
             (((~MODE_FLAGS_53 & 0x40) == 0 && ((~MODE_FLAGS_53 & 2) == 0)))) &&
            ((RPM_IDLE_FLAGS_42 & 1) != 0)) &&
           (((~RPM_FLAGS_44 & 0x10) == 0 && ((~LOAD_FLAGS_4D & 2) != 0)))))))) goto LAB_bc47;
      goto LAB_bc42;
    }
    if ((ENGINE_THROTTLE_STATE_FLAGS_57 & 0x40) != 0) goto LAB_bc42;
LAB_bc47:
    FUEL_CUT_COND_FLAGS_68 = FUEL_CUT_COND_FLAGS_68 & 0xfb;
  }
  else {
    if ((ENGINE_STATE_FLAGS_58 & 2) == 0) goto LAB_bc47;
LAB_bc42:
    FUEL_CUT_COND_FLAGS_68 = FUEL_CUT_COND_FLAGS_68 | 4;
  }
  if (((~ENGINE_STALL_IDLE_FLAGS_3D & 0x40) != 0) ||
     (((SWITCH_INPUTS_55 & 1) != 0 && ((~RPM_FLAGS_43 & 0x10) == 0)))) {
    ENGINE_FUEL_STATE_67 = 1;
    return;
  }
  if ((~REV_LIMIT_FLAGS_3F & 1) == 0) {
    if ((OUTPUT_REQUEST_FLAGS_6B & 0x10) != 0) {
      if ((STATE_FLAGS_7A & 0x80) == 0) {
        bVar1 = AIRFLOW_FLAGS_4E & 2;
      }
      else {
        bVar1 = ~AIRFLOW_FLAGS_4E & 0x10;
      }
      if (bVar1 != 0) goto LAB_bc70;
    }
    if ((((VEHICLE_SPEED_FLAGS_52 & 1) != 0) && ((REV_LIMIT_FLAGS_3F & 2) != 0)) &&
       ((VARIANT_CODE_STRAPS_5E & 2) != 0)) {
      ENGINE_FUEL_STATE_67 = 8;
      return;
    }
    if (((POSTSTART_DELAY_189 != '\0') || ((FUEL_CUT_COND_FLAGS_68 & 4) == 0)) ||
       (((FUEL_CUT_COND_FLAGS_68 & 2) == 0 ||
        ((DECELCUT_DELAY_190 != '\0' || ((~DTC_FLAGS_ENGINE_7C & 0x80) != 0)))))) {
      if (((FUEL_CUT_COND_FLAGS_68 & 4) != 0) &&
         (((((ENGINE_STATE_FLAGS_58 & 0x80) != 0 && ((COOLANT_FLAGS_48 & 8) != 0)) &&
           (AFTERSTART_ENRICH_13F == 0)) &&
          (((ENGINE_THROTTLE_STATE_FLAGS_57 & 0x80) == 0 || (POSTSTART_DELAY_189 == '\0')))))) {
        ENGINE_FUEL_STATE_67 = 0x20;
        return;
      }
      if (((((LOAD_FLAGS_4C & 1) == 0) || (DAT_018f != '\0')) &&
          (((~THROTTLE_FLAGS_4F & 1) == 0 && ((RPM_FLAGS_43 & 0x20) == 0)))) ||
         (((ENGINE_THROTTLE_STATE_FLAGS_57 & 0x80) != 0 && (POSTSTART_DELAY_189 != '\0')))) {
        ENGINE_FUEL_STATE_67 = 0x80;
        return;
      }
      ENGINE_FUEL_STATE_67 = 0x40;
      return;
    }
    ENGINE_FUEL_STATE_67 = 0x10;
  }
  else {
LAB_bc70:
    ENGINE_FUEL_STATE_67 = 2;
  }
  return;
}


// ===== UPDATE_FUEL_DELAY_18A_19F @ bcdf

/* Decrements FUEL_STATE_DELAY_18A while 2C91<=CAL 8A65; reloads 019F from CAL 8247 when 4C.4 else
   decrements [confirmed] */

void UPDATE_FUEL_DELAY_18A_19F(void)

{
  char cVar1;
  
  if ((ISC_DASHPOT_2C91 <= CAL_DASHPOT_FUEL_DELAY_THRESH_8A65) && (FUEL_STATE_DELAY_18A != '\0')) {
    FUEL_STATE_DELAY_18A = FUEL_STATE_DELAY_18A + -1;
  }
  cVar1 = CAL_HIGHLOAD_HOLD_TIME_8247;
  if (((~LOAD_FLAGS_4C & 0x10) == 0) && (cVar1 = DAT_019f, DAT_019f != '\0')) {
    cVar1 = DAT_019f + -1;
  }
  DAT_019f = cVar1;
  return;
}


// ===== DEC_FUEL_DELAY_18F @ bd01

/* Decrements 018F while 4C bit0 set [confirmed] */

void DEC_FUEL_DELAY_18F(void)

{
  if (((LOAD_FLAGS_4C & 1) != 0) && (DAT_018f != '\0')) {
    DAT_018f = DAT_018f + -1;
  }
  return;
}


// ===== DEC_POSTSTART_DELAY_189 @ bd0f

/* Decrements POSTSTART_DELAY_189 (reloaded from CAL 8240 in start mode, blocks decel fuel cut)
   [confirmed] */

void DEC_POSTSTART_DELAY_189(void)

{
  if (POSTSTART_DELAY_189 != '\0') {
    POSTSTART_DELAY_189 = POSTSTART_DELAY_189 + -1;
  }
  return;
}


// ===== UPDATE_FUELCUT_REQ_6B4 @ bd19

/* Delay counter 01A0 (reload CAL 8246) and request flag 6B bit4 from 4E bits/4B.3 (feeds FUEL_MODE
   0x02 decision) [working] */

void UPDATE_FUELCUT_REQ_6B4(void)

{
  byte bVar1;
  char cVar2;
  
  if ((STATE_FLAGS_7A & 0x80) == 0) {
    bVar1 = AIRFLOW_FLAGS_4E & 2;
  }
  else {
    bVar1 = AIRFLOW_FLAGS_4E & 0x10;
  }
  cVar2 = CAL_FUELCUT_REQ_DELAY_8246;
  if ((((bVar1 != 0) && ((~ENGINE_STATE_FLAGS_58 & 0x40) == 0)) &&
      ((~ENGINE_STATE_FLAGS_58 & 0x80) == 0)) &&
     (((~VEHICLE_SPEED_FLAGS_52 & 4) == 0 && (cVar2 = DAT_01a0, DAT_01a0 != '\0')))) {
    cVar2 = DAT_01a0 + -1;
  }
  DAT_01a0 = cVar2;
  if ((STATE_FLAGS_7A & 0x80) == 0) {
    bVar1 = AIRFLOW_FLAGS_4E & 8;
  }
  else {
    bVar1 = AIRFLOW_FLAGS_4E & 0x40;
  }
  if (bVar1 == 0) {
    OUTPUT_REQUEST_FLAGS_6B = OUTPUT_REQUEST_FLAGS_6B & 0xef;
  }
  else if (((TEMP_A0_FLAGS_4B & 8) != 0) && (cVar2 == '\0')) {
    OUTPUT_REQUEST_FLAGS_6B = OUTPUT_REQUEST_FLAGS_6B | 0x10;
  }
  return;
}


// ===== DEC_DECELCUT_DELAY_190 @ bd5f

/* Decrements 0190 (delay before decel fuel cut after 58.6 event) [confirmed] */

void DEC_DECELCUT_DELAY_190(void)

{
  if (DECELCUT_DELAY_190 != '\0') {
    DECELCUT_DELAY_190 = DECELCUT_DELAY_190 + -1;
  }
  return;
}


// ===== DEC_DELAYS_18E_191 @ bd69

/* Decrements counters 018E and 0191 (0191 read by O2 feedback c52b/c630) [confirmed] */

void DEC_DELAYS_18E_191(void)

{
  if (DAT_018e != '\0') {
    DAT_018e = DAT_018e + -1;
  }
  if (O2_FB_RESTORE_TIMER_191 != '\0') {
    O2_FB_RESTORE_TIMER_191 = O2_FB_RESTORE_TIMER_191 + -1;
  }
  return;
}


// ===== UPDATE_BANK_FUEL_CUT_TEST @ bd7c

/* Per-bank injection cut control: INJ_GROUP_MODE_FLAGS_69 bit3 (bank B/D/F, mode CAL 8242) and bit5
   (bank A/C/E, mode CAL 8243) set when many conditions hold (45.3,!45.4,48.6,58.6,4F.2, no sensor
   faults 7E.0-2, !7C.7,!7C.4); on rising edge loads cut timers
   INJ_ODD_GROUP_INHIBIT_18C/INJ_EVEN_GROUP_INHIBIT_18D from CAL 8244/8245 then counts them down
   (bits 2/4 = previous state); likely a bank-wise O2/injector diagnostic cut [working] */

void UPDATE_BANK_FUEL_CUT_TEST(void)

{
  bool bVar1;
  bool bVar2;
  char cVar3;
  
  if (((((RPM_FLAGS_45 & 8) == 0) || ((~RPM_FLAGS_45 & 0x10) != 0)) ||
      ((COOLANT_FLAGS_48 & 0x40) == 0)) ||
     ((((((ENGINE_STATE_FLAGS_58 & 0x40) == 0 || ((THROTTLE_FLAGS_4F & 4) == 0)) ||
        (((~DTC_FLAGS_SENSOR_7E & 1) != 0 ||
         (((~DTC_FLAGS_SENSOR_7E & 2) != 0 || ((~DTC_FLAGS_SENSOR_7E & 4) != 0)))))) ||
       ((~DTC_FLAGS_ENGINE_7C & 0x80) != 0)) || ((~DTC_FLAGS_ENGINE_7C & 0x10) != 0)))) {
    INJ_GROUP_MODE_FLAGS_69 = INJ_GROUP_MODE_FLAGS_69 & 0xd7;
    bVar2 = false;
    bVar1 = false;
  }
  else {
    if ((CAL_BANK_CUT_MODE_BDF_8242 == '\0') ||
       (((CAL_BANK_CUT_MODE_BDF_8242 != '\x02' || ((~ENGINE_STATE_FLAGS_58 & 8) == 0)) &&
        ((ENGINE_STATE_FLAGS_58 & 0x20) == 0)))) {
      INJ_GROUP_MODE_FLAGS_69 = INJ_GROUP_MODE_FLAGS_69 & 0xf7;
      bVar1 = false;
    }
    else {
      INJ_GROUP_MODE_FLAGS_69 = INJ_GROUP_MODE_FLAGS_69 | 8;
      bVar1 = true;
    }
    if ((CAL_BANK_CUT_MODE_ACE_8243 == '\0') ||
       (((CAL_BANK_CUT_MODE_ACE_8243 != '\x02' || ((~ENGINE_STATE_FLAGS_58 & 8) == 0)) &&
        ((ENGINE_STATE_FLAGS_58 & 0x20) == 0)))) {
      INJ_GROUP_MODE_FLAGS_69 = INJ_GROUP_MODE_FLAGS_69 & 0xdf;
      bVar2 = false;
    }
    else {
      INJ_GROUP_MODE_FLAGS_69 = INJ_GROUP_MODE_FLAGS_69 | 0x20;
      bVar2 = true;
    }
  }
  if ((((~INJ_GROUP_MODE_FLAGS_69 & 4) != 0) ||
      (cVar3 = CAL_BANK_CUT_MAX_TIME_BDF_8244, !(bool)(~bVar1 & 1))) &&
     (cVar3 = INJ_ODD_GROUP_INHIBIT_18C, INJ_ODD_GROUP_INHIBIT_18C != '\0')) {
    cVar3 = INJ_ODD_GROUP_INHIBIT_18C + -1;
  }
  INJ_ODD_GROUP_INHIBIT_18C = cVar3;
  if (bVar1) {
    INJ_GROUP_MODE_FLAGS_69 = INJ_GROUP_MODE_FLAGS_69 | 4;
  }
  else {
    INJ_GROUP_MODE_FLAGS_69 = INJ_GROUP_MODE_FLAGS_69 & 0xfb;
  }
  if ((((~INJ_GROUP_MODE_FLAGS_69 & 0x10) != 0) ||
      (cVar3 = CAL_BANK_CUT_MAX_TIME_ACE_8245, !(bool)(~bVar2 & 1))) &&
     (cVar3 = INJ_EVEN_GROUP_INHIBIT_18D, INJ_EVEN_GROUP_INHIBIT_18D != '\0')) {
    cVar3 = INJ_EVEN_GROUP_INHIBIT_18D + -1;
  }
  INJ_EVEN_GROUP_INHIBIT_18D = cVar3;
  if (bVar2) {
    INJ_GROUP_MODE_FLAGS_69 = INJ_GROUP_MODE_FLAGS_69 | 0x10;
  }
  else {
    INJ_GROUP_MODE_FLAGS_69 = INJ_GROUP_MODE_FLAGS_69 & 0xef;
  }
  return;
}


// ===== CALC_FINAL_INJ_PULSE_WIDTHS @ be1f

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Main pulse width calc: INJ_PW_BASE_134 = BASE_LOAD_BD*(1+k/256)*f(CAL 81DE) (k by variant 5C);
   per bank: eff = INJ_PW_BASE_134*FUEL_CORR_TOTAL_xxx/4096 (0130 B/D/F, 012E A/C/E), min
   CAL_MIN_EFF_PW_81E1, + INJ_DEAD_TIME_128, max ENGINE_PERIOD_X3_MINUS_500_132 ->
   INJ_PW_FINAL_BDF_12C / INJ_PW_FINAL_ACE_12A [confirmed] */

ushort CALC_FINAL_INJ_PULSE_WIDTHS(void)

{
  byte extraout_A;
  byte extraout_A_00;
  ushort uVar1;
  short sVar2;
  ushort uVar3;
  ushort uVar4;
  
  uVar1 = LIB_MUL_X16_A8_SHR8();
  sVar2 = uVar1 + ENGINE_LOAD_BD;
  if (CARRY2(uVar1,ENGINE_LOAD_BD)) {
    sVar2 = -1;
  }
  INJ_PW_BASE_134 = LIB_MUL_X_BY_FACTOR_SAT_A(sVar2);
  uVar1 = FUEL_CORR_TOTAL_BDF_136;
  LIB_MUL_D16_X16();
  if ((uVar1 & 0xf000) == 0) {
    _INJ_PW_EFF_BDF_130 = (ushort)(extraout_A >> 4) + uVar1 * 0x10;
  }
  else {
    _INJ_PW_EFF_BDF_130 = 0xffff;
  }
  uVar1 = _INJ_PW_EFF_BDF_130;
  if (_INJ_PW_EFF_BDF_130 < CAL_MIN_EFF_PW_81E1) {
    uVar1 = CAL_MIN_EFF_PW_81E1;
  }
  if ((CARRY2(uVar1,INJ_DEAD_TIME_128)) ||
     (INJ_PW_FINAL_BDF_12C = uVar1 + INJ_DEAD_TIME_128,
     ENGINE_PERIOD_X3_MINUS_500_132 <= uVar1 + INJ_DEAD_TIME_128)) {
    INJ_PW_FINAL_BDF_12C = ENGINE_PERIOD_X3_MINUS_500_132;
  }
  uVar1 = FUEL_CORR_TOTAL_ACE_138;
  LIB_MUL_D16_X16();
  if ((uVar1 & 0xf000) == 0) {
    sVar2 = uVar1 * 0x10;
    uVar1 = CONCAT11(extraout_A_00,extraout_A_00 >> 4);
    _INJ_PW_EFF_ACE_12E = (ushort)(extraout_A_00 >> 4) + sVar2;
  }
  else {
    _INJ_PW_EFF_ACE_12E = 0xffff;
  }
  uVar4 = _INJ_PW_EFF_ACE_12E;
  if (_INJ_PW_EFF_ACE_12E < CAL_MIN_EFF_PW_81E1) {
    uVar4 = CAL_MIN_EFF_PW_81E1;
  }
  INJ_PW_FINAL_ACE_12A = uVar4 + INJ_DEAD_TIME_128;
  uVar3 = INJ_PW_FINAL_ACE_12A;
  if ((CARRY2(uVar4,INJ_DEAD_TIME_128)) ||
     (uVar3 = uVar1, ENGINE_PERIOD_X3_MINUS_500_132 <= INJ_PW_FINAL_ACE_12A)) {
    INJ_PW_FINAL_ACE_12A = ENGINE_PERIOD_X3_MINUS_500_132;
  }
  return uVar3;
}


// ===== CALC_CRANK_PULSE_WIDTH @ bebe

/* Below RPM band 38.0: INJ_PW_CRANK_HALF_126 = TBL_CRANK_PW_BY_ECT_824E[COOLANT_TEMP_IDX_B1] *
   f(CC)^2, reduced by CAL 823F (x0.59) once CRANK_PW_FULL_COUNTER_18B has expired; actual cranking
   pulse = 2*0126 + dead time [confirmed] */

void CALC_CRANK_PULSE_WIDTH(void)

{
  short sVar1;
  short sVar2;
  
  if ((~SYS_FLAGS_38 & 1) != 0) {
    return;
  }
  LIB_INTERP1D_U16_BY_COOLANT_B1();
  LIB_MUL_X_BY_FACTOR_SAT_A();
  sVar1 = LIB_MUL_X_BY_FACTOR_SAT_A();
  if (CRANK_PW_FULL_COUNTER_18B == '\0') {
    sVar2 = LIB_MUL_X16_A8_SHR8(sVar1);
    sVar1 = sVar2 << 1;
    if (sVar2 < 0) {
      INJ_PW_CRANK_HALF_126 = 0xffff;
      return;
    }
  }
  if (sVar1 < 0) {
    INJ_PW_CRANK_HALF_126 = 0xffff;
    return;
  }
  INJ_PW_CRANK_HALF_126 = sVar1 << 1;
  return;
}


// ===== UPDATE_CRANK_PW_FULL_COUNTER @ beee

/* CRANK_PW_FULL_COUNTER_18B: reloaded with CAL 823E (12) when not in start phase, decremented per
   call during start (016B!=0 or mode START) when 48.4 set and not stalled [strong] */

void UPDATE_CRANK_PW_FULL_COUNTER(void)

{
  char cVar1;
  
  cVar1 = CAL_CRANK_PW_FULL_TIME_823E;
  if ((((INJ_START_EVENT_COUNT_16B != '\0') || ((ENGINE_FUEL_STATE_67 & 1) != 0)) &&
      ((~ENGINE_STALL_IDLE_FLAGS_3D & 0x40) == 0)) &&
     (((COOLANT_FLAGS_48 & 0x10) != 0 &&
      (cVar1 = CRANK_PW_FULL_COUNTER_18B, CRANK_PW_FULL_COUNTER_18B != '\0')))) {
    cVar1 = CRANK_PW_FULL_COUNTER_18B + -1;
  }
  CRANK_PW_FULL_COUNTER_18B = cVar1;
  return;
}


// ===== CALC_INJ_DEAD_TIME @ bf0c

/* INJ_DEAD_TIME_128 =
   TBL_INJ_DEAD_TIME_BY_VBAT_82A2[(clamp(BATTERY_VOLTAGE_ADC_B8,0x43..0xD3)-0x43)/16] * 8 ticks
   (battery voltage compensation) [confirmed] */

void CALC_INJ_DEAD_TIME(void)

{
  byte bVar1;
  byte bVar2;
  ushort uVar3;
  
  bVar1 = BATTERY_VOLTAGE_B8;
  if (0xd3 < BATTERY_VOLTAGE_B8) {
    bVar1 = 0xd3;
  }
  bVar2 = bVar1 + 0xbd;
  if (bVar1 < 0x43) {
    bVar2 = 0;
  }
  uVar3 = LIB_INTERP1D_U8((ushort)bVar2 * 0x10,&TBL_INJ_DEADTIME_VS_VBATT_82A2);
  INJ_DEAD_TIME_128 = uVar3 >> 5;
  return;
}


// ===== ASYNC_INJ_TIPIN_PULSE @ bf2b

/* On falling edge of 57.7 (6A bit5 = previous 57.7) fires all 6 injectors asynchronously: width
   max(0x320,CAL 81E1) if 55.7, else (FUEL_MODE 0x10 ? ASYNC_INJ_PW_FCUT_RECOVER_192 : CAL 8249)*32
   when FUEL_MODE in 0x10..0x80, not stalled and OUTPUT_INHIBIT_COUNTER_19B rule; also reloads 019B
   (CAL 8235) on falling edge of 58.7. Renamed from MAYBE_SCHEDULE_ALL_TIMED_OUTPUTS_SCALED [strong]
    */

void ASYNC_INJ_TIPIN_PULSE(void)

{
  byte bVar1;
  ushort uVar2;
  
  if (((OUTPUT_STATE_FLAGS_6A & 1) == 0) || ((~ENGINE_STATE_FLAGS_58 & 0x80) != 0)) {
    if (OUTPUT_INHIBIT_COUNTER_19B != '\0') {
      OUTPUT_INHIBIT_COUNTER_19B = OUTPUT_INHIBIT_COUNTER_19B + -1;
    }
  }
  else {
    OUTPUT_INHIBIT_COUNTER_19B = CAL_ASYNC_INHIBIT_TIME_8235;
  }
  if ((ENGINE_STATE_FLAGS_58 & 0x80) == 0) {
    OUTPUT_STATE_FLAGS_6A = OUTPUT_STATE_FLAGS_6A & 0xfe;
  }
  else {
    OUTPUT_STATE_FLAGS_6A = OUTPUT_STATE_FLAGS_6A | 1;
  }
  if (((~ENGINE_THROTTLE_STATE_FLAGS_57 & 0x80) == 0) && ((OUTPUT_STATE_FLAGS_6A & 0x20) != 0)) {
    if ((SWITCH_INPUTS_55 & 0x80) == 0) {
      if ((((ENGINE_FUEL_STATE_67 & 0xf0) == 0) || ((~ENGINE_STALL_IDLE_FLAGS_3D & 0x40) != 0)) ||
         (((STATE_FLAGS_49 & 1) != 0 && (OUTPUT_INHIBIT_COUNTER_19B != '\0')))) goto LAB_bf8a;
      bVar1 = ASYNC_INJ_PW_FCUT_RECOVER_192;
      if ((~ENGINE_FUEL_STATE_67 & 0x10) == 0) {
        bVar1 = CAL_TIPIN_ASYNC_PW_8249;
      }
      uVar2 = (ushort)bVar1 << 5;
    }
    else {
      uVar2 = 800;
      if (800 < CAL_MIN_EFF_PW_81E1) {
        uVar2 = CAL_MIN_EFF_PW_81E1;
      }
    }
    SCHEDULE_ALL_INJECTOR_TIMERS(uVar2);
  }
LAB_bf8a:
  if ((ENGINE_THROTTLE_STATE_FLAGS_57 & 0x80) == 0) {
    OUTPUT_STATE_FLAGS_6A = OUTPUT_STATE_FLAGS_6A & 0xdf;
  }
  else {
    OUTPUT_STATE_FLAGS_6A = OUTPUT_STATE_FLAGS_6A | 0x20;
  }
  return;
}


// ===== CALC_ASYNC_PW_FCUT_RECOVER @ bf97

/* ASYNC_INJ_PW_FCUT_RECOVER_192 = min(CAL 8220 limit, TBL 8286[ENGINE_SPEED_DE] * TBL
   828C[COOLANT_TEMP_IDX_B1] * 4 >>8) (all-injector pulse base when leaving decel fuel cut) [strong]
    */

void CALC_ASYNC_PW_FCUT_RECOVER(void)

{
  byte extraout_A;
  byte extraout_A_00;
  ushort uVar1;
  
  uVar1 = CAL_ASYNC_FCUT_RECOVER_PW_MAX_8220;
  if ((CAL_ASYNC_FCUT_RECOVER_PW_MAX_8220 & 0xe000) != 0) {
    uVar1 = 0x1fff;
  }
  PTR_WORK_26 = (byte)((uVar1 << 3) >> 8);
  LIB_INTERP1D_U8();
  DAT_0027 = extraout_A;
  LIB_INTERP1D_U8_STEP32();
  uVar1 = (ushort)extraout_A_00 * (ushort)DAT_0027;
  if ((uVar1 & 0xc000) != 0) {
    uVar1 = 0x3fff;
  }
  ASYNC_INJ_PW_FCUT_RECOVER_192 = (byte)((uVar1 << 2) >> 8);
  if (ASYNC_INJ_PW_FCUT_RECOVER_192 < PTR_WORK_26) {
    ASYNC_INJ_PW_FCUT_RECOVER_192 = PTR_WORK_26;
  }
  return;
}


// ===== ASYNC_INJ_START_PRIME @ bfdf

/* On rising edge of 55.0 (6A bit6 = previous) starts delay 019A (CAL 8238); when it expires (and
   not 43.4, not flood-clear 4F.3) fires all injectors with START_PRIME_PW_199*64 if >= CAL 8236;
   disabled above RPM band 38.0 [strong] */

void ASYNC_INJ_START_PRIME(void)

{
  if ((SYS_FLAGS_38 & 1) == 0) {
    if (((SWITCH_INPUTS_55 & 1) == 0) || ((~OUTPUT_STATE_FLAGS_6A & 0x40) != 0)) {
      if (START_PRIME_DELAY_19A == '\0') goto LAB_c022;
      START_PRIME_DELAY_19A = START_PRIME_DELAY_19A + -1;
    }
    else {
      START_PRIME_DELAY_19A = CAL_START_PRIME_DELAY_8238;
    }
    if ((((START_PRIME_DELAY_19A == '\0') && ((~RPM_FLAGS_43 & 0x10) == 0)) &&
        (((THROTTLE_FLAGS_4F & 8) == 0 || ((DTC_FLAGS_SENSOR_7E & 4) != 0)))) &&
       (CAL_START_PRIME_MIN_PW_8236 <= (ushort)START_PRIME_PW_199 << 6)) {
      SCHEDULE_ALL_INJECTOR_TIMERS();
    }
  }
  else {
    START_PRIME_DELAY_19A = '\0';
  }
LAB_c022:
  if ((SWITCH_INPUTS_55 & 1) == 0) {
    OUTPUT_STATE_FLAGS_6A = OUTPUT_STATE_FLAGS_6A & 0xbf;
  }
  else {
    OUTPUT_STATE_FLAGS_6A = OUTPUT_STATE_FLAGS_6A | 0x40;
  }
  return;
}


// ===== CALC_START_PRIME_PW @ c02f

/* START_PRIME_PW_199 = 2*TBL_START_PRIME_PW_8266[COOLANT_TEMP_IDX_B1] (saturated), only below RPM
   band 38.0 [confirmed] */

void CALC_START_PRIME_PW(void)

{
  char extraout_A;
  
  if ((~SYS_FLAGS_38 & 1) == 0) {
    LIB_INTERP1D_U8_STEP32();
    START_PRIME_PW_199 = extraout_A << 1;
    if (extraout_A < '\0') {
      START_PRIME_PW_199 = -1;
    }
  }
  return;
}


// ===== ASYNC_INJ_ACCEL_PULSE @ c044

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Asynchronous acceleration injection (all 6 injectors): when FUEL_MODE in 0x20/0x40/0x80 and
   signed rates D5/D4 (0x80 offset, ADC_RESULT_BUF_1 derived) exceed threshold of param set
   8222/8226/822A/822E, width=(TBL 826E/8276/827E[ECT] * clamp(gain*(D4-0x80)/D3+ofs,max))>>3 if >=
   CAL 8233; limited by windows 0197 (CAL 8232) and holdoff 0198 (ASYNC_ACCEL_INJ_INTERVAL_196)
   [strong] */

void ASYNC_INJ_ACCEL_PULSE(void)

{
  ushort uVar1;
  byte bVar2;
  undefined *puVar3;
  
  if (((((~ENGINE_STALL_IDLE_FLAGS_3D & 0x40) == 0) &&
       ((~ENGINE_THROTTLE_STATE_FLAGS_57 & 0x80) == 0)) &&
      ((OUTPUT_INHIBIT_COUNTER_19B == '\0' || ((~STATE_FLAGS_49 & 2) == 0)))) &&
     ((((~ENGINE_FUEL_STATE_67 & 0x20) != 0 || ((~ENGINE_FUEL_STATE_67 & 0x40) != 0)) ||
      ((~ENGINE_FUEL_STATE_67 & 0x80) != 0)))) {
    _PTR_WORK_26 = &CAL_ASYNC_ACCEL_PARAMS_8222;
    if ((((~ENGINE_STATE_FLAGS_58 & 0x80) == 0) &&
        (_PTR_WORK_26 = &CAL_ASYNC_ACCEL_PARAMS_NOT58_822E, (ENGINE_STATE_FLAGS_58 & 0x40) != 0)) &&
       (_PTR_WORK_26 = &CAL_ASYNC_ACCEL_PARAMS_MOVING_8226, (~VEHICLE_SPEED_FLAGS_52 & 4) == 0)) {
      _PTR_WORK_26 = &CAL_ASYNC_ACCEL_PARAMS_STOP_822A;
    }
    if (((0x80 < TPS_DELTA_PREV_D5) && (*_PTR_WORK_26 < (byte)(TPS_DELTA_PREV_D5 + 0x80))) &&
       ((0x80 < TPS_DELTA_D4 && (*_PTR_WORK_26 < (byte)(TPS_DELTA_D4 + 0x80))))) {
      if (ASYNC_ACCEL_INJ_HOLDOFF_198 == '\0') {
        ASYNC_ACCEL_INJ_HOLDOFF_198 = ASYNC_ACCEL_INJ_INTERVAL_196;
        ASYNC_ACCEL_INJ_WINDOW_197 = CAL_ASYNC_ACCEL_WINDOW_8232;
      }
      if ((ASYNC_ACCEL_INJ_WINDOW_197 != '\0') && (TPS_8BIT_PREV_D3 != '\0')) {
        uVar1 = LIB_DIV_X16_BY_A8((ushort)_PTR_WORK_26[1] * (ushort)(byte)(TPS_DELTA_D4 + 0x80));
        if (((byte)(uVar1 >> 9) != 0) ||
           ((bVar2 = (byte)(uVar1 >> 1), TMP_Y_SAVE_24 = bVar2 + _PTR_WORK_26[2],
            CARRY1(bVar2,_PTR_WORK_26[2]) || (_PTR_WORK_26[3] < TMP_Y_SAVE_24)))) {
          TMP_Y_SAVE_24 = _PTR_WORK_26[3];
        }
        bVar2 = COOLANT_TEMP_B1;
        if (0xdf < COOLANT_TEMP_B1) {
          bVar2 = 0xe0;
        }
        puVar3 = &TBL_ASYNC_ACCEL_ECT_826E;
        if (((~ENGINE_STATE_FLAGS_58 & 0x80) == 0) &&
           (puVar3 = &TBL_ASYNC_ACCEL_ECT_B_8276, (~ENGINE_STATE_FLAGS_58 & 0x40) == 0)) {
          puVar3 = &TBL_ASYNC_ACCEL_ECT_C_827E;
        }
        if (CAL_ASYNC_ACCEL_MIN_PW_8233 <=
            (ushort)(byte)puVar3[bVar2 >> 5] * (ushort)TMP_Y_SAVE_24 >> 3) {
          SCHEDULE_ALL_INJECTOR_TIMERS();
        }
      }
    }
  }
  if ((ASYNC_ACCEL_INJ_WINDOW_197 == '\0') && (ASYNC_ACCEL_INJ_HOLDOFF_198 != '\0')) {
    ASYNC_ACCEL_INJ_HOLDOFF_198 = ASYNC_ACCEL_INJ_HOLDOFF_198 + -1;
  }
  if (ASYNC_ACCEL_INJ_WINDOW_197 != '\0') {
    ASYNC_ACCEL_INJ_WINDOW_197 = ASYNC_ACCEL_INJ_WINDOW_197 + -1;
  }
  return;
}


// ===== CALC_ASYNC_ACCEL_INTERVAL @ c112

/* ASYNC_ACCEL_INJ_INTERVAL_196 = TBL 8294[GET_DE_NORMALIZED] (RPM dependent holdoff for async accel
   injection). Renamed from LOOKUP_STORE_0196 [strong] */

void CALC_ASYNC_ACCEL_INTERVAL(void)

{
  undefined1 extraout_A;
  
  GET_DE_NORMALIZED();
  LIB_INTERP1D_U8(&TBL_ASYNC_ACCEL_INTERVAL_8294);
  ASYNC_ACCEL_INJ_INTERVAL_196 = extraout_A;
  return;
}


// ===== SCHEDULE_ALL_INJECTOR_TIMERS @ c11f

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Issues the same pulse width D to all 6 channels in order
   A(TOC4),B(PTM1),C(TOC3),D(PTM2),E(TOC2),F(PTM3) - simultaneous/asynchronous injection [confirmed]
    */

void SCHEDULE_ALL_INJECTOR_TIMERS(undefined2 param_1)

{
  _TMP_Y_SAVE_24 = param_1;
  SCHEDULE_INJ_CH_A_HC11_TOC4();
  SCHEDULE_INJ_CH_B_PTM1(_TMP_Y_SAVE_24);
  SCHEDULE_INJ_CH_C_HC11_TOC3(_TMP_Y_SAVE_24);
  SCHEDULE_INJ_CH_D_PTM2(_TMP_Y_SAVE_24);
  SCHEDULE_INJ_CH_E_HC11_TOC2(_TMP_Y_SAVE_24);
  SCHEDULE_INJ_CH_F_PTM3(_TMP_Y_SAVE_24);
  return;
}


// ===== CALC_TOTAL_FUEL_CORRECTIONS @ c143

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* FUEL_CORR_TOTAL_BDF_136 and FUEL_CORR_TOTAL_ACE_138 (0x1000=1.0) =
   32*(0x20+ACCEL_145+RPM_14B+WARMUP_13A + BANK_TRIM_152/151) + 8*O2_LEARN_15C/15D + AFTERSTART_13F
   + O2_FB_154/158 + EVENT_14F + LOADSW_14C - 32*DECEL_148, clamped 0..CAL 81EE [confirmed] */

undefined2 CALC_TOTAL_FUEL_CORRECTIONS(void)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  undefined2 uVar4;
  
  uVar2 = (ushort)DECEL_ENLEAN_148;
  _TMP_Y_SAVE_24 = uVar2 * 0x20;
  _PTR_WORK_26 = (ushort)RPM_ENRICH_14B + ACCEL_ENRICH_145 + 0x20 + WARMUP_ENRICH_13A;
  uVar3 = ((ushort)O2_LEARN_CORR_BANK_BDF_15C + ((ushort)BANK_TRIM_BDF_152 + _PTR_WORK_26) * 4) * 8;
  uVar1 = uVar3 + AFTERSTART_ENRICH_13F;
  WORK_INDEX_28._0_1_ = CARRY2(uVar3,AFTERSTART_ENRICH_13F);
  uVar3 = uVar1 + O2_FB_CORR_BANK_BDF_154;
  if (CARRY2(uVar1,O2_FB_CORR_BANK_BDF_154)) {
    WORK_INDEX_28._0_1_ = WORK_INDEX_28._0_1_ + '\x01';
  }
  uVar1 = uVar3 + EVENT_ENRICH_14F;
  if (CARRY2(uVar3,EVENT_ENRICH_14F)) {
    WORK_INDEX_28._0_1_ = WORK_INDEX_28._0_1_ + '\x01';
  }
  uVar3 = uVar1 + LOAD_SWITCH_ENRICH_14C;
  if (CARRY2(uVar1,LOAD_SWITCH_ENRICH_14C)) {
    WORK_INDEX_28._0_1_ = WORK_INDEX_28._0_1_ + '\x01';
  }
  FUEL_CORR_TOTAL_BDF_136 = uVar3 + uVar2 * -0x20;
  if (uVar3 < _TMP_Y_SAVE_24) {
    WORK_INDEX_28._0_1_ = WORK_INDEX_28._0_1_ + -1;
  }
  if (WORK_INDEX_28._0_1_ == '\0') {
LAB_c1a5:
    if (FUEL_CORR_TOTAL_BDF_136 < CAL_FUEL_CORR_MAX_81EE) goto LAB_c1ad;
  }
  else if (WORK_INDEX_28._0_1_ < '\0') {
    FUEL_CORR_TOTAL_BDF_136 = 0;
    goto LAB_c1a5;
  }
  FUEL_CORR_TOTAL_BDF_136 = CAL_FUEL_CORR_MAX_81EE;
LAB_c1ad:
  uVar3 = ((ushort)O2_LEARN_CORR_BANK_ACE_15D + ((ushort)BANK_TRIM_ACE_151 + _PTR_WORK_26) * 4) * 8;
  uVar1 = uVar3 + AFTERSTART_ENRICH_13F;
  WORK_INDEX_28._0_1_ = CARRY2(uVar3,AFTERSTART_ENRICH_13F);
  uVar3 = uVar1 + O2_FB_CORR_BANK_ACE_158;
  if (CARRY2(uVar1,O2_FB_CORR_BANK_ACE_158)) {
    WORK_INDEX_28._0_1_ = WORK_INDEX_28._0_1_ + '\x01';
  }
  uVar1 = uVar3 + EVENT_ENRICH_14F;
  if (CARRY2(uVar3,EVENT_ENRICH_14F)) {
    WORK_INDEX_28._0_1_ = WORK_INDEX_28._0_1_ + '\x01';
  }
  uVar3 = uVar1 + LOAD_SWITCH_ENRICH_14C;
  if (CARRY2(uVar1,LOAD_SWITCH_ENRICH_14C)) {
    WORK_INDEX_28._0_1_ = WORK_INDEX_28._0_1_ + '\x01';
  }
  FUEL_CORR_TOTAL_ACE_138 = uVar3 + uVar2 * -0x20;
  if (uVar3 < _TMP_Y_SAVE_24) {
    WORK_INDEX_28._0_1_ = WORK_INDEX_28._0_1_ + -1;
  }
  uVar4 = CONCAT11((char)(_TMP_Y_SAVE_24 >> 8),O2_LEARN_CORR_BANK_ACE_15D);
  if (WORK_INDEX_28._0_1_ != '\0') {
    if (-1 < WORK_INDEX_28._0_1_) {
      FUEL_CORR_TOTAL_ACE_138 = CAL_FUEL_CORR_MAX_81EE;
      return uVar4;
    }
    FUEL_CORR_TOTAL_ACE_138 = 0;
  }
  if (FUEL_CORR_TOTAL_ACE_138 < CAL_FUEL_CORR_MAX_81EE) {
    return uVar4;
  }
  FUEL_CORR_TOTAL_ACE_138 = CAL_FUEL_CORR_MAX_81EE;
  return uVar4;
}


// ===== CALC_WARMUP_ENRICH_GAINS @ c203

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* WARMUP_ENRICH_GAIN_13C = MAP_833C[ECT B1][start ECT B4], WARMUP_ENRICH_LIMIT_13D =
   MAP_837E[B1][B4] (2D, 8x8) [confirmed] */

void CALC_WARMUP_ENRICH_GAINS(void)

{
  undefined1 extraout_A;
  undefined1 extraout_A_00;
  
  _LIB_SCRATCH_30 = (ushort)COOLANT_TEMP_B1 * 8;
  LIB_INTERP2D_U8((ushort)COOLANT_TEMP_AT_START_B4 * 8,&MAP_WARMUP_GAIN_833C);
  _LIB_SCRATCH_30 = (ushort)COOLANT_TEMP_B1 * 8;
  WARMUP_ENRICH_013C = extraout_A;
  LIB_INTERP2D_U8((ushort)COOLANT_TEMP_AT_START_B4 * 8,&MAP_WARMUP_LIMIT_837E);
  WARMUP_ENRICH_LIMIT_13D = extraout_A_00;
  return;
}


// ===== CALC_WARMUP_ENRICH @ c22e

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* WARMUP_ENRICH_13A = min(TBL 82AC/82B5/82BE[(BASE_LOAD_BD-0x400) 9pt, selected by 58.6/58.7] *
   013C >>5, 2*013D) [strong] */

void CALC_WARMUP_ENRICH(void)

{
  byte extraout_A;
  ushort uVar1;
  short sVar2;
  
  uVar1 = ENGINE_LOAD_BD;
  if (0xc00 < ENGINE_LOAD_BD) {
    uVar1 = 0xc00;
  }
  sVar2 = uVar1 - 0x400;
  if (uVar1 < 0x400) {
    sVar2 = 0;
  }
  LIB_INTERP1D_U8(sVar2);
  _TMP_Y_SAVE_24 = (ushort)extraout_A * (ushort)WARMUP_ENRICH_013C >> 5;
  WARMUP_ENRICH_13A = (ushort)WARMUP_ENRICH_LIMIT_13D * 2;
  if (_TMP_Y_SAVE_24 < (ushort)WARMUP_ENRICH_LIMIT_13D * 2) {
    WARMUP_ENRICH_13A = _TMP_Y_SAVE_24;
  }
  return;
}


// ===== INIT_AFTERSTART_ENRICH @ c270

/* In start/stall: AFTERSTART_ENRICH_13F = TBL 82C7/82CF[ECT] (by 53.3) or, when 00B2 <= CAL 81F0,
   from table 8332/8336 indexed by IAT B5 thresholds 81F4..81F6; scaled >>2..3 [strong] */

void INIT_AFTERSTART_ENRICH(void)

{
  ushort uVar1;
  byte *pbVar2;
  byte *pbVar3;
  undefined *puVar4;
  
  if (((~ENGINE_FUEL_STATE_67 & 1) != 0) || ((ENGINE_STALL_IDLE_FLAGS_3D & 0x40) != 0)) {
    if (CAL_HOTRESTART_B2_THR_81F0 < FAN_TEMP_SENSOR_RAW10_B2) {
      puVar4 = &TBL_AFTERSTART_BY_ECT_82C7;
      if ((~MODE_FLAGS_53 & 8) == 0) {
        puVar4 = &TBL_AFTERSTART_BY_ECT_B_82CF;
      }
      uVar1 = LIB_INTERP1D_U8_STEP32(puVar4);
    }
    else {
      pbVar2 = &TBL_HOT_RESTART_ENRICH_BY_IAT_8332;
      if (FAN_TEMP_SENSOR_RAW10_B2 <= CAL_HOTRESTART_B2_THR2_81F2) {
        pbVar2 = &TBL_HOT_RESTART_ENRICH_BY_IAT_B_8336;
      }
      pbVar3 = pbVar2;
      if (((CAL_HOTRESTART_IAT_THR_81F4 <= INTAKE_AIR_TEMP_B5) &&
          (pbVar3 = pbVar2 + 1, CAL_HOTRESTART_IAT_THR_E1_81F5 <= INTAKE_AIR_TEMP_B5)) &&
         (pbVar3 = pbVar2 + 2, CAL_HOTRESTART_IAT_THR_E2_81F6 <= INTAKE_AIR_TEMP_B5)) {
        pbVar3 = pbVar2 + 3;
      }
      uVar1 = (ushort)*pbVar3 << 7;
    }
    AFTERSTART_ENRICH_13F = uVar1 >> 2;
  }
  return;
}


// ===== DECAY_AFTERSTART_ENRICH @ c2bd

/* WARNING: Removing unreachable block (RAM,0xc2e5) */
/* Outside start mode decrements AFTERSTART_ENRICH_13F by TBL 82D7/82DF[start ECT B4] per call
   (saturating at 0) [confirmed] */

void DECAY_AFTERSTART_ENRICH(void)

{
  byte bVar1;
  undefined *puVar2;
  
  if ((~ENGINE_FUEL_STATE_67 & 1) == 0) {
    bVar1 = COOLANT_TEMP_AT_START_B4;
    if (0xe0 < COOLANT_TEMP_AT_START_B4) {
      bVar1 = 0xe0;
    }
    puVar2 = &TBL_AFTERSTART_DECAY_82D7;
    if ((~MODE_FLAGS_53 & 8) == 0) {
      puVar2 = &TBL_AFTERSTART_DECAY_B_82DF;
    }
    TMP_Y_SAVE_24 = puVar2[bVar1 >> 5];
    AFTERSTART_ENRICH_13F =
         CONCAT11((char)((ushort)AFTERSTART_ENRICH_13F >> 8) -
                  ((byte)AFTERSTART_ENRICH_13F < TMP_Y_SAVE_24),
                  (byte)AFTERSTART_ENRICH_13F - TMP_Y_SAVE_24);
  }
  return;
}


// ===== CALC_ACCEL_ENRICH @ c2eb

/* ACCEL_ENRICH_145 = (min(LOAD_RATE_POS_C7,81F8)-81F9) * (TBL 82EF[ECT]+0146) / (81F8-81F9); 0 when
   57.7, 55.0 or (019B and 49.2) [strong] */

void CALC_ACCEL_ENRICH(void)

{
  byte bVar1;
  ushort uVar2;
  byte bVar3;
  
  bVar3 = 0;
  if ((((~ENGINE_THROTTLE_STATE_FLAGS_57 & 0x80) == 0) && ((~SWITCH_INPUTS_55 & 1) == 0)) &&
     ((OUTPUT_INHIBIT_COUNTER_19B == '\0' || ((~STATE_FLAGS_49 & 4) == 0)))) {
    bVar1 = LOAD_RISE_RATE_C7;
    if (CAL_ACCEL_ENRICH_RATE_MAX_81F8 < LOAD_RISE_RATE_C7) {
      bVar1 = CAL_ACCEL_ENRICH_RATE_MAX_81F8;
    }
    bVar3 = 0;
    if (CAL_ACCEL_ENRICH_RATE_MIN_81F9 <= bVar1 &&
        (byte)(bVar1 - CAL_ACCEL_ENRICH_RATE_MIN_81F9) != 0) {
      TMP_Y_SAVE_24 = bVar1 - CAL_ACCEL_ENRICH_RATE_MIN_81F9;
      uVar2 = LIB_INTERP1D_U8_STEP32();
      DAT_0025 = (byte)(uVar2 + ACCEL_ENRICH_COLD_GAIN_146 >> 8);
      if (CARRY2(uVar2,ACCEL_ENRICH_COLD_GAIN_146)) {
        DAT_0025 = 0xff;
      }
      if (CAL_ACCEL_ENRICH_RATE_MIN_81F9 < CAL_ACCEL_ENRICH_RATE_MAX_81F8) {
        bVar3 = LIB_DIV_X16_BY_A8((ushort)DAT_0025 * (ushort)TMP_Y_SAVE_24);
      }
      else {
        bVar3 = DAT_0025;
      }
    }
  }
  ACCEL_ENRICH_145 = bVar3;
  return;
}


// ===== INIT_ACCEL_COLD_GAIN @ c336

/* In start/stall: ACCEL_ENRICH_COLD_GAIN_146 = TBL 82FF[ECT] [confirmed] */

void INIT_ACCEL_COLD_GAIN(void)

{
  if (((~ENGINE_FUEL_STATE_67 & 1) != 0) || ((ENGINE_STALL_IDLE_FLAGS_3D & 0x40) != 0)) {
    ACCEL_ENRICH_COLD_GAIN_146 = LIB_INTERP1D_U8_STEP32(&TBL_ACCEL_COLD_GAIN_82FF);
  }
  return;
}


// ===== DECAY_ACCEL_COLD_GAIN @ c34a

/* WARNING: Removing unreachable block (RAM,0xc35c) */
/* Running: ACCEL_ENRICH_COLD_GAIN_146 -= CAL 81FA per call (saturating) [confirmed] */

void DECAY_ACCEL_COLD_GAIN(void)

{
  if (((~ENGINE_FUEL_STATE_67 & 1) == 0) && ((~ENGINE_STALL_IDLE_FLAGS_3D & 0x40) == 0)) {
    ACCEL_ENRICH_COLD_GAIN_146 =
         CONCAT11((char)((ushort)ACCEL_ENRICH_COLD_GAIN_146 >> 8) -
                  ((byte)ACCEL_ENRICH_COLD_GAIN_146 < CAL_ACCEL_COLD_GAIN_DECAY_81FA),
                  (byte)ACCEL_ENRICH_COLD_GAIN_146 - CAL_ACCEL_COLD_GAIN_DECAY_81FA);
  }
  return;
}


// ===== CALC_DECEL_ENLEAN @ c362

/* DECEL_ENLEAN_148 = (min(LOAD_RATE_NEG_C8,81FB)-81FC) * TBL 82F7[ECT] / (81FB-81FC); 0 when 57.7
   or 55.0 [strong] */

void CALC_DECEL_ENLEAN(void)

{
  byte bVar1;
  byte extraout_A;
  byte bVar2;
  
  bVar2 = 0;
  if (((~ENGINE_THROTTLE_STATE_FLAGS_57 & 0x80) == 0) && ((~SWITCH_INPUTS_55 & 1) == 0)) {
    bVar1 = LOAD_FALL_RATE_C8;
    if (CAL_DECEL_ENLEAN_RATE_MAX_81FB < LOAD_FALL_RATE_C8) {
      bVar1 = CAL_DECEL_ENLEAN_RATE_MAX_81FB;
    }
    bVar2 = 0;
    if (CAL_DECEL_ENLEAN_RATE_MIN_81FC <= bVar1 &&
        (byte)(bVar1 - CAL_DECEL_ENLEAN_RATE_MIN_81FC) != 0) {
      TMP_Y_SAVE_24 = bVar1 - CAL_DECEL_ENLEAN_RATE_MIN_81FC;
      LIB_INTERP1D_U8_STEP32();
      DAT_0025 = extraout_A;
      if (CAL_DECEL_ENLEAN_RATE_MIN_81FC < CAL_DECEL_ENLEAN_RATE_MAX_81FB) {
        bVar2 = LIB_DIV_X16_BY_A8((ushort)extraout_A * (ushort)TMP_Y_SAVE_24);
      }
      else {
        bVar2 = extraout_A;
      }
    }
  }
  DECEL_ENLEAN_148 = bVar2;
  return;
}


// ===== CALC_RPM_ENRICH @ c39d

/* RPM_ENRICH_14B = max(0, TBL 8307[ENGINE_SPEED_DE] - WARMUP_13A) in FUEL_MODE 0x20 (and 53.0 or
   CAL 8248); 0 in RPM band 38.4 [strong] */

void CALC_RPM_ENRICH(void)

{
  byte extraout_A;
  char cVar1;
  
  cVar1 = '\0';
  if ((SYS_FLAGS_38 & 0x10) != 0) {
    RPM_ENRICH_14B = 0;
    return;
  }
  if (((ENGINE_FUEL_STATE_67 & 0x20) != 0) &&
     (((MODE_FLAGS_53 & 1) == 0 || (cVar1 = '\0', CAL_RPM_ENRICH_ENABLE_53_8248 != '\0')))) {
    LIB_INTERP1D_U8();
    cVar1 = extraout_A - (char)WARMUP_ENRICH_13A;
    if (extraout_A < WARMUP_ENRICH_13A) {
      cVar1 = '\0';
    }
  }
  RPM_ENRICH_14B = cVar1;
  return;
}


// ===== UPDATE_LOAD_SWITCH_ENRICH @ c3d8

/* LOAD_SWITCH_STATE_14E bit0=7A.7, bit1=53.5; on a newly set bit (with 4A.0 && !4A.1)
   LOAD_SWITCH_ENRICH_14C = CAL 824B*32; cleared in START mode or 4F.5 [strong] */

void UPDATE_LOAD_SWITCH_ENRICH(void)

{
  byte bVar1;
  
  bVar1 = LOAD_SWITCH_STATE_14E;
  LOAD_SWITCH_STATE_14E = (STATE_FLAGS_7A & 0x80) != 0;
  if ((MODE_FLAGS_53 & 0x20) != 0) {
    LOAD_SWITCH_STATE_14E = LOAD_SWITCH_STATE_14E | 2;
  }
  if (((LOAD_SWITCH_STATE_14E == 0) || ((~ENGINE_FUEL_STATE_67 & 1) != 0)) ||
     ((~THROTTLE_FLAGS_4F & 0x20) != 0)) {
    LOAD_SWITCH_ENRICH_14C = 0;
  }
  else {
    if ((COOLANT_THRESH_FLAGS_4A & 1) == 0) {
      return;
    }
    if ((~COOLANT_THRESH_FLAGS_4A & 2) != 0) {
      return;
    }
    if ((~bVar1 & LOAD_SWITCH_STATE_14E) == 0) {
      return;
    }
    LOAD_SWITCH_ENRICH_14C = (ushort)CAL_LOAD_SWITCH_ENRICH_STEP_824B << 5;
  }
  return;
}


// ===== DECAY_EVENT_ENRICH @ c412

/* WARNING: Removing unreachable block (RAM,0xc41c) */
/* Decays EVENT_ENRICH_14F by CAL 81F7 and LOAD_SWITCH_ENRICH_14C by CAL 824C per call [confirmed]
    */

void DECAY_EVENT_ENRICH(void)

{
  short sVar1;
  
  EVENT_ENRICH_14F =
       CONCAT11((char)((ushort)EVENT_ENRICH_14F >> 8) -
                ((byte)EVENT_ENRICH_14F < CAL_EVENT_ENRICH_DECAY_81F7),
                (byte)EVENT_ENRICH_14F - CAL_EVENT_ENRICH_DECAY_81F7);
  sVar1 = LOAD_SWITCH_ENRICH_14C - CAL_LOAD_SWITCH_ENRICH_DECAY_824C;
  if (LOAD_SWITCH_ENRICH_14C < CAL_LOAD_SWITCH_ENRICH_DECAY_824C) {
    sVar1 = 0;
  }
  LOAD_SWITCH_ENRICH_14C = sVar1;
  return;
}


// ===== UPDATE_EVENT_ENRICH @ c42f

/* On rising edge of 58.6 (6A bit2 = previous; request 6B bit3 when 57.7 and 014F==0) loads
   EVENT_ENRICH_14F = TBL 82E7[ECT]>>3; above RPM band 38.2 only tracks edge [strong] */

void UPDATE_EVENT_ENRICH(void)

{
  ushort uVar1;
  
  if ((SYS_FLAGS_38 & 4) != 0) {
    if ((ENGINE_STATE_FLAGS_58 & 0x40) == 0) {
      OUTPUT_STATE_FLAGS_6A = OUTPUT_STATE_FLAGS_6A & 0xfb;
    }
    else {
      OUTPUT_STATE_FLAGS_6A = OUTPUT_STATE_FLAGS_6A | 4;
    }
    OUTPUT_REQUEST_FLAGS_6B = OUTPUT_REQUEST_FLAGS_6B & 0xf7;
    return;
  }
  if ((ENGINE_STATE_FLAGS_58 & 0x40) == 0) {
    OUTPUT_STATE_FLAGS_6A = OUTPUT_STATE_FLAGS_6A & 0xfb;
  }
  else {
    if ((((~OUTPUT_STATE_FLAGS_6A & 4) == 0) && ((ENGINE_THROTTLE_STATE_FLAGS_57 & 0x80) != 0)) &&
       (EVENT_ENRICH_14F == 0)) {
      OUTPUT_REQUEST_FLAGS_6B = OUTPUT_REQUEST_FLAGS_6B | 8;
    }
    OUTPUT_STATE_FLAGS_6A = OUTPUT_STATE_FLAGS_6A | 4;
  }
  uVar1 = 0;
  if (((~ENGINE_FUEL_STATE_67 & 1) == 0) && ((ENGINE_STATE_FLAGS_58 & 0x40) != 0)) {
    if ((OUTPUT_REQUEST_FLAGS_6B & 8) == 0) {
      return;
    }
    uVar1 = LIB_INTERP1D_U8_STEP32(&TBL_EVENT_ENRICH_82E7);
    uVar1 = uVar1 >> 3;
  }
  EVENT_ENRICH_14F = uVar1;
  OUTPUT_REQUEST_FLAGS_6B = OUTPUT_REQUEST_FLAGS_6B & 0xf7;
  return;
}


// ===== CALC_BANK_TRIMS @ c47f

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* BANK_TRIM_ACE_151 / BANK_TRIM_BDF_152 (0x20=neutral): in FUEL_MODE 0x02/0x40 from per-bank RPM
   tables 8314/8322 (4F.0 && !7E.2) or common 2D map 83C0[RPM][BASE_LOAD_BD-0x400]; else 0x20
   [strong] */

void CALC_BANK_TRIMS(void)

{
  undefined1 extraout_A;
  undefined1 extraout_A_00;
  undefined1 uVar1;
  undefined1 extraout_A_01;
  undefined1 extraout_A_02;
  undefined2 uVar2;
  short sVar3;
  
  if (((~ENGINE_FUEL_STATE_67 & 2) != 0) || (uVar1 = 0x20, (ENGINE_FUEL_STATE_67 & 0x40) != 0)) {
    uVar2 = GET_DE_NORMALIZED();
    if (((THROTTLE_FLAGS_4F & 1) == 0) || ((~DTC_FLAGS_SENSOR_7E & 4) != 0)) {
      sVar3 = ENGINE_LOAD_BD - 0x400;
      if (ENGINE_LOAD_BD < 0x400) {
        sVar3 = 0;
      }
      _LIB_SCRATCH_30 = uVar2;
      LIB_INTERP2D_U8(sVar3);
      uVar1 = extraout_A_00;
    }
    else {
      LIB_INTERP1D_U8();
      uVar1 = extraout_A;
    }
  }
  BANK_TRIM_ACE_151 = uVar1;
  uVar1 = 0x20;
  if (((~ENGINE_FUEL_STATE_67 & 2) != 0) || ((ENGINE_FUEL_STATE_67 & 0x40) != 0)) {
    uVar2 = GET_DE_NORMALIZED();
    if (((THROTTLE_FLAGS_4F & 1) == 0) || ((~DTC_FLAGS_SENSOR_7E & 4) != 0)) {
      sVar3 = ENGINE_LOAD_BD - 0x400;
      if (ENGINE_LOAD_BD < 0x400) {
        sVar3 = 0;
      }
      _LIB_SCRATCH_30 = uVar2;
      LIB_INTERP2D_U8(sVar3,&MAP_BANK_TRIM_83C0);
      uVar1 = extraout_A_02;
    }
    else {
      LIB_INTERP1D_U8(&TBL_BANK_TRIM_BDF_8322);
      uVar1 = extraout_A_01;
    }
  }
  BANK_TRIM_BDF_152 = uVar1;
  return;
}


// ===== UPDATE_O2_FB_HOLD @ c4e2

/* Stores clamped (CAL 8213..8215) copies of O2_FB_CORR_BDF_154 -> 0156 and O2_FB_CORR_ACE_158 ->
   015A when 6C.7/6D.7 set (used as restart value) [working] */

void UPDATE_O2_FB_HOLD(void)

{
  if (((((~ENGINE_THROTTLE_STATE_FLAGS_57 & 0x80) == 0) && ((~PURGE_FLAGS_79 & 1) == 0)) &&
      ((FUEL_CUT_COND_FLAGS_68 & 2) != 0)) && ((STATE_FLAGS_49 & 8) != 0)) {
    if ((O2_FB_FLAGS_BANK1_6C & 0x80) != 0) {
      O2_FB_SAVED_BANK_BDF_156 = O2_FB_CORR_BANK_BDF_154;
      if (CAL_O2_FB_SAVE_MAX_8213 < O2_FB_CORR_BANK_BDF_154) {
        O2_FB_SAVED_BANK_BDF_156 = CAL_O2_FB_SAVE_MAX_8213;
      }
      if (O2_FB_SAVED_BANK_BDF_156 < CAL_O2_FB_SAVE_MIN_8215) {
        O2_FB_SAVED_BANK_BDF_156 = CAL_O2_FB_SAVE_MIN_8215;
      }
    }
    if ((O2_FB_FLAGS_BANK2_6D & 0x80) != 0) {
      O2_FB_SAVED_BANK_ACE_15A = O2_FB_CORR_BANK_ACE_158;
      if (CAL_O2_FB_SAVE_MAX_8213 < O2_FB_CORR_BANK_ACE_158) {
        O2_FB_SAVED_BANK_ACE_15A = CAL_O2_FB_SAVE_MAX_8213;
      }
      if (O2_FB_SAVED_BANK_ACE_15A < CAL_O2_FB_SAVE_MIN_8215) {
        O2_FB_SAVED_BANK_ACE_15A = CAL_O2_FB_SAVE_MIN_8215;
      }
    }
  }
  return;
}


// ===== CALC_O2_FB_CORR_BDF @ c52b

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Closed-loop feedback factor O2_FB_CORR_BDF_154 (0x400=1.0) for bank B/D/F: requires FUEL_MODE
   0x80, 60.2, 0121!=0, no faults; integration/skip steps CAL 81FD..8207, 8212, 8217, 8219, sign by
   5F bit0, limits 820B/820D/820F; else 0x400 [strong] */

void CALC_O2_FB_CORR_BDF(void)

{
  bool bVar1;
  byte bVar2;
  byte bVar3;
  ushort uVar4;
  byte bVar5;
  ushort *puVar6;
  ushort *puVar7;
  
  if ((((((O2_B_DIAG_FLAGS_60 & 4) == 0) || (O2_B_ACTIVATION_TIMER_0121 == '\0')) ||
       ((~DTC_FLAGS_ENGINE_7C & 0x80) != 0)) ||
      (((~DTC_FLAGS_SENSOR_7E & 8) != 0 || ((ENGINE_FUEL_STATE_67 & 0x80) == 0)))) ||
     (((RPM_IDLE_FLAGS_42 & 1) == 0 || ((~ENGINE_THROTTLE_STATE_FLAGS_57 & 0x80) != 0)))) {
    bVar2 = O2_FB_FLAGS_BANK1_6C & 0xfd;
    if ((~bVar2 & 0x80) == 0) {
      O2_B_FLAGS_5F = O2_B_FLAGS_5F | 8;
      _TMP_Y_SAVE_24 = 0x400;
      O2_FB_FLAGS_BANK1_6C = bVar2;
    }
    else {
      uVar4 = O2_FB_CORR_BANK_BDF_154;
      if ((O2_FB_FLAGS_BANK1_6C & 0x40) != 0) {
        uVar4 = 0x400;
      }
      _TMP_Y_SAVE_24 = uVar4;
      if (((O2_FB_FLAGS_BANK1_6C & 0x20) != 0) &&
         ((CARRY2(uVar4,CAL_O2_FB_PRC_OFF_STEP_8217) ||
          (_TMP_Y_SAVE_24 = uVar4 + CAL_O2_FB_PRC_OFF_STEP_8217,
          CAL_O2_FB_MAX_820B < uVar4 + CAL_O2_FB_PRC_OFF_STEP_8217)))) {
        _TMP_Y_SAVE_24 = CAL_O2_FB_MAX_820B;
      }
      if ((((O2_FB_FLAGS_BANK1_6C & 0x10) != 0) && ((O2_B_FLAGS_5F & 1) != 0)) &&
         (_TMP_Y_SAVE_24 = CAL_O2_FB_PRESET_PRC_8219, CAL_O2_FB_MAX_820B < CAL_O2_FB_PRESET_PRC_8219
         )) {
        _TMP_Y_SAVE_24 = CAL_O2_FB_MAX_820B;
      }
      if ((((~ENGINE_THROTTLE_STATE_FLAGS_57 & 0x80) == 0) && (O2_FB_RESTORE_TIMER_191 != '\0')) &&
         ((bVar5 = (byte)O2_FB_SAVED_BANK_BDF_156,
          bVar3 = (byte)((ushort)O2_FB_SAVED_BANK_BDF_156 >> 8),
          _TMP_Y_SAVE_24 =
               CONCAT11(bVar3 + CARRY1(bVar5,CAL_O2_FB_RESTORE_OFFSET_8212),
                        bVar5 + CAL_O2_FB_RESTORE_OFFSET_8212),
          CARRY1(bVar3,CARRY1(bVar5,CAL_O2_FB_RESTORE_OFFSET_8212)) ||
          (CAL_O2_FB_MAX_820B < _TMP_Y_SAVE_24)))) {
        _TMP_Y_SAVE_24 = CAL_O2_FB_MAX_820B;
      }
      if ((O2_B_FLAGS_5F & 8) == 0) {
        bVar3 = O2_FB_FLAGS_BANK1_6C & 4;
        O2_FB_FLAGS_BANK1_6C = bVar2;
        if (bVar3 == 0) goto LAB_c606;
        puVar6 = &CAL_O2_FB_STEP_81FD;
      }
      else {
        O2_B_FLAGS_5F = O2_B_FLAGS_5F & 0xf7;
        O2_FB_FLAGS_BANK1_6C = bVar2;
        LEARN_O2_ADAPTIVE_BANK1();
        puVar6 = &CAL_O2_FB_SKIP_81FF;
      }
      puVar7 = puVar6;
      if ((((ENGINE_THROTTLE_STATE_FLAGS_57 & 0x20) != 0) &&
          (puVar7 = puVar6 + 2, (MODE_FLAGS_53 & 0x20) != 0)) &&
         ((COOLANT_THRESH_FLAGS_4A & 0x80) != 0)) {
        puVar7 = puVar6 + 4;
      }
      if ((O2_B_FLAGS_5F & 1) == 0) {
        bVar1 = CARRY2(_TMP_Y_SAVE_24,*puVar7);
        _TMP_Y_SAVE_24 = _TMP_Y_SAVE_24 + *puVar7;
        if (bVar1) {
          _TMP_Y_SAVE_24 = 0xffff;
        }
      }
      else {
        bVar1 = _TMP_Y_SAVE_24 < *puVar7;
        _TMP_Y_SAVE_24 = _TMP_Y_SAVE_24 - *puVar7;
        if (bVar1) {
          _TMP_Y_SAVE_24 = 0;
        }
      }
    }
  }
  else {
    bVar2 = O2_FB_FLAGS_BANK1_6C | 2;
    bVar3 = O2_FB_FLAGS_BANK1_6C & 4;
    _TMP_Y_SAVE_24 = O2_FB_CORR_BANK_BDF_154;
    O2_FB_FLAGS_BANK1_6C = bVar2;
    if ((bVar3 != 0) &&
       ((_TMP_Y_SAVE_24 = O2_FB_CORR_BANK_BDF_154 + CAL_O2_FB_STEP_81FD,
        CARRY2(O2_FB_CORR_BANK_BDF_154,CAL_O2_FB_STEP_81FD) ||
        (CAL_O2_FB_RAMP_MAX_820F < _TMP_Y_SAVE_24)))) {
      _TMP_Y_SAVE_24 = CAL_O2_FB_RAMP_MAX_820F;
    }
  }
LAB_c606:
  O2_FB_CORR_BANK_BDF_154 = CAL_O2_FB_MAX_820B;
  if ((O2_FB_FLAGS_BANK1_6C & 2) != 0) {
    O2_FB_CORR_BANK_BDF_154 = CAL_O2_FB_RAMP_MAX_820F;
  }
  if (_TMP_Y_SAVE_24 < O2_FB_CORR_BANK_BDF_154) {
    O2_FB_CORR_BANK_BDF_154 = _TMP_Y_SAVE_24;
  }
  if (O2_FB_CORR_BANK_BDF_154 < CAL_O2_FB_MIN_820D) {
    O2_FB_CORR_BANK_BDF_154 = CAL_O2_FB_MIN_820D;
  }
  O2_FB_FLAGS_BANK1_6C = O2_FB_FLAGS_BANK1_6C & 0x8b;
  return;
}


// ===== UPDATE_O2_FEEDBACK_BANK2_158 @ c630

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Bank-2 closed-loop O2 integrator: 0x158 (neutral 0x400) +/- step 81FD/81FF(+4 if 57.5,+8 if
   53.5&&4A.7) per rev-tick 6D.2 using rich flag 61.0, resets to 0x400 on 6D.6/open loop, +8217 on
   PRC-off edge 6D.5, preset 8219 (6D.4), restore 0x15A+8212 after idle (0x191), O2-check ramp when
   62.2&&0x122; clamps 820D..820B (820F when ramp); calls LEARN_O2_ADAPTIVE_BANK2 on 61.3 (sensor
   switch) [strong] */

void UPDATE_O2_FEEDBACK_BANK2_158(void)

{
  bool bVar1;
  byte bVar2;
  byte bVar3;
  ushort uVar4;
  byte bVar5;
  ushort *puVar6;
  ushort *puVar7;
  
  if ((((((O2_A_DIAG_FLAGS_62 & 4) == 0) || (O2_A_ACTIVATION_TIMER_0122 == '\0')) ||
       ((~DTC_FLAGS_ENGINE_7C & 0x80) != 0)) ||
      (((~DTC_FLAGS_SENSOR_7E & 8) != 0 || ((ENGINE_FUEL_STATE_67 & 0x80) == 0)))) ||
     (((RPM_IDLE_FLAGS_42 & 1) == 0 || ((~ENGINE_THROTTLE_STATE_FLAGS_57 & 0x80) != 0)))) {
    bVar2 = O2_FB_FLAGS_BANK2_6D & 0xfd;
    if ((~bVar2 & 0x80) == 0) {
      O2_A_FLAGS_61 = O2_A_FLAGS_61 | 8;
      _TMP_Y_SAVE_24 = 0x400;
      O2_FB_FLAGS_BANK2_6D = bVar2;
    }
    else {
      uVar4 = O2_FB_CORR_BANK_ACE_158;
      if ((O2_FB_FLAGS_BANK2_6D & 0x40) != 0) {
        uVar4 = 0x400;
      }
      _TMP_Y_SAVE_24 = uVar4;
      if (((O2_FB_FLAGS_BANK2_6D & 0x20) != 0) &&
         ((CARRY2(uVar4,CAL_O2_FB_PRC_OFF_STEP_8217) ||
          (_TMP_Y_SAVE_24 = uVar4 + CAL_O2_FB_PRC_OFF_STEP_8217,
          CAL_O2_FB_MAX_820B < uVar4 + CAL_O2_FB_PRC_OFF_STEP_8217)))) {
        _TMP_Y_SAVE_24 = CAL_O2_FB_MAX_820B;
      }
      if ((((O2_FB_FLAGS_BANK2_6D & 0x10) != 0) && ((O2_A_FLAGS_61 & 1) != 0)) &&
         (_TMP_Y_SAVE_24 = CAL_O2_FB_PRESET_PRC_8219, CAL_O2_FB_MAX_820B < CAL_O2_FB_PRESET_PRC_8219
         )) {
        _TMP_Y_SAVE_24 = CAL_O2_FB_MAX_820B;
      }
      if ((((~ENGINE_THROTTLE_STATE_FLAGS_57 & 0x80) == 0) && (O2_FB_RESTORE_TIMER_191 != '\0')) &&
         ((bVar5 = (byte)O2_FB_SAVED_BANK_ACE_15A,
          bVar3 = (byte)((ushort)O2_FB_SAVED_BANK_ACE_15A >> 8),
          _TMP_Y_SAVE_24 =
               CONCAT11(bVar3 + CARRY1(bVar5,CAL_O2_FB_RESTORE_OFFSET_8212),
                        bVar5 + CAL_O2_FB_RESTORE_OFFSET_8212),
          CARRY1(bVar3,CARRY1(bVar5,CAL_O2_FB_RESTORE_OFFSET_8212)) ||
          (CAL_O2_FB_MAX_820B < _TMP_Y_SAVE_24)))) {
        _TMP_Y_SAVE_24 = CAL_O2_FB_MAX_820B;
      }
      if ((O2_A_FLAGS_61 & 8) == 0) {
        bVar3 = O2_FB_FLAGS_BANK2_6D & 4;
        O2_FB_FLAGS_BANK2_6D = bVar2;
        if (bVar3 == 0) goto LAB_c70d;
        puVar6 = &CAL_O2_FB_STEP_81FD;
      }
      else {
        O2_A_FLAGS_61 = O2_A_FLAGS_61 & 0xf7;
        O2_FB_FLAGS_BANK2_6D = bVar2;
        LEARN_O2_ADAPTIVE_BANK2();
        puVar6 = &CAL_O2_FB_SKIP_81FF;
      }
      puVar7 = puVar6;
      if ((((ENGINE_THROTTLE_STATE_FLAGS_57 & 0x20) != 0) &&
          (puVar7 = puVar6 + 2, (MODE_FLAGS_53 & 0x20) != 0)) &&
         ((COOLANT_THRESH_FLAGS_4A & 0x80) != 0)) {
        puVar7 = puVar6 + 4;
      }
      if ((O2_A_FLAGS_61 & 1) == 0) {
        bVar1 = CARRY2(_TMP_Y_SAVE_24,*puVar7);
        _TMP_Y_SAVE_24 = _TMP_Y_SAVE_24 + *puVar7;
        if (bVar1) {
          _TMP_Y_SAVE_24 = 0xffff;
        }
      }
      else {
        bVar1 = _TMP_Y_SAVE_24 < *puVar7;
        _TMP_Y_SAVE_24 = _TMP_Y_SAVE_24 - *puVar7;
        if (bVar1) {
          _TMP_Y_SAVE_24 = 0;
        }
      }
    }
  }
  else {
    bVar2 = O2_FB_FLAGS_BANK2_6D | 2;
    bVar3 = O2_FB_FLAGS_BANK2_6D & 4;
    _TMP_Y_SAVE_24 = O2_FB_CORR_BANK_ACE_158;
    O2_FB_FLAGS_BANK2_6D = bVar2;
    if ((bVar3 != 0) &&
       ((_TMP_Y_SAVE_24 = O2_FB_CORR_BANK_ACE_158 + CAL_O2_FB_STEP_81FD,
        CARRY2(O2_FB_CORR_BANK_ACE_158,CAL_O2_FB_STEP_81FD) ||
        (CAL_O2_FB_RAMP_MAX_820F < _TMP_Y_SAVE_24)))) {
      _TMP_Y_SAVE_24 = CAL_O2_FB_RAMP_MAX_820F;
    }
  }
LAB_c70d:
  O2_FB_CORR_BANK_ACE_158 = CAL_O2_FB_MAX_820B;
  if ((O2_FB_FLAGS_BANK2_6D & 2) != 0) {
    O2_FB_CORR_BANK_ACE_158 = CAL_O2_FB_RAMP_MAX_820F;
  }
  if (_TMP_Y_SAVE_24 < O2_FB_CORR_BANK_ACE_158) {
    O2_FB_CORR_BANK_ACE_158 = _TMP_Y_SAVE_24;
  }
  if (O2_FB_CORR_BANK_ACE_158 < CAL_O2_FB_MIN_820D) {
    O2_FB_CORR_BANK_ACE_158 = CAL_O2_FB_MIN_820D;
  }
  O2_FB_FLAGS_BANK2_6D = O2_FB_FLAGS_BANK2_6D & 0x8b;
  return;
}


// ===== UPDATE_O2_FEEDBACK_ENABLE_FLAGS @ c737

/* Sets 6B.1 (enrich map 0x13C <= 8209, hyst 820A), 6B.2 (closed loop allowed: 6B.1 && 67.7 normal
   fuel mode && !7C.7), 6C.7/6D.7 per bank (needs O2 status 5F.4/61.4 set, 5F.5/61.5 clear; on start
   with PRC PB4 active sets 6C.4/6D.4), 6C.6/6D.6 reset on throttle-closed entry 57.7, converts rev
   tick 6B.0 into 6C.2/6D.2 [strong] */

void UPDATE_O2_FEEDBACK_ENABLE_FLAGS(void)

{
  byte bVar1;
  
  bVar1 = CAL_O2_CL_ENRICH_THRESH_8209;
  if (((OUTPUT_REQUEST_FLAGS_6B & 2) == 0) ||
     (bVar1 = CAL_O2_CL_ENRICH_THRESH_8209 + CAL_O2_CL_ENRICH_HYST_820A,
     !CARRY1(CAL_O2_CL_ENRICH_THRESH_8209,CAL_O2_CL_ENRICH_HYST_820A))) {
    if (bVar1 < WARMUP_ENRICH_013C) {
      OUTPUT_REQUEST_FLAGS_6B = OUTPUT_REQUEST_FLAGS_6B & 0xfd;
    }
    else {
      OUTPUT_REQUEST_FLAGS_6B = OUTPUT_REQUEST_FLAGS_6B | 2;
    }
  }
  if ((((OUTPUT_REQUEST_FLAGS_6B & 2) == 0) || ((ENGINE_FUEL_STATE_67 & 0x80) == 0)) ||
     ((~DTC_FLAGS_ENGINE_7C & 0x80) != 0)) {
    OUTPUT_REQUEST_FLAGS_6B = OUTPUT_REQUEST_FLAGS_6B & 0xfb;
  }
  else {
    OUTPUT_REQUEST_FLAGS_6B = OUTPUT_REQUEST_FLAGS_6B | 4;
  }
  if ((((OUTPUT_REQUEST_FLAGS_6B & 4) == 0) || ((O2_B_FLAGS_5F & 0x10) == 0)) ||
     ((~O2_B_FLAGS_5F & 0x20) != 0)) {
    O2_FB_FLAGS_BANK1_6C = O2_FB_FLAGS_BANK1_6C & 0x7f;
  }
  else {
    if ((((~O2_FB_FLAGS_BANK1_6C & 0x80) == 0) && ((~IAT_FLAGS_50 & 4) == 0)) &&
       (bVar1 = PIA_PORTB_DDRB, (~bVar1 & 0x10) == 0)) {
      O2_FB_FLAGS_BANK1_6C = O2_FB_FLAGS_BANK1_6C | 0x10;
    }
    O2_FB_FLAGS_BANK1_6C = O2_FB_FLAGS_BANK1_6C | 0x80;
  }
  if ((((OUTPUT_REQUEST_FLAGS_6B & 4) == 0) || ((O2_A_FLAGS_61 & 0x10) == 0)) ||
     ((~O2_A_FLAGS_61 & 0x20) != 0)) {
    O2_FB_FLAGS_BANK2_6D = O2_FB_FLAGS_BANK2_6D & 0x7f;
  }
  else {
    if ((((~O2_FB_FLAGS_BANK2_6D & 0x80) == 0) && ((~IAT_FLAGS_50 & 4) == 0)) &&
       (bVar1 = PIA_PORTB_DDRB, (~bVar1 & 0x10) == 0)) {
      O2_FB_FLAGS_BANK2_6D = O2_FB_FLAGS_BANK2_6D | 0x10;
    }
    O2_FB_FLAGS_BANK2_6D = O2_FB_FLAGS_BANK2_6D | 0x80;
  }
  if ((ENGINE_THROTTLE_STATE_FLAGS_57 & 0x80) == 0) {
    OUTPUT_STATE_FLAGS_6A = OUTPUT_STATE_FLAGS_6A & 0xf7;
  }
  else {
    if (((~OUTPUT_STATE_FLAGS_6A & 8) == 0) && ((~ENGINE_STATE_FLAGS_58 & 0x80) == 0)) {
      O2_FB_FLAGS_BANK2_6D = O2_FB_FLAGS_BANK2_6D | 0x40;
      O2_FB_FLAGS_BANK1_6C = O2_FB_FLAGS_BANK1_6C | 0x40;
    }
    OUTPUT_STATE_FLAGS_6A = OUTPUT_STATE_FLAGS_6A | 8;
  }
  if ((OUTPUT_REQUEST_FLAGS_6B & 1) != 0) {
    O2_FB_FLAGS_BANK2_6D = O2_FB_FLAGS_BANK2_6D | 4;
    O2_FB_FLAGS_BANK1_6C = O2_FB_FLAGS_BANK1_6C | 4;
  }
  OUTPUT_REQUEST_FLAGS_6B = OUTPUT_REQUEST_FLAGS_6B & 0xfe;
  return;
}


// ===== DETECT_PRC_SOLENOID_OFF_EDGE @ c7da

/* Reads PIA PB4 (PRC solenoid output latch, active low); on PB4 0->1 (solenoid switched off) sets
   6C.5/6D.5 = add richen step 8217 to both O2 integrators; 6A.2 = PB4 was low [working] */

void DETECT_PRC_SOLENOID_OFF_EDGE(void)

{
  byte bVar1;
  
  bVar1 = PIA_PORTB_DDRB;
  if ((bVar1 & 0x10) == 0) {
    OUTPUT_STATE_FLAGS_6A = OUTPUT_STATE_FLAGS_6A | 2;
  }
  else {
    if ((OUTPUT_STATE_FLAGS_6A & 2) != 0) {
      O2_FB_FLAGS_BANK2_6D = O2_FB_FLAGS_BANK2_6D | 0x20;
      O2_FB_FLAGS_BANK1_6C = O2_FB_FLAGS_BANK1_6C | 0x20;
    }
    OUTPUT_STATE_FLAGS_6A = OUTPUT_STATE_FLAGS_6A & 0xfd;
  }
  return;
}


// ===== SET_O2_FB_RESTORE_TIMER_191 @ c7f4

/* 0x191 = 8211 while throttle closed 57.7 (and 67.5 or !67.4), 0 when open; non-zero 0x191 lets the
   integrators restart from saved 0x156/0x15A (8211=0 in this cal => disabled) [working] */

void SET_O2_FB_RESTORE_TIMER_191(void)

{
  undefined1 uVar1;
  
  uVar1 = 0;
  if ((((ENGINE_THROTTLE_STATE_FLAGS_57 & 0x80) == 0) ||
      (uVar1 = CAL_O2_FB_RESTORE_TIME_8211, (~ENGINE_FUEL_STATE_67 & 0x20) != 0)) ||
     ((ENGINE_FUEL_STATE_67 & 0x10) != 0)) {
    O2_FB_RESTORE_TIMER_191 = uVar1;
  }
  return;
}


// ===== LEARN_O2_ADAPTIVE_BANK1 @ c808

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Bank-1 adaptive learning: sums 0x154>>3 and airflow BB>>4 over 821C samples after delay 0x168,
   then writes KAM pair 0x07/0x06 (learned correction, 0x80 neutral, clamp 821E..821D, complement in
   0x06) and 0x09/0x08 (airflow reference), delta to 0x166, sets valid bit7 of KAM 0x13/0x12 and
   6C.3 [strong] */

void LEARN_O2_ADAPTIVE_BANK1(void)

{
  short sVar1;
  short sVar2;
  byte bVar6;
  ushort uVar3;
  ushort uVar4;
  byte bVar7;
  undefined2 uVar5;
  byte bVar8;
  
  if ((SYS_FLAGS_38 & 1) != 0) {
    O2_LEARN_SUM_FB_BANK1_15E = 0;
    O2_LEARN_SUM_AIRFLOW_BANK1_162 = 0;
    O2_LEARN_SAMPLE_COUNTER_BANK1_169 = CAL_O2_LEARN_SAMPLES_821C;
    return;
  }
  if (O2_LEARN_DELAY_COUNTER_168 != '\0') {
    O2_LEARN_SAMPLE_COUNTER_BANK1_169 = CAL_O2_LEARN_SAMPLES_821C;
    O2_LEARN_SUM_AIRFLOW_BANK1_162 = 0;
    O2_LEARN_SUM_FB_BANK1_15E = 0;
    return;
  }
  sVar1 = (AIRFLOW_RATE_BB >> 4) + O2_LEARN_SUM_AIRFLOW_BANK1_162;
  if (CARRY2(AIRFLOW_RATE_BB >> 4,O2_LEARN_SUM_AIRFLOW_BANK1_162)) {
    sVar1 = -1;
  }
  sVar2 = (O2_FB_CORR_BANK_BDF_154 >> 3) + O2_LEARN_SUM_FB_BANK1_15E;
  if (CARRY2(O2_FB_CORR_BANK_BDF_154 >> 3,O2_LEARN_SUM_FB_BANK1_15E)) {
    sVar2 = -1;
  }
  if (O2_LEARN_SAMPLE_COUNTER_BANK1_169 == '\0') {
    O2_LEARN_SUM_FB_BANK1_15E = 0;
    O2_LEARN_SUM_AIRFLOW_BANK1_162 = 0;
    O2_LEARN_SAMPLE_COUNTER_BANK1_169 = CAL_O2_LEARN_SAMPLES_821C;
    return;
  }
  if ((char)(O2_LEARN_SAMPLE_COUNTER_BANK1_169 + -1) != '\0') {
    O2_LEARN_SUM_FB_BANK1_15E = sVar2;
    O2_LEARN_SUM_AIRFLOW_BANK1_162 = sVar1;
    O2_LEARN_SAMPLE_COUNTER_BANK1_169 = O2_LEARN_SAMPLE_COUNTER_BANK1_169 + -1;
    return;
  }
  O2_LEARN_SUM_FB_BANK1_15E = sVar2;
  O2_LEARN_SUM_AIRFLOW_BANK1_162 = sVar1;
  _PTR_WORK_26 = LIB_DIV_X16_BY_A8();
  bVar7 = (byte)(_PTR_WORK_26 >> 8);
  if ((_KAM_O2_LEARN_VALID_INV_12 & 0x80) == 0) {
    if (bVar7 == 0) {
      uVar4 = _PTR_WORK_26;
      if ((byte)_PTR_WORK_26 < CAL_O2_LEARN_MIN_821E) {
        uVar4 = (ushort)CAL_O2_LEARN_MIN_821E;
      }
      bVar7 = (byte)uVar4;
      if (CAL_O2_LEARN_MAX_821D < (byte)uVar4) goto LAB_c8c4;
    }
    else {
LAB_c8c4:
      bVar7 = CAL_O2_LEARN_MAX_821D;
    }
    O2_LEARN_DELTA_BANK1_166 = bVar7 + 0x80;
    _KAM_O2_LEARN_CORR_BANK1_INV_06 = CONCAT11(~bVar7,bVar7);
    _KAM_O2_LEARN_VALID_INV_12 =
         CONCAT11(~(KAM_O2_LEARN_VALID_13 | 0x80),KAM_O2_LEARN_VALID_13) | 0x80;
    uVar5 = LIB_DIV_X16_BY_A8();
    if ((char)((ushort)uVar5 >> 8) != '\0') {
      uVar5 = 0xff;
    }
    _KAM_O2_LEARN_AIRFLOW_BANK1_INV_08 = CONCAT11(~(byte)uVar5,(byte)uVar5);
    goto LAB_c8eb;
  }
  bVar6 = (byte)(_PTR_WORK_26 >> 1);
  uVar3 = CONCAT11((bVar7 >> 1) + CARRY1(bVar6,KAM_O2_LEARN_CORR_BANK1_07),
                   bVar6 + KAM_O2_LEARN_CORR_BANK1_07);
  uVar4 = uVar3 - 0x40;
  if (uVar3 < 0x40) {
LAB_c882:
    uVar4 = (ushort)CAL_O2_LEARN_MIN_821E;
LAB_c885:
    bVar7 = (byte)uVar4;
    if (CAL_O2_LEARN_MAX_821D < (byte)uVar4) goto LAB_c88a;
  }
  else {
    if ((char)(uVar4 >> 8) == '\0') {
      if ((byte)uVar4 < CAL_O2_LEARN_MIN_821E) goto LAB_c882;
      goto LAB_c885;
    }
LAB_c88a:
    bVar7 = CAL_O2_LEARN_MAX_821D;
  }
  O2_LEARN_DELTA_BANK1_166 = bVar7 - KAM_O2_LEARN_CORR_BANK1_07;
  _KAM_O2_LEARN_CORR_BANK1_INV_06 = CONCAT11(~bVar7,bVar7);
  uVar5 = LIB_DIV_X16_BY_A8();
  bVar8 = (byte)uVar5;
  bVar6 = (byte)((ushort)uVar5 >> 8);
  bVar7 = bVar6 + CARRY1(bVar8,KAM_O2_LEARN_AIRFLOW_BANK1_09);
  if ((CARRY1(bVar6,CARRY1(bVar8,KAM_O2_LEARN_AIRFLOW_BANK1_09))) ||
     (bVar6 = (byte)(CONCAT11(bVar7,bVar8 + KAM_O2_LEARN_AIRFLOW_BANK1_09) >> 1), bVar7 >> 1 != 0))
  {
    bVar6 = 0xff;
  }
  _KAM_O2_LEARN_AIRFLOW_BANK1_INV_08 = CONCAT11(~bVar6,bVar6);
LAB_c8eb:
  O2_FB_FLAGS_BANK1_6C = O2_FB_FLAGS_BANK1_6C | 8;
  O2_LEARN_SUM_FB_BANK1_15E = 0;
  O2_LEARN_SUM_AIRFLOW_BANK1_162 = 0;
  O2_LEARN_SAMPLE_COUNTER_BANK1_169 = CAL_O2_LEARN_SAMPLES_821C;
  return;
}


// ===== LEARN_O2_ADAPTIVE_BANK2 @ c8fd

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Bank-2 twin of LEARN_O2_ADAPTIVE_BANK1: 0x158/BB sums 0x160/0x164, counter 0x16A, KAM 0x0B/0x0A
   and 0x0D/0x0C, delta 0x167, valid bit6 of 0x13, sets 6D.3 [strong] */

void LEARN_O2_ADAPTIVE_BANK2(void)

{
  short sVar1;
  short sVar2;
  byte bVar6;
  ushort uVar3;
  ushort uVar4;
  byte bVar7;
  undefined2 uVar5;
  byte bVar8;
  
  if ((SYS_FLAGS_38 & 1) != 0) {
    O2_LEARN_SUM_FB_BANK2_160 = 0;
    O2_LEARN_SUM_AIRFLOW_BANK2_164 = 0;
    O2_LEARN_SAMPLE_COUNTER_BANK2_16A = CAL_O2_LEARN_SAMPLES_821C;
    return;
  }
  if (O2_LEARN_DELAY_COUNTER_168 != '\0') {
    O2_LEARN_SAMPLE_COUNTER_BANK2_16A = CAL_O2_LEARN_SAMPLES_821C;
    O2_LEARN_SUM_AIRFLOW_BANK2_164 = 0;
    O2_LEARN_SUM_FB_BANK2_160 = 0;
    return;
  }
  sVar1 = (AIRFLOW_RATE_BB >> 4) + O2_LEARN_SUM_AIRFLOW_BANK2_164;
  if (CARRY2(AIRFLOW_RATE_BB >> 4,O2_LEARN_SUM_AIRFLOW_BANK2_164)) {
    sVar1 = -1;
  }
  sVar2 = (O2_FB_CORR_BANK_ACE_158 >> 3) + O2_LEARN_SUM_FB_BANK2_160;
  if (CARRY2(O2_FB_CORR_BANK_ACE_158 >> 3,O2_LEARN_SUM_FB_BANK2_160)) {
    sVar2 = -1;
  }
  if (O2_LEARN_SAMPLE_COUNTER_BANK2_16A == '\0') {
    O2_LEARN_SUM_FB_BANK2_160 = 0;
    O2_LEARN_SUM_AIRFLOW_BANK2_164 = 0;
    O2_LEARN_SAMPLE_COUNTER_BANK2_16A = CAL_O2_LEARN_SAMPLES_821C;
    return;
  }
  if ((char)(O2_LEARN_SAMPLE_COUNTER_BANK2_16A + -1) != '\0') {
    O2_LEARN_SUM_FB_BANK2_160 = sVar2;
    O2_LEARN_SUM_AIRFLOW_BANK2_164 = sVar1;
    O2_LEARN_SAMPLE_COUNTER_BANK2_16A = O2_LEARN_SAMPLE_COUNTER_BANK2_16A + -1;
    return;
  }
  O2_LEARN_SUM_FB_BANK2_160 = sVar2;
  O2_LEARN_SUM_AIRFLOW_BANK2_164 = sVar1;
  _PTR_WORK_26 = LIB_DIV_X16_BY_A8();
  bVar7 = (byte)(_PTR_WORK_26 >> 8);
  if ((_KAM_O2_LEARN_VALID_INV_12 & 0x40) == 0) {
    if (bVar7 == 0) {
      uVar4 = _PTR_WORK_26;
      if ((byte)_PTR_WORK_26 < CAL_O2_LEARN_MIN_821E) {
        uVar4 = (ushort)CAL_O2_LEARN_MIN_821E;
      }
      bVar7 = (byte)uVar4;
      if (CAL_O2_LEARN_MAX_821D < (byte)uVar4) goto LAB_c9b9;
    }
    else {
LAB_c9b9:
      bVar7 = CAL_O2_LEARN_MAX_821D;
    }
    O2_LEARN_DELTA_BANK2_167 = bVar7 + 0x80;
    _KAM_O2_LEARN_CORR_BANK2_INV_0A = CONCAT11(~bVar7,bVar7);
    _KAM_O2_LEARN_VALID_INV_12 =
         CONCAT11(~(KAM_O2_LEARN_VALID_13 | 0x40),KAM_O2_LEARN_VALID_13) | 0x40;
    uVar5 = LIB_DIV_X16_BY_A8();
    if ((char)((ushort)uVar5 >> 8) != '\0') {
      uVar5 = 0xff;
    }
    _KAM_O2_LEARN_AIRFLOW_BANK2_INV_0C = CONCAT11(~(byte)uVar5,(byte)uVar5);
    goto LAB_c9e0;
  }
  bVar6 = (byte)(_PTR_WORK_26 >> 1);
  uVar3 = CONCAT11((bVar7 >> 1) + CARRY1(bVar6,KAM_O2_LEARN_CORR_BANK2_0B),
                   bVar6 + KAM_O2_LEARN_CORR_BANK2_0B);
  uVar4 = uVar3 - 0x40;
  if (uVar3 < 0x40) {
LAB_c977:
    uVar4 = (ushort)CAL_O2_LEARN_MIN_821E;
LAB_c97a:
    bVar7 = (byte)uVar4;
    if (CAL_O2_LEARN_MAX_821D < (byte)uVar4) goto LAB_c97f;
  }
  else {
    if ((char)(uVar4 >> 8) == '\0') {
      if ((byte)uVar4 < CAL_O2_LEARN_MIN_821E) goto LAB_c977;
      goto LAB_c97a;
    }
LAB_c97f:
    bVar7 = CAL_O2_LEARN_MAX_821D;
  }
  O2_LEARN_DELTA_BANK2_167 = bVar7 - KAM_O2_LEARN_CORR_BANK2_0B;
  _KAM_O2_LEARN_CORR_BANK2_INV_0A = CONCAT11(~bVar7,bVar7);
  uVar5 = LIB_DIV_X16_BY_A8();
  bVar8 = (byte)uVar5;
  bVar6 = (byte)((ushort)uVar5 >> 8);
  bVar7 = bVar6 + CARRY1(bVar8,KAM_O2_LEARN_AIRFLOW_BANK2_0D);
  if ((CARRY1(bVar6,CARRY1(bVar8,KAM_O2_LEARN_AIRFLOW_BANK2_0D))) ||
     (bVar6 = (byte)(CONCAT11(bVar7,bVar8 + KAM_O2_LEARN_AIRFLOW_BANK2_0D) >> 1), bVar7 >> 1 != 0))
  {
    bVar6 = 0xff;
  }
  _KAM_O2_LEARN_AIRFLOW_BANK2_INV_0C = CONCAT11(~bVar6,bVar6);
LAB_c9e0:
  O2_FB_FLAGS_BANK2_6D = O2_FB_FLAGS_BANK2_6D | 8;
  O2_LEARN_SUM_FB_BANK2_160 = 0;
  O2_LEARN_SUM_AIRFLOW_BANK2_164 = 0;
  O2_LEARN_SAMPLE_COUNTER_BANK2_16A = CAL_O2_LEARN_SAMPLES_821C;
  return;
}


// ===== APPLY_O2_ADAPTIVE_BANK1_15C @ c9f2

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* If KAM 0x13.7 valid: 0x15C = 0x80 + (L07-0x80)*(L09*256/(BB>>4))/256 (learned additive injector
   correction scaled by 1/airflow), else 0x80; on new learn (6C.3) moves the learned delta out of
   integrator 0x154 (clamp 820D..820B) [strong] */

void APPLY_O2_ADAPTIVE_BANK1_15C(void)

{
  char cVar1;
  byte bVar2;
  ushort uVar3;
  
  if ((KAM_O2_LEARN_VALID_13 & 0x80) == 0) {
    O2_LEARN_CORR_BANK_BDF_15C = -0x80;
  }
  else {
    uVar3 = LIB_DIV_X16_BY_A8((ushort)KAM_O2_LEARN_AIRFLOW_BANK1_09 << 8);
    if ((char)(uVar3 >> 8) != '\0') {
      uVar3 = 0xff;
    }
    _TMP_Y_SAVE_24 = CONCAT11((char)uVar3,DAT_0025);
    if (KAM_O2_LEARN_CORR_BANK1_07 < 0x80) {
      cVar1 = -(char)((ushort)(byte)-(KAM_O2_LEARN_CORR_BANK1_07 + 0x80) * (uVar3 & 0xff) >> 8);
    }
    else {
      cVar1 = (char)((ushort)(byte)(KAM_O2_LEARN_CORR_BANK1_07 + 0x80) * (uVar3 & 0xff) >> 8);
    }
    O2_LEARN_CORR_BANK_BDF_15C = cVar1 + -0x80;
    if ((O2_FB_FLAGS_BANK1_6C & 8) != 0) {
      bVar2 = O2_LEARN_DELTA_BANK1_166;
      if ((char)O2_LEARN_DELTA_BANK1_166 < '\0') {
        bVar2 = -O2_LEARN_DELTA_BANK1_166;
      }
      _TMP_Y_SAVE_24 = (ushort)bVar2 * (uVar3 & 0xff) >> 5;
      if ((char)O2_LEARN_DELTA_BANK1_166 < '\0') {
        uVar3 = O2_FB_CORR_BANK_BDF_154 + _TMP_Y_SAVE_24;
        if (CARRY2(O2_FB_CORR_BANK_BDF_154,_TMP_Y_SAVE_24)) {
          uVar3 = 0xffff;
        }
      }
      else {
        uVar3 = O2_FB_CORR_BANK_BDF_154 - _TMP_Y_SAVE_24;
        if (O2_FB_CORR_BANK_BDF_154 < _TMP_Y_SAVE_24) {
          uVar3 = 0;
        }
      }
      if (uVar3 < CAL_O2_FB_MIN_820D) {
        uVar3 = CAL_O2_FB_MIN_820D;
      }
      O2_FB_CORR_BANK_BDF_154 = uVar3;
      if (CAL_O2_FB_MAX_820B < uVar3) {
        O2_FB_CORR_BANK_BDF_154 = CAL_O2_FB_MAX_820B;
      }
      O2_FB_FLAGS_BANK1_6C = O2_FB_FLAGS_BANK1_6C & 0xf7;
    }
  }
  return;
}


// ===== APPLY_O2_ADAPTIVE_BANK2_15D @ ca6e

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Bank-2 twin of APPLY_O2_ADAPTIVE_BANK1_15C (KAM 0x0B/0x0D, flag 0x13.6, output 0x15D, integrator
   0x158, flag 6D.3) [strong] */

void APPLY_O2_ADAPTIVE_BANK2_15D(void)

{
  char cVar1;
  byte bVar2;
  ushort uVar3;
  
  if ((KAM_O2_LEARN_VALID_13 & 0x40) == 0) {
    O2_LEARN_CORR_BANK_ACE_15D = -0x80;
  }
  else {
    uVar3 = LIB_DIV_X16_BY_A8((ushort)KAM_O2_LEARN_AIRFLOW_BANK2_0D << 8);
    if ((char)(uVar3 >> 8) != '\0') {
      uVar3 = 0xff;
    }
    _TMP_Y_SAVE_24 = CONCAT11((char)uVar3,DAT_0025);
    if (KAM_O2_LEARN_CORR_BANK2_0B < 0x80) {
      cVar1 = -(char)((ushort)(byte)-(KAM_O2_LEARN_CORR_BANK2_0B + 0x80) * (uVar3 & 0xff) >> 8);
    }
    else {
      cVar1 = (char)((ushort)(byte)(KAM_O2_LEARN_CORR_BANK2_0B + 0x80) * (uVar3 & 0xff) >> 8);
    }
    O2_LEARN_CORR_BANK_ACE_15D = cVar1 + -0x80;
    if ((O2_FB_FLAGS_BANK2_6D & 8) != 0) {
      bVar2 = O2_LEARN_DELTA_BANK2_167;
      if ((char)O2_LEARN_DELTA_BANK2_167 < '\0') {
        bVar2 = -O2_LEARN_DELTA_BANK2_167;
      }
      _TMP_Y_SAVE_24 = (ushort)bVar2 * (uVar3 & 0xff) >> 5;
      if ((char)O2_LEARN_DELTA_BANK2_167 < '\0') {
        uVar3 = O2_FB_CORR_BANK_ACE_158 + _TMP_Y_SAVE_24;
        if (CARRY2(O2_FB_CORR_BANK_ACE_158,_TMP_Y_SAVE_24)) {
          uVar3 = 0xffff;
        }
      }
      else {
        uVar3 = O2_FB_CORR_BANK_ACE_158 - _TMP_Y_SAVE_24;
        if (O2_FB_CORR_BANK_ACE_158 < _TMP_Y_SAVE_24) {
          uVar3 = 0;
        }
      }
      if (uVar3 < CAL_O2_FB_MIN_820D) {
        uVar3 = CAL_O2_FB_MIN_820D;
      }
      O2_FB_CORR_BANK_ACE_158 = uVar3;
      if (CAL_O2_FB_MAX_820B < uVar3) {
        O2_FB_CORR_BANK_ACE_158 = CAL_O2_FB_MAX_820B;
      }
      O2_FB_FLAGS_BANK2_6D = O2_FB_FLAGS_BANK2_6D & 0xf7;
    }
  }
  return;
}


// ===== UPDATE_O2_LEARN_DELAY_168 @ caea

/* Learning-allowed delay: 0x168 reloaded with 821B unless both banks closed loop (6C.7,6D.7),
   !38.0, 77.5, 48.1 (coolant), PRC off (PB4=1), no sensor faults 7E.0/1/3; counts down to 0 =>
   learning sample window open [strong] */

void UPDATE_O2_LEARN_DELAY_168(void)

{
  byte bVar1;
  char cVar2;
  
  cVar2 = CAL_O2_LEARN_DELAY_821B;
  if (((((((~SYS_FLAGS_38 & 1) == 0) && ((O2_FB_FLAGS_BANK1_6C & 0x80) != 0)) &&
        ((O2_FB_FLAGS_BANK2_6D & 0x80) != 0)) &&
       (((ISC_STATUS_FLAGS_77 & 0x20) != 0 && ((COOLANT_FLAGS_48 & 2) != 0)))) &&
      ((bVar1 = PIA_PORTB_DDRB, (bVar1 & 0x10) != 0 &&
       (((~DTC_FLAGS_SENSOR_7E & 8) == 0 && ((~DTC_FLAGS_SENSOR_7E & 2) == 0)))))) &&
     ((~DTC_FLAGS_SENSOR_7E & 1) == 0)) {
    if (O2_LEARN_DELAY_COUNTER_168 == '\0') {
      return;
    }
    cVar2 = O2_LEARN_DELAY_COUNTER_168 + -1;
  }
  O2_LEARN_DELAY_COUNTER_168 = cVar2;
  return;
}


// ===== INIT_08 @ cb30

/* Ignition/spark init (keep user name; suggested INIT_08_IGNITION): spark mode 6F/70=1, flags 72.x
   = current switch states, 2C00/01/02/04 = 8E22 reference, 2C12/2C13=0x2B, dwell 2C3F=8E20<<6,
   2C3A=FF (fixed reference spark), 2C47/2C46 counters, knock timers 2C4D, calls CALC_* init
   routines [confirmed] */

void INIT_08(void)

{
  SPARK_MODE_6F = 1;
  SPARK_MODE_ISR_70 = 1;
  if ((ENGINE_STATE_FLAGS_58 & 0x10) == 0) {
    IGN_PREV_INPUTS_72 = IGN_PREV_INPUTS_72 & 0x7f;
  }
  else {
    IGN_PREV_INPUTS_72 = IGN_PREV_INPUTS_72 | 0x80;
  }
  if ((ENGINE_FUEL_STATE_67 & 0x10) == 0) {
    IGN_PREV_INPUTS_72 = IGN_PREV_INPUTS_72 & 0xbf;
  }
  else {
    IGN_PREV_INPUTS_72 = IGN_PREV_INPUTS_72 | 0x40;
  }
  UPDATE_IDLE_ENTRY_TIMER_2C22();
  CALC_SPARK_AFTERSTART_CORR_2C14();
  SPARK_ADVANCE_LIMITED_2C01 = CAL_SPARK_ADVANCE_FIXED_8E22;
  SPARK_ADVANCE_OUTPUT_2C02._0_1_ = CAL_SPARK_ADVANCE_FIXED_8E22;
  SPARK_ADVANCE_TARGET_2C00 = CAL_SPARK_ADVANCE_FIXED_8E22;
  SPARK_ADVANCE_BASE_2C04 = CAL_SPARK_ADVANCE_FIXED_8E22;
  SPARK_MAP_BASE_2C13 = 0x2b;
  SPARK_IDLE_BASE_2C12 = 0x2b;
  CALC_SPARK_COOLANT_CORR_2C0B();
  CALC_SPARK_ADVANCE_LIMIT_2C09();
  SPARK_ADVANCE_MAX_2C0A = SPARK_ADVANCE_MAX_CALC_2C09;
  SPARK_CORR_IDLE_SPEED_2C0F = 0x80;
  SPARK_CORR_ALTREF_2C0D = 0x80;
  DWELL_TIME_2C3F = (ushort)CAL_DWELL_MAX_CRANK_8E20 << 6;
  SW1_STEP_COUNTER_2C23 = 0x80;
  if ((MODE_FLAGS_53 & 0x20) == 0) {
    IGN_PREV_INPUTS_72 = IGN_PREV_INPUTS_72 & 0xfe;
  }
  else {
    IGN_PREV_INPUTS_72 = IGN_PREV_INPUTS_72 | 1;
  }
  SW2_STEP_COUNTER_2C24 = 0x80;
  if ((MODE_FLAGS_53 & 0x10) == 0) {
    IGN_PREV_INPUTS_72 = IGN_PREV_INPUTS_72 & 0xfd;
  }
  else {
    IGN_PREV_INPUTS_72 = IGN_PREV_INPUTS_72 | 2;
  }
  SW3_STEP_COUNTER_2C25 = 0x80;
  if ((MODE_FLAGS_53 & 2) == 0) {
    IGN_PREV_INPUTS_72 = IGN_PREV_INPUTS_72 & 0xfb;
  }
  else {
    IGN_PREV_INPUTS_72 = IGN_PREV_INPUTS_72 | 4;
  }
  IGN_STATE_2C3A = 0xff;
  IGN_FIXED_SPARK_COUNT_2C47 = CAL_FIXED_SPARK_COUNT_8E1B;
  if (CAL_FIXED_SPARK_COUNT_8E1B != '\0') {
    IGN_FIXED_SPARK_COUNT_2C47 = CAL_FIXED_SPARK_COUNT_8E1B + -1;
  }
  IGN_KNOCK_TIMER_2C46 = CAL_IGN_STALL_TIMEOUT_8E1E;
  CALC_DWELL_VS_BATTERY_2C42();
  KNOCK_MAXRETARD_HOLD_TIMER_2C4D = (ushort)CAL_KNOCK_RETARD_HOLD_8492 << 2;
  SPI_LEVEL_OUT_2C52 = 0xff;
  SPI_SEND_LEVEL_BYTE_2C52();
  TIME_SINCE_IDLE_EXIT_2C1C = CAL_IDLE_EXIT_TIME_8487;
  if ((~STATE_FLAGS_49 & 0x80) == 0) {
    OCTANE_MAP_REVERT_TIMER_2C21 = CAL_OCTANE_MAP_REVERT_DELAY_84A3;
  }
  else {
    IGN_KNOCK_FLAGS_71 = IGN_KNOCK_FLAGS_71 | 1;
  }
  CALC_KNOCK_RETARD_MAX_2C4F();
  return;
}


// ===== CALC_DWELL_TIME_START_2C3F @ cbfc

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Dwell time 2C3F: cranking (55.0 starter) = min(E9*8E1D/256, 8E20<<6); else if !45.0 (low rpm) =
   max(0, E9/16 + 2C42 - 8E1F*8) [strong] */

ushort CALC_DWELL_TIME_START_2C3F(ushort param_1,ushort param_2)

{
  ushort uVar1;
  
  if ((SWITCH_INPUTS_55 & 1) == 0) {
    if ((~RPM_FLAGS_45 & 1) != 0) {
      return param_1;
    }
    _TMP_Y_SAVE_24 = (ushort)CAL_DWELL_LOWRPM_OFFSET_8E1F * 8;
    uVar1 = (ENGINE_PERIOD_CURRENT_E9 >> 4) + DWELL_BASE_BATTERY_2C42;
    if (CARRY2(ENGINE_PERIOD_CURRENT_E9 >> 4,DWELL_BASE_BATTERY_2C42)) {
      uVar1 = 0xffff;
    }
    DWELL_TIME_2C3F = uVar1 + (ushort)CAL_DWELL_LOWRPM_OFFSET_8E1F * -8;
    if (uVar1 < _TMP_Y_SAVE_24) {
      DWELL_TIME_2C3F = 0;
    }
  }
  else {
    DWELL_TIME_2C3F = LIB_MUL_X16_A8_SHR8();
    param_2 = (ushort)CAL_DWELL_MAX_CRANK_8E20 << 6;
    _TMP_Y_SAVE_24 = param_2;
    if (param_2 < DWELL_TIME_2C3F) {
      DWELL_TIME_2C3F = param_2;
    }
  }
  return param_2;
}


// ===== CALC_DWELL_TIME_RUN_2C3F @ cc40

/* Dwell time when running above rpm band 45.0 and not cranking: 2C3F = min(EF*8E1C/256, battery
   dwell 2C42) [strong] */

void CALC_DWELL_TIME_RUN_2C3F(void)

{
  if (((~SWITCH_INPUTS_55 & 1) == 0) && ((RPM_FLAGS_45 & 1) != 0)) {
    DWELL_TIME_2C3F = LIB_MUL_X16_A8_SHR8();
    if (DWELL_BASE_BATTERY_2C42 < DWELL_TIME_2C3F) {
      DWELL_TIME_2C3F = DWELL_BASE_BATTERY_2C42;
    }
  }
  return;
}


// ===== CALC_DWELL_VS_BATTERY_2C42 @ cc5d

/* 2C42 = table 8E53 (11 pts) vs battery voltage B8 clamp 0x53..0xF3 step 0x10, result <<5 (TCNT
   ticks); falling with voltage [strong] */

void CALC_DWELL_VS_BATTERY_2C42(void)

{
  byte bVar1;
  byte bVar2;
  ushort uVar3;
  
  bVar1 = BATTERY_VOLTAGE_B8;
  if (0xf3 < BATTERY_VOLTAGE_B8) {
    bVar1 = 0xf3;
  }
  bVar2 = bVar1 + 0xad;
  if (bVar1 < 0x53) {
    bVar2 = 0;
  }
  uVar3 = LIB_INTERP1D_U8((ushort)bVar2 * 0x10,&TBL_DWELL_VS_BATTERY_8E53);
  DWELL_BASE_BATTERY_2C42 = uVar3 >> 3;
  return;
}


// ===== CALC_SPARK_LATENCY_VS_RPM_2C41 @ cc7a

/* 2C41 = table 8560 (14 pts) vs engine speed DE (GET_DE_NORMALIZED); used *4 as time offset
   subtracted from spark delay [working] */

void CALC_SPARK_LATENCY_VS_RPM_2C41(void)

{
  undefined1 extraout_A;
  
  GET_DE_NORMALIZED();
  LIB_INTERP1D_U8(&TBL_SPARK_LATENCY_VS_RPM_8560);
  SPARK_LATENCY_COMP_2C41 = extraout_A;
  return;
}


// ===== CHECK_IGNITION_STALL_TIMEOUT @ cc87

/* Slow-task decrement of 2C46 (reloaded 8E1E by every event-A); at 0 (no crank events): spark mode
   6F/70=1, force PA7/OC1 high (no dwell) via TOC1, arm 1054, 2C3A=FF, 2C47=8E1B, clear 73.2
   [strong] */

void CHECK_IGNITION_STALL_TIMEOUT(void)

{
  short sVar1;
  byte bVar2;
  
  if ((IGN_KNOCK_TIMER_2C46 == '\0') ||
     (IGN_KNOCK_TIMER_2C46 = IGN_KNOCK_TIMER_2C46 + -1, IGN_KNOCK_TIMER_2C46 == '\0')) {
    SPARK_MODE_6F = 1;
    SPARK_MODE_ISR_70 = 1;
    sVar1 = HC11_TCNT_100E;
    MCU_TOC1_1016 = sVar1 + 10;
    bVar2 = MCU_OC1D_100D;
    MCU_OC1D_100D = bVar2 | 0x80;
    RAM1054 = sVar1 + 10;
    bVar2 = MCU_CUSTOM_CAP_CTL_50_1050;
    MCU_CUSTOM_CAP_CTL_50_1050 = bVar2 & 0xfb;
    IGN_STATE_2C3A = 0xff;
    IGN_FIXED_SPARK_COUNT_2C47 = CAL_FIXED_SPARK_COUNT_8E1B;
    KNOCK_HW_FLAGS_73 = KNOCK_HW_FLAGS_73 & 0xfb;
  }
  return;
}


// ===== SELECT_SPARK_MODE_6F @ ccc1

/* 6F = 1 fixed reference (7C.7 or cranking 55.0&&!43.4 or stalled 2C46=0), 2 fixed 847D (only if
   847C!=0, disabled), 4 idle (throttle closed 57.7 and !45.2), 8 main map (else) [strong] */

void SELECT_SPARK_MODE_6F(void)

{
  SPARK_MODE_6F = 1;
  if (((((~DTC_FLAGS_ENGINE_7C & 0x80) == 0) &&
       ((((SWITCH_INPUTS_55 & 1) == 0 || ((RPM_FLAGS_43 & 0x10) != 0)) &&
        (IGN_KNOCK_TIMER_2C46 != '\0')))) &&
      (SPARK_MODE_6F = 2, CAL_FIXED_SPARK_ENABLE_847C == '\0')) &&
     ((SPARK_MODE_6F = 4, (ENGINE_THROTTLE_STATE_FLAGS_57 & 0x80) == 0 || ((RPM_FLAGS_45 & 4) != 0))
     )) {
    SPARK_MODE_6F = 8;
  }
  return;
}


// ===== CALC_SPARK_ADVANCE_LIMIT_2C09 @ ccea

/* WARNING: Removing unreachable block (RAM,0xcd1a) */
/* 2C09 = clamp(2C13+2C0B+2C14+84CB-0x2B, 0..8497) when mode 1/4 and running conditions (55.7 clear,
   74.5, 77.4, !43.0), else 8497; copied to 2C0A as max advance [strong] */

void CALC_SPARK_ADVANCE_LIMIT_2C09(void)

{
  byte bVar1;
  byte bVar2;
  
  SPARK_ADVANCE_MAX_CALC_2C09 = CAL_SPARK_ADVANCE_MAX_8497;
  if (((((SPARK_MODE_6F & 5) != 0) && ((~SWITCH_INPUTS_55 & 0x80) == 0)) &&
      ((ISC_MODE_FLAGS_74 & 0x20) != 0)) &&
     ((((ISC_STATUS_FLAGS_77 & 0x10) != 0 && ((~RPM_FLAGS_43 & 1) == 0)) &&
      ((bVar1 = SPARK_MAP_BASE_2C13 + SPARK_CORR_COOLANT_2C0B + SPARK_CORR_AFTERSTART_2C14,
       bVar2 = bVar1 + CAL_SPARK_LIMIT_MARGIN_84CB, SPARK_ADVANCE_MAX_CALC_2C09 = bVar2 - 0x2b,
       (bool)(CARRY1(SPARK_MAP_BASE_2C13,SPARK_CORR_COOLANT_2C0B) +
              CARRY1(SPARK_MAP_BASE_2C13 + SPARK_CORR_COOLANT_2C0B,SPARK_CORR_AFTERSTART_2C14) +
             CARRY1(bVar1,CAL_SPARK_LIMIT_MARGIN_84CB)) != bVar2 < 0x2b ||
       (CAL_SPARK_ADVANCE_MAX_8497 < SPARK_ADVANCE_MAX_CALC_2C09)))))) {
    SPARK_ADVANCE_MAX_CALC_2C09 = CAL_SPARK_ADVANCE_MAX_8497;
  }
  return;
}


// ===== CALC_SPARK_ADVANCE_TARGET_2C00 @ cd2c

/* WARNING: Removing unreachable block (RAM,0xcd79) */
/* WARNING: Removing unreachable block (RAM,0xcdd8) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Spark advance target: mode4 base=2C12+2C0B+2C14+2C0F-0xAB, mode8
   base=2C13+2C0B+2C14+2C0C+2C0D-2C15-0xAB, 2C04=avg(old,base); 2C00 = 2C04 + max(2C16,2C18,2C1A) -
   max(2C10,2C17,2C19,2C1B) (idle) or 2C04 - max(2C11,2C29,2C0E,2C10) (map), mode2 = 847D, mode1
   untouched; copies 2C09->2C0A, 6F->70 [confirmed] */

void CALC_SPARK_ADVANCE_TARGET_2C00(void)

{
  bool bVar1;
  byte bVar2;
  ushort uVar3;
  short sVar4;
  byte bVar5;
  byte bVar6;
  
  SPARK_ADVANCE_TARGET_2C00 = CAL_SPARK_ADVANCE_FIXED_8E22;
  if ((~SPARK_MODE_6F & 1) == 0) {
    if ((SPARK_MODE_6F & 4) == 0) {
      if ((SPARK_MODE_6F & 8) == 0) goto LAB_cd8f;
      bVar5 = SPARK_MAP_BASE_2C13 + SPARK_CORR_COOLANT_2C0B + SPARK_CORR_AFTERSTART_2C14;
      bVar6 = bVar5 + SPARK_CORR_EGR_2C0C;
      bVar2 = bVar6 + SPARK_CORR_ALTREF_2C0D;
      uVar3 = CONCAT11((CARRY1(SPARK_MAP_BASE_2C13,SPARK_CORR_COOLANT_2C0B) +
                        CARRY1(SPARK_MAP_BASE_2C13 + SPARK_CORR_COOLANT_2C0B,
                               SPARK_CORR_AFTERSTART_2C14) + CARRY1(bVar5,SPARK_CORR_EGR_2C0C) +
                       CARRY1(bVar6,SPARK_CORR_ALTREF_2C0D)) - (bVar2 < SPARK_RETARD_IAT_2C15),
                       bVar2 - SPARK_RETARD_IAT_2C15);
    }
    else {
      bVar5 = SPARK_IDLE_BASE_2C12 + SPARK_CORR_COOLANT_2C0B + SPARK_CORR_AFTERSTART_2C14;
      uVar3 = CONCAT11(CARRY1(SPARK_IDLE_BASE_2C12,SPARK_CORR_COOLANT_2C0B) +
                       CARRY1(SPARK_IDLE_BASE_2C12 + SPARK_CORR_COOLANT_2C0B,
                              SPARK_CORR_AFTERSTART_2C14) + CARRY1(bVar5,SPARK_CORR_IDLE_SPEED_2C0F)
                       ,bVar5 + SPARK_CORR_IDLE_SPEED_2C0F);
    }
    _TMP_Y_SAVE_24 = 0xab;
    sVar4 = uVar3 - 0xab;
    if (uVar3 < 0xab) {
      sVar4 = 0;
    }
    if ((char)((ushort)sVar4 >> 8) != '\0') {
      sVar4 = 0xff;
    }
    SPARK_ADVANCE_TARGET_2C00 =
         (byte)(SPARK_ADVANCE_BASE_2C04 + (byte)sVar4) >> 1 |
         CARRY1(SPARK_ADVANCE_BASE_2C04,(byte)sVar4) << 7;
  }
  SPARK_ADVANCE_BASE_2C04 = SPARK_ADVANCE_TARGET_2C00;
LAB_cd8f:
  if ((SPARK_MODE_6F & 1) == 0) {
    if ((SPARK_MODE_6F & 4) == 0) {
      if ((SPARK_MODE_6F & 2) == 0) {
        bVar5 = SPARK_RETARD_ACCEL_2C11;
        if (SPARK_RETARD_ACCEL_2C11 < SPARK_RETARD_SURGE_2C29) {
          bVar5 = SPARK_RETARD_SURGE_2C29;
        }
        if (bVar5 < SPARK_RETARD_SHIFT_2C0E) {
          bVar5 = SPARK_RETARD_SHIFT_2C0E;
        }
        if (bVar5 < SPARK_RETARD_FUELCUT_RECOVERY_2C10) {
          bVar5 = SPARK_RETARD_FUELCUT_RECOVERY_2C10;
        }
        bVar1 = SPARK_ADVANCE_TARGET_2C00 < bVar5;
        SPARK_ADVANCE_TARGET_2C00 = SPARK_ADVANCE_TARGET_2C00 - bVar5;
        if (bVar1) {
          SPARK_ADVANCE_TARGET_2C00 = 0;
        }
      }
      else {
        SPARK_ADVANCE_TARGET_2C00 = CAL_FIXED_SPARK_ADVANCE_847D;
      }
    }
    else {
      bVar5 = SPARK_STEP_ADV_SW1_2C16;
      if (SPARK_STEP_ADV_SW1_2C16 < SPARK_STEP_ADV_SW2_2C18) {
        bVar5 = SPARK_STEP_ADV_SW2_2C18;
      }
      if (bVar5 < SPARK_STEP_ADV_SW3_2C1A) {
        bVar5 = SPARK_STEP_ADV_SW3_2C1A;
      }
      bVar6 = SPARK_RETARD_FUELCUT_RECOVERY_2C10;
      if (SPARK_RETARD_FUELCUT_RECOVERY_2C10 < SPARK_STEP_RET_SW1_2C17) {
        bVar6 = SPARK_STEP_RET_SW1_2C17;
      }
      if (bVar6 < SPARK_STEP_RET_SW2_2C19) {
        bVar6 = SPARK_STEP_RET_SW2_2C19;
      }
      if (bVar6 < SPARK_STEP_RET_SW3_2C1B) {
        bVar6 = SPARK_STEP_RET_SW3_2C1B;
      }
      _TMP_Y_SAVE_24 = CONCAT11(bVar6,DAT_0025);
      SPARK_ADVANCE_TARGET_2C00 = (bVar5 + SPARK_ADVANCE_BASE_2C04) - bVar6;
      if (CARRY1(bVar5,SPARK_ADVANCE_BASE_2C04) != (byte)(bVar5 + SPARK_ADVANCE_BASE_2C04) < bVar6)
      {
        SPARK_ADVANCE_TARGET_2C00 = 0xff;
      }
    }
  }
  SPARK_ADVANCE_MAX_2C0A = SPARK_ADVANCE_MAX_CALC_2C09;
  SPARK_MODE_ISR_70 = SPARK_MODE_6F;
  return;
}


// ===== CALC_SPARK_RETARD_IAT_2C15 @ ce1b

/* 2C15 = table 8583 (11 pts) vs intake air temp B5 (stretched axis, extra resolution above 0xC0);
   retard grows at hot intake air [working] */

void CALC_SPARK_RETARD_IAT_2C15(void)

{
  undefined1 extraout_A;
  ushort uVar1;
  
  uVar1 = (ushort)INTAKE_AIR_TEMP_B5;
  if (0xc0 < INTAKE_AIR_TEMP_B5) {
    uVar1 = uVar1 * 2 - 0xc0;
  }
  LIB_INTERP1D_U8(uVar1 << 3,&TBL_SPARK_RETARD_VS_IAT_8583);
  SPARK_RETARD_IAT_2C15 = extraout_A;
  return;
}


// ===== CALC_SPARK_BASE_MAP_2C13 @ ce33

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* 2C13 = 2D map 8644 (15 load x 14 rpm) or knock-fallback map 8718 when 71.3, X = GET_DE (rpm), Y =
   load BD-0x200; 71.4 request clears knock retard 2C05 [strong] */

void CALC_SPARK_BASE_MAP_2C13(void)

{
  undefined1 extraout_A;
  short sVar1;
  undefined *puVar2;
  
  _LIB_SCRATCH_30 = GET_DE_NORMALIZED();
  sVar1 = ENGINE_LOAD_BD - 0x200;
  if (ENGINE_LOAD_BD < 0x200) {
    sVar1 = 0;
  }
  if ((IGN_KNOCK_FLAGS_71 & 0x10) != 0) {
    KNOCK_RETARD_2C05 = 0;
    IGN_KNOCK_FLAGS_71 = IGN_KNOCK_FLAGS_71 & 0xef;
  }
  puVar2 = &MAP_SPARK_ADVANCE_BASE_8644;
  if ((IGN_KNOCK_FLAGS_71 & 8) != 0) {
    puVar2 = &MAP_SPARK_ADVANCE_KNOCK_FALLBACK_8718;
  }
  LIB_INTERP2D_U8(sVar1,puVar2);
  SPARK_MAP_BASE_2C13 = extraout_A;
  return;
}


// ===== STUB_RTS_CE5C @ ce5c

/* Empty routine (single RTS) in the 90B3 task list [confirmed] */

void STUB_RTS_CE5C(void)

{
  return;
}


// ===== CALC_SPARK_IDLE_BASE_2C12 @ ce5d

/* 2C12 = idle advance table vs DE 0x200..0x800 (13 pts): 84CC if 58.7, 84D9 if !58.6, else 84E6
   (2C22 expired, warm 4A.7) / 84F3 (cold) / 84D9 (2C22 running) [strong] */

void CALC_SPARK_IDLE_BASE_2C12(void)

{
  undefined1 extraout_A;
  undefined *puVar1;
  
  puVar1 = &TBL_SPARK_IDLE_58B7_84CC;
  if (((((~ENGINE_STATE_FLAGS_58 & 0x80) == 0) &&
       (puVar1 = &TBL_SPARK_IDLE_DEFAULT_84D9, (ENGINE_STATE_FLAGS_58 & 0x40) != 0)) &&
      (IDLE_ENTRY_TIMER_2C22 == '\0')) &&
     (puVar1 = &TBL_SPARK_IDLE_58B6_WARM_84E6, (~COOLANT_THRESH_FLAGS_4A & 0x80) == 0)) {
    puVar1 = &TBL_SPARK_IDLE_58B6_COLD_84F3;
  }
  LIB_INTERP1D_U8(puVar1);
  SPARK_IDLE_BASE_2C12 = extraout_A;
  return;
}


// ===== UPDATE_IDLE_ENTRY_TIMER_2C22 @ ce94

/* 2C22 reloaded 84BA while throttle open (57.7 clear); counts down at idle when 58.6 or cold; used
   to select idle advance table [strong] */

void UPDATE_IDLE_ENTRY_TIMER_2C22(void)

{
  char cVar1;
  
  cVar1 = '\0';
  if (((ENGINE_THROTTLE_STATE_FLAGS_57 & 0x80) != 0) &&
     ((((~ENGINE_STATE_FLAGS_58 & 0x40) != 0 ||
       (cVar1 = CAL_IDLE_ENTRY_TIME_84BA, (~COOLANT_THRESH_FLAGS_4A & 0x80) == 0)) &&
      (cVar1 = IDLE_ENTRY_TIMER_2C22, IDLE_ENTRY_TIMER_2C22 != '\0')))) {
    cVar1 = IDLE_ENTRY_TIMER_2C22 + -1;
  }
  IDLE_ENTRY_TIMER_2C22 = cVar1;
  return;
}


// ===== TRIGGER_ACCEL_RETARD_2C1E @ ceae

/* If D5 and D4 > 8489, throttle not closed and no retard active: 2C1E = 848A (acceleration retard
   event counter) [working] */

void TRIGGER_ACCEL_RETARD_2C1E(void)

{
  if ((((CAL_ACCEL_TRIGGER_THRESH_8489 < TPS_DELTA_PREV_D5) &&
       (CAL_ACCEL_TRIGGER_THRESH_8489 < TPS_DELTA_D4)) &&
      ((~ENGINE_THROTTLE_STATE_FLAGS_57 & 0x80) == 0)) && (SPARK_RETARD_ACCEL_2C11 == '\0')) {
    ACCEL_RETARD_COUNTER_2C1E = CAL_ACCEL_RETARD_EVENTS_848A;
  }
  return;
}


// ===== CALC_SPARK_ACCEL_RETARD_2C11 @ cecc

/* 2C11 = table[10-min(2C1E,10)] from 8500/8514 (49.5) or 850A/851E (!49.5), 53.3 picks set; 0 when
   2C1E=0 or rpm band 38.6 [strong] */

void CALC_SPARK_ACCEL_RETARD_2C11(void)

{
  byte bVar1;
  undefined1 *puVar2;
  
  if ((SYS_FLAGS_38 & 0x40) != 0) {
    ACCEL_RETARD_COUNTER_2C1E = 0;
    SPARK_RETARD_ACCEL_2C11 = 0;
    return;
  }
  if (ACCEL_RETARD_COUNTER_2C1E == 0) {
    SPARK_RETARD_ACCEL_2C11 = 0;
  }
  else {
    bVar1 = ACCEL_RETARD_COUNTER_2C1E;
    if (10 < ACCEL_RETARD_COUNTER_2C1E) {
      bVar1 = 10;
    }
    if ((~STATE_FLAGS_49 & 0x20) == 0) {
      puVar2 = &TBL_ACCEL_RETARD_B_850A;
      if ((~MODE_FLAGS_53 & 8) == 0) {
        puVar2 = &TBL_ACCEL_RETARD_D_851E;
      }
    }
    else {
      puVar2 = &TBL_ACCEL_RETARD_A_8500;
      if ((~MODE_FLAGS_53 & 8) == 0) {
        puVar2 = &TBL_ACCEL_RETARD_C_8514;
      }
    }
    SPARK_RETARD_ACCEL_2C11 = puVar2[(byte)-(bVar1 - 10)];
  }
  return;
}


// ===== DEC_ACCEL_RETARD_COUNTER_2C1E @ cf0a

/* Per event-A (ISR_9397) decrement of 2C1E [confirmed] */

void DEC_ACCEL_RETARD_COUNTER_2C1E(void)

{
  if (ACCEL_RETARD_COUNTER_2C1E != '\0') {
    ACCEL_RETARD_COUNTER_2C1E = ACCEL_RETARD_COUNTER_2C1E + -1;
  }
  return;
}


// ===== CALC_SPARK_SURGE_RETARD_2C29 @ cf14

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Pushes period delta ED-E9 into history 2C34..2C39, averages 3 (6 if 46.3) /3 -> 2C32; if above
   filtered 2C33 computes retard (8488*2C1D*diff*DE) into 7-step delay line 2C2A..2C30; 2C29 =
   delayed entry (rpm bands 45.5..46.2) limited 2C31, only when 53.3 && 49.4 [working] */

void CALC_SPARK_SURGE_RETARD_2C29(void)

{
  char cVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  byte bVar5;
  byte bVar6;
  byte bVar7;
  byte bVar8;
  undefined1 uVar9;
  byte extraout_A;
  undefined1 extraout_A_00;
  undefined1 extraout_A_01;
  short sVar10;
  byte bVar12;
  ushort uVar11;
  byte *pbVar13;
  
  bVar8 = DAT_2c38;
  bVar7 = DAT_2c37;
  bVar6 = DAT_2c36;
  bVar5 = DAT_2c35;
  bVar4 = ENGINE_PERIOD_DELTA_HISTORY_2C34;
  _TMP_Y_SAVE_24 = ENGINE_PERIOD_CURRENT_E9;
  sVar10 = ENGINE_PERIOD_PREVIOUS_ED - ENGINE_PERIOD_CURRENT_E9;
  if (ENGINE_PERIOD_PREVIOUS_ED < ENGINE_PERIOD_CURRENT_E9) {
    sVar10 = 0;
  }
  if ((char)((ushort)sVar10 >> 8) != '\0') {
    sVar10 = 0xff;
  }
  bVar12 = (byte)sVar10;
  DAT_2c39 = DAT_2c38;
  DAT_2c38 = DAT_2c37;
  DAT_2c37 = DAT_2c36;
  DAT_2c36 = DAT_2c35;
  DAT_2c35 = ENGINE_PERIOD_DELTA_HISTORY_2C34;
  ENGINE_PERIOD_DELTA_HISTORY_2C34 = bVar12;
  if ((SYS_FLAGS_38 & 0x40) != 0) {
    SPARK_RETARD_SURGE_2C29 = 0;
    ENGINE_ACCEL_AVG_2C32 = 0;
    SURGE_RETARD_DELAYLINE_2C2A = 0;
    _DAT_2c2b = 0;
    _DAT_2c2d = 0;
    _DAT_2c2f = 0;
    return;
  }
  bVar2 = bVar12 + bVar4;
  bVar3 = bVar2 + bVar5;
  cVar1 = CARRY1(bVar12,bVar4) + CARRY1(bVar2,bVar5);
  uVar11 = CONCAT11(cVar1,bVar3);
  if ((RPM_FLAGS_46 & 8) != 0) {
    bVar4 = bVar3 + bVar6;
    bVar5 = bVar4 + bVar7;
    uVar11 = CONCAT11(cVar1 + CARRY1(bVar3,bVar6) + CARRY1(bVar4,bVar7) + CARRY1(bVar5,bVar8),
                      bVar5 + bVar8) >> 1;
  }
  ENGINE_ACCEL_AVG_2C32 = LIB_DIV_X16_BY_A8(uVar11);
  if (ENGINE_ACCEL_AVG_2C32 < ENGINE_ACCEL_FILTERED_2C33 ||
      (byte)(ENGINE_ACCEL_AVG_2C32 - ENGINE_ACCEL_FILTERED_2C33) == 0) {
    uVar9 = 0;
  }
  else {
    PTR_WORK_26 = ENGINE_ACCEL_AVG_2C32 - ENGINE_ACCEL_FILTERED_2C33;
    LIB_ASLD3_SAT16();
    LIB_ASLD3_SAT16((ushort)extraout_A * (ushort)PTR_WORK_26);
    _TMP_Y_SAVE_24 = CONCAT11(extraout_A_00,DAT_0025);
    LIB_MUL_X16_A8_SHR8();
    LIB_ASLD3_SAT16();
    LIB_ASLD3_SAT16();
    uVar9 = extraout_A_01;
  }
  pbVar13 = &SURGE_RETARD_DELAYLINE_2C2A;
  _DAT_2c2f = CONCAT11(DAT_2c2e,DAT_2c2f);
  _DAT_2c2d = CONCAT11(DAT_2c2c,DAT_2c2d);
  _DAT_2c2b = CONCAT11(SURGE_RETARD_DELAYLINE_2C2A,DAT_2c2b);
  SURGE_RETARD_DELAYLINE_2C2A = uVar9;
  if (((MODE_FLAGS_53 & 8) == 0) || ((~STATE_FLAGS_49 & 0x10) == 0)) {
    SPARK_RETARD_SURGE_2C29 = 0;
  }
  else {
    if ((((RPM_FLAGS_45 & 0x20) != 0) &&
        (((pbVar13 = &DAT_2c2b, (RPM_FLAGS_45 & 0x40) != 0 &&
          (pbVar13 = &DAT_2c2c, (RPM_FLAGS_45 & 0x80) != 0)) &&
         (pbVar13 = &DAT_2c2d, (RPM_FLAGS_46 & 1) != 0)))) &&
       ((pbVar13 = &DAT_2c2e, (RPM_FLAGS_46 & 2) != 0 &&
        (pbVar13 = &DAT_2c2f, (RPM_FLAGS_46 & 4) != 0)))) {
      pbVar13 = &DAT_2c30;
    }
    SPARK_RETARD_SURGE_2C29 = *pbVar13;
    if (SURGE_RETARD_MAX_2C31 < *pbVar13) {
      SPARK_RETARD_SURGE_2C29 = SURGE_RETARD_MAX_2C31;
    }
  }
  return;
}


// ===== CALC_SURGE_RETARD_LIMIT_2C31 @ cffe

/* 2C31 = table 8544 (14 pts) vs DE: max surge/tip-in retard [strong] */

void CALC_SURGE_RETARD_LIMIT_2C31(void)

{
  undefined1 extraout_A;
  
  GET_DE_NORMALIZED();
  LIB_INTERP1D_U8(&TBL_SURGE_RETARD_MAX_VS_RPM_8544);
  SURGE_RETARD_MAX_2C31 = extraout_A;
  return;
}


// ===== FILTER_ENGINE_ACCEL_2C33 @ d00b

/* 2C33 = first-order lag of 2C32 with gain 8484, forced to 0 in band 38.6 and while 71.6 (surge
   active) [strong] */

void FILTER_ENGINE_ACCEL_2C33(void)

{
  char cVar1;
  
  if ((SYS_FLAGS_38 & 0x40) != 0) {
    ENGINE_ACCEL_FILTERED_2C33 = 0;
    return;
  }
  if ((IGN_KNOCK_FLAGS_71 & 0x40) == 0) {
    if (ENGINE_ACCEL_FILTERED_2C33 < ENGINE_ACCEL_AVG_2C32) {
      cVar1 = -(char)((ushort)CAL_ACCEL_FILTER_GAIN_8484 *
                      (ushort)(byte)-(ENGINE_ACCEL_FILTERED_2C33 - ENGINE_ACCEL_AVG_2C32) >> 8);
    }
    else {
      cVar1 = (char)((ushort)CAL_ACCEL_FILTER_GAIN_8484 *
                     (ushort)(byte)(ENGINE_ACCEL_FILTERED_2C33 - ENGINE_ACCEL_AVG_2C32) >> 8);
    }
    ENGINE_ACCEL_FILTERED_2C33 = cVar1 + ENGINE_ACCEL_AVG_2C32;
  }
  else {
    ENGINE_ACCEL_FILTERED_2C33 = '\0';
  }
  return;
}


// ===== CALC_IDLE_SPEED_SPARK_CORR_2C0F @ d033

/* Idle speed feedback via spark: err = DE - idle target 2CAA, 2C0F = 0x80 -/+ err*gain(8483 if 58.7
   else 8482)/256 clamped [847E/847F] or [8480/8481]; 0x80 in band 38.2 or when held [strong] */

void CALC_IDLE_SPEED_SPARK_CORR_2C0F(void)

{
  short sVar1;
  undefined1 uVar2;
  undefined1 extraout_A;
  undefined *puVar3;
  
  uVar2 = 0x80;
  if ((SYS_FLAGS_38 & 4) != 0) {
    SPARK_CORR_IDLE_SPEED_2C0F = 0x80;
    return;
  }
  if (((((~SWITCH_INPUTS_55 & 0x80) == 0) && ((ISC_MODE_FLAGS_74 & 0x20) != 0)) &&
      ((ISC_STATUS_FLAGS_77 & 0x10) != 0)) && ((~RPM_FLAGS_43 & 1) == 0)) {
    sVar1 = ENGINE_SPEED_DE - IDLE_TARGET_RPM_2CAA;
    if (ENGINE_SPEED_DE < IDLE_TARGET_RPM_2CAA || sVar1 == 0) {
      LIB_MUL_X16_A8_SHR8(CONCAT11(-((char)-(char)sVar1 != '\0') - (char)((ushort)sVar1 >> 8),
                                   -(char)sVar1));
    }
    else {
      LIB_MUL_X16_A8_SHR8(sVar1);
    }
    puVar3 = &CAL_IDLE_SPARK_CORR_LIMITS_58B7_8480;
    if ((~ENGINE_STATE_FLAGS_58 & 0x80) == 0) {
      puVar3 = &CAL_IDLE_SPARK_CORR_LIMITS_847E;
    }
    LIB_CLAMP_A_X0MAX_X1MIN(puVar3);
    uVar2 = extraout_A;
  }
  SPARK_CORR_IDLE_SPEED_2C0F = uVar2;
  return;
}


// ===== CALC_SPARK_COOLANT_CORR_2C0B @ d09a

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* 2C0B (0x2B neutral) = cold advance: 1D table 858E/8599 vs coolant B1 when neither 58.7 nor 58.6,
   else 2D map 85A6/85F5 (11 coolant x 7 rpm 0x400..0x1C00); 53.3 selects set [strong] */

void CALC_SPARK_COOLANT_CORR_2C0B(void)

{
  undefined1 extraout_A;
  undefined1 extraout_A_00;
  ushort uVar1;
  undefined *puVar2;
  
  uVar1 = (ushort)COOLANT_TEMP_B1;
  if (0xc0 < COOLANT_TEMP_B1) {
    uVar1 = uVar1 * 2 - 0xc0;
  }
  _TMP_Y_SAVE_24 = uVar1 << 3;
  if (((~ENGINE_STATE_FLAGS_58 & 0x80) == 0) && ((~ENGINE_STATE_FLAGS_58 & 0x40) == 0)) {
    puVar2 = &TBL_SPARK_COLD_ADV_53B3_858E;
    if ((~MODE_FLAGS_53 & 8) == 0) {
      puVar2 = &TBL_SPARK_COLD_ADV_8599;
    }
    LIB_INTERP1D_U8(puVar2);
    SPARK_CORR_COOLANT_2C0B = extraout_A;
  }
  else {
    uVar1 = ENGINE_SPEED_DE;
    if (0x1c00 < ENGINE_SPEED_DE) {
      uVar1 = 0x1c00;
    }
    _LIB_SCRATCH_30 = uVar1 - 0x400;
    if (uVar1 < 0x400) {
      _LIB_SCRATCH_30 = 0;
    }
    _LIB_SCRATCH_30 = _LIB_SCRATCH_30 >> 2;
    puVar2 = &MAP_SPARK_COLD_ADV_53B3_85A6;
    if ((~MODE_FLAGS_53 & 8) == 0) {
      puVar2 = &MAP_SPARK_COLD_ADV_85F5;
    }
    LIB_INTERP2D_U8(_TMP_Y_SAVE_24,puVar2);
    SPARK_CORR_COOLANT_2C0B = extraout_A_00;
  }
  return;
}


// ===== CALC_SPARK_AFTERSTART_CORR_2C14 @ d0ea

/* After-start advance: 2C1F = 84A9 in crank mode, 2C14 = 84A7/84A8 (53.3) while 2C1F>0 and coolant
   between 4A.0 and 4A.1 thresholds and !58.7/!58.6, else 0 [strong] */

void CALC_SPARK_AFTERSTART_CORR_2C14(void)

{
  if ((SPARK_MODE_6F & 1) != 0) {
    AFTERSTART_TIMER_2C1F = CAL_AFTERSTART_ADV_TIME_84A9;
  }
  SPARK_CORR_AFTERSTART_2C14 = 0;
  if ((((AFTERSTART_TIMER_2C1F != '\0') && ((~ENGINE_STATE_FLAGS_58 & 0x80) == 0)) &&
      ((~ENGINE_STATE_FLAGS_58 & 0x40) == 0)) &&
     ((((COOLANT_THRESH_FLAGS_4A & 1) != 0 && ((~COOLANT_THRESH_FLAGS_4A & 2) == 0)) &&
      (SPARK_CORR_AFTERSTART_2C14 = CAL_AFTERSTART_ADV_84A7, (~MODE_FLAGS_53 & 8) == 0)))) {
    SPARK_CORR_AFTERSTART_2C14 = CAL_AFTERSTART_ADV_N53B3_84A8;
  }
  return;
}


// ===== DEC_AFTERSTART_TIMER_2C1F @ d118

/* Decrement 2C1F (called from 91EB) [confirmed] */

void DEC_AFTERSTART_TIMER_2C1F(void)

{
  if (AFTERSTART_TIMER_2C1F != '\0') {
    AFTERSTART_TIMER_2C1F = AFTERSTART_TIMER_2C1F + -1;
  }
  return;
}


// ===== CALC_SPARK_EGR_CORR_2C0C @ d122

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* 2C0C = 2D map 87EC/8872 (53.3) vs DE and load BD-0x300 when 2CC0-2CC3 > 8491 and !5E.1 !7E.4
   2CC4==0 (EGR-active advance candidate), else 0; 0 in band 38.7 [working] */

void CALC_SPARK_EGR_CORR_2C0C(void)

{
  undefined1 uVar1;
  undefined1 extraout_A;
  short sVar2;
  undefined *puVar3;
  
  uVar1 = 0;
  if ((SYS_FLAGS_38 & 0x80) != 0) {
    SPARK_CORR_EGR_2C0C = 0;
    return;
  }
  if ((((~VARIANT_CODE_STRAPS_5E & 2) == 0) && ((~DTC_FLAGS_SENSOR_7E & 0x10) == 0)) &&
     (EGR_ZERO_SAMPLE_CNT_2CC4 == '\0')) {
    uVar1 = 0;
    if ((EGR_ZERO_POS_2CC3 <= EGR_POS_2CC0) &&
       (CAL_EGR_ADV_THRESH_8491 < (byte)(EGR_POS_2CC0 - EGR_ZERO_POS_2CC3))) {
      _LIB_SCRATCH_30 = GET_DE_NORMALIZED();
      sVar2 = ENGINE_LOAD_BD - 0x300;
      if (ENGINE_LOAD_BD < 0x300) {
        sVar2 = 0;
      }
      puVar3 = &MAP_SPARK_EGR_ADV_53B3_87EC;
      if ((~MODE_FLAGS_53 & 8) == 0) {
        puVar3 = &MAP_SPARK_EGR_ADV_8872;
      }
      LIB_INTERP2D_U8(sVar2,puVar3);
      uVar1 = extraout_A;
    }
  }
  SPARK_CORR_EGR_2C0C = uVar1;
  return;
}


// ===== CALC_SPARK_ALTREF_CORR_2C0D @ d164

/* 2C0D = table 8552 vs DE when 6E.0 (alternate/backup reference mode mirroring $1002.7), else 0x80
   neutral [working] */

void CALC_SPARK_ALTREF_CORR_2C0D(void)

{
  undefined1 uVar1;
  undefined1 extraout_A;
  
  uVar1 = 0x80;
  if ((SYNC_FALLBACK_STATE_6E & 1) != 0) {
    GET_DE_NORMALIZED();
    LIB_INTERP1D_U8(&TBL_SPARK_ALTREF_CORR_VS_RPM_8552);
    uVar1 = extraout_A;
  }
  SPARK_CORR_ALTREF_2C0D = uVar1;
  return;
}


// ===== UPDATE_SHIFT_RETARD_2C0E @ d177

/* 2C0E = 84A5 while 58.4 and window 2C48 running, else decays by 84A6 per call (torque-reduction
   retard, candidate EC-AT shift signal) [working] */

void UPDATE_SHIFT_RETARD_2C0E(void)

{
  char cVar1;
  
  if (((ENGINE_STATE_FLAGS_58 & 0x10) == 0) || (SHIFT_RETARD_WINDOW_2C48 == '\0')) {
    if (SPARK_RETARD_SHIFT_2C0E == 0) {
      return;
    }
    cVar1 = SPARK_RETARD_SHIFT_2C0E - CAL_SHIFT_RETARD_DECAY_84A6;
    if (SPARK_RETARD_SHIFT_2C0E < CAL_SHIFT_RETARD_DECAY_84A6) {
      cVar1 = '\0';
    }
  }
  else {
    cVar1 = CAL_SHIFT_RETARD_84A5;
  }
  SPARK_RETARD_SHIFT_2C0E = cVar1;
  return;
}


// ===== UPDATE_FUELCUT_RECOVERY_RETARD_2C10 @ d197

/* On falling edge of fuel-cut mode 67.4 (72.6 = previous) with 58.7/58.6 and 43.0: 2C10 = 848B/848C
   (53.3), then decays by 848D..8490 (57.7, 53.3); 0 if neither 58.7/58.6 [working] */

void UPDATE_FUELCUT_RECOVERY_RETARD_2C10(void)

{
  char cVar1;
  byte *pbVar2;
  
  cVar1 = '\0';
  if ((((~ENGINE_STATE_FLAGS_58 & 0x80) != 0) || ((ENGINE_STATE_FLAGS_58 & 0x40) != 0)) &&
     ((RPM_FLAGS_43 & 1) != 0)) {
    if (((~ENGINE_FUEL_STATE_67 & 0x10) == 0) && ((IGN_PREV_INPUTS_72 & 0x40) != 0)) {
      cVar1 = CAL_FUELCUT_RECOVERY_RETARD_848B;
      if ((~MODE_FLAGS_53 & 8) == 0) {
        cVar1 = CAL_FUELCUT_RECOVERY_RETARD_N53B3_848C;
      }
    }
    else {
      pbVar2 = &CAL_FUELCUT_RECOVERY_DECAY_848D;
      if ((ENGINE_THROTTLE_STATE_FLAGS_57 & 0x80) != 0) {
        pbVar2 = &CAL_FUELCUT_RECOVERY_DECAY_IDLE_848F;
      }
      if ((~MODE_FLAGS_53 & 8) == 0) {
        pbVar2 = pbVar2 + 1;
      }
      cVar1 = SPARK_RETARD_FUELCUT_RECOVERY_2C10 - *pbVar2;
      if (SPARK_RETARD_FUELCUT_RECOVERY_2C10 < *pbVar2) {
        cVar1 = '\0';
      }
    }
  }
  SPARK_RETARD_FUELCUT_RECOVERY_2C10 = cVar1;
  if ((ENGINE_FUEL_STATE_67 & 0x10) == 0) {
    IGN_PREV_INPUTS_72 = IGN_PREV_INPUTS_72 & 0xbf;
  }
  else {
    IGN_PREV_INPUTS_72 = IGN_PREV_INPUTS_72 | 0x40;
  }
  return;
}


// ===== UPDATE_LOAD_SWITCH_SPARK_STEPS @ d1df

/* Edge detect of switch inputs 53.5/53.4/53.1 (prev in 72.0/1/2) when warm 4A.7: counters
   2C23/2C24/2C25 = 0x80 +/- step (84AA..84AD,84BB..84BE) decaying to 0x80; while above 0x80 advance
   2C16/2C18/2C1A from 84AE/84BF/84C5, below retard 2C17/2C19/2C1B from 84B4/84C2/84C8 (index by
   58.7/58.6/58.2) [strong] */

void UPDATE_LOAD_SWITCH_SPARK_STEPS(void)

{
  byte bVar1;
  undefined *puVar2;
  undefined1 *puVar3;
  
  if ((COOLANT_THRESH_FLAGS_4A & 0x80) == 0) {
LAB_d213:
    if (SW1_STEP_COUNTER_2C23 != 0x80) {
      if (SW1_STEP_COUNTER_2C23 < 0x80) {
        SW1_STEP_COUNTER_2C23 = SW1_STEP_COUNTER_2C23 + 1;
      }
      else {
        SW1_STEP_COUNTER_2C23 = SW1_STEP_COUNTER_2C23 - 1;
      }
    }
  }
  else if ((MODE_FLAGS_53 & 0x20) == 0) {
    if ((IGN_PREV_INPUTS_72 & 1) == 0) goto LAB_d213;
    bVar1 = CAL_SW1_OFF_TIME_84AC;
    if ((~ENGINE_STATE_FLAGS_58 & 4) == 0) {
      bVar1 = CAL_SW1_OFF_TIME_N58B2_84AD;
    }
    SW1_STEP_COUNTER_2C23 = 0x80 - bVar1;
    if (0x80 < bVar1) {
      SW1_STEP_COUNTER_2C23 = 0;
    }
  }
  else {
    if ((~IGN_PREV_INPUTS_72 & 1) != 0) goto LAB_d213;
    bVar1 = CAL_SW_STEP_COUNTS_84AA;
    if ((~ENGINE_STATE_FLAGS_58 & 4) == 0) {
      bVar1 = CAL_SW1_ON_TIME_N58B2_84AB;
    }
    SW1_STEP_COUNTER_2C23 = bVar1 + 0x80;
    if (0x7f < bVar1) {
      SW1_STEP_COUNTER_2C23 = 0xff;
    }
  }
  if (SW1_STEP_COUNTER_2C23 == 0x80) {
    SPARK_STEP_ADV_SW1_2C16 = 0;
    SPARK_STEP_RET_SW1_2C17 = 0;
  }
  else if (SW1_STEP_COUNTER_2C23 < 0x80) {
    puVar2 = &TBL_SW1_RETARD_STEP_84B4;
    if (((~ENGINE_STATE_FLAGS_58 & 0x80) == 0) &&
       (puVar2 = &UNK_84b6, (~ENGINE_STATE_FLAGS_58 & 0x40) == 0)) {
      puVar2 = &DAT_84b8;
    }
    if ((~ENGINE_STATE_FLAGS_58 & 4) == 0) {
      puVar2 = puVar2 + 1;
    }
    SPARK_STEP_RET_SW1_2C17 = *puVar2;
    SPARK_STEP_ADV_SW1_2C16 = 0;
  }
  else {
    puVar2 = &TBL_SW_STEP_VALUES_84AE;
    if (((~ENGINE_STATE_FLAGS_58 & 0x80) == 0) &&
       (puVar2 = &UNK_84b0, (~ENGINE_STATE_FLAGS_58 & 0x40) == 0)) {
      puVar2 = &DAT_84b2;
    }
    if ((~ENGINE_STATE_FLAGS_58 & 4) == 0) {
      puVar2 = puVar2 + 1;
    }
    SPARK_STEP_ADV_SW1_2C16 = *puVar2;
    SPARK_STEP_RET_SW1_2C17 = 0;
  }
  if ((MODE_FLAGS_53 & 0x20) == 0) {
    IGN_PREV_INPUTS_72 = IGN_PREV_INPUTS_72 & 0xfe;
  }
  else {
    IGN_PREV_INPUTS_72 = IGN_PREV_INPUTS_72 | 1;
  }
  if ((COOLANT_THRESH_FLAGS_4A & 0x80) == 0) {
LAB_d295:
    if (SW2_STEP_COUNTER_2C24 != 0x80) {
      if (SW2_STEP_COUNTER_2C24 < 0x80) {
        SW2_STEP_COUNTER_2C24 = SW2_STEP_COUNTER_2C24 + 1;
      }
      else {
        SW2_STEP_COUNTER_2C24 = SW2_STEP_COUNTER_2C24 - 1;
      }
    }
  }
  else if ((MODE_FLAGS_53 & 0x10) == 0) {
    if ((IGN_PREV_INPUTS_72 & 2) == 0) goto LAB_d295;
    SW2_STEP_COUNTER_2C24 = 0x80 - CAL_SW2_OFF_TIME_84BD;
    if (0x80 < CAL_SW2_OFF_TIME_84BD) {
      SW2_STEP_COUNTER_2C24 = 0;
    }
  }
  else {
    if ((~IGN_PREV_INPUTS_72 & 2) != 0) goto LAB_d295;
    SW2_STEP_COUNTER_2C24 = CAL_SW2_ON_TIME_84BB + 0x80;
    if (0x7f < CAL_SW2_ON_TIME_84BB) {
      SW2_STEP_COUNTER_2C24 = 0xff;
    }
  }
  if (SW2_STEP_COUNTER_2C24 == 0x80) {
    SPARK_STEP_ADV_SW2_2C18 = 0;
    SPARK_STEP_RET_SW2_2C19 = 0;
  }
  else if (SW2_STEP_COUNTER_2C24 < 0x80) {
    puVar3 = &TBL_SW2_RETARD_STEP_84C2;
    if (((~ENGINE_STATE_FLAGS_58 & 0x80) == 0) &&
       (puVar3 = &DAT_84c3, (~ENGINE_STATE_FLAGS_58 & 0x40) == 0)) {
      puVar3 = &DAT_84c4;
    }
    SPARK_STEP_RET_SW2_2C19 = *puVar3;
    SPARK_STEP_ADV_SW2_2C18 = 0;
  }
  else {
    puVar3 = &TBL_SW2_ADVANCE_STEP_84BF;
    if (((~ENGINE_STATE_FLAGS_58 & 0x80) == 0) &&
       (puVar3 = &DAT_84c0, (~ENGINE_STATE_FLAGS_58 & 0x40) == 0)) {
      puVar3 = &DAT_84c1;
    }
    SPARK_STEP_ADV_SW2_2C18 = *puVar3;
    SPARK_STEP_RET_SW2_2C19 = 0;
  }
  if ((MODE_FLAGS_53 & 0x10) == 0) {
    IGN_PREV_INPUTS_72 = IGN_PREV_INPUTS_72 & 0xfd;
  }
  else {
    IGN_PREV_INPUTS_72 = IGN_PREV_INPUTS_72 | 2;
  }
  if ((COOLANT_THRESH_FLAGS_4A & 0x80) != 0) {
    if ((MODE_FLAGS_53 & 2) == 0) {
      if ((IGN_PREV_INPUTS_72 & 4) != 0) {
        SW3_STEP_COUNTER_2C25 = 0x80 - CAL_SW3_OFF_TIME_84BE;
        if (0x80 < CAL_SW3_OFF_TIME_84BE) {
          SW3_STEP_COUNTER_2C25 = 0;
        }
        goto LAB_d316;
      }
    }
    else if ((~IGN_PREV_INPUTS_72 & 4) == 0) {
      SW3_STEP_COUNTER_2C25 = CAL_SW3_ON_TIME_84BC + 0x80;
      if (0x7f < CAL_SW3_ON_TIME_84BC) {
        SW3_STEP_COUNTER_2C25 = 0xff;
      }
      goto LAB_d316;
    }
  }
  if (SW3_STEP_COUNTER_2C25 != 0x80) {
    if (SW3_STEP_COUNTER_2C25 < 0x80) {
      SW3_STEP_COUNTER_2C25 = SW3_STEP_COUNTER_2C25 + 1;
    }
    else {
      SW3_STEP_COUNTER_2C25 = SW3_STEP_COUNTER_2C25 - 1;
    }
  }
LAB_d316:
  if (SW3_STEP_COUNTER_2C25 == 0x80) {
    SPARK_STEP_ADV_SW3_2C1A = 0;
    SPARK_STEP_RET_SW3_2C1B = 0;
  }
  else if (SW3_STEP_COUNTER_2C25 < 0x80) {
    puVar3 = &TBL_SW3_RETARD_STEP_84C8;
    if (((~ENGINE_STATE_FLAGS_58 & 0x80) == 0) &&
       (puVar3 = &DAT_84c9, (~ENGINE_STATE_FLAGS_58 & 0x40) == 0)) {
      puVar3 = &DAT_84ca;
    }
    SPARK_STEP_RET_SW3_2C1B = *puVar3;
    SPARK_STEP_ADV_SW3_2C1A = 0;
  }
  else {
    puVar3 = &TBL_SW3_ADVANCE_STEP_84C5;
    if (((~ENGINE_STATE_FLAGS_58 & 0x80) == 0) &&
       (puVar3 = &DAT_84c6, (~ENGINE_STATE_FLAGS_58 & 0x40) == 0)) {
      puVar3 = &DAT_84c7;
    }
    SPARK_STEP_ADV_SW3_2C1A = *puVar3;
    SPARK_STEP_RET_SW3_2C1B = 0;
  }
  if ((MODE_FLAGS_53 & 2) == 0) {
    IGN_PREV_INPUTS_72 = IGN_PREV_INPUTS_72 & 0xfb;
  }
  else {
    IGN_PREV_INPUTS_72 = IGN_PREV_INPUTS_72 | 4;
  }
  return;
}


// ===== TRIGGER_SHIFT_RETARD_WINDOW_2C48 @ d358

/* On rising edge of 58.4 (prev 72.7) with 4C.1, 48.6, 45.3, !45.4, 58.6, no faults
   7C.7/7C.4/7E.0-2: 2C48 = 84A4; clears 2C48 if !4C.1 [working] */

void TRIGGER_SHIFT_RETARD_WINDOW_2C48(void)

{
  char cVar1;
  
  cVar1 = '\0';
  if ((ENGINE_STATE_FLAGS_58 & 0x10) == 0) {
    IGN_PREV_INPUTS_72 = IGN_PREV_INPUTS_72 & 0x7f;
  }
  else if ((~IGN_PREV_INPUTS_72 & 0x80) == 0) {
    cVar1 = -1;
    IGN_PREV_INPUTS_72 = IGN_PREV_INPUTS_72 | 0x80;
  }
  if ((~LOAD_FLAGS_4C & 2) == 0) {
    SHIFT_RETARD_WINDOW_2C48 = 0;
  }
  else {
    if (cVar1 == '\0') {
      return;
    }
    if ((COOLANT_FLAGS_48 & 0x40) == 0) {
      return;
    }
    if ((RPM_FLAGS_45 & 8) == 0) {
      return;
    }
    if ((~RPM_FLAGS_45 & 0x10) != 0) {
      return;
    }
    if ((ENGINE_STATE_FLAGS_58 & 0x40) == 0) {
      return;
    }
    if ((~DTC_FLAGS_ENGINE_7C & 0x80) != 0) {
      return;
    }
    if ((~DTC_FLAGS_ENGINE_7C & 0x10) != 0) {
      return;
    }
    if ((~DTC_FLAGS_SENSOR_7E & 1) != 0) {
      return;
    }
    if ((~DTC_FLAGS_SENSOR_7E & 2) != 0) {
      return;
    }
    if ((~DTC_FLAGS_SENSOR_7E & 4) != 0) {
      return;
    }
    SHIFT_RETARD_WINDOW_2C48 = CAL_SHIFT_RETARD_WINDOW_84A4;
  }
  return;
}


// ===== DEC_SHIFT_RETARD_WINDOW_2C48 @ d39f

/* Decrement 2C48 (called from 90FA) [confirmed] */

void DEC_SHIFT_RETARD_WINDOW_2C48(void)

{
  if (SHIFT_RETARD_WINDOW_2C48 != '\0') {
    SHIFT_RETARD_WINDOW_2C48 = SHIFT_RETARD_WINDOW_2C48 + -1;
  }
  return;
}


// ===== UPDATE_SURGE_RETARD_GAIN_2C1D @ d3a9

/* 2C1C = 8487 while throttle closed, then counts down; 2C1D = 8486 and 71.6 set when 58.7 and load
   rise rate C7 >= 8485 and 46.4, 49.4 (and 2C1C>0 if 46.5), else decays [working] */

void UPDATE_SURGE_RETARD_GAIN_2C1D(void)

{
  if ((ENGINE_THROTTLE_STATE_FLAGS_57 & 0x80) == 0) {
    if (TIME_SINCE_IDLE_EXIT_2C1C != '\0') {
      TIME_SINCE_IDLE_EXIT_2C1C = TIME_SINCE_IDLE_EXIT_2C1C + -1;
    }
  }
  else {
    TIME_SINCE_IDLE_EXIT_2C1C = CAL_IDLE_EXIT_TIME_8487;
  }
  if ((SYS_FLAGS_38 & 0x40) != 0) {
    SURGE_RETARD_GAIN_2C1D = 0;
    IGN_KNOCK_FLAGS_71 = IGN_KNOCK_FLAGS_71 & 0xbf;
    return;
  }
  if ((~ENGINE_STATE_FLAGS_58 & 0x80) == 0) {
    IGN_KNOCK_FLAGS_71 = IGN_KNOCK_FLAGS_71 & 0xbf;
    SURGE_RETARD_GAIN_2C1D = '\0';
  }
  else if (((LOAD_RISE_RATE_C7 < CAL_SURGE_LOAD_RATE_THRESH_8485) ||
           ((((RPM_FLAGS_46 & 0x20) != 0 && (TIME_SINCE_IDLE_EXIT_2C1C == '\0')) ||
            ((RPM_FLAGS_46 & 0x10) == 0)))) || ((STATE_FLAGS_49 & 0x10) == 0)) {
    IGN_KNOCK_FLAGS_71 = IGN_KNOCK_FLAGS_71 & 0xbf;
    if (SURGE_RETARD_GAIN_2C1D == '\0') {
      return;
    }
    SURGE_RETARD_GAIN_2C1D = SURGE_RETARD_GAIN_2C1D + -1;
  }
  else {
    IGN_KNOCK_FLAGS_71 = IGN_KNOCK_FLAGS_71 | 0x40;
    SURGE_RETARD_GAIN_2C1D = CAL_SURGE_RETARD_GAIN_8486;
  }
  return;
}


// ===== CALC_KNOCK_RETARD_MAX_2C4F @ d3fe

/* 2C4F = table 8528 (14 pts) vs DE: maximum knock retard (limit for 2C05 in D9E8) [strong] */

void CALC_KNOCK_RETARD_MAX_2C4F(void)

{
  undefined1 extraout_A;
  
  GET_DE_NORMALIZED();
  LIB_INTERP1D_U8(&TBL_KNOCK_MAX_RETARD_VS_RPM_8528);
  KNOCK_RETARD_MAX_2C4F = extraout_A;
  return;
}


// ===== DEC_KNOCK_TIMERS_2C4B_2C4D @ d40b

/* RTI-driven 16-bit decrement of knock retard recovery timers 2C4B and 2C4D [strong] */

void DEC_KNOCK_TIMERS_2C4B_2C4D(void)

{
  if (KNOCK_RETARD_HOLD_TIMER_2C4B != 0) {
    KNOCK_RETARD_HOLD_TIMER_2C4B = KNOCK_RETARD_HOLD_TIMER_2C4B + -1;
  }
  if (KNOCK_MAXRETARD_HOLD_TIMER_2C4D != 0) {
    KNOCK_MAXRETARD_HOLD_TIMER_2C4D = KNOCK_MAXRETARD_HOLD_TIMER_2C4D + -1;
  }
  return;
}


// ===== IGN_EVENT_A_HANDLER @ d424

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Ignition per crank event A (ISR_9397, 5A.7): predicted period F9 (E9 +/- delta*8478..847B), spark
   delays 2C3D (from B) and 2C3B (from A) from (8E22-2C02)*F9/256 minus 2C41*4, spark time 2C44;
   reloads stall timer 2C46; state machine 2C3A decides dwell start (TOC1, OC1D7=0) or
   fixed-reference mode (FF) using 2C47 counter and 71.7 late-spark flag [strong] */

void IGN_EVENT_A_HANDLER(void)

{
  ushort uVar1;
  byte bVar4;
  ushort uVar2;
  short sVar3;
  
  if (IGN_STATE_2C3A == -1) {
    sVar3 = HC11_TCNT_100E;
    MCU_TOC1_1016 = sVar3 + 9;
    bVar4 = MCU_OC1D_100D;
    MCU_OC1D_100D = bVar4 & 0x7f;
  }
  IGN_KNOCK_TIMER_2C46 = CAL_IGN_STALL_TIMEOUT_8E1E;
  uVar1 = ENGINE_PERIOD_CURRENT_E9;
  if (((~RPM_FLAGS_44 & 0x80) == 0) && ((RPM_FLAGS_44 & 0x40) != 0)) {
    uVar1 = LIB_MUL_X16_A8_SHR8(ENGINE_PERIOD_CURRENT_E9);
    if ((uVar1 & 0xc000) != 0) {
      uVar1 = 0xffff;
    }
    INJ_TIMER_DELTA_TMP_2A = uVar1 * 4;
    _PORTA_SNAPSHOT_2C = 0;
    uVar2 = ENGINE_PERIOD_CURRENT_E9 - ENGINE_PERIOD_PREVIOUS_ED;
    if (ENGINE_PERIOD_CURRENT_E9 < ENGINE_PERIOD_PREVIOUS_ED) {
      _PORTA_SNAPSHOT_2C = 0xffff;
      uVar2 = CONCAT11(-((char)-(char)uVar2 != '\0') - (char)(uVar2 >> 8),-(char)uVar2);
    }
    sVar3 = uVar2 + uVar1 * -4;
    if (uVar2 < INJ_TIMER_DELTA_TMP_2A || sVar3 == 0) {
      uVar1 = ENGINE_PERIOD_CURRENT_E9;
    }
    else {
      uVar1 = LIB_MUL_X16_A8_SHR8(sVar3);
      if ((uVar1 & 0xc000) != 0) {
        uVar1 = 0xffff;
      }
      uVar2 = uVar1 * 4;
      if (PORTA_SNAPSHOT_2C == '\0') {
        uVar1 = ENGINE_PERIOD_CURRENT_E9 + uVar2;
        if (CARRY2(ENGINE_PERIOD_CURRENT_E9,uVar2)) {
          uVar1 = 0xffff;
        }
      }
      else {
        uVar1 = ENGINE_PERIOD_CURRENT_E9 + uVar1 * -4;
        if (ENGINE_PERIOD_CURRENT_E9 < uVar2) {
          uVar1 = 0;
        }
      }
    }
  }
  bVar4 = SPARK_LATENCY_COMP_2C41;
  if ((SYNC_FALLBACK_STATE_6E & 1) != 0) {
    bVar4 = CAL_SPARK_LATENCY_ALTREF_8E24;
  }
  INJ_TIMER_DELTA_TMP_2A = (ushort)bVar4 << 2;
  PREDICTED_ENGINE_PERIOD_F9 = uVar1;
  if (CAL_SPARK_ADVANCE_FIXED_8E22 < SPARK_ADVANCE_OUTPUT_2C02._0_1_) {
    SPARK_DELAY_FROM_B_2C3D = 0;
  }
  else {
    uVar1 = LIB_MUL_X16_A8_SHR8();
    SPARK_DELAY_FROM_B_2C3D = (uVar1 >> 1) - INJ_TIMER_DELTA_TMP_2A;
    if (uVar1 >> 1 < INJ_TIMER_DELTA_TMP_2A) {
      SPARK_DELAY_FROM_B_2C3D = 0;
    }
  }
  _PORTA_SNAPSHOT_2C = PREDICTED_ENGINE_PERIOD_F9;
  if (CAL_SPARK_ADVANCE_FIXED_8E22 < SPARK_ADVANCE_OUTPUT_2C02._0_1_) {
    _PORTA_SNAPSHOT_2C = 0;
  }
  uVar2 = LIB_MUL_X16_A8_SHR8();
  uVar1 = uVar2 + _PORTA_SNAPSHOT_2C >> 1;
  uVar1 = CONCAT11((byte)(uVar1 >> 8) | CARRY2(uVar2,_PORTA_SNAPSHOT_2C) << 7,(char)uVar1);
  SPARK_DELAY_FROM_A_2C3B = uVar1 - INJ_TIMER_DELTA_TMP_2A;
  if (uVar1 < INJ_TIMER_DELTA_TMP_2A) {
    SPARK_DELAY_FROM_A_2C3B = 0;
  }
  SPARK_TIME_ABS_2C44 = (SPARK_DELAY_FROM_A_2C3B >> 1) + ENGINE_CAPTURE_LAST_EVENT_A_F5;
  if ((ENGINE_EDGE_INIT_FLAGS_5B & 0x10) != 0) {
    ENGINE_EDGE_INIT_FLAGS_5B = ENGINE_EDGE_INIT_FLAGS_5B & 0xef;
    IGN_FIXED_SPARK_COUNT_2C47 = '\x02';
    goto LAB_d632;
  }
  if (((~SPARK_MODE_6F & 1) == 0) && (ENGINE_EVENT_A_PERIOD_RAW_EB < 50000)) {
    if (((~RPM_FLAGS_44 & 0x20) == 0) &&
       ((((RPM_FLAGS_43 & 0x10) != 0 && (CAL_LATE_SPARK_MARGIN_8E21 < CAL_SPARK_ADVANCE_FIXED_8E22))
        && ((byte)(CAL_SPARK_ADVANCE_FIXED_8E22 - CAL_LATE_SPARK_MARGIN_8E21) <
            SPARK_ADVANCE_OUTPUT_2C02._0_1_)))) {
      INJ_TIMER_DELTA_TMP_2A = ENGINE_PERIOD_CURRENT_E9 - ENGINE_PERIOD_PREVIOUS_ED;
      if (ENGINE_PERIOD_CURRENT_E9 < ENGINE_PERIOD_PREVIOUS_ED) {
        INJ_TIMER_DELTA_TMP_2A =
             CONCAT11(-((char)-(char)INJ_TIMER_DELTA_TMP_2A != '\0') -
                      (char)(INJ_TIMER_DELTA_TMP_2A >> 8),-(char)INJ_TIMER_DELTA_TMP_2A);
      }
      uVar1 = ENGINE_PERIOD_CURRENT_E9;
      if (0x7f < (byte)(ENGINE_PERIOD_CURRENT_E9 >> 8)) {
        uVar1 = 0x7fff;
      }
      sVar3 = ((uVar1 & 0x7fff) >> 7) * (ushort)CAL_ACCEL_INSTAB_GAIN_8476;
      uVar1 = sVar3 * 2;
      if (sVar3 < 0) {
        uVar1 = 0xffff;
      }
      if (uVar1 <= INJ_TIMER_DELTA_TMP_2A) goto LAB_d559;
    }
    if (IGN_FIXED_SPARK_COUNT_2C47 != '\0') {
      IGN_FIXED_SPARK_COUNT_2C47 = IGN_FIXED_SPARK_COUNT_2C47 + -1;
    }
  }
  else {
LAB_d559:
    IGN_FIXED_SPARK_COUNT_2C47 = '\0';
    if (CAL_FIXED_SPARK_COUNT_8E1B != '\0') {
      IGN_FIXED_SPARK_COUNT_2C47 = CAL_FIXED_SPARK_COUNT_8E1B + -1;
      goto LAB_d632;
    }
  }
  if (((CAL_SPARK_ADVANCE_FIXED_8E22 < CAL_LATE_SPARK_MARGIN_8E21) ||
      ((byte)(CAL_SPARK_ADVANCE_FIXED_8E22 - CAL_LATE_SPARK_MARGIN_8E21) <
       SPARK_ADVANCE_OUTPUT_2C02._0_1_)) || ((~RPM_FLAGS_45 & 2) != 0)) {
    IGN_KNOCK_FLAGS_71 = IGN_KNOCK_FLAGS_71 & 0x7f;
  }
  else {
    IGN_KNOCK_FLAGS_71 = IGN_KNOCK_FLAGS_71 | 0x80;
  }
  if ((IGN_STATE_2C3A == '\x05') || (IGN_STATE_2C3A == '\x04')) {
    bVar4 = HC11_PORTA_1000;
    if ((~bVar4 & 0x80) == 0) {
      IGN_SCHEDULE_SPARK_AT_2C44();
    }
    IGN_STATE_2C3A = 0x16;
    return;
  }
  if ((IGN_STATE_2C3A != '\x01') && (IGN_STATE_2C3A != '\0')) {
    if (IGN_STATE_2C3A != '\b') {
LAB_d632:
      sVar3 = HC11_TCNT_100E;
      MCU_TOC1_1016 = sVar3 + 8;
      bVar4 = MCU_OC1D_100D;
      MCU_OC1D_100D = bVar4 & 0x7f;
      IGN_STATE_2C3A = 0xff;
      return;
    }
    uVar1 = (ushort)CARRY2(PREDICTED_ENGINE_PERIOD_F9,SPARK_DELAY_FROM_A_2C3B);
    if (PREDICTED_ENGINE_PERIOD_F9 + SPARK_DELAY_FROM_A_2C3B < DWELL_TIME_2C3F) {
      uVar1 = uVar1 - 1;
    }
    if (-1 < (short)uVar1) {
      if (uVar1 != 0) {
        IGN_STATE_2C3A = 0;
        return;
      }
      uVar1 = ((PREDICTED_ENGINE_PERIOD_F9 + SPARK_DELAY_FROM_A_2C3B) - DWELL_TIME_2C3F >> 1) +
              ENGINE_CAPTURE_LAST_EVENT_A_F5;
      sVar3 = HC11_TCNT_100E;
      INJ_TIMER_DELTA_TMP_2A = uVar1;
      if ((uVar1 - sVar3) - 0xc < 0xe000) goto LAB_d5d5;
    }
    sVar3 = HC11_TCNT_100E;
    uVar1 = sVar3 + 8;
LAB_d5d5:
    MCU_TOC1_1016 = uVar1;
    bVar4 = MCU_OC1D_100D;
    MCU_OC1D_100D = bVar4 & 0x7f;
    IGN_STATE_2C3A = 0;
    return;
  }
  bVar4 = HC11_PORTA_1000;
  if ((~bVar4 & 0x80) == 0) {
    IGN_SCHEDULE_SPARK_AT_2C44();
    IGN_STATE_2C3A = 0x12;
    return;
  }
  if (DWELL_TIME_2C3F <= SPARK_DELAY_FROM_A_2C3B) {
    uVar1 = (SPARK_DELAY_FROM_A_2C3B - DWELL_TIME_2C3F >> 1) + ENGINE_CAPTURE_LAST_EVENT_A_F5;
    sVar3 = HC11_TCNT_100E;
    INJ_TIMER_DELTA_TMP_2A = uVar1;
    if ((uVar1 - sVar3) - 0xc < 0xe000) goto LAB_d612;
  }
  sVar3 = HC11_TCNT_100E;
  uVar1 = sVar3 + 8;
LAB_d612:
  MCU_TOC1_1016 = uVar1;
  bVar4 = MCU_OC1D_100D;
  MCU_OC1D_100D = bVar4 & 0x7f;
  IGN_STATE_2C3A = 0x12;
  return;
}


// ===== IGN_SCHEDULE_SPARK_AT_2C44 @ d647

/* Programs TOC1 = 2C44 with OC1D7=1 (PA7 rising edge = spark), mirrors time into custom compare
   $1054 and clears $1050.2 if $1031.1; skipped when 71.7 and spark not yet reachable [strong] */

short IGN_SCHEDULE_SPARK_AT_2C44(void)

{
  byte bVar1;
  short sVar2;
  
  if (((IGN_KNOCK_FLAGS_71 & 0x80) == 0) ||
     (sVar2 = (short)&O2_LEARN_SUM_FB_BANK1_15E +
              (PREDICTED_ENGINE_PERIOD_F9 >> 1) + ENGINE_CAPTURE_LAST_EVENT_B_F7,
     -1 < sVar2 - SPARK_TIME_ABS_2C44)) {
    sVar2 = HC11_TCNT_100E;
    if ((SPARK_TIME_ABS_2C44 - sVar2) - 0x12U < 0xe000) {
      sVar2 = SPARK_TIME_ABS_2C44;
    }
    else {
      sVar2 = HC11_TCNT_100E;
      sVar2 = sVar2 + 0xe;
    }
    MCU_TOC1_1016 = sVar2;
    bVar1 = MCU_OC1D_100D;
    MCU_OC1D_100D = bVar1 | 0x80;
    bVar1 = MCU_PORT_1031;
    if ((bVar1 & 2) != 0) {
      RAM1054 = sVar2;
      bVar1 = MCU_CUSTOM_CAP_CTL_50_1050;
      MCU_CUSTOM_CAP_CTL_50_1050 = bVar1 & 0xfb;
    }
  }
  return sVar2;
}


// ===== IGN_EVENT_B_HANDLER @ d68c

/* Ignition per crank event B (ISR_9397, 5A.6): recomputes 2C44 = 2C3D/2 + F7 for late states,
   starts dwell or schedules spark, FF state fires spark at event B (fixed reference timing) and
   latches 2C02=8E22 [strong] */

void IGN_EVENT_B_HANDLER(void)

{
  byte bVar1;
  ushort uVar2;
  short sVar3;
  ushort uVar4;
  
  if (IGN_STATE_2C3A == 0xff) goto LAB_d79d;
  if (IGN_STATE_2C3A < 0x10) {
    if (IGN_STATE_2C3A == 4) {
      bVar1 = HC11_PORTA_1000;
      if ((~bVar1 & 0x80) == 0) {
        if (!CARRY2(PREDICTED_ENGINE_PERIOD_F9 >> 1,SPARK_DELAY_FROM_A_2C3B)) {
          INJ_TIMER_DELTA_TMP_2A =
               ((PREDICTED_ENGINE_PERIOD_F9 >> 1) + SPARK_DELAY_FROM_A_2C3B >> 1) +
               ENGINE_CAPTURE_LAST_EVENT_B_F7;
          sVar3 = HC11_TCNT_100E;
          if ((INJ_TIMER_DELTA_TMP_2A - sVar3) - 0x12 < 0xe000) {
            uVar2 = INJ_TIMER_DELTA_TMP_2A;
          }
          else {
            sVar3 = HC11_TCNT_100E;
            uVar2 = sVar3 + 0xe;
          }
          MCU_TOC1_1016 = uVar2;
          bVar1 = MCU_OC1D_100D;
          MCU_OC1D_100D = bVar1 | 0x80;
          bVar1 = MCU_PORT_1031;
          if ((bVar1 & 2) != 0) {
            RAM1054 = uVar2;
            bVar1 = MCU_CUSTOM_CAP_CTL_50_1050;
            MCU_CUSTOM_CAP_CTL_50_1050 = bVar1 & 0xfb;
          }
        }
        IGN_STATE_2C3A = 5;
        return;
      }
LAB_d79d:
      sVar3 = HC11_TCNT_100E;
      MCU_TOC1_1016 = sVar3 + 0xb;
      bVar1 = MCU_OC1D_100D;
      MCU_OC1D_100D = bVar1 | 0x80;
      RAM1054 = sVar3 + 0xb;
      bVar1 = MCU_CUSTOM_CAP_CTL_50_1050;
      MCU_CUSTOM_CAP_CTL_50_1050 = bVar1 & 0xfb;
      SPARK_ADVANCE_OUTPUT_2C02._0_1_ = CAL_SPARK_ADVANCE_FIXED_8E22;
      IGN_STATE_2C3A = 0;
      if (IGN_FIXED_SPARK_COUNT_2C47 != '\0') {
        IGN_STATE_2C3A = 0xff;
      }
      return;
    }
    if (IGN_STATE_2C3A == 8) {
      return;
    }
    if (IGN_STATE_2C3A != 0) goto LAB_d79d;
    uVar2 = (ENGINE_EVENT_B_PERIOD_FILTERED_EF >> 1) + SPARK_DELAY_FROM_A_2C3B;
    uVar4 = (ushort)CARRY2(ENGINE_EVENT_B_PERIOD_FILTERED_EF >> 1,SPARK_DELAY_FROM_A_2C3B);
    if (uVar2 < DWELL_TIME_2C3F) {
      uVar4 = uVar4 - 1;
    }
    if (-1 < (short)uVar4) {
      if (uVar4 != 0) {
        IGN_STATE_2C3A = 1;
        return;
      }
      INJ_TIMER_DELTA_TMP_2A = uVar2 - DWELL_TIME_2C3F >> 1;
      sVar3 = HC11_TCNT_100E;
      if ((sVar3 - ENGINE_CAPTURE_LAST_EVENT_B_F7) + 0xeU < INJ_TIMER_DELTA_TMP_2A) {
        sVar3 = INJ_TIMER_DELTA_TMP_2A + ENGINE_CAPTURE_LAST_EVENT_B_F7;
        goto LAB_d745;
      }
    }
    sVar3 = HC11_TCNT_100E;
    sVar3 = sVar3 + 8;
LAB_d745:
    MCU_TOC1_1016 = sVar3;
    bVar1 = MCU_OC1D_100D;
    MCU_OC1D_100D = bVar1 & 0x7f;
    IGN_STATE_2C3A = 1;
    return;
  }
  SPARK_TIME_ABS_2C44 = (SPARK_DELAY_FROM_B_2C3D >> 1) + ENGINE_CAPTURE_LAST_EVENT_B_F7;
  if ((IGN_STATE_2C3A == 0x14) || (IGN_STATE_2C3A == 0x16)) {
    bVar1 = HC11_PORTA_1000;
    if ((~bVar1 & 0x80) == 0) {
      IGN_SCHEDULE_SPARK_AT_2C44_ALT();
    }
    IGN_STATE_2C3A = 0x17;
    return;
  }
  if (IGN_STATE_2C3A != 0x12) goto LAB_d79d;
  bVar1 = HC11_PORTA_1000;
  if ((~bVar1 & 0x80) == 0) {
    IGN_SCHEDULE_SPARK_AT_2C44_ALT();
    IGN_STATE_2C3A = 0x13;
    return;
  }
  if (DWELL_TIME_2C3F <= SPARK_DELAY_FROM_B_2C3D) {
    uVar2 = (SPARK_DELAY_FROM_B_2C3D - DWELL_TIME_2C3F >> 1) + ENGINE_CAPTURE_LAST_EVENT_B_F7;
    sVar3 = HC11_TCNT_100E;
    INJ_TIMER_DELTA_TMP_2A = uVar2;
    if (-1 < (short)((uVar2 - sVar3) + -0xb)) goto LAB_d6e0;
  }
  sVar3 = HC11_TCNT_100E;
  uVar2 = sVar3 + 8;
LAB_d6e0:
  MCU_TOC1_1016 = uVar2;
  bVar1 = MCU_OC1D_100D;
  MCU_OC1D_100D = bVar1 & 0x7f;
  IGN_STATE_2C3A = 0x13;
  return;
}


// ===== IGN_SCHEDULE_SPARK_AT_2C44_ALT @ d7c6

/* Same as IGN_SCHEDULE_SPARK_AT_2C44 without the 71.7 check (TOC1=2C44 or now+0xE, OC1D7=1, $1054)
   [strong] */

short IGN_SCHEDULE_SPARK_AT_2C44_ALT(void)

{
  byte bVar1;
  short sVar2;
  
  sVar2 = HC11_TCNT_100E;
  if ((SPARK_TIME_ABS_2C44 - sVar2) + -0x11 < 0) {
    sVar2 = HC11_TCNT_100E;
    sVar2 = sVar2 + 0xe;
  }
  else {
    sVar2 = SPARK_TIME_ABS_2C44;
  }
  MCU_TOC1_1016 = sVar2;
  bVar1 = MCU_OC1D_100D;
  MCU_OC1D_100D = bVar1 | 0x80;
  bVar1 = MCU_PORT_1031;
  if ((bVar1 & 2) != 0) {
    RAM1054 = sVar2;
    bVar1 = MCU_CUSTOM_CAP_CTL_50_1050;
    MCU_CUSTOM_CAP_CTL_50_1050 = bVar1 & 0xfb;
  }
  return sVar2;
}


// ===== IGN_DWELL_STARTED_HANDLER @ d7f6

/* Called from TOC1 ISR / ISR_9397 when PA7 is low (dwell running): schedules the spark edge
   (TOC1=2C44 or dwell-end = TOC1+2C3F/2), states 0x14/0x04 [strong] */

void IGN_DWELL_STARTED_HANDLER(void)

{
  byte bVar1;
  short sVar2;
  
  if (IGN_STATE_2C3A != 0xff) {
    if (IGN_STATE_2C3A < 0x10) {
      sVar2 = MCU_TOC1_1016;
      INJ_TIMER_DELTA_TMP_2A = (DWELL_TIME_2C3F >> 1) + sVar2;
      sVar2 = HC11_TCNT_100E;
      if ((INJ_TIMER_DELTA_TMP_2A - sVar2) + -0x11 < 0) {
        sVar2 = HC11_TCNT_100E;
        sVar2 = sVar2 + 0xe;
      }
      else {
        sVar2 = INJ_TIMER_DELTA_TMP_2A;
      }
      MCU_TOC1_1016 = sVar2;
      bVar1 = MCU_OC1D_100D;
      MCU_OC1D_100D = bVar1 | 0x80;
      bVar1 = MCU_PORT_1031;
      if ((bVar1 & 2) != 0) {
        RAM1054 = sVar2;
        bVar1 = MCU_CUSTOM_CAP_CTL_50_1050;
        MCU_CUSTOM_CAP_CTL_50_1050 = bVar1 & 0xfb;
      }
      IGN_STATE_2C3A = 4;
    }
    else {
      if (((IGN_STATE_2C3A == 0x13) || ((IGN_KNOCK_FLAGS_71 & 0x80) == 0)) ||
         (-1 < (short)((short)&O2_LEARN_SUM_FB_BANK1_15E +
                      (((PREDICTED_ENGINE_PERIOD_F9 >> 1) + ENGINE_CAPTURE_LAST_EVENT_B_F7) -
                      SPARK_TIME_ABS_2C44)))) {
        sVar2 = HC11_TCNT_100E;
        if ((SPARK_TIME_ABS_2C44 - sVar2) + -0x11 < 0) {
          sVar2 = HC11_TCNT_100E;
          sVar2 = sVar2 + 0xe;
        }
        else {
          sVar2 = SPARK_TIME_ABS_2C44;
        }
        MCU_TOC1_1016 = sVar2;
        bVar1 = MCU_OC1D_100D;
        MCU_OC1D_100D = bVar1 | 0x80;
        bVar1 = MCU_PORT_1031;
        if ((bVar1 & 2) != 0) {
          RAM1054 = sVar2;
          bVar1 = MCU_CUSTOM_CAP_CTL_50_1050;
          MCU_CUSTOM_CAP_CTL_50_1050 = bVar1 & 0xfb;
        }
      }
      IGN_STATE_2C3A = 0x14;
    }
  }
  return;
}


// ===== SCHEDULE_IGT_DWELL_START_AND_FINAL_ADVANCE @ d888

/* TOC1 ISR part when PA7 is high (just after spark edge): 2C01 = clamp(2C00 - knock retard 2C05
   [skipped if $70&5], <=2C0A, >=CAL 8498); 2C02 = 2C01 (or ADC $94 in factory test 2CF6=A5, or CAL
   8E22 when 2C3A=FF); schedules PA7 falling edge via TOC1 at 2C54+(F9-2C3F)/2 (OC1D.7=0) and clears
   2C3A [strong] */

short SCHEDULE_IGT_DWELL_START_AND_FINAL_ADVANCE(void)

{
  short sVar1;
  byte bVar2;
  short sVar3;
  
  SPARK_EDGE_TIME_2C54 = MCU_TOC1_1016;
  SPARK_ADVANCE_LIMITED_2C01 = SPARK_ADVANCE_TARGET_2C00;
  if (((SPARK_MODE_ISR_70 & 5) == 0) &&
     (SPARK_ADVANCE_LIMITED_2C01 = SPARK_ADVANCE_TARGET_2C00 - KNOCK_RETARD_2C05,
     SPARK_ADVANCE_TARGET_2C00 < KNOCK_RETARD_2C05)) {
    SPARK_ADVANCE_LIMITED_2C01 = 0;
  }
  if (SPARK_ADVANCE_MAX_2C0A < SPARK_ADVANCE_LIMITED_2C01) {
    SPARK_ADVANCE_LIMITED_2C01 = SPARK_ADVANCE_MAX_2C0A;
  }
  if (SPARK_ADVANCE_LIMITED_2C01 < CAL_SPARK_ADVANCE_MIN_8498) {
    SPARK_ADVANCE_LIMITED_2C01 = CAL_SPARK_ADVANCE_MIN_8498;
  }
  SPARK_ADVANCE_OUTPUT_2C02._0_1_ = SPARK_ADVANCE_LIMITED_2C01;
  if (FACTORY_TEST_MODE_2CF6 == -0x5b) {
    SPARK_ADVANCE_OUTPUT_2C02._0_1_ = ADC1_TPS_RAW_94._0_1_;
  }
  if (IGN_STATE_2C3A == 0xff) {
    SPARK_ADVANCE_OUTPUT_2C02._0_1_ = CAL_SPARK_ADVANCE_FIXED_8E22;
    return CONCAT11(CAL_SPARK_ADVANCE_FIXED_8E22,FACTORY_TEST_MODE_2CF6);
  }
  if ((IGN_STATE_2C3A != 0) && (IGN_STATE_2C3A < 0x10)) {
    IGN_STATE_2C3A = 8;
    return CONCAT11(8,FACTORY_TEST_MODE_2CF6);
  }
  if (DWELL_TIME_2C3F <= PREDICTED_ENGINE_PERIOD_F9) {
    sVar3 = (PREDICTED_ENGINE_PERIOD_F9 - DWELL_TIME_2C3F >> 1) + SPARK_EDGE_TIME_2C54;
    sVar1 = HC11_TCNT_100E;
    INJ_TIMER_DELTA_TMP_2A = sVar3;
    if ((sVar3 - sVar1) - 0xcU < 0xe000) goto LAB_d8fb;
  }
  sVar3 = HC11_TCNT_100E;
  sVar3 = sVar3 + 8;
LAB_d8fb:
  MCU_TOC1_1016 = sVar3;
  bVar2 = MCU_OC1D_100D;
  MCU_OC1D_100D = bVar2 & 0x7f;
  IGN_STATE_2C3A = 0;
  return sVar3;
}


// ===== KNOCK_SET_THRESHOLD_AND_OPEN_WINDOW @ d908

/* Knock threshold 2C50 = TBL 856E[rpm]*noise ref 2C51/4 + CAL 849E (sat FF); sends ~2C50 (or ~ADC
   $AD in test mode) to the SPI level device; arms custom compare $1054 at 2C54 +
   min(F9*CAL849D,849B)/4 and sets $1050|=0C, $73.2 (window armed); if engine stopped or 2C46=0
   disarms ($1050 bit2 clr, $73.2 clr) [strong] */

void KNOCK_SET_THRESHOLD_AND_OPEN_WINDOW(void)

{
  short sVar1;
  byte bVar4;
  byte bVar5;
  ushort uVar2;
  ushort uVar3;
  short sVar6;
  
  bVar5 = ENGINE_SPEED_DE._0_1_;
  if (0x16 < ENGINE_SPEED_DE._0_1_) {
    bVar5 = 0x16;
  }
  bVar4 = bVar5 - 2;
  if (bVar5 < 2) {
    bVar4 = 0;
  }
  bVar5 = (byte)((ushort)(byte)(&TBL_KNOCK_THRESHOLD_GAIN_VS_RPM_856E)[bVar4] *
                 (ushort)KNOCK_NOISE_REF_2C51 >> 2);
  KNOCK_THRESHOLD_2C50 = bVar5 + CAL_KNOCK_THRESHOLD_OFFSET_849E;
  if ((byte)((byte)((ushort)(byte)(&TBL_KNOCK_THRESHOLD_GAIN_VS_RPM_856E)[bVar4] *
                    (ushort)KNOCK_NOISE_REF_2C51 >> 10) +
            CARRY1(bVar5,CAL_KNOCK_THRESHOLD_OFFSET_849E)) != '\0') {
    KNOCK_THRESHOLD_2C50 = 0xff;
  }
  bVar5 = KNOCK_THRESHOLD_2C50;
  if (FACTORY_TEST_MODE_2CF6 == -0x5b) {
    bVar5 = ADC_MUX_X5_FANTEMP_RAW_AD;
  }
  SPI_LEVEL_OUT_2C52 = ~bVar5;
  SPI_SEND_LEVEL_BYTE_2C52();
  if ((PREDICTED_ENGINE_PERIOD_F9 < 0xfff0) && (IGN_KNOCK_TIMER_2C46 != '\0')) {
    uVar2 = LIB_MUL_X16_A8_SHR8();
    uVar3 = uVar2 >> 1;
    if (CAL_KNOCK_WINDOW_DELAY_MAX_849B <= uVar2 >> 1) {
      uVar3 = CAL_KNOCK_WINDOW_DELAY_MAX_849B;
    }
    sVar6 = (uVar3 >> 1) + SPARK_EDGE_TIME_2C54;
    sVar1 = HC11_TCNT_100E;
    INJ_TIMER_DELTA_TMP_2A = sVar1 + 10;
    if (sVar6 - INJ_TIMER_DELTA_TMP_2A < 0) {
      sVar6 = HC11_TCNT_100E;
      sVar6 = sVar6 + 7;
    }
    RAM1054 = sVar6;
    bVar5 = MCU_CUSTOM_CAP_CTL_50_1050;
    MCU_CUSTOM_CAP_CTL_50_1050 = bVar5 | 0xc;
    KNOCK_HW_FLAGS_73 = KNOCK_HW_FLAGS_73 | 4;
  }
  else {
    sVar6 = HC11_TCNT_100E;
    RAM1054 = sVar6 + 8;
    bVar5 = MCU_CUSTOM_CAP_CTL_50_1050;
    MCU_CUSTOM_CAP_CTL_50_1050 = bVar5 & 0xfb | 8;
    KNOCK_HW_FLAGS_73 = KNOCK_HW_FLAGS_73 & 0xfb;
  }
  return;
}


// ===== KNOCK_READ_NOISE_COUNT_AND_TRACK_REF @ d9a1

/* At spark: reads custom counter $1075 (FF if overflow $1073.1) into 2C4A, clears counter
   ($1075=0,$1073=2); noise reference 2C51 += CAL 8494 (max 8495) if any pulse counted else -= 8494
   (min 8496) [strong] */

void KNOCK_READ_NOISE_COUNT_AND_TRACK_REF(void)

{
  byte bVar1;
  
  KNOCK_NOISE_COUNT_2C4A = KNOCK_PULSE_COUNT_1075;
  bVar1 = KNOCK_COUNTER_CTRL_1073;
  if ((bVar1 & 2) != 0) {
    KNOCK_NOISE_COUNT_2C4A = -1;
  }
  KNOCK_PULSE_COUNT_1075 = 0;
  KNOCK_COUNTER_CTRL_1073 = 2;
  if (KNOCK_NOISE_COUNT_2C4A == '\0') {
    bVar1 = KNOCK_NOISE_REF_2C51 - CAL_KNOCK_NOISE_REF_STEP_8494;
    if ((KNOCK_NOISE_REF_2C51 < CAL_KNOCK_NOISE_REF_STEP_8494) ||
       (KNOCK_NOISE_REF_2C51 = bVar1, bVar1 < CAL_KNOCK_NOISE_REF_MIN_8496)) {
      KNOCK_NOISE_REF_2C51 = CAL_KNOCK_NOISE_REF_MIN_8496;
    }
  }
  else {
    bVar1 = CAL_KNOCK_NOISE_REF_STEP_8494 + KNOCK_NOISE_REF_2C51;
    if ((CARRY1(CAL_KNOCK_NOISE_REF_STEP_8494,KNOCK_NOISE_REF_2C51)) ||
       (KNOCK_NOISE_REF_2C51 = bVar1, CAL_KNOCK_NOISE_REF_MAX_8495 < bVar1)) {
      KNOCK_NOISE_REF_2C51 = CAL_KNOCK_NOISE_REF_MAX_8495;
    }
  }
  return;
}


// ===== KNOCK_UPDATE_RETARD_AND_OCTANE_SWITCH @ d9e8

/* If knock window was armed ($73.2): knock count 2C49 > CAL 8499 adds CAL 849A to retard 2C05 (max
   2C4F, hold timer 2C4B/2C4D reload 8492*4), else recovers by 8493 after hold; disabled conditions
   ($4C.2,$46.6,$49.6,$46.7) zero it; knock-sensor fault $7C.4 forces max/8E23 retard and low-octane
   map; accumulates severity 2C07 in window 2C20 and sets $71.3|$71.4 (switch to alternate spark map
   8718) when 2C05>=84A0 or 2C07>=84A1 [strong] */

void KNOCK_UPDATE_RETARD_AND_OCTANE_SWITCH(void)

{
  char cVar1;
  byte bVar2;
  ushort uVar3;
  byte bVar4;
  
  if ((~KNOCK_HW_FLAGS_73 & 4) == 0) {
    return;
  }
  if (((((LOAD_FLAGS_4C & 4) == 0) || ((RPM_FLAGS_46 & 0x40) == 0)) ||
      ((STATE_FLAGS_49 & 0x40) == 0)) || ((RPM_FLAGS_46 & 0x80) != 0)) {
    KNOCK_RETARD_HOLD_TIMER_2C4B = 0;
    KNOCK_RETARD_2C05 = 0;
    if (((DTC_FLAGS_ENGINE_7C & 0x10) != 0) &&
       (KNOCK_RETARD_2C05 = KNOCK_RETARD_MAX_2C4F,
       CAL_KNOCK_RETARD_SENSOR_FAIL_8E23 < KNOCK_RETARD_MAX_2C4F)) {
      KNOCK_RETARD_2C05 = CAL_KNOCK_RETARD_SENSOR_FAIL_8E23;
    }
  }
  else if ((DTC_FLAGS_ENGINE_7C & 0x10) == 0) {
    bVar2 = 0;
    if (CAL_KNOCK_COUNT_THRESHOLD_8499 < KNOCK_WINDOW_COUNT_2C49) {
      bVar2 = CAL_KNOCK_RETARD_STEP_849A;
    }
    if (bVar2 == 0) {
      if ((KNOCK_RETARD_HOLD_TIMER_2C4B == 0) && (KNOCK_RETARD_2C05 != 0)) {
        bVar2 = KNOCK_RETARD_2C05 - CAL_KNOCK_RETARD_RECOVER_STEP_8493;
        if (KNOCK_RETARD_2C05 < CAL_KNOCK_RETARD_RECOVER_STEP_8493) {
          bVar2 = 0;
        }
        KNOCK_RETARD_HOLD_TIMER_2C4B = (ushort)CAL_KNOCK_RETARD_HOLD_8492 << 2;
        KNOCK_RETARD_2C05 = bVar2;
      }
    }
    else {
      KNOCK_RETARD_HOLD_TIMER_2C4B = (ushort)CAL_KNOCK_RETARD_HOLD_8492 << 2;
      if (KNOCK_MAXRETARD_HOLD_TIMER_2C4D == 0) {
        bVar4 = KNOCK_RETARD_2C05 - CAL_KNOCK_RETARD_RECOVER_STEP_8493;
        if (KNOCK_RETARD_2C05 < CAL_KNOCK_RETARD_RECOVER_STEP_8493) {
          bVar4 = 0;
        }
      }
      else if ((CARRY1(bVar2,KNOCK_RETARD_2C05)) ||
              (bVar4 = bVar2 + KNOCK_RETARD_2C05,
              KNOCK_RETARD_MAX_2C4F < (byte)(bVar2 + KNOCK_RETARD_2C05))) {
        bVar4 = KNOCK_RETARD_MAX_2C4F;
      }
      KNOCK_RETARD_2C05 = bVar4;
    }
  }
  else {
    KNOCK_RETARD_2C05 = KNOCK_RETARD_MAX_2C4F;
    KNOCK_RETARD_HOLD_TIMER_2C4B = 0;
  }
  if (KNOCK_RETARD_2C05 < KNOCK_RETARD_MAX_2C4F) {
    KNOCK_MAXRETARD_HOLD_TIMER_2C4D = (ushort)CAL_KNOCK_RETARD_HOLD_8492 << 2;
  }
  INJ_TIMER_DELTA_TMP_2A._0_1_ = '\0';
  if (KNOCK_RETARD_PREV_2C06 < KNOCK_RETARD_2C05) {
    bVar2 = ENGINE_SPEED_DE._0_1_;
    if (0x1c < ENGINE_SPEED_DE._0_1_) {
      bVar2 = 0x1c;
    }
    bVar4 = bVar2 - 2;
    INJ_TIMER_DELTA_TMP_2A._0_1_ = '\0';
    if (bVar2 < 2) {
      bVar4 = 0;
    }
    if ((byte)(&TBL_KNOCK_SIGNIFICANT_RETARD_VS_RPM_8536)[bVar4 >> 1] <= KNOCK_RETARD_2C05) {
      INJ_TIMER_DELTA_TMP_2A._0_1_ = -1;
    }
  }
  KNOCK_RETARD_PREV_2C06 = KNOCK_RETARD_2C05;
  cVar1 = '\0';
  if (((((~IGN_KNOCK_FLAGS_71 & 8) != 0) || ((~ENGINE_STALL_IDLE_FLAGS_3D & 0x40) != 0)) ||
      ((LOAD_FLAGS_4C & 4) == 0)) ||
     ((((RPM_FLAGS_46 & 0x40) == 0 || ((~RPM_FLAGS_46 & 0x80) != 0)) ||
      (cVar1 = CAL_KNOCK_SEVERITY_WINDOW_849F, INJ_TIMER_DELTA_TMP_2A._0_1_ != '\0')))) {
    KNOCK_SEVERITY_WINDOW_2C20 = cVar1;
  }
  uVar3 = 0;
  if (KNOCK_SEVERITY_WINDOW_2C20 != '\0') {
    if (INJ_TIMER_DELTA_TMP_2A._0_1_ == '\0') goto LAB_dafa;
    bVar4 = (byte)KNOCK_SEVERITY_SUM_2C07;
    bVar2 = (byte)(KNOCK_SEVERITY_SUM_2C07 >> 8);
    uVar3 = CONCAT11(bVar2 + CARRY1(bVar4,KNOCK_RETARD_2C05),bVar4 + KNOCK_RETARD_2C05);
    if (CARRY1(bVar2,CARRY1(bVar4,KNOCK_RETARD_2C05))) {
      uVar3 = 0xffff;
    }
  }
  KNOCK_SEVERITY_SUM_2C07 = uVar3;
LAB_dafa:
  if ((DTC_FLAGS_ENGINE_7C & 0x10) == 0) {
    if (((CAL_KNOCK_RETARD_MAPSWITCH_84A0 <= KNOCK_RETARD_2C05) ||
        (CAL_KNOCK_SEVERITY_MAPSWITCH_84A1 <= KNOCK_SEVERITY_SUM_2C07)) &&
       ((~IGN_KNOCK_FLAGS_71 & 8) == 0)) {
      IGN_KNOCK_FLAGS_71 = IGN_KNOCK_FLAGS_71 | 0x18;
    }
  }
  else {
    IGN_KNOCK_FLAGS_71 = IGN_KNOCK_FLAGS_71 & 0xef | 8;
  }
  return;
}


// ===== KNOCK_DEC_SEVERITY_WINDOW_2C20 @ db22

/* Event task ($3B.4): decrements knock severity accumulation window counter 2C20 down to 0
   (SEI-protected) [confirmed] */

void KNOCK_DEC_SEVERITY_WINDOW_2C20(void)

{
  if (KNOCK_SEVERITY_WINDOW_2C20 != '\0') {
    KNOCK_SEVERITY_WINDOW_2C20 = KNOCK_SEVERITY_WINDOW_2C20 + -1;
  }
  return;
}


// ===== UPDATE_OCTANE_MAP_REVERT @ db2e

/* Event task ($3B.6): timer 2C21 reloads CAL 84A3 while $49.7 clear and counts down while set;
   clears low-octane-map flag $71.3 on rising edge of $49.7 or when 2C21 expires (not if knock
   sensor fault $7C.4); $71.0 = previous $49.7 [strong] */

void UPDATE_OCTANE_MAP_REVERT(void)

{
  char cVar1;
  char cVar2;
  
  cVar1 = OCTANE_MAP_REVERT_TIMER_2C21;
  TMP_Y_SAVE_24 = OCTANE_MAP_REVERT_TIMER_2C21;
  cVar2 = CAL_OCTANE_MAP_REVERT_DELAY_84A3;
  if (((STATE_FLAGS_49 & 0x80) != 0) &&
     (cVar2 = OCTANE_MAP_REVERT_TIMER_2C21, OCTANE_MAP_REVERT_TIMER_2C21 != '\0')) {
    cVar2 = OCTANE_MAP_REVERT_TIMER_2C21 + -1;
  }
  OCTANE_MAP_REVERT_TIMER_2C21 = cVar2;
  if (((~DTC_FLAGS_ENGINE_7C & 0x10) == 0) &&
     ((((~IGN_KNOCK_FLAGS_71 & 1) == 0 && ((~STATE_FLAGS_49 & 0x80) != 0)) ||
      ((cVar1 != '\0' && (cVar2 == '\0')))))) {
    IGN_KNOCK_FLAGS_71 = IGN_KNOCK_FLAGS_71 & 0xf7;
  }
  if ((STATE_FLAGS_49 & 0x80) == 0) {
    IGN_KNOCK_FLAGS_71 = IGN_KNOCK_FLAGS_71 & 0xfe;
  }
  else {
    IGN_KNOCK_FLAGS_71 = IGN_KNOCK_FLAGS_71 | 1;
  }
  return;
}


// ===== KNOCK_READ_WINDOW_COUNT_AND_SEND_NOISE_REF @ db68

/* TIC1 ISR (PA2 low reference edge): if window armed reads knock pulse counter $1075 (FF on
   overflow) into 2C49, clears counter, then sends ~2C51 (noise reference level) to the SPI level
   device for the following noise window [strong] */

void KNOCK_READ_WINDOW_COUNT_AND_SEND_NOISE_REF(void)

{
  byte bVar1;
  
  if ((KNOCK_HW_FLAGS_73 & 4) != 0) {
    KNOCK_WINDOW_COUNT_2C49 = KNOCK_PULSE_COUNT_1075;
    bVar1 = KNOCK_COUNTER_CTRL_1073;
    if ((bVar1 & 2) != 0) {
      KNOCK_WINDOW_COUNT_2C49 = 0xff;
    }
  }
  KNOCK_PULSE_COUNT_1075 = 0;
  KNOCK_COUNTER_CTRL_1073 = 2;
  SPI_LEVEL_OUT_2C52 = ~KNOCK_NOISE_REF_2C51;
  SPI_SEND_LEVEL_BYTE_2C52();
  return;
}


// ===== ISR_FFD4_LATCH_1031_BIT1 @ db8f

/* Custom vector FFD4 body: copies custom status $1031 bit1 into $73 bit1 (meaning unknown; same bit
   gates $1054 arming in d7f6) [confirmed] */

void ISR_FFD4_LATCH_1031_BIT1(void)

{
  byte bVar1;
  
  bVar1 = MCU_PORT_1031;
  if ((~bVar1 & 2) == 0) {
    KNOCK_HW_FLAGS_73 = KNOCK_HW_FLAGS_73 & 0xfd;
  }
  else {
    KNOCK_HW_FLAGS_73 = KNOCK_HW_FLAGS_73 | 2;
  }
  return;
}


// ===== SPI_SEND_LEVEL_BYTE_2C52 @ db9f

/* Writes 2C52 to SPDR ($102A) with SPCR=0x50 (master), waits SPIF, then pulses PD5 high/low as
   latch strobe; only used by knock code and ignition init (cbdd) [confirmed] */

void SPI_SEND_LEVEL_BYTE_2C52(void)

{
  byte bVar1;
  undefined2 uVar2;
  
  bVar1 = MCU_PORTD_1008;
  MCU_PORTD_1008 = bVar1 & 0xdf;
  MCU_SPCR_1028 = 0x50;
  uVar2 = MCU_SPSR_1029;
  MCU_SPSR_1029._1_1_ = SPI_LEVEL_OUT_2C52;
  do {
    bVar1 = MCU_SPSR_1029._0_1_;
  } while ((bVar1 & 0x80) == 0);
  bVar1 = MCU_PORTD_1008;
  MCU_PORTD_1008 = bVar1 | 0x20;
  bVar1 = MCU_PORTD_1008;
  MCU_PORTD_1008 = bVar1 & 0xdf;
  return;
}


// ===== INIT_09 @ dbd0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Init of ISC/idle state: sets ISC mode crank ($74.7), builds previous-load snapshot $75/$77,
   presets 2C98/2CB7/2CB4/2CB6, integrator 2C9A=0x400, 2CA0=learned 1C, then runs all ISC table
   calcs once and starts TOC5 ISC PWM (TCTL1 OL5/OM5 set, TI4O5=TCNT+1000) [confirmed] */

void INIT_09(void)

{
  byte bVar1;
  ushort uVar2;
  short sVar3;
  
  ISC_MODE_FLAGS_74 = ISC_MODE_FLAGS_74 | 0x80;
  ISC_LOAD_INPUTS_PREV_75 = 0;
  if ((STATE_FLAGS_7A & 0x80) != 0) {
    ISC_LOAD_INPUTS_PREV_75 = 0x80;
  }
  if ((MODE_FLAGS_53 & 0x20) != 0) {
    ISC_LOAD_INPUTS_PREV_75 = ISC_LOAD_INPUTS_PREV_75 | 0x40;
  }
  if ((ENGINE_THROTTLE_STATE_FLAGS_57 & 2) != 0) {
    ISC_LOAD_INPUTS_PREV_75 = ISC_LOAD_INPUTS_PREV_75 | 0x20;
  }
  if ((MODE_FLAGS_53 & 0x10) != 0) {
    ISC_LOAD_INPUTS_PREV_75 = ISC_LOAD_INPUTS_PREV_75 | 0x10;
  }
  if ((MODE_FLAGS_53 & 2) != 0) {
    ISC_LOAD_INPUTS_PREV_75 = ISC_LOAD_INPUTS_PREV_75 | 8;
  }
  if ((MODE_FLAGS_53 & 0x40) != 0) {
    ISC_LOAD_INPUTS_PREV_75 = ISC_LOAD_INPUTS_PREV_75 | 4;
  }
  if ((MODE_FLAGS_53 & 0x80) != 0) {
    ISC_LOAD_INPUTS_PREV_75 = ISC_LOAD_INPUTS_PREV_75 | 2;
  }
  if ((ENGINE_STATE_FLAGS_58 & 0x40) != 0) {
    ISC_LOAD_INPUTS_PREV_75 = ISC_LOAD_INPUTS_PREV_75 | 1;
  }
  ISC_STATUS_FLAGS_77 = (ENGINE_THROTTLE_STATE_FLAGS_57 & 0x20) != 0;
  if ((ENGINE_STATE_FLAGS_58 & 0x80) != 0) {
    ISC_STATUS_FLAGS_77 = ISC_STATUS_FLAGS_77 | 2;
  }
  if ((ENGINE_THROTTLE_STATE_FLAGS_57 & 4) != 0) {
    ISC_STATUS_FLAGS_77 = ISC_STATUS_FLAGS_77 | 4;
  }
  if ((ENGINE_STATE_FLAGS_58 & 0x80) != 0) {
    ISC_STATUS_FLAGS_77 = ISC_STATUS_FLAGS_77 | 0x80;
  }
  ISC_OVERSPEED_STEP_TIMER_2C98 = CAL_ISC_OVERSPEED_INTERVAL_8A74;
  ISC_ERROR_AVG_CNT_2CB7 = CAL_ISC_ERROR_AVG_N_8A5E;
  ISC_LEARN_DELAY_2CB4 = CAL_ISC_LEARN_DELAY_8A59;
  ISC_LEARN_SAMPLE_CNT_2CB6 = CAL_ISC_LEARN_SAMPLES_8A60;
  ISC_FB_INTEGRATOR_2C9A = 0x400;
  IDLE_HOLD_TIMER_2CB5 = CAL_IDLE_HOLD_TIME_8A6E;
  _ISC_LEARNED_FLOW_COPY_2CA0 = KAM_ISC_LEARNED_FLOW_1C;
  CALC_ISC_DASHPOT_GAIN_VS_RPM();
  bVar1 = COOLANT_TEMP_B1;
  if (0xe0 < COOLANT_TEMP_B1) {
    bVar1 = 0xe0;
  }
  bVar1 = (&TBL_ISC_DASHPOT_GAIN_VS_COOLANT_8AD4)[bVar1 >> 5];
  uVar2 = CONCAT11(bVar1,ISC_DASHPOT_GAIN_RPM_2C94);
  if (((~ENGINE_STATE_FLAGS_58 & 0x80) == 0) &&
     (uVar2 = CONCAT11(bVar1,CAL_ISC_DASHPOT_GAIN_58_6_8A61), (~ENGINE_STATE_FLAGS_58 & 0x40) == 0))
  {
    uVar2 = (ushort)bVar1 << 8;
  }
  sVar3 = (uVar2 >> 8) * (uVar2 & 0xff);
  ISC_DASHPOT_GAIN_2C95 = (undefined1)((ushort)(sVar3 * 2) >> 8);
  if (sVar3 < 0) {
    ISC_DASHPOT_GAIN_2C95 = 0xff;
  }
  UPDATE_ISC_NEAR_TARGET_FLAG();
  UPDATE_ISC_AFTERSTART_ADDERS();
  CALC_IDLE_TARGET_VS_COOLANT_EAAB();
  CALC_ISC_TARGET_RPM_2CAA();
  CALC_IDLE_RPM_THRESHOLD_2CB2();
  CALC_ISC_BASE_FLOW_TABLES();
  SELECT_ISC_BASE_FLOW_2C71();
  CALC_ISC_IAT_FACTOR_AND_AIR_OFFSET();
  bVar1 = HC11_TCTL1_1020;
  HC11_TCTL1_1020 = bVar1 | 3;
  sVar3 = HC11_TCNT_100E;
  MCU_TI4O5_101E = sVar3 + 1000;
  IAC_PWM_LAST_EDGE_2CBC = sVar3 + 1000;
  return;
}


// ===== UPDATE_ISC_NEAR_TARGET_FLAG @ dcaa

/* $76.1 set when idle-confirmed ($57.7) and rpm < target 2CAA + CAL 8A79, cleared at rpm >= target
   + CAL 8A7B or off idle; while set counts 2CBA down from CAL 8A78 [confirmed] */

void UPDATE_ISC_NEAR_TARGET_FLAG(void)

{
  char cVar1;
  ushort uVar2;
  
  if ((ENGINE_THROTTLE_STATE_FLAGS_57 & 0x80) != 0) {
    uVar2 = IDLE_TARGET_RPM_2CAA + CAL_ISC_NEAR_TARGET_SET_8A79;
    if (CARRY2(IDLE_TARGET_RPM_2CAA,CAL_ISC_NEAR_TARGET_SET_8A79)) {
      uVar2 = 0xffff;
    }
    if (ENGINE_SPEED_DE < uVar2) {
      ISC_STATUS_FLAGS_76 = ISC_STATUS_FLAGS_76 | 2;
      goto LAB_dcd6;
    }
    uVar2 = IDLE_TARGET_RPM_2CAA + CAL_ISC_NEAR_TARGET_CLR_8A7B;
    if (CARRY2(IDLE_TARGET_RPM_2CAA,CAL_ISC_NEAR_TARGET_CLR_8A7B)) {
      uVar2 = 0xffff;
    }
    if (ENGINE_SPEED_DE < uVar2) goto LAB_dcd6;
  }
  ISC_STATUS_FLAGS_76 = ISC_STATUS_FLAGS_76 & 0xfd;
LAB_dcd6:
  cVar1 = CAL_ISC_NEAR_TARGET_TIME_8A78;
  if (((ISC_STATUS_FLAGS_76 & 2) != 0) &&
     (cVar1 = ISC_NEAR_TARGET_TIMER_2CBA, ISC_NEAR_TARGET_TIMER_2CBA != '\0')) {
    cVar1 = ISC_NEAR_TARGET_TIMER_2CBA + -1;
  }
  ISC_NEAR_TARGET_TIMER_2CBA = cVar1;
  return;
}


// ===== SELECT_ISC_BASE_FLOW_2C71 @ dce7

/* Selects ISC base flow 2C71 = 2C75 if $58.6, 2C73 if $58.7 and !$7A.7, else 2C77 [confirmed] */

void SELECT_ISC_BASE_FLOW_2C71(void)

{
  ISC_BASE_FLOW_2C71 = ISC_BASE_FLOW_B_2C75;
  if (((~ENGINE_STATE_FLAGS_58 & 0x40) == 0) &&
     (((ENGINE_STATE_FLAGS_58 & 0x80) == 0 ||
      (ISC_BASE_FLOW_2C71 = ISC_BASE_FLOW_A_2C73, (STATE_FLAGS_7A & 0x80) != 0)))) {
    ISC_BASE_FLOW_2C71 = ISC_BASE_FLOW_C_2C77;
  }
  return;
}


// ===== CALC_ISC_FLOW_REQUEST_AND_DUTY @ dd00

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Main ISC calculation: load-change detection, dashpot (2C91..2C95 from TPS $D2-$D6), load kick
   adders 2C86..2C90 and steady load adder 2C81 (MAP 88F6/89F6), sum 2C60, per-rev transient
   compensation 2C62..2C6F, after-start/learned/IAT terms, integrator anti-windup, flow request 2C58
   (<=8A72) linearised by TBL 8A7E to TOC5 on-time 2C56 (clamp 8E27..8E25), clamp flags $74.3/$74.2,
   updates prev-load snapshots $75/$77 [strong] */

void CALC_ISC_FLOW_REQUEST_AND_DUTY(void)

{
  char cVar1;
  byte extraout_A;
  byte bVar2;
  byte extraout_A_00;
  byte extraout_A_01;
  byte extraout_A_02;
  ushort uVar3;
  short sVar4;
  byte bVar8;
  ushort uVar5;
  ushort uVar6;
  undefined2 uVar7;
  undefined1 uVar9;
  byte *pbVar10;
  byte *pbVar11;
  undefined *puVar12;
  bool bVar13;
  
  if ((~SYS_FLAGS_38 & 8) == 0) {
    if ((((((ISC_LOAD_INPUTS_PREV_75 & 1) != 0) && ((ENGINE_STATE_FLAGS_58 & 0x40) == 0)) ||
         (((ISC_LOAD_INPUTS_PREV_75 & 0x80) != 0 && ((STATE_FLAGS_7A & 0x80) == 0)))) ||
        (((ISC_LOAD_INPUTS_PREV_75 & 0x40) != 0 && ((MODE_FLAGS_53 & 0x20) == 0)))) ||
       (((ISC_STATUS_FLAGS_77 & 4) != 0 && ((~ENGINE_THROTTLE_STATE_FLAGS_57 & 4) == 0)))) {
      ISC_STATUS_FLAGS_77 = ISC_STATUS_FLAGS_77 | 8;
    }
    if (((ISC_STATUS_FLAGS_77 & 8) != 0) &&
       (ISC_STATUS_FLAGS_77 = ISC_STATUS_FLAGS_77 & 0xf7, ISC_FB_INTEGRATOR_2C9A < 0x400)) {
      ISC_FB_INTEGRATOR_2C9A = 0x400;
    }
  }
  uVar3 = ENGINE_SPEED_DE;
  if (0x800 < ENGINE_SPEED_DE) {
    uVar3 = 0x800;
  }
  sVar4 = uVar3 - 0x200;
  if (uVar3 < 0x200) {
    sVar4 = 0;
  }
  LIB_INTERP1D_U8(sVar4);
  bVar2 = COOLANT_TEMP_B1;
  if (0xe0 < COOLANT_TEMP_B1) {
    bVar2 = 0xe0;
  }
  bVar2 = (&TBL_ISC_DASHPOT_GAIN_VS_COOLANT_8AD4)[bVar2 >> 5];
  uVar3 = CONCAT11(bVar2,ISC_DASHPOT_GAIN_RPM_2C94);
  if ((((~ENGINE_STATE_FLAGS_58 & 0x80) == 0) && (OUTPUT_INHIBIT_COUNTER_19B == '\0')) &&
     (uVar3 = CONCAT11(bVar2,CAL_ISC_DASHPOT_GAIN_58_6_8A61), (~ENGINE_STATE_FLAGS_58 & 0x40) == 0))
  {
    uVar3 = (ushort)bVar2 << 8;
  }
  sVar4 = (uVar3 >> 8) * (uVar3 & 0xff);
  ISC_DASHPOT_GAIN_2C95 = (byte)((ushort)(sVar4 * 2) >> 8);
  if (sVar4 < 0) {
    ISC_DASHPOT_GAIN_2C95 = 0xff;
  }
  ISC_DASHPOT_TPS_DEADBAND_2C93 = extraout_A;
  bVar2 = 0;
  if ((((~ENGINE_THROTTLE_STATE_FLAGS_57 & 0x80) == 0) && ((~DTC_FLAGS_SENSOR_7E & 4) == 0)) &&
     (((~ENGINE_STATE_FLAGS_58 & 0x80) != 0 ||
      (((~ENGINE_STATE_FLAGS_58 & 0x40) != 0 || (bVar2 = 0, OUTPUT_INHIBIT_COUNTER_19B != '\0'))))))
  {
    if ((TPS_8BIT_D2 < TPS_CLOSED_LEARNED_8BIT_D6) ||
       ((byte)(TPS_8BIT_D2 - TPS_CLOSED_LEARNED_8BIT_D6) < extraout_A)) {
      bVar2 = 0;
    }
    else if ((CAL_ISC_DASHPOT_TPS_SPAN_8A62 < extraout_A) ||
            (uVar3 = LIB_DIV_X16_BY_A8((ushort)(byte)((TPS_8BIT_D2 - TPS_CLOSED_LEARNED_8BIT_D6) -
                                                     extraout_A) << 8), (char)(uVar3 >> 8) != '\0'))
    {
      bVar2 = ISC_DASHPOT_GAIN_2C95;
    }
    else {
      bVar2 = (byte)((ushort)ISC_DASHPOT_GAIN_2C95 * (uVar3 & 0xff) >> 8);
    }
  }
  ISC_DASHPOT_TARGET_2C92 = bVar2;
  bVar2 = 0;
  if (((~DTC_FLAGS_SENSOR_7E & 4) == 0) &&
     (((((~ENGINE_STATE_FLAGS_58 & 0x80) != 0 || ((~ENGINE_STATE_FLAGS_58 & 0x40) != 0)) ||
       (bVar2 = 0, OUTPUT_INHIBIT_COUNTER_19B != '\0')) &&
      (bVar2 = ISC_DASHPOT_TARGET_2C92, ISC_DASHPOT_TARGET_2C92 < ISC_DASHPOT_2C91)))) {
    bVar2 = ISC_DASHPOT_2C91;
  }
  ISC_DASHPOT_2C91 = bVar2;
  if ((STATE_FLAGS_7A & 0x80) == 0) {
    ISC_KICK_7A7_ON_2C86 = 0;
    ISC_RAMPIN_7A7_ON_2C87 = 0;
    if ((((ISC_LOAD_INPUTS_PREV_75 & 0x80) != 0) &&
        (ISC_KICK_7A7_OFF_2C88 = CAL_ISC_KICK_7A7_OFF_58_7_8A1A,
        (~ENGINE_STATE_FLAGS_58 & 0x80) == 0)) &&
       (ISC_KICK_7A7_OFF_2C88 = CAL_ISC_KICK_7A7_OFF_58_6_8A1B, (~ENGINE_STATE_FLAGS_58 & 0x40) == 0
       )) {
      ISC_KICK_7A7_OFF_2C88 = CAL_ISC_KICK_7A7_OFF_OTHER_8A1C;
    }
  }
  else {
    ISC_KICK_7A7_OFF_2C88 = 0;
    if ((~ISC_LOAD_INPUTS_PREV_75 & 0x80) == 0) {
      ISC_RAMPIN_7A7_ON_2C87 = CAL_ISC_RAMPIN_7A7_58_7_8A17;
      if (((~ENGINE_STATE_FLAGS_58 & 0x80) == 0) &&
         (ISC_RAMPIN_7A7_ON_2C87 = CAL_ISC_RAMPIN_7A7_58_6_8A18,
         (~ENGINE_STATE_FLAGS_58 & 0x40) == 0)) {
        ISC_RAMPIN_7A7_ON_2C87 = CAL_ISC_RAMPIN_7A7_OTHER_8A19;
      }
      ISC_KICK_7A7_ON_2C86 = CAL_ISC_KICK_7A7_ON_8A16;
    }
  }
  if ((MODE_FLAGS_53 & 0x20) == 0) {
    ISC_KICK_53_5_ON_2C89 = 0;
    if ((ISC_LOAD_INPUTS_PREV_75 & 0x40) != 0) {
      pbVar10 = &CAL_ISC_KICK_53_5_OFF_B58_2_53_3_8A25;
      if ((~ENGINE_STATE_FLAGS_58 & 4) == 0) {
        pbVar10 = &CAL_ISC_KICK_53_5_OFF_NB58_2_53_3_8A28;
      }
      pbVar11 = pbVar10;
      if (((~MODE_FLAGS_53 & 8) == 0) &&
         (pbVar11 = pbVar10 + 1, (ENGINE_STATE_FLAGS_58 & 0x40) != 0)) {
        pbVar11 = pbVar10 + 2;
      }
      ISC_KICK_53_5_OFF_2C8A = *pbVar11;
    }
  }
  else {
    ISC_KICK_53_5_OFF_2C8A = 0;
    if ((~ISC_LOAD_INPUTS_PREV_75 & 0x40) == 0) {
      pbVar10 = &CAL_ISC_KICK_53_5_8A1F;
      if ((~ENGINE_STATE_FLAGS_58 & 4) == 0) {
        pbVar10 = &CAL_ISC_KICK_53_5_ON_NB58_2_53_3_8A22;
      }
      pbVar11 = pbVar10;
      if (((~MODE_FLAGS_53 & 8) == 0) &&
         (pbVar11 = pbVar10 + 1, (ENGINE_STATE_FLAGS_58 & 0x40) != 0)) {
        pbVar11 = pbVar10 + 2;
      }
      ISC_KICK_53_5_ON_2C89 = *pbVar11;
    }
  }
  bVar2 = 0;
  if ((ENGINE_THROTTLE_STATE_FLAGS_57 & 2) == 0) {
LAB_de8a:
    ISC_KICK_57_1_ON_2C8B = bVar2;
  }
  else if ((~ISC_LOAD_INPUTS_PREV_75 & 0x20) == 0) {
    bVar2 = CAL_ISC_KICK_OTHER_LOADS_8A2E;
    if ((~MODE_FLAGS_53 & 8) == 0) {
      bVar2 = CAL_ISC_KICK_57_1_N53_3_8A2F;
    }
    goto LAB_de8a;
  }
  bVar2 = 0;
  if ((MODE_FLAGS_53 & 0x10) == 0) {
LAB_de9a:
    ISC_KICK_53_4_ON_2C8C = bVar2;
  }
  else if ((~ISC_LOAD_INPUTS_PREV_75 & 0x10) == 0) {
    bVar2 = CAL_ISC_KICK_53_4_8A30;
    goto LAB_de9a;
  }
  bVar2 = 0;
  if ((MODE_FLAGS_53 & 2) == 0) {
LAB_deaa:
    ISC_KICK_53_1_ON_2C8D = bVar2;
  }
  else if ((~ISC_LOAD_INPUTS_PREV_75 & 8) == 0) {
    bVar2 = CAL_ISC_KICK_53_1_8A31;
    goto LAB_deaa;
  }
  bVar2 = 0;
  if ((MODE_FLAGS_53 & 0x40) == 0) {
LAB_deba:
    ISC_KICK_53_6_ON_2C8E = bVar2;
  }
  else if ((~ISC_LOAD_INPUTS_PREV_75 & 4) == 0) {
    bVar2 = CAL_ISC_KICK_53_6_8A32;
    goto LAB_deba;
  }
  bVar2 = 0;
  if ((MODE_FLAGS_53 & 0x80) == 0) {
LAB_deca:
    ISC_KICK_53_7_ON_2C8F = bVar2;
  }
  else if ((~ISC_LOAD_INPUTS_PREV_75 & 2) == 0) {
    bVar2 = CAL_ISC_KICK_53_7_8A33;
    goto LAB_deca;
  }
  bVar2 = 0;
  if ((ENGINE_STATE_FLAGS_58 & 0x40) == 0) {
LAB_dedf:
    ISC_KICK_58_6_ON_2C90 = bVar2;
  }
  else if ((~ISC_LOAD_INPUTS_PREV_75 & 1) == 0) {
    LIB_INTERP1D_U8_STEP32();
    bVar2 = extraout_A_00;
    goto LAB_dedf;
  }
  if (((((CARRY1(ISC_KICK_7A7_ON_2C86,ISC_KICK_7A7_OFF_2C88)) ||
        (bVar2 = ISC_KICK_7A7_ON_2C86 + ISC_KICK_7A7_OFF_2C88 + ISC_KICK_53_5_ON_2C89,
        CARRY1(ISC_KICK_7A7_ON_2C86 + ISC_KICK_7A7_OFF_2C88,ISC_KICK_53_5_ON_2C89))) ||
       (bVar8 = bVar2 + ISC_KICK_53_5_OFF_2C8A, CARRY1(bVar2,ISC_KICK_53_5_OFF_2C8A))) ||
      (((bVar2 = bVar8 + ISC_KICK_57_1_ON_2C8B, CARRY1(bVar8,ISC_KICK_57_1_ON_2C8B) ||
        (bVar8 = bVar2 + ISC_KICK_53_4_ON_2C8C, CARRY1(bVar2,ISC_KICK_53_4_ON_2C8C))) ||
       ((bVar2 = bVar8 + ISC_KICK_53_1_ON_2C8D, CARRY1(bVar8,ISC_KICK_53_1_ON_2C8D) ||
        ((bVar8 = bVar2 + ISC_KICK_53_6_ON_2C8E, CARRY1(bVar2,ISC_KICK_53_6_ON_2C8E) ||
         (bVar2 = bVar8 + ISC_KICK_53_7_ON_2C8F, CARRY1(bVar8,ISC_KICK_53_7_ON_2C8F))))))))) ||
     (ISC_LOAD_KICK_SUM_2C85 = bVar2 + ISC_KICK_58_6_ON_2C90, CARRY1(bVar2,ISC_KICK_58_6_ON_2C90)))
  {
    ISC_LOAD_KICK_SUM_2C85 = 0xff;
  }
  ISC_ADDER_53_7_2C83 = 0;
  if ((((MODE_FLAGS_53 & 0x80) != 0) &&
      (ISC_ADDER_53_7_2C83 = CAL_ISC_ADDER_53_7_8A3E, (~MODE_FLAGS_53 & 8) == 0)) &&
     (ISC_ADDER_53_7_2C83 = CAL_ISC_ADDER_53_7_58_6_8A40, (~ENGINE_STATE_FLAGS_58 & 0x40) == 0)) {
    ISC_ADDER_53_7_2C83 = CAL_ISC_ADDER_53_7_OTHER_8A3F;
  }
  ISC_ADDER_53_0_2C84 = 0;
  if ((((MODE_FLAGS_53 & 1) != 0) &&
      (ISC_ADDER_53_0_2C84 = CAL_ISC_ADDER_53_0_8A41, (~MODE_FLAGS_53 & 8) == 0)) &&
     (ISC_ADDER_53_0_2C84 = CAL_ISC_ADDER_53_0_58_6_8A43, (~ENGINE_STATE_FLAGS_58 & 0x40) == 0)) {
    ISC_ADDER_53_0_2C84 = CAL_ISC_ADDER_53_0_OTHER_8A42;
  }
  bVar2 = 0;
  if ((MODE_FLAGS_53 & 0x40) != 0) {
    bVar2 = 8;
  }
  bVar13 = (MODE_FLAGS_53 & 2) != 0;
  bVar8 = bVar2;
  if (bVar13) {
    bVar8 = bVar2 + 4;
  }
  bVar13 = bVar13 && 0xfb < bVar2;
  bVar2 = bVar8;
  if ((MODE_FLAGS_53 & 0x10) != 0) {
    bVar2 = bVar8 + 2;
    bVar13 = 0xfd < bVar8;
  }
  ISC_LOAD_INDEX_PARTIAL_2C82 = bVar2;
  if ((ENGINE_THROTTLE_STATE_FLAGS_57 & 2) != 0) {
    ISC_LOAD_INDEX_PARTIAL_2C82 = bVar2 + 1;
    bVar13 = 0xfe < bVar2;
  }
  bVar2 = ISC_LOAD_INDEX_PARTIAL_2C82;
  if ((STATE_FLAGS_7A & 0x80) != 0) {
    bVar2 = ISC_LOAD_INDEX_PARTIAL_2C82 + 0x10;
    bVar13 = 0xef < ISC_LOAD_INDEX_PARTIAL_2C82;
  }
  if ((MODE_FLAGS_53 & 0x20) != 0) {
    bVar13 = 0xdf < bVar2;
    bVar8 = bVar2 + 0x20;
    if ((ENGINE_STATE_FLAGS_58 & 4) != 0) {
      bVar8 = bVar2 + 0x30;
      bVar13 = 0xef < (byte)(bVar2 + 0x20);
    }
    bVar2 = bVar8;
    if ((STATE_FLAGS_7A & 0x80) != 0) {
      bVar2 = bVar8 + 0x10;
      bVar13 = 0xef < bVar8;
    }
  }
  bVar8 = bVar2;
  if ((~MODE_FLAGS_53 & 8) == 0) {
    bVar13 = 0x9f < bVar2;
    bVar8 = bVar2 + 0x60;
    if ((ENGINE_STATE_FLAGS_58 & 0x40) != 0) {
      bVar8 = bVar2 - 0x40;
      bVar13 = 0x9f < (byte)(bVar2 + 0x60);
    }
  }
  if (bVar13) {
    puVar12 = &MAP_ISC_LOAD_ADDER_HI_89F6;
  }
  else {
    puVar12 = &MAP_ISC_LOAD_ADDER_88F6;
  }
  ISC_LOAD_ADDER_STEADY_2C81 = puVar12[bVar8];
  bVar2 = ISC_LOAD_ADDER_STEADY_2C81 + ISC_LOAD_KICK_SUM_2C85 + ISC_ADDER_53_7_2C83;
  bVar8 = bVar2 + ISC_ADDER_53_0_2C84;
  cVar1 = CARRY1(ISC_LOAD_ADDER_STEADY_2C81,ISC_LOAD_KICK_SUM_2C85) +
          CARRY1(ISC_LOAD_ADDER_STEADY_2C81 + ISC_LOAD_KICK_SUM_2C85,ISC_ADDER_53_7_2C83) +
          CARRY1(bVar2,ISC_ADDER_53_0_2C84);
  ISC_LOAD_ADDER_TOTAL_2C80 = bVar8 - ISC_RAMPIN_7A7_ON_2C87;
  if ((bool)cVar1 != bVar8 < ISC_RAMPIN_7A7_ON_2C87) {
    if ((char)(cVar1 - (bVar8 < ISC_RAMPIN_7A7_ON_2C87)) < '\0') {
      ISC_LOAD_ADDER_TOTAL_2C80 = 0;
    }
    else {
      ISC_LOAD_ADDER_TOTAL_2C80 = 0xff;
    }
  }
  uVar3 = (ushort)ISC_IDLE_ENTRY_REDUCTION_2C96 * 8 + 0x400;
  _TMP_Y_SAVE_24 = CONCAT21(uVar3,PTR_WORK_26);
  uVar5 = CONCAT11(CARRY1(ISC_AFTERSTART_ADDER_COOLANT_2C7A,ISC_AFTERSTART_ADDER_IAT_2C7B) +
                   CARRY1(ISC_AFTERSTART_ADDER_COOLANT_2C7A + ISC_AFTERSTART_ADDER_IAT_2C7B,
                          ISC_LOAD_ADDER_TOTAL_2C80),
                   ISC_AFTERSTART_ADDER_COOLANT_2C7A + ISC_AFTERSTART_ADDER_IAT_2C7B +
                   ISC_LOAD_ADDER_TOTAL_2C80) * 4;
  sVar4 = uVar5 + ISC_BASE_FLOW_2C71;
  if (CARRY2(uVar5,ISC_BASE_FLOW_2C71)) {
LAB_dfea:
    uVar6 = 0xffff;
  }
  else {
    uVar5 = sVar4 * 2;
    if (sVar4 < 0) {
      uVar5 = 0xffff;
    }
    uVar6 = uVar5 + ISC_FB_INTEGRATOR_2C9A;
    if (CARRY2(uVar5,ISC_FB_INTEGRATOR_2C9A)) goto LAB_dfea;
  }
  uVar5 = uVar6 - uVar3;
  if (uVar6 < uVar3) {
    uVar5 = 0;
  }
  ISC_LATCH_COPY_2C7C = ISC_FLOW_PER_REV_LATCH_2C64;
  _ISC_FILTER_STATE_2C7E = ISC_FLOW_PER_REV_FILT_LATCH_2C6A;
  ISC_FLOW_SUM_2C60 = uVar5;
  LIB_MUL_D16_X16();
  _TMP_Y_SAVE_24 = CONCAT21(uVar5,PTR_WORK_26);
  uVar3 = LIB_MUL_X16_A8_SHR8();
  if ((CARRY2(uVar3,_TMP_Y_SAVE_24)) ||
     (ISC_FLOW_PER_REV_2C66 = uVar3 + _TMP_Y_SAVE_24 + _TMP_Y_SAVE_24,
     CARRY2(uVar3 + _TMP_Y_SAVE_24,_TMP_Y_SAVE_24))) {
    ISC_FLOW_PER_REV_2C66 = 0xffff;
  }
  if (((~ISC_MODE_FLAGS_74 & 0x80) == 0) && ((ISC_MODE_FLAGS_74 & 0x40) == 0)) {
    LIB_SCRATCH_30 = CAL_ISC_TRANSIENT_FILTER_8A69;
    ISC_FLOW_PER_REV_FILT_2C68 = LIB_FILTER16();
    ISC_FLOW_TRANSIENT_2C6C = ISC_FLOW_PER_REV_2C66 - ISC_FLOW_PER_REV_FILT_2C68;
    if (ISC_FLOW_PER_REV_2C66 < ISC_FLOW_PER_REV_FILT_2C68) {
      ISC_FLOW_TRANSIENT_2C6C = 0;
    }
    LIB_MUL_X16_A8_SHR8();
    uVar3 = ENGINE_SPEED_DE;
    LIB_MUL_D16_X16();
    ISC_FLOW_TRANSIENT_RATE_2C6F._1_1_ =
         (byte)(extraout_A_01 >> 1 | (char)uVar3 << 7) >> 1 | (char)(uVar3 >> 1) << 7;
    _TMP_Y_SAVE_24 = CONCAT12((byte)ISC_FLOW_TRANSIENT_RATE_2C6F,_DAT_0025);
    if ((byte)(uVar3 >> 10) == 0) {
      ISC_FLOW_TRANSIENT_RATE_2C6F._0_1_ = (char)(uVar3 >> 2);
    }
    else {
      ISC_FLOW_TRANSIENT_RATE_2C6F._1_1_ = 0xff;
      ISC_FLOW_TRANSIENT_RATE_2C6F._0_1_ = -1;
    }
    if (((ENGINE_THROTTLE_STATE_FLAGS_57 & 0x80) == 0) ||
       ((((ENGINE_STATE_FLAGS_58 & 0x80) != 0 && ((RPM_FLAGS_43 & 1) == 0)) ||
        ((COOLANT_THRESH_FLAGS_4A & 8) == 0)))) {
LAB_e0c6:
      uVar3 = 0;
    }
    else if ((ISC_FLOW_TRANSIENT_RATE_2C6F._0_1_ == '\0') &&
            ((byte)ISC_FLOW_TRANSIENT_RATE_2C6F < CAL_ISC_TRANSIENT_HIGH_8A67)) {
      if ((byte)ISC_FLOW_TRANSIENT_RATE_2C6F < CAL_ISC_TRANSIENT_LIMITS_8A66 ||
          (byte)((byte)ISC_FLOW_TRANSIENT_RATE_2C6F - CAL_ISC_TRANSIENT_LIMITS_8A66) == 0)
      goto LAB_e0c6;
      if (((CAL_ISC_TRANSIENT_HIGH_8A67 <= CAL_ISC_TRANSIENT_LIMITS_8A66) ||
          (uVar3 = LIB_DIV_X16_BY_A8((ushort)CAL_ISC_TRANSIENT_GAIN_MAX_8A68 *
                                     (ushort)(byte)((byte)ISC_FLOW_TRANSIENT_RATE_2C6F -
                                                   CAL_ISC_TRANSIENT_LIMITS_8A66)),
          (char)(uVar3 >> 8) != '\0')) || (CAL_ISC_TRANSIENT_GAIN_MAX_8A68 < (byte)uVar3))
      goto LAB_e0c1;
    }
    else {
LAB_e0c1:
      uVar3 = (ushort)CAL_ISC_TRANSIENT_GAIN_MAX_8A68;
    }
    ISC_TRANSIENT_GAIN_2C6E = (char)uVar3;
    if (ISC_TRANSIENT_GAIN_2C6E == '\0') {
      ISC_FLOW_PER_REV_COMP_2C62 = ISC_FLOW_PER_REV_2C66;
    }
    else {
      uVar3 = LIB_MUL_X16_A8_SHR8();
      _TMP_Y_SAVE_24 = CONCAT12(TMP_Y_SAVE_24,uVar3);
      sVar4 = ISC_FLOW_PER_REV_2C66 - uVar3;
      if (ISC_FLOW_PER_REV_2C66 < uVar3 || sVar4 == 0) {
        ISC_FLOW_PER_REV_COMP_2C62 = 0;
      }
      else {
        _TMP_Y_SAVE_24 = CONCAT12(-ISC_TRANSIENT_GAIN_2C6E,uVar3);
        uVar7 = LIB_DIV_X16_BY_A8();
        if ((char)((ushort)uVar7 >> 8) == '\0') {
          _DAT_0025 = CONCAT11((char)uVar7,PTR_WORK_26);
          uVar9 = LIB_DIV_X16_BY_A8(sVar4 << 8);
          ISC_FLOW_PER_REV_COMP_2C62 = CONCAT11(DAT_0025,uVar9);
        }
        else {
          ISC_FLOW_PER_REV_COMP_2C62 = 0xffff;
        }
      }
    }
  }
  else {
    ISC_FLOW_TRANSIENT_2C6C = 0;
    ISC_FLOW_TRANSIENT_RATE_2C6F._1_1_ = 0;
    ISC_FLOW_TRANSIENT_RATE_2C6F._0_1_ = '\0';
    ISC_TRANSIENT_GAIN_2C6E = '\0';
    ISC_FLOW_PER_REV_COMP_2C62 = ISC_FLOW_PER_REV_2C66;
    ISC_FLOW_PER_REV_LATCH_2C64 = ISC_FLOW_PER_REV_2C66;
    ISC_FLOW_PER_REV_FILT_2C68 = ISC_FLOW_PER_REV_2C66;
    ISC_FLOW_PER_REV_FILT_LATCH_2C6A = ISC_FLOW_PER_REV_2C66;
  }
  if ((~ISC_MODE_FLAGS_74 & 0x40) == 0) {
    if ((((~ISC_MODE_FLAGS_74 & 0x80) == 0) && ((ENGINE_THROTTLE_STATE_FLAGS_57 & 0x80) != 0)) &&
       ((CAL_ISC_TRANSIENT_NEAR_TGT_ENA_8A7D == '\0' || (ISC_NEAR_TARGET_TIMER_2CBA != '\0')))) {
      LIB_MUL_X16_A8_SHR8();
      uVar3 = ENGINE_SPEED_DE;
      LIB_MUL_D16_X16();
      bVar2 = extraout_A_02 >> 1 | (char)uVar3 << 7;
      _TMP_Y_SAVE_24 = CONCAT12(bVar2,_DAT_0025);
      if ((byte)(uVar3 >> 9) == 0) {
        uVar3 = CONCAT11((char)(uVar3 >> 1),bVar2);
      }
      else {
        uVar3 = 0xffff;
      }
      if (ISC_FLOW_SUM_2C60 <= uVar3) {
        _TMP_Y_SAVE_24 = (uint3)uVar3;
        ISC_FLOW_WITH_DASHPOT_2C5E = (ushort)ISC_DASHPOT_2C91 * 8 + uVar3;
        bVar13 = CARRY2((ushort)ISC_DASHPOT_2C91 * 8,uVar3);
        goto LAB_e171;
      }
    }
    ISC_FLOW_WITH_DASHPOT_2C5E = (ushort)ISC_DASHPOT_2C91 * 8 + ISC_FLOW_SUM_2C60;
    bVar13 = CARRY2((ushort)ISC_DASHPOT_2C91 * 8,ISC_FLOW_SUM_2C60);
LAB_e171:
    if (bVar13 != false) goto LAB_e173;
  }
  else {
    uVar3 = 0;
    if ((MODE_FLAGS_53 & 0x80) != 0) {
      uVar3 = (ushort)ISC_LOAD_ADDER_TOTAL_2C80 << 2;
    }
    if (!CARRY2(uVar3,ISC_BASE_FLOW_C_2C77)) {
      bVar13 = SUB21(uVar3 + ISC_BASE_FLOW_C_2C77 >> 0xf,0);
      ISC_FLOW_WITH_DASHPOT_2C5E = (uVar3 + ISC_BASE_FLOW_C_2C77) * 2;
      goto LAB_e171;
    }
LAB_e173:
    ISC_FLOW_WITH_DASHPOT_2C5E = 0xffff;
  }
  _TMP_Y_SAVE_24 = (uint3)_DAT_0025;
  uVar5 = LIB_MUL_X16_A8_SHR8();
  uVar3 = uVar5;
  if ((ISC_IAT_FACTOR_2C5C < '\0') &&
     (uVar3 = uVar5 + ISC_FLOW_WITH_DASHPOT_2C5E, CARRY2(uVar5,ISC_FLOW_WITH_DASHPOT_2C5E))) {
    _TMP_Y_SAVE_24 = (uint3)(byte)(TMP_Y_SAVE_24 + 1) << 0x10;
  }
  if ((~ISC_MODE_FLAGS_74 & 0x80) == 0) {
    if (CARRY2(uVar3,KAM_ISC_LEARNED_FLOW_1C)) {
      TMP_Y_SAVE_24 = TMP_Y_SAVE_24 + '\x01';
    }
    uVar5 = uVar3 + KAM_ISC_LEARNED_FLOW_1C + KAM_ISC_LEARNED_FLOW_1C;
    if (CARRY2(uVar3 + KAM_ISC_LEARNED_FLOW_1C,KAM_ISC_LEARNED_FLOW_1C)) {
      TMP_Y_SAVE_24 = TMP_Y_SAVE_24 + '\x01';
    }
    uVar3 = uVar5 - 0x400;
    if (uVar5 < 0x400) {
      TMP_Y_SAVE_24 = TMP_Y_SAVE_24 + -1;
    }
  }
  uVar6 = (ushort)ISC_OVERSPEED_REDUCTION_2C97 * 8;
  uVar5 = uVar3 + (ushort)ISC_OVERSPEED_REDUCTION_2C97 * -8;
  if (uVar3 < uVar6) {
    TMP_Y_SAVE_24 = TMP_Y_SAVE_24 + -1;
  }
  uVar3 = uVar5 - ISC_AIR_OFFSET_2C5A;
  if (uVar5 < ISC_AIR_OFFSET_2C5A) {
    TMP_Y_SAVE_24 = TMP_Y_SAVE_24 + -1;
  }
  _TMP_Y_SAVE_24 = CONCAT12(TMP_Y_SAVE_24,uVar6);
  if (TMP_Y_SAVE_24 != '\0') {
    if (TMP_Y_SAVE_24 < '\0') {
      cVar1 = -((char)-(char)uVar3 != '\0') - (char)(uVar3 >> 8);
      sVar4 = CONCAT11(cVar1,-(char)uVar3);
      if (cVar1 != '\0') {
        sVar4 = 0xff;
      }
      uVar5 = LIB_DIV_X16_BY_A8(sVar4 << 8);
      uVar3 = (uVar5 >> 1) + ISC_FB_INTEGRATOR_2C9A;
      if (CARRY2(uVar5 >> 1,ISC_FB_INTEGRATOR_2C9A)) {
        uVar3 = 0xffff;
      }
      uVar5 = (ushort)CAL_ISC_FB_MAX_8A6F << 3;
      _TMP_Y_SAVE_24 = CONCAT21(uVar5,PTR_WORK_26);
      ISC_FB_INTEGRATOR_2C9A = uVar3;
      if (uVar5 < uVar3) {
        ISC_FB_INTEGRATOR_2C9A = uVar5;
      }
      uVar3 = 0;
    }
    else {
      uVar3 = 0xffff;
    }
  }
  ISC_FLOW_REQUEST_2C58 = uVar3;
  if ((~ISC_MODE_FLAGS_74 & 0x80) == 0) {
    _TMP_Y_SAVE_24 = CONCAT21(uVar3,PTR_WORK_26);
    ISC_FLOW_REQUEST_2C58 = (ushort)ISC_RPM_ADDER_2C5D * 0x10 + uVar3;
    if (CARRY2((ushort)ISC_RPM_ADDER_2C5D * 0x10,uVar3)) {
      ISC_FLOW_REQUEST_2C58 = 0xffff;
    }
  }
  if (CAL_ISC_FLOW_MAX_8A72 <= ISC_FLOW_REQUEST_2C58) {
    ISC_FLOW_REQUEST_2C58 = CAL_ISC_FLOW_MAX_8A72;
  }
  IAC_DUTY_ONTIME_2C56 = LIB_INTERP1D_U16();
  if (IAC_DUTY_ONTIME_2C56 < CAL_ISC_ONTIME_MAX_8E25) {
    if (CAL_ISC_ONTIME_MIN_8E27 < IAC_DUTY_ONTIME_2C56) {
      if (ISC_FLOW_REQUEST_2C58 != 0) {
        if (ISC_FLOW_REQUEST_2C58 != CAL_ISC_FLOW_MAX_8A72) {
          ISC_MODE_FLAGS_74 = ISC_MODE_FLAGS_74 & 0xf3;
          goto LAB_e27e;
        }
        goto LAB_e278;
      }
    }
    else {
      IAC_DUTY_ONTIME_2C56 = CAL_ISC_ONTIME_MIN_8E27;
    }
    ISC_MODE_FLAGS_74 = ISC_MODE_FLAGS_74 & 0xfb | 8;
  }
  else {
    IAC_DUTY_ONTIME_2C56 = CAL_ISC_ONTIME_MAX_8E25;
LAB_e278:
    ISC_MODE_FLAGS_74 = ISC_MODE_FLAGS_74 & 0xf7 | 4;
  }
LAB_e27e:
  ISC_LOAD_INPUTS_PREV_75 = 0;
  if ((STATE_FLAGS_7A & 0x80) != 0) {
    ISC_LOAD_INPUTS_PREV_75 = 0x80;
  }
  if ((MODE_FLAGS_53 & 0x20) != 0) {
    ISC_LOAD_INPUTS_PREV_75 = ISC_LOAD_INPUTS_PREV_75 | 0x40;
  }
  if ((ENGINE_THROTTLE_STATE_FLAGS_57 & 2) != 0) {
    ISC_LOAD_INPUTS_PREV_75 = ISC_LOAD_INPUTS_PREV_75 | 0x20;
  }
  if ((MODE_FLAGS_53 & 0x10) != 0) {
    ISC_LOAD_INPUTS_PREV_75 = ISC_LOAD_INPUTS_PREV_75 | 0x10;
  }
  if ((MODE_FLAGS_53 & 2) != 0) {
    ISC_LOAD_INPUTS_PREV_75 = ISC_LOAD_INPUTS_PREV_75 | 8;
  }
  if ((MODE_FLAGS_53 & 0x40) != 0) {
    ISC_LOAD_INPUTS_PREV_75 = ISC_LOAD_INPUTS_PREV_75 | 4;
  }
  if ((MODE_FLAGS_53 & 0x80) != 0) {
    ISC_LOAD_INPUTS_PREV_75 = ISC_LOAD_INPUTS_PREV_75 | 2;
  }
  if ((ENGINE_STATE_FLAGS_58 & 0x40) != 0) {
    ISC_LOAD_INPUTS_PREV_75 = ISC_LOAD_INPUTS_PREV_75 | 1;
  }
  if ((ENGINE_THROTTLE_STATE_FLAGS_57 & 4) == 0) {
    ISC_STATUS_FLAGS_77 = ISC_STATUS_FLAGS_77 & 0xfb;
  }
  else {
    ISC_STATUS_FLAGS_77 = ISC_STATUS_FLAGS_77 | 4;
  }
  if ((ENGINE_THROTTLE_STATE_FLAGS_57 & 0x20) == 0) {
    ISC_STATUS_FLAGS_77 = ISC_STATUS_FLAGS_77 & 0xfe;
  }
  else {
    ISC_STATUS_FLAGS_77 = ISC_STATUS_FLAGS_77 | 1;
  }
  if ((ENGINE_STATE_FLAGS_58 & 0x80) == 0) {
    ISC_STATUS_FLAGS_77 = ISC_STATUS_FLAGS_77 & 0xfd;
  }
  else {
    ISC_STATUS_FLAGS_77 = ISC_STATUS_FLAGS_77 | 2;
  }
  return;
}


// ===== UPDATE_ISC_RPM_ADDER_2C5D @ e2d9

/* Ramps ISC adder 2C5D up by CAL 8A76 (limited by TBL 8B83[rpm]) when
   $67.4,$57.7,!$53.0,$44.4,$4A.4,$51.0,!$4D.0 hold, else ramps down by CAL 8A77 (0 if $53.0); $77.7
   = $58.7 [working] */

void UPDATE_ISC_RPM_ADDER_2C5D(void)

{
  byte extraout_A;
  byte bVar1;
  
  GET_DE_NORMALIZED();
  LIB_INTERP1D_U8();
  TMP_Y_SAVE_24 = extraout_A;
  if ((((((ENGINE_FUEL_STATE_67 & 0x10) == 0) || ((ENGINE_THROTTLE_STATE_FLAGS_57 & 0x80) == 0)) ||
       ((~MODE_FLAGS_53 & 1) != 0)) ||
      (((RPM_FLAGS_44 & 0x10) == 0 || ((COOLANT_THRESH_FLAGS_4A & 0x10) == 0)))) ||
     (((BARO_FLAGS_51 & 1) == 0 || ((~LOAD_FLAGS_4D & 1) != 0)))) {
    bVar1 = 0;
    if (((~MODE_FLAGS_53 & 1) == 0) &&
       ((((ISC_STATUS_FLAGS_77 & 0x80) == 0 || ((ENGINE_STATE_FLAGS_58 & 0x80) != 0)) &&
        (((~ENGINE_FUEL_STATE_67 & 0x10) != 0 || ((~ENGINE_THROTTLE_STATE_FLAGS_57 & 0x80) == 0)))))
       ) {
      bVar1 = ISC_RPM_ADDER_2C5D - CAL_ISC_RPM_ADDER_RAMP_DOWN_8A77;
      if (ISC_RPM_ADDER_2C5D < CAL_ISC_RPM_ADDER_RAMP_DOWN_8A77) {
        bVar1 = 0;
      }
      if (extraout_A < bVar1) {
        bVar1 = extraout_A;
      }
    }
  }
  else {
    bVar1 = ISC_RPM_ADDER_2C5D + CAL_ISC_RPM_ADDER_RAMP_8A76;
    if (CARRY1(ISC_RPM_ADDER_2C5D,CAL_ISC_RPM_ADDER_RAMP_8A76)) {
      bVar1 = 0xff;
    }
    if (extraout_A < bVar1) {
      bVar1 = extraout_A;
    }
  }
  ISC_RPM_ADDER_2C5D = bVar1;
  if ((ENGINE_STATE_FLAGS_58 & 0x80) == 0) {
    ISC_STATUS_FLAGS_77 = ISC_STATUS_FLAGS_77 & 0x7f;
  }
  else {
    ISC_STATUS_FLAGS_77 = ISC_STATUS_FLAGS_77 | 0x80;
  }
  return;
}


// ===== LATCH_ISC_FILTER_STATES_PER_EVENT @ e346

/* TIC1 ISR (synced): copies 2C66->2C64 and (unless crank/fixed mode) filtered 2C68->2C6A for the
   next transient-compensation step [confirmed] */

void LATCH_ISC_FILTER_STATES_PER_EVENT(void)

{
  ISC_FLOW_PER_REV_LATCH_2C64 = ISC_FLOW_PER_REV_2C66;
  if (((~ISC_MODE_FLAGS_74 & 0x80) == 0) && ((~ISC_MODE_FLAGS_74 & 0x40) == 0)) {
    ISC_FLOW_PER_REV_FILT_LATCH_2C6A = ISC_FLOW_PER_REV_FILT_2C68;
  }
  return;
}


// ===== CALC_ISC_IAT_FACTOR_AND_AIR_OFFSET @ e35b

/* 2C5C = TBL 8E3B[IAT $B5] (flow factor, used as (2C5C+0x80)/256); 2C5A = U16 TBL 8AEE/8AFE[coolant
   2CBB, or 0xC0 in fixed mode] = coolant-dependent air subtracted from ISC request [strong] */

void CALC_ISC_IAT_FACTOR_AND_AIR_OFFSET(void)

{
  undefined1 extraout_A;
  byte bVar1;
  
  LIB_INTERP1D_U8_STEP32();
  bVar1 = 0xc0;
  if ((~ISC_MODE_FLAGS_74 & 0x40) == 0) {
    bVar1 = COOLANT_TEMP_FOR_CTRL_2CBB;
  }
  if (0xe0 < bVar1) {
    bVar1 = 0xe0;
  }
  ISC_IAT_FACTOR_2C5C = extraout_A;
  ISC_AIR_OFFSET_2C5A = LIB_INTERP1D_U16((ushort)bVar1 << 3);
  return;
}


// ===== CALC_ISC_BASE_FLOW_TABLES @ e38a

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Base ISC flows vs coolant 2CBB scaled by factor TBL 8E4B[$B7] (voltage candidate): 2C73=TBL 8B2E,
   2C75=TBL 8B3E, 2C77=TBL 8B0E/8B1E (index fixed 0x600 in fixed mode) [strong] */

void CALC_ISC_BASE_FLOW_TABLES(void)

{
  undefined1 extraout_A;
  byte bVar3;
  undefined2 uVar1;
  short sVar2;
  
  bVar3 = COOLANT_TEMP_FOR_CTRL_2CBB;
  if (0xe0 < COOLANT_TEMP_FOR_CTRL_2CBB) {
    bVar3 = 0xe0;
  }
  _TMP_Y_SAVE_24 = (ushort)bVar3 << 3;
  LIB_INTERP1D_U8();
  WORK_INDEX_28._0_1_ = extraout_A;
  uVar1 = LIB_INTERP1D_U16();
  sVar2 = LIB_MUL_X16_A8_SHR8(uVar1);
  ISC_BASE_FLOW_A_2C73 = sVar2 << 1;
  if (sVar2 < 0) {
    ISC_BASE_FLOW_A_2C73 = -1;
  }
  uVar1 = LIB_INTERP1D_U16();
  sVar2 = LIB_MUL_X16_A8_SHR8(uVar1);
  ISC_BASE_FLOW_B_2C75 = sVar2 << 1;
  if (sVar2 < 0) {
    ISC_BASE_FLOW_B_2C75 = -1;
  }
  uVar1 = LIB_INTERP1D_U16();
  sVar2 = LIB_MUL_X16_A8_SHR8(uVar1);
  ISC_BASE_FLOW_C_2C77 = sVar2 << 1;
  if (sVar2 < 0) {
    ISC_BASE_FLOW_C_2C77 = -1;
  }
  return;
}


// ===== UPDATE_ISC_AFTERSTART_ADDERS @ e405

/* WARNING: Removing unreachable block (RAM,0xe40f) */
/* WARNING: Removing unreachable block (RAM,0xe430) */
/* While start phase $67.0: 2C7B = TBL 8ADC[IAT] and 2C7A = TBL 8ABC/8AC4[coolant]; afterwards
   decays 2C7B by TBL 8AE5[IAT at start $B6] and 2C7A by TBL 8ACC[coolant at start $B4] per call
   [strong] */

void UPDATE_ISC_AFTERSTART_ADDERS(void)

{
  bool bVar1;
  byte extraout_A;
  byte bVar2;
  byte extraout_A_00;
  byte bVar3;
  undefined *puVar4;
  
  if ((ENGINE_FUEL_STATE_67 & 1) == 0) {
    if (((~ISC_MODE_FLAGS_74 & 0x80) == 0) && (ISC_AFTERSTART_ADDER_IAT_2C7B != 0)) {
      bVar2 = IAT_AT_START_B6 + 0x80;
      if (IAT_AT_START_B6 < 0x80) {
        bVar2 = 0;
      }
      bVar1 = ISC_AFTERSTART_ADDER_IAT_2C7B < (byte)(&TBL_ISC_AFTERSTART_IAT_DECAY_8AE5)[bVar2 >> 4]
      ;
      ISC_AFTERSTART_ADDER_IAT_2C7B =
           ISC_AFTERSTART_ADDER_IAT_2C7B - (&TBL_ISC_AFTERSTART_IAT_DECAY_8AE5)[bVar2 >> 4];
      if (bVar1) {
        ISC_AFTERSTART_ADDER_IAT_2C7B = 0;
      }
    }
  }
  else {
    LIB_INTERP1D_U8();
    ISC_AFTERSTART_ADDER_IAT_2C7B = extraout_A;
  }
  if ((ENGINE_FUEL_STATE_67 & 1) == 0) {
    if ((~ISC_MODE_FLAGS_74 & 0x80) != 0) {
      return;
    }
    bVar2 = ISC_AFTERSTART_ADDER_COOLANT_2C7A;
    if (ISC_AFTERSTART_ADDER_COOLANT_2C7A != 0) {
      bVar3 = COOLANT_TEMP_AT_START_B4;
      if (0xe0 < COOLANT_TEMP_AT_START_B4) {
        bVar3 = 0xe0;
      }
      bVar2 = ISC_AFTERSTART_ADDER_COOLANT_2C7A - (&TBL_ISC_AFTERSTART_DECAY_8ACC)[bVar3 >> 5];
      if (ISC_AFTERSTART_ADDER_COOLANT_2C7A < (byte)(&TBL_ISC_AFTERSTART_DECAY_8ACC)[bVar3 >> 5]) {
        bVar2 = 0;
      }
    }
  }
  else {
    puVar4 = &TBL_ISC_AFTERSTART_COOLANT_8ABC;
    if ((~MODE_FLAGS_53 & 8) == 0) {
      puVar4 = &TBL_ISC_AFTERSTART_COOLANT_N53_3_8AC4;
    }
    LIB_INTERP1D_U8_STEP32(puVar4);
    bVar2 = extraout_A_00;
  }
  ISC_AFTERSTART_ADDER_COOLANT_2C7A = bVar2;
  return;
}


// ===== UPDATE_ISC_MODE_AND_DECAY_KICKS @ e485

/* Sets exclusive ISC mode $74: bit7 if !$42.1 (engine not running), bit6 if $55.7 (fixed/adjust
   mode input), bit5 if idle-confirmed $57.7 and !$42.0 (feedback), else bit4; sets idle-entry
   reduction 2C96 (8A6A/8A6B); decays load kicks 2C86..2C90 by their CAL steps [strong] */

void UPDATE_ISC_MODE_AND_DECAY_KICKS(void)

{
  undefined1 uVar1;
  byte bVar2;
  byte bVar3;
  
  if ((~RPM_IDLE_FLAGS_42 & 2) == 0) {
    ISC_MODE_FLAGS_74 = ISC_MODE_FLAGS_74 & 0x8f | 0x80;
  }
  else if ((SWITCH_INPUTS_55 & 0x80) == 0) {
    if (((ENGINE_THROTTLE_STATE_FLAGS_57 & 0x80) == 0) || ((~RPM_IDLE_FLAGS_42 & 1) != 0)) {
      ISC_MODE_FLAGS_74 = ISC_MODE_FLAGS_74 & 0x1f | 0x10;
    }
    else {
      ISC_MODE_FLAGS_74 = ISC_MODE_FLAGS_74 & 0x2f | 0x20;
    }
  }
  else {
    ISC_MODE_FLAGS_74 = ISC_MODE_FLAGS_74 & 0x4f | 0x40;
  }
  uVar1 = 0;
  if (((ENGINE_THROTTLE_STATE_FLAGS_57 & 0x80) != 0) &&
     ((((~ENGINE_STATE_FLAGS_58 & 0x80) != 0 || ((ENGINE_STATE_FLAGS_58 & 0x40) != 0)) &&
      ((RPM_FLAGS_44 & 8) != 0)))) {
    if ((ENGINE_FUEL_STATE_67 & 0x10) == 0) goto LAB_e4da;
    uVar1 = CAL_ISC_IDLE_ENTRY_RED_8A6A;
    if ((~MODE_FLAGS_53 & 8) == 0) {
      uVar1 = CAL_ISC_IDLE_ENTRY_RED_N53_3_8A6B;
    }
  }
  ISC_IDLE_ENTRY_REDUCTION_2C96 = uVar1;
LAB_e4da:
  if (ISC_KICK_7A7_ON_2C86 != 0) {
    bVar3 = ISC_KICK_7A7_ON_2C86 - CAL_ISC_KICK_7A7_ON_DECAY_8A34;
    if (ISC_KICK_7A7_ON_2C86 < CAL_ISC_KICK_7A7_ON_DECAY_8A34) {
      bVar3 = 0;
    }
    ISC_KICK_7A7_ON_2C86 = bVar3;
  }
  if (ISC_RAMPIN_7A7_ON_2C87 != 0) {
    bVar3 = ISC_RAMPIN_7A7_ON_2C87 - CAL_ISC_RAMPIN_7A7_DECAY_8A1D;
    if (ISC_RAMPIN_7A7_ON_2C87 < CAL_ISC_RAMPIN_7A7_DECAY_8A1D) {
      bVar3 = 0;
    }
    ISC_RAMPIN_7A7_ON_2C87 = bVar3;
  }
  if (ISC_KICK_7A7_OFF_2C88 != 0) {
    bVar3 = ISC_KICK_7A7_OFF_2C88 - CAL_ISC_KICK_7A7_OFF_DECAY_8A1E;
    if (ISC_KICK_7A7_OFF_2C88 < CAL_ISC_KICK_7A7_OFF_DECAY_8A1E) {
      bVar3 = 0;
    }
    ISC_KICK_7A7_OFF_2C88 = bVar3;
  }
  if (ISC_KICK_53_5_ON_2C89 != 0) {
    bVar3 = CAL_ISC_KICK_53_5_ON_DECAY_53_3_8A35;
    if (((~MODE_FLAGS_53 & 8) == 0) &&
       (bVar3 = CAL_ISC_KICK_53_5_ON_DECAY_58_6_8A37, (~ENGINE_STATE_FLAGS_58 & 0x40) == 0)) {
      bVar3 = CAL_ISC_KICK_53_5_ON_DECAY_OTHER_8A36;
    }
    bVar2 = ISC_KICK_53_5_ON_2C89 - bVar3;
    if (ISC_KICK_53_5_ON_2C89 < bVar3) {
      bVar2 = 0;
    }
    ISC_KICK_53_5_ON_2C89 = bVar2;
  }
  if (ISC_KICK_53_5_OFF_2C8A != 0) {
    bVar3 = CAL_ISC_KICK_53_5_OFF_DECAY_53_3_8A2B;
    if (((~MODE_FLAGS_53 & 8) == 0) &&
       (bVar3 = CAL_ISC_KICK_53_5_OFF_DECAY_58_6_8A2D, (~ENGINE_STATE_FLAGS_58 & 0x40) == 0)) {
      bVar3 = CAL_ISC_KICK_53_5_OFF_DECAY_OTHER_8A2C;
    }
    bVar2 = ISC_KICK_53_5_OFF_2C8A - bVar3;
    if (ISC_KICK_53_5_OFF_2C8A < bVar3) {
      bVar2 = 0;
    }
    ISC_KICK_53_5_OFF_2C8A = bVar2;
  }
  if (ISC_KICK_57_1_ON_2C8B != 0) {
    bVar3 = ISC_KICK_57_1_ON_2C8B - CAL_ISC_KICK_57_1_DECAY_8A38;
    if (ISC_KICK_57_1_ON_2C8B < CAL_ISC_KICK_57_1_DECAY_8A38) {
      bVar3 = 0;
    }
    ISC_KICK_57_1_ON_2C8B = bVar3;
  }
  if (ISC_KICK_53_4_ON_2C8C != 0) {
    bVar3 = ISC_KICK_53_4_ON_2C8C - CAL_ISC_KICK_53_4_DECAY_8A39;
    if (ISC_KICK_53_4_ON_2C8C < CAL_ISC_KICK_53_4_DECAY_8A39) {
      bVar3 = 0;
    }
    ISC_KICK_53_4_ON_2C8C = bVar3;
  }
  if (ISC_KICK_53_1_ON_2C8D != 0) {
    bVar3 = ISC_KICK_53_1_ON_2C8D - CAL_ISC_KICK_53_1_DECAY_8A3A;
    if (ISC_KICK_53_1_ON_2C8D < CAL_ISC_KICK_53_1_DECAY_8A3A) {
      bVar3 = 0;
    }
    ISC_KICK_53_1_ON_2C8D = bVar3;
  }
  if (ISC_KICK_53_6_ON_2C8E != 0) {
    bVar3 = ISC_KICK_53_6_ON_2C8E - CAL_ISC_KICK_53_6_DECAY_8A3B;
    if (ISC_KICK_53_6_ON_2C8E < CAL_ISC_KICK_53_6_DECAY_8A3B) {
      bVar3 = 0;
    }
    ISC_KICK_53_6_ON_2C8E = bVar3;
  }
  if (ISC_KICK_53_7_ON_2C8F != 0) {
    bVar3 = ISC_KICK_53_7_ON_2C8F - CAL_ISC_KICK_53_7_DECAY_8A3C;
    if (ISC_KICK_53_7_ON_2C8F < CAL_ISC_KICK_53_7_DECAY_8A3C) {
      bVar3 = 0;
    }
    ISC_KICK_53_7_ON_2C8F = bVar3;
  }
  if (ISC_KICK_58_6_ON_2C90 != 0) {
    bVar3 = ISC_KICK_58_6_ON_2C90 - CAL_ISC_KICK_58_6_DECAY_8A3D;
    if (ISC_KICK_58_6_ON_2C90 < CAL_ISC_KICK_58_6_DECAY_8A3D) {
      bVar3 = 0;
    }
    ISC_KICK_58_6_ON_2C90 = bVar3;
  }
  return;
}


// ===== DECAY_ISC_DASHPOT_2C91 @ e593

/* Dashpot 2C91 -= CAL 8A63 (8A64 when !$58.7 and $19B active), not below dashpot target 2C92 (0
   when idle-confirmed) [confirmed] */

void DECAY_ISC_DASHPOT_2C91(void)

{
  byte bVar1;
  byte bVar2;
  
  if (((~ENGINE_STATE_FLAGS_58 & 0x80) != 0) ||
     (bVar2 = CAL_ISC_DASHPOT_DECAY_ALT_8A64, OUTPUT_INHIBIT_COUNTER_19B == '\0')) {
    bVar2 = CAL_ISC_DASHPOT_DECAY_8A63;
  }
  bVar1 = ISC_DASHPOT_2C91 - bVar2;
  if (ISC_DASHPOT_2C91 < bVar2) {
    bVar1 = 0;
  }
  bVar2 = ISC_DASHPOT_TARGET_2C92;
  if ((ENGINE_THROTTLE_STATE_FLAGS_57 & 0x80) != 0) {
    bVar2 = 0;
  }
  if (bVar1 < bVar2) {
    bVar1 = bVar2;
  }
  ISC_DASHPOT_2C91 = bVar1;
  return;
}


// ===== CALC_ISC_DASHPOT_GAIN_VS_RPM @ e5b9

/* 2C94 = TBL 8B75[rpm] (dashpot gain used when $58.7) [confirmed] */

void CALC_ISC_DASHPOT_GAIN_VS_RPM(void)

{
  undefined1 extraout_A;
  
  GET_DE_NORMALIZED();
  LIB_INTERP1D_U8(&TBL_ISC_DASHPOT_GAIN_VS_RPM_8B75);
  ISC_DASHPOT_GAIN_RPM_2C94 = extraout_A;
  return;
}


// ===== DECAY_ISC_IDLE_ENTRY_REDUCTION_2C96 @ e5c6

/* When !$67.4 decrements idle-entry reduction 2C96 by CAL 8A6C to 0 [confirmed] */

void DECAY_ISC_IDLE_ENTRY_REDUCTION_2C96(void)

{
  byte bVar1;
  
  if ((~ENGINE_FUEL_STATE_67 & 0x10) == 0) {
    bVar1 = ISC_IDLE_ENTRY_REDUCTION_2C96 - CAL_ISC_IDLE_ENTRY_RED_DECAY_8A6C;
    if (ISC_IDLE_ENTRY_REDUCTION_2C96 < CAL_ISC_IDLE_ENTRY_RED_DECAY_8A6C) {
      bVar1 = 0;
    }
    ISC_IDLE_ENTRY_REDUCTION_2C96 = bVar1;
  }
  return;
}


// ===== UPDATE_ISC_OVERSPEED_REDUCTION_2C97 @ e5d7

/* $76.0 learn-ready flag; when idle-confirmed without loads and learn-ready, every CAL 8A74 calls
   adds step TBL 8B91[rpm-target]*(2C5C+0x80) to reduction 2C97 (max 8A75), else 2C97=0 [working] */

void UPDATE_ISC_OVERSPEED_REDUCTION_2C97(void)

{
  byte bVar1;
  byte bVar2;
  ushort uVar3;
  short sVar4;
  undefined2 uVar5;
  char cVar6;
  
  if ((((~ENGINE_STATE_FLAGS_58 & 0x80) == 0) && ((~ENGINE_STATE_FLAGS_58 & 0x40) == 0)) &&
     ((COOLANT_THRESH_FLAGS_4A & 4) != 0)) {
    if ((((ENGINE_THROTTLE_STATE_FLAGS_57 & 0x80) == 0) || ((ISC_MODE_FLAGS_74 & 0x10) == 0)) ||
       ((ISC_AFTERSTART_ADDER_COOLANT_2C7A != '\0' ||
        ((ISC_AFTERSTART_ADDER_IAT_2C7B != '\0' || (ISC_DASHPOT_2C91 != '\0')))))) {
      if (((ISC_STATUS_FLAGS_77 & 0x20) != 0) &&
         ((((((O2_FB_FLAGS_BANK1_6C & 0x80) != 0 && ((O2_FB_FLAGS_BANK2_6D & 0x80) != 0)) &&
            ((~MODE_FLAGS_53 & 0x20) == 0)) &&
           (((~ENGINE_THROTTLE_STATE_FLAGS_57 & 4) == 0 && ((~STATE_FLAGS_7A & 0x80) == 0)))) &&
          ((~IAT_FLAGS_50 & 2) == 0)))) {
        LIB_INTERP1D_U8_STEP32();
        uVar3 = LIB_LSRD5();
        if (ISC_FB_INTEGRATOR_2C9A <= uVar3) goto LAB_e628;
      }
      goto LAB_e62d;
    }
LAB_e628:
    ISC_STATUS_FLAGS_76 = ISC_STATUS_FLAGS_76 | 1;
  }
  else {
LAB_e62d:
    ISC_STATUS_FLAGS_76 = ISC_STATUS_FLAGS_76 & 0xfe;
  }
  if ((((ENGINE_THROTTLE_STATE_FLAGS_57 & 0x80) == 0) || ((~ENGINE_STATE_FLAGS_58 & 0x80) != 0)) ||
     (((~ENGINE_STATE_FLAGS_58 & 0x40) != 0 ||
      ((((~MODE_FLAGS_53 & 0x20) != 0 || ((~ENGINE_THROTTLE_STATE_FLAGS_57 & 4) != 0)) ||
       ((STATE_FLAGS_7A & 0x80) != 0)))))) {
    ISC_OVERSPEED_REDUCTION_2C97 = 0;
    ISC_OVERSPEED_STEP_TIMER_2C98 = CAL_ISC_OVERSPEED_INTERVAL_8A74;
    return;
  }
  bVar1 = ISC_OVERSPEED_REDUCTION_2C97;
  if ((~ISC_STATUS_FLAGS_76 & 1) == 0) {
    cVar6 = CAL_ISC_OVERSPEED_INTERVAL_8A74;
    goto LAB_e6bc;
  }
  cVar6 = ISC_OVERSPEED_STEP_TIMER_2C98 + -1;
  if ((char)(ISC_OVERSPEED_STEP_TIMER_2C98 + -1) != '\0') goto LAB_e6bc;
  uVar3 = ENGINE_SPEED_DE - IDLE_TARGET_RPM_2CAA;
  if (ENGINE_SPEED_DE < IDLE_TARGET_RPM_2CAA) {
LAB_e67b:
    sVar4 = 0;
  }
  else {
    if (0x200 < uVar3) {
      uVar3 = 0x200;
    }
    sVar4 = uVar3 - 0x40;
    if (uVar3 < 0x40) goto LAB_e67b;
  }
  bVar1 = (byte)((ushort)(sVar4 << 2) >> 8);
  uVar5 = LIB_MUL_X16_A8_SHR8(CONCAT11((&TBL_ISC_OVERSPEED_STEP_8B91)[bVar1],bVar1),
                              CONCAT11(0x7f < ISC_IAT_FACTOR_2C5C,ISC_IAT_FACTOR_2C5C + 0x80));
  if ((char)((ushort)uVar5 >> 8) != '\0') {
    uVar5 = 0xff;
  }
  ISC_OVERSPEED_STEP_2C99 = (byte)uVar5;
  bVar2 = ISC_OVERSPEED_STEP_2C99;
  if (((byte)(ISC_FLOW_REQUEST_2C58 >> 0xb) == 0) &&
     (bVar1 = (byte)(ISC_FLOW_REQUEST_2C58 >> 3), bVar1 < ISC_OVERSPEED_STEP_2C99)) {
    bVar2 = bVar1;
  }
  bVar1 = bVar2 + ISC_OVERSPEED_REDUCTION_2C97;
  if (CARRY1(bVar2,ISC_OVERSPEED_REDUCTION_2C97)) {
    bVar1 = 0xff;
  }
  cVar6 = CAL_ISC_OVERSPEED_INTERVAL_8A74;
LAB_e6bc:
  if (CAL_ISC_OVERSPEED_MAX_8A75 < bVar1) {
    bVar1 = CAL_ISC_OVERSPEED_MAX_8A75;
  }
  ISC_OVERSPEED_STEP_TIMER_2C98 = cVar6;
  ISC_OVERSPEED_REDUCTION_2C97 = bVar1;
  return;
}


// ===== UPDATE_ISC_FEEDBACK_AND_LEARNING @ e6cb

/* WARNING: Removing unreachable block (RAM,0xe85a) */
/* WARNING: Removing unreachable block (RAM,0xe88f) */
/* WARNING: Removing unreachable block (RAM,0xe7f0) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Idle-speed feedback and adaptation: mean |rpm-target| over 8A5E calls -> stable flag $77.6;
   feedback permit $77.4/active $77.5; integrator 2C9A += steps TBL 8AAA[|err|] (anti-windup
   $74.2/$74.3, floor 2C9E, cap 8A6F*8); learning averages 2C9A over 8A60 samples into persistent
   1C/1A (limits 8A5C..8A5A) and sets persistent flag $0F.0; fixed mode resets 2C9A=0x400 and
   1C=0x200 [strong] */

void UPDATE_ISC_FEEDBACK_AND_LEARNING(void)

{
  char cVar1;
  char cVar2;
  short sVar3;
  byte bVar7;
  byte bVar8;
  ushort uVar4;
  ushort uVar5;
  ushort uVar6;
  
  uVar4 = IDLE_TARGET_RPM_2CAA - ENGINE_SPEED_DE;
  if (IDLE_TARGET_RPM_2CAA < ENGINE_SPEED_DE) {
    uVar4 = CONCAT11(-((char)-(char)uVar4 != '\0') - (char)(uVar4 >> 8),-(char)uVar4);
  }
  sVar3 = uVar4 + ISC_ABS_ERROR_SUM_2CA8;
  if (CARRY2(uVar4,ISC_ABS_ERROR_SUM_2CA8)) {
    sVar3 = -1;
  }
  cVar1 = ISC_ERROR_AVG_CNT_2CB7 + -1;
  ISC_ABS_ERROR_SUM_2CA8 = sVar3;
  if (ISC_ERROR_AVG_CNT_2CB7 == '\0' || (char)(ISC_ERROR_AVG_CNT_2CB7 + -1) == '\0') {
    if (ISC_ERROR_AVG_CNT_2CB7 != '\0') {
      ISC_MEAN_ABS_ERROR_2CA6 = LIB_DIV_X16_BY_A8();
      if (ISC_MEAN_ABS_ERROR_2CA6 < CAL_ISC_STABLE_ERROR_8A5F) {
        ISC_STATUS_FLAGS_77 = ISC_STATUS_FLAGS_77 | 0x40;
      }
      else {
        ISC_STATUS_FLAGS_77 = ISC_STATUS_FLAGS_77 & 0xbf;
      }
    }
    ISC_ABS_ERROR_SUM_2CA8 = 0;
    cVar1 = CAL_ISC_ERROR_AVG_N_8A5E;
  }
  if (((~ISC_MODE_FLAGS_74 & 0x80) == 0) && ((~ISC_MODE_FLAGS_74 & 0x10) == 0)) {
    if ((ENGINE_SPEED_DE <= IDLE_TARGET_RPM_2CAA) ||
       (((IDLE_HOLD_TIMER_2CB5 == '\0' && ISC_AFTERSTART_ADDER_COOLANT_2C7A == '\0') &&
        ISC_AFTERSTART_ADDER_IAT_2C7B == '\0') && ISC_DASHPOT_2C91 == '\0')) {
      ISC_STATUS_FLAGS_77 = ISC_STATUS_FLAGS_77 | 0x10;
    }
  }
  else {
    ISC_STATUS_FLAGS_77 = ISC_STATUS_FLAGS_77 & 0xef;
  }
  if (((ISC_MODE_FLAGS_74 & 0x20) == 0) || ((ISC_STATUS_FLAGS_77 & 0x10) == 0)) {
LAB_e753:
    ISC_STATUS_FLAGS_77 = ISC_STATUS_FLAGS_77 & 0xdf;
  }
  else {
    if ((~ENGINE_STATE_FLAGS_58 & 0x40) == 0) {
      bVar8 = ENGINE_STATE_FLAGS_58 & 0x80;
    }
    else {
      bVar8 = ~VEHICLE_SPEED_FLAGS_52 & 2;
    }
    if (bVar8 != 0) goto LAB_e753;
    ISC_STATUS_FLAGS_77 = ISC_STATUS_FLAGS_77 | 0x20;
  }
  cVar2 = CAL_ISC_LEARN_DELAY_8A59;
  if (((((((ISC_STATUS_FLAGS_77 & 0x20) != 0) && ((ISC_STATUS_FLAGS_77 & 0x40) != 0)) &&
        ((~IAT_FLAGS_50 & 2) == 0)) &&
       (((COOLANT_THRESH_FLAGS_4A & 4) != 0 && ((O2_FB_FLAGS_BANK1_6C & 0x80) != 0)))) &&
      ((((O2_FB_FLAGS_BANK2_6D & 0x80) != 0 &&
        ((bVar8 = PIA_PORTB_DDRB, (bVar8 & 0x10) != 0 && ((~ENGINE_STATE_FLAGS_58 & 0x40) == 0))))
       && ((~MODE_FLAGS_53 & 0x20) == 0)))) &&
     ((((((~ENGINE_THROTTLE_STATE_FLAGS_57 & 4) == 0 && ((~STATE_FLAGS_7A & 0x80) == 0)) &&
        ((~DTC_FLAGS_SENSOR_7E & 1) == 0)) &&
       ((((~DTC_FLAGS_SENSOR_7E & 2) == 0 && ((~DTC_FLAGS_SENSOR_7E & 8) == 0)) &&
        (((~DTC_FLAGS_SENSOR_7E & 4) == 0 &&
         (((~ISC_MODE_FLAGS_74 & 4) == 0 && ((~ISC_MODE_FLAGS_74 & 8) == 0)))))))) &&
      (cVar2 = ISC_LEARN_DELAY_2CB4, ISC_LEARN_DELAY_2CB4 != '\0')))) {
    cVar2 = ISC_LEARN_DELAY_2CB4 + -1;
  }
  if (cVar2 != '\0') {
    ISC_LEARN_SAMPLE_CNT_2CB6 = CAL_ISC_LEARN_SAMPLES_8A60;
    ISC_LEARN_SUM_2CA4 = 0;
  }
  ISC_LEARN_DELAY_2CB4 = cVar2;
  ISC_ERROR_AVG_CNT_2CB7 = cVar1;
  if ((ISC_MODE_FLAGS_74 & 0x40) != 0) {
    ISC_FB_INTEGRATOR_2C9A = 0x400;
    KAM_ISC_LEARNED_FLOW_1C = 0x200;
    ISC_LEARNED_FLOW_COMPL_1A = 0xfdff;
    goto LAB_e9df;
  }
  if ((~ISC_STATUS_FLAGS_77 & 0x20) == 0) {
    bVar8 = (byte)(ISC_FB_INTEGRATOR_2C9A - CAL_ISC_FB_NEUTRAL_8A70 >> 8);
    bVar7 = (byte)(ISC_FB_INTEGRATOR_2C9A - CAL_ISC_FB_NEUTRAL_8A70);
    if (ISC_FB_INTEGRATOR_2C9A < CAL_ISC_FB_NEUTRAL_8A70) {
      sVar3 = CONCAT11(bVar8 + CARRY1(bVar7,CAL_ISC_FB_RELAX_STEP_8A6D),
                       bVar7 + CAL_ISC_FB_RELAX_STEP_8A6D);
      if (CARRY1(bVar8,CARRY1(bVar7,CAL_ISC_FB_RELAX_STEP_8A6D))) {
        sVar3 = 0;
      }
    }
    else {
      sVar3 = CONCAT11(bVar8 - (bVar7 < CAL_ISC_FB_RELAX_STEP_8A6D),
                       bVar7 - CAL_ISC_FB_RELAX_STEP_8A6D);
    }
    ISC_FB_INTEGRATOR_2C9A = sVar3 + CAL_ISC_FB_NEUTRAL_8A70;
    goto LAB_e9df;
  }
  sVar3 = ENGINE_SPEED_DE - IDLE_TARGET_RPM_2CAA;
  cVar1 = (char)((ushort)sVar3 >> 8);
  if (ENGINE_SPEED_DE < IDLE_TARGET_RPM_2CAA) {
    if ((~ISC_MODE_FLAGS_74 & 4) != 0) goto LAB_e85e;
    bVar8 = -(char)sVar3;
    if (-(bVar8 != 0) != cVar1) {
      bVar8 = 0xff;
    }
    if (0xa0 < bVar8) {
      bVar8 = 0xa0;
    }
    bVar7 = bVar8 - 0x10;
    if (bVar8 < 0x10) {
      bVar7 = 0;
    }
    uVar4 = (byte)(&TBL_ISC_FB_STEP_VS_ERROR_8AAA)[bVar7 >> 4] + ISC_FB_INTEGRATOR_2C9A;
    if (!CARRY2((ushort)(byte)(&TBL_ISC_FB_STEP_VS_ERROR_8AAA)[bVar7 >> 4],ISC_FB_INTEGRATOR_2C9A))
    goto LAB_e861;
LAB_e8a8:
    uVar4 = 0xffff;
  }
  else {
    if ((~ISC_MODE_FLAGS_74 & 8) == 0) {
      if (cVar1 != '\0') {
        sVar3 = 0xff;
      }
      bVar8 = (byte)sVar3;
      if (0xa0 < bVar8) {
        bVar8 = 0xa0;
      }
      bVar7 = bVar8 - 0x10;
      if (bVar8 < 0x10) {
        bVar7 = 0;
      }
      bVar8 = (&TBL_ISC_FB_STEP_VS_ERROR_8AAA)[bVar7 >> 4];
      _PTR_WORK_26 = CONCAT11(bVar8,DAT_0027);
      uVar4 = CONCAT11((char)(ISC_FB_INTEGRATOR_2C9A >> 8) - ((byte)ISC_FB_INTEGRATOR_2C9A < bVar8),
                       (byte)ISC_FB_INTEGRATOR_2C9A - bVar8);
    }
    else {
LAB_e85e:
      uVar4 = ISC_FB_INTEGRATOR_2C9A;
    }
LAB_e861:
    _TMP_Y_SAVE_24 = uVar4;
    if (ISC_AFTERSTART_ADDER_COOLANT_2C7A != '\0') {
      bVar8 = COOLANT_TEMP_AT_START_B4;
      if (0xe0 < COOLANT_TEMP_AT_START_B4) {
        bVar8 = 0xe0;
      }
      _TMP_Y_SAVE_24 = (ushort)(byte)(&TBL_ISC_AFTERSTART_DECAY_8ACC)[bVar8 >> 5] * 8 + uVar4;
      if (CARRY2((ushort)(byte)(&TBL_ISC_AFTERSTART_DECAY_8ACC)[bVar8 >> 5] * 8,uVar4))
      goto LAB_e8a8;
    }
    uVar4 = _TMP_Y_SAVE_24;
    if (ISC_AFTERSTART_ADDER_IAT_2C7B != '\0') {
      bVar8 = IAT_AT_START_B6 + 0x80;
      if (IAT_AT_START_B6 < 0x80) {
        bVar8 = 0;
      }
      uVar4 = (ushort)(byte)(&TBL_ISC_AFTERSTART_IAT_DECAY_8AE5)[bVar8 >> 4] * 8 + _TMP_Y_SAVE_24;
      if (CARRY2((ushort)(byte)(&TBL_ISC_AFTERSTART_IAT_DECAY_8AE5)[bVar8 >> 4] * 8,_TMP_Y_SAVE_24))
      goto LAB_e8a8;
    }
  }
  _TMP_Y_SAVE_24 = uVar4;
  LIB_INTERP1D_U8_STEP32();
  ISC_FB_FLOOR_2C9E = LIB_LSRD5();
  ISC_FB_INTEGRATOR_2C9A = ISC_FB_FLOOR_2C9E;
  if (ISC_FB_FLOOR_2C9E < _TMP_Y_SAVE_24) {
    ISC_FB_INTEGRATOR_2C9A = _TMP_Y_SAVE_24;
  }
  _TMP_Y_SAVE_24 = (ushort)CAL_ISC_FB_MAX_8A6F << 3;
  if (_TMP_Y_SAVE_24 < ISC_FB_INTEGRATOR_2C9A) {
    ISC_FB_INTEGRATOR_2C9A = _TMP_Y_SAVE_24;
  }
  if (ISC_LEARN_DELAY_2CB4 == '\0') {
    uVar4 = (ISC_FB_INTEGRATOR_2C9A >> 1) + ISC_LEARN_SUM_2CA4;
    if (CARRY2(ISC_FB_INTEGRATOR_2C9A >> 1,ISC_LEARN_SUM_2CA4)) {
      uVar4 = 0xffff;
    }
    if (ISC_LEARN_SAMPLE_CNT_2CB6 == '\0') {
      ISC_LEARN_SAMPLE_CNT_2CB6 = CAL_ISC_LEARN_SAMPLES_8A60;
      ISC_LEARN_SUM_2CA4 = 0;
    }
    else {
      ISC_LEARN_SAMPLE_CNT_2CB6 = ISC_LEARN_SAMPLE_CNT_2CB6 + -1;
      ISC_LEARN_SUM_2CA4 = uVar4;
      if (ISC_LEARN_SAMPLE_CNT_2CB6 == '\0') {
        ISC_LEARN_SAMPLE_CNT_2CB6 = CAL_ISC_LEARN_SAMPLES_8A60;
        _PTR_WORK_26 = LIB_DIV_X16_BY_A8(uVar4);
        _PTR_WORK_26 = _PTR_WORK_26 >> 1;
        ISC_LEARN_SUM_2CA4 = 0;
        WORK_INDEX_28 = (ushort)ISC_OVERSPEED_REDUCTION_2C97 * 4 + 0x100;
        _TMP_Y_SAVE_24 = KAM_ISC_LEARNED_FLOW_1C;
        uVar4 = KAM_ISC_LEARNED_FLOW_1C + _PTR_WORK_26;
        if (CARRY2(KAM_ISC_LEARNED_FLOW_1C,_PTR_WORK_26)) {
          uVar5 = uVar4 - WORK_INDEX_28;
          if (WORK_INDEX_28 <= uVar4) {
            uVar5 = 0xffff;
          }
        }
        else {
          uVar5 = uVar4 - WORK_INDEX_28;
          if (uVar4 < WORK_INDEX_28) {
            uVar5 = 0;
          }
        }
        if (uVar5 < CAL_ISC_LEARN_MIN_8A5C) {
          uVar5 = CAL_ISC_LEARN_MIN_8A5C;
        }
        if (CAL_ISC_LEARN_MAX_8A5A < uVar5) {
          uVar5 = CAL_ISC_LEARN_MAX_8A5A;
        }
        ISC_LEARNED_FLOW_COMPL_1A = CONCAT11(~(byte)(uVar5 >> 8),~(byte)uVar5);
        uVar4 = (ushort)ISC_OVERSPEED_REDUCTION_2C97 * 4 + uVar5;
        uVar6 = uVar4 - KAM_ISC_LEARNED_FLOW_1C;
        cVar1 = (char)(uVar6 >> 8);
        if (uVar4 < KAM_ISC_LEARNED_FLOW_1C) {
          cVar1 = -((char)-(char)uVar6 != '\0') - cVar1;
          uVar4 = CONCAT11(cVar1,-(char)uVar6);
          if (cVar1 != '\0') {
            uVar4 = 0xff;
          }
          KAM_ISC_LEARNED_FLOW_1C = uVar5;
          sVar3 = LIB_DIV_X16_BY_A8((uVar4 & 0xff) << 7);
          uVar4 = sVar3 * 2 + ISC_FB_INTEGRATOR_2C9A;
          if (CARRY2(sVar3 * 2,ISC_FB_INTEGRATOR_2C9A)) {
            uVar4 = 0xffff;
          }
        }
        else {
          if (cVar1 != '\0') {
            uVar6 = 0xff;
          }
          KAM_ISC_LEARNED_FLOW_1C = uVar5;
          sVar3 = LIB_DIV_X16_BY_A8((uVar6 & 0xff) << 7);
          uVar4 = ISC_FB_INTEGRATOR_2C9A + sVar3 * -2;
          if (ISC_FB_INTEGRATOR_2C9A < (ushort)(sVar3 * 2)) {
            uVar4 = 0;
          }
        }
        if (uVar4 < ISC_FB_FLOOR_2C9E) {
          uVar4 = ISC_FB_FLOOR_2C9E;
        }
        _TMP_Y_SAVE_24 = (ushort)CAL_ISC_FB_MAX_8A6F << 3;
        ISC_FB_INTEGRATOR_2C9A = uVar4;
        if (_TMP_Y_SAVE_24 < uVar4) {
          ISC_FB_INTEGRATOR_2C9A = _KAM_MAGIC_5AA5_0000;
        }
        ISC_OVERSPEED_REDUCTION_2C97 = 0;
        ISC_OVERSPEED_STEP_TIMER_2C98 = CAL_ISC_OVERSPEED_INTERVAL_8A74;
        _PERSIST_FLAGS_0F_COMPL_0E = CONCAT11(~(PERSIST_FLAGS_0F | 1),PERSIST_FLAGS_0F) | 1;
      }
    }
  }
  else {
    ISC_LEARN_SAMPLE_CNT_2CB6 = CAL_ISC_LEARN_SAMPLES_8A60;
    ISC_LEARN_SUM_2CA4 = 0;
  }
LAB_e9df:
  if ((CAL_ISC_LEARN_MAX_8A5A < KAM_ISC_LEARNED_FLOW_1C) ||
     (KAM_ISC_LEARNED_FLOW_1C < CAL_ISC_LEARN_MIN_8A5C)) {
    KAM_ISC_LEARNED_FLOW_1C = 0x200;
    ISC_LEARNED_FLOW_COMPL_1A = 0xfdff;
  }
  _ISC_LEARNED_FLOW_COPY_2CA0 = KAM_ISC_LEARNED_FLOW_1C;
  return;
}


// ===== CALC_IDLE_RPM_THRESHOLD_2CB2 @ e9fd

/* 2CB2 = min(FF, target rpm 2CAA/32 + TBL 8B66[coolant]/4); read by a465/a8c4 (idle/decel logic)
   [confirmed] */

void CALC_IDLE_RPM_THRESHOLD_2CB2(void)

{
  byte extraout_A;
  
  if ((byte)(IDLE_TARGET_RPM_2CAA >> 0xd) == 0) {
    TMP_Y_SAVE_24 = (byte)(IDLE_TARGET_RPM_2CAA >> 5);
    LIB_INTERP1D_U8_STEP32();
    if (!CARRY1(extraout_A >> 2,TMP_Y_SAVE_24)) {
      IDLE_RPM_THRESHOLD_2CB2 = (extraout_A >> 2) + TMP_Y_SAVE_24;
      return;
    }
  }
  IDLE_RPM_THRESHOLD_2CB2 = 0xff;
  return;
}


// ===== CALC_ISC_TARGET_RPM_2CAA @ ea1f

/* Target idle rpm: min level 2CAE from load inputs (CAL rows 8A4D/8A50/8A53/8A56 selected by
   $53.3/$58.6), max with coolant target 2CAF/2CB0/2CB1, x8 into 2CAC, then filtered (CAL 8A4C,
   LIB_FILTER16) into 2CAA (unfiltered in crank mode) [confirmed] */

void CALC_ISC_TARGET_RPM_2CAA(void)

{
  byte bVar2;
  short sVar1;
  byte *pbVar3;
  
  pbVar3 = &CAL_ISC_TARGET_MIN_LOADS_8A4D;
  if (((~MODE_FLAGS_53 & 8) == 0) && (pbVar3 = &DAT_8a4f, (~ENGINE_STATE_FLAGS_58 & 0x40) == 0)) {
    pbVar3 = &DAT_8a4e;
  }
  ISC_TARGET_MIN_LOADS_2CAE = 0;
  if (((STATE_FLAGS_7A & 0x80) != 0) && (*pbVar3 != 0)) {
    ISC_TARGET_MIN_LOADS_2CAE = *pbVar3;
  }
  if (((MODE_FLAGS_53 & 0x20) != 0) && (ISC_TARGET_MIN_LOADS_2CAE < pbVar3[3])) {
    ISC_TARGET_MIN_LOADS_2CAE = pbVar3[3];
  }
  if ((((((MODE_FLAGS_53 & 0x40) != 0) && ((~MODE_FLAGS_53 & 0x10) != 0)) ||
       (((MODE_FLAGS_53 & 0x10) != 0 && ((~MODE_FLAGS_53 & 2) != 0)))) ||
      (((MODE_FLAGS_53 & 2) != 0 && ((MODE_FLAGS_53 & 0x40) != 0)))) &&
     (ISC_TARGET_MIN_LOADS_2CAE < pbVar3[6])) {
    ISC_TARGET_MIN_LOADS_2CAE = pbVar3[6];
  }
  bVar2 = PIA_PORTB_DDRB;
  if (((bVar2 & 0x10) == 0) && (ISC_TARGET_MIN_LOADS_2CAE < pbVar3[9])) {
    ISC_TARGET_MIN_LOADS_2CAE = pbVar3[9];
  }
  bVar2 = IDLE_TARGET_DEFAULT_2CB1;
  if ((ENGINE_STATE_FLAGS_58 & 0x80) == 0) {
    if ((ENGINE_STATE_FLAGS_58 & 0x40) != 0) {
      bVar2 = IDLE_TARGET_B_2CB0;
    }
  }
  else if ((~STATE_FLAGS_7A & 0x80) == 0) {
    bVar2 = IDLE_TARGET_A_2CAF;
  }
  if (bVar2 <= ISC_TARGET_MIN_LOADS_2CAE) {
    bVar2 = ISC_TARGET_MIN_LOADS_2CAE;
  }
  sVar1 = (ushort)bVar2 << 3;
  IDLE_TARGET_RPM_RAW_2CAC = sVar1;
  if ((~ISC_MODE_FLAGS_74 & 0x80) == 0) {
    LIB_SCRATCH_30 = CAL_ISC_TARGET_FILTER_8A4C;
    sVar1 = LIB_FILTER16(sVar1,&IDLE_TARGET_RPM_2CAA);
  }
  IDLE_TARGET_RPM_2CAA = sVar1;
  return;
}


// ===== CALC_IDLE_TARGET_VS_COOLANT_EAAB @ eaab

/* Three 8-point coolant-temperature curves (axis COOLANT_TEMP_FOR_IAC_2CBB, LIB_INTERP1D_U8_STEP32)
   -> IDLE_TGT_A_2CAF (TBL 8B56), IDLE_TGT_B_2CB0 (TBL 8B5E), IDLE_TGT_DEFAULT_2CB1 (TBL 8B4E);
   consumer at ea73 picks one by $58 bit7/bit6 and A/C state, takes min and shifts <<3 into 2CAC
   (idle target rpm, 8 rpm/bit); runs every 131 ms and at INIT_09 [strong] */

void CALC_IDLE_TARGET_VS_COOLANT_EAAB(void)

{
  undefined1 extraout_A;
  undefined1 extraout_A_00;
  undefined1 extraout_A_01;
  
  LIB_INTERP1D_U8_STEP32(COOLANT_TEMP_FOR_CTRL_2CBB,&TBL_IDLE_TARGET_A_VS_ECT_8B56);
  IDLE_TARGET_A_2CAF = extraout_A;
  LIB_INTERP1D_U8_STEP32(COOLANT_TEMP_FOR_CTRL_2CBB,&TBL_IDLE_TARGET_B_VS_ECT_8B5E);
  IDLE_TARGET_B_2CB0 = extraout_A_00;
  LIB_INTERP1D_U8_STEP32(COOLANT_TEMP_FOR_CTRL_2CBB,&TBL_IDLE_TARGET_DEFAULT_VS_ECT_8B4E);
  IDLE_TARGET_DEFAULT_2CB1 = extraout_A_01;
  return;
}


// ===== UPDATE_IDLE_HOLD_TIMER_2CB5_EAD0 @ ead0

/* Every 65 ms: reload IDLE_HOLD_TIMER_2CB5 with CAL 8A6E (=4) while idle-state bit $74.4 is set,
   otherwise count down to 0; read by idle code at e722 [working] */

void UPDATE_IDLE_HOLD_TIMER_2CB5_EAD0(void)

{
  char cVar1;
  
  cVar1 = CAL_IDLE_HOLD_TIME_8A6E;
  if (((~ISC_MODE_FLAGS_74 & 0x10) == 0) &&
     (cVar1 = IDLE_HOLD_TIMER_2CB5, IDLE_HOLD_TIMER_2CB5 != '\0')) {
    cVar1 = IDLE_HOLD_TIMER_2CB5 + -1;
  }
  IDLE_HOLD_TIMER_2CB5 = cVar1;
  return;
}


// ===== ISR_OC5_IAC_PWM_EAF1 @ eaf1

/* TOC5/TI4O5 ISR body (called from 92bf): generates the IAC valve PWM on PA3/OC5 (connector 3Q);
   falling edge every 0x800 TCNT ticks (2CBC = last falling-edge time), low (=valve energised) time
   = IAC_DUTY_TICKS_2C56 +/- dither from 8-step table EAE1
   (0,+0x66,+0xCC,+0x66,0,-0x66,-0xCC,-0x66), clamped 0..0x800; in factory test mode (2CF6=A5) low
   time = 8*{$B5 | 0x66 | 0x80 | 0x99 | 0xD9 | 0x4C} selected by switch inputs
   $53.1/$53.5/$53.0/$55.6/$53.2 [strong] */

short ISR_OC5_IAC_PWM_EAF1(void)

{
  short sVar1;
  byte bVar2;
  byte bVar3;
  ushort uVar4;
  ushort uVar5;
  short sVar6;
  
  bVar3 = HC11_PORTA_1000;
  if ((~bVar3 & 8) == 0) {
    if (FACTORY_TEST_MODE_2CF6 == -0x5b) {
      if ((MODE_FLAGS_53 & 2) == 0) {
        if ((MODE_FLAGS_53 & 0x20) == 0) {
          if ((MODE_FLAGS_53 & 1) == 0) {
            if ((SWITCH_INPUTS_55 & 0x40) == 0) {
              if ((MODE_FLAGS_53 & 4) == 0) {
                bVar3 = 0x4c;
              }
              else {
                bVar3 = 0xd9;
              }
            }
            else {
              bVar3 = 0x99;
            }
          }
          else {
            bVar3 = 0x80;
          }
        }
        else {
          bVar3 = 0x66;
        }
      }
      else {
        bVar3 = INTAKE_AIR_TEMP_B5;
      }
      bVar2 = HC11_TCTL1_1020;
      HC11_TCTL1_1020 = bVar2 | 3;
      sVar1 = MCU_TI4O5_101E;
      INJ_TIMER_DELTA_TMP_2A = sVar1 + (ushort)bVar3 * 8;
      sVar1 = HC11_TCNT_100E;
      sVar6 = sVar1 + 10;
      if ((sVar1 + 10) - INJ_TIMER_DELTA_TMP_2A < 0) {
        sVar6 = INJ_TIMER_DELTA_TMP_2A;
      }
      MCU_TI4O5_101E = sVar6;
      return sVar6;
    }
    uVar4 = *(ushort *)
             (&TBL_IAC_DITHER_EAE1 + (ushort)IAC_DITHER_INDEX_2CBE + (ushort)IAC_DITHER_INDEX_2CBE);
    if ((short)uVar4 < 0) {
      uVar4 = CONCAT11(-((char)-(char)uVar4 != '\0') - (char)(uVar4 >> 8),-(char)uVar4);
    }
    if ((short)*(ushort *)
                (&TBL_IAC_DITHER_EAE1 +
                (ushort)IAC_DITHER_INDEX_2CBE + (ushort)IAC_DITHER_INDEX_2CBE) < 0) {
      uVar5 = IAC_DUTY_ONTIME_2C56 - uVar4;
      if (IAC_DUTY_ONTIME_2C56 < uVar4) {
        uVar5 = 0;
      }
    }
    else {
      uVar5 = IAC_DUTY_ONTIME_2C56 + uVar4;
      if (CARRY2(IAC_DUTY_ONTIME_2C56,uVar4)) {
        uVar5 = 0xffff;
      }
    }
    if (0x800 < uVar5) {
      uVar5 = 0x800;
    }
    bVar3 = HC11_TCTL1_1020;
    HC11_TCTL1_1020 = bVar3 | 3;
    sVar1 = MCU_TI4O5_101E;
    INJ_TIMER_DELTA_TMP_2A = sVar1 + uVar5;
    IAC_DITHER_INDEX_2CBE = IAC_DITHER_INDEX_2CBE + 1;
    if (7 < IAC_DITHER_INDEX_2CBE) {
      IAC_DITHER_INDEX_2CBE = 0;
    }
    sVar1 = HC11_TCNT_100E;
    sVar6 = sVar1 + 10;
    if ((sVar1 + 10) - INJ_TIMER_DELTA_TMP_2A < 0) {
      sVar6 = INJ_TIMER_DELTA_TMP_2A;
    }
  }
  else {
    bVar3 = HC11_TCTL1_1020;
    HC11_TCTL1_1020 = bVar3 & 0xfe | 2;
    INJ_TIMER_DELTA_TMP_2A = IAC_PWM_LAST_EDGE_2CBC + 0x800;
    sVar1 = HC11_TCNT_100E;
    sVar6 = sVar1 + 10;
    if ((sVar1 + 10) - INJ_TIMER_DELTA_TMP_2A < 0) {
      sVar6 = INJ_TIMER_DELTA_TMP_2A;
    }
    IAC_PWM_LAST_EDGE_2CBC = sVar6;
  }
  MCU_TI4O5_101E = sVar6;
  return sVar6;
}


// ===== INIT_10_PURGE_INIT @ ec00

/* Power-on init of canister purge: computes BARO factor (ED70), loads purge start-delay
   PURGE_START_DELAY_2CD5 from CAL 8B9A (A/C allowed $7A.7) or 8B99, and PURGE_RAMP_HOLD_2CD6 from
   CAL 8BA5 [strong] */

void INIT_10_PURGE_INIT(void)

{
  CALC_PURGE_BARO_FACTOR_ED70();
  PURGE_START_DELAY_2CD5 = CAL_PURGE_START_DELAY_AC_8B9A;
  if ((~STATE_FLAGS_7A & 0x80) == 0) {
    PURGE_START_DELAY_2CD5 = CAL_PURGE_START_DELAY_8B99;
  }
  PURGE_RAMP_HOLD_2CD6 = CAL_PURGE_RAMP_HOLD_8BA5;
  return;
}


// ===== CALC_PURGE_DUTY_EC17 @ ec17

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Canister purge control every 16 ms: decides PURGE_FLAGS_79.0 (enable: warm $4A.5, $42.2, not long
   idle $57.7, delays 2CD5/2CD7 expired, 013F=0, O2 feedback active $6C/$6D.7), O2-correction window
   check of O2_FB_CORR 0154/0158 vs CAL 8B9D/8B9F/8BA1 -> $79.1 and reduction PURGE_REDUCTION_2CD4
   (+/-CAL 8BA4, max 8BA3), base duty from 2D map MAP 8BAE ($53.3 set) or 8C08 (load $BD x rpm $DE)
   x BARO factor 2CD2 x ramp 2CD3 x (1-2CD4/256) -> PURGE_DUTY_RAW_2CCE, clamp CAL 8E31 ->
   PURGE_DUTY_2CCF [strong] */

void CALC_PURGE_DUTY_EC17(void)

{
  char cVar1;
  undefined1 uVar2;
  byte bVar3;
  byte extraout_A;
  byte bVar4;
  undefined1 extraout_A_00;
  short sVar5;
  ushort uVar6;
  
  if (((ENGINE_THROTTLE_STATE_FLAGS_57 & 0x80) != 0) &&
     (PURGE_START_DELAY_2CD5 = CAL_PURGE_START_DELAY_AC_8B9A, (~STATE_FLAGS_7A & 0x80) == 0)) {
    PURGE_START_DELAY_2CD5 = CAL_PURGE_START_DELAY_8B99;
  }
  bVar3 = 0;
  cVar1 = CAL_PURGE_RAMP_HOLD_8BA5;
  if ((PURGE_FLAGS_79 & 1) != 0) {
    if (PURGE_RAMP_HOLD_2CD6 == '\0') goto LAB_ec3f;
    bVar3 = CAL_PURGE_RAMP_START_8B9B;
    cVar1 = PURGE_RAMP_HOLD_2CD6 + -1;
  }
  PURGE_RAMP_HOLD_2CD6 = cVar1;
  PURGE_RAMP_2CD3 = bVar3;
LAB_ec3f:
  if ((~ISC_MODE_FLAGS_74 & 0x10) == 0) {
    PURGE_HOLDOFF_2CD7 = CAL_PURGE_HOLDOFF_8BA6;
  }
  if (((((~ENGINE_STATE_FLAGS_58 & 0x80) == 0) && ((ENGINE_STATE_FLAGS_58 & 0x40) == 0)) ||
      (((((ENGINE_FUEL_STATE_67 & 0x40) == 0 || ((LOAD_FLAGS_4C & 1) != 0)) &&
        (((O2_FB_FLAGS_BANK2_6D & 0x80) == 0 || ((O2_FB_FLAGS_BANK1_6C & 0x80) == 0)))) ||
       ((COOLANT_THRESH_FLAGS_4A & 0x20) == 0)))) ||
     (((((RPM_IDLE_FLAGS_42 & 4) == 0 || ((~ENGINE_THROTTLE_STATE_FLAGS_57 & 0x80) != 0)) ||
       (PURGE_START_DELAY_2CD5 != '\0')) ||
      ((PURGE_HOLDOFF_2CD7 != '\0' || (AFTERSTART_ENRICH_13F != 0)))))) {
    PURGE_FLAGS_79 = PURGE_FLAGS_79 & 0xfe;
  }
  else {
    PURGE_FLAGS_79 = PURGE_FLAGS_79 | 1;
  }
  if (((O2_FB_CORR_BANK_ACE_158 < CAL_PURGE_O2CORR_MAX_8B9D) &&
      (CAL_PURGE_O2CORR_MIN_8B9F < O2_FB_CORR_BANK_ACE_158)) &&
     ((O2_FB_CORR_BANK_BDF_154 < CAL_PURGE_O2CORR_MAX_8B9D &&
      (CAL_PURGE_O2CORR_MIN_8B9F < O2_FB_CORR_BANK_BDF_154)))) {
    if (((((CAL_PURGE_O2CORR_HYST_8BA1 <= CAL_PURGE_O2CORR_MAX_8B9D) &&
          (O2_FB_CORR_BANK_ACE_158 < CAL_PURGE_O2CORR_MAX_8B9D - CAL_PURGE_O2CORR_HYST_8BA1)) &&
         (O2_FB_CORR_BANK_BDF_154 < CAL_PURGE_O2CORR_MAX_8B9D - CAL_PURGE_O2CORR_HYST_8BA1)) &&
        ((!CARRY2(CAL_PURGE_O2CORR_MIN_8B9F,CAL_PURGE_O2CORR_HYST_8BA1) &&
         (CAL_PURGE_O2CORR_MIN_8B9F + CAL_PURGE_O2CORR_HYST_8BA1 < O2_FB_CORR_BANK_ACE_158)))) &&
       (CAL_PURGE_O2CORR_MIN_8B9F + CAL_PURGE_O2CORR_HYST_8BA1 < O2_FB_CORR_BANK_BDF_154)) {
      PURGE_FLAGS_79 = PURGE_FLAGS_79 & 0xfd;
    }
  }
  else {
    PURGE_FLAGS_79 = PURGE_FLAGS_79 | 2;
  }
  if ((((~O2_FB_FLAGS_BANK2_6D & 0x80) != 0) || ((O2_FB_FLAGS_BANK1_6C & 0x80) != 0)) &&
     ((PURGE_FLAGS_79 & 1) != 0)) {
    if ((PURGE_FLAGS_79 & 2) == 0) {
      bVar3 = PURGE_REDUCTION_2CD4 - CAL_PURGE_REDUCTION_STEP_8BA4;
      if (PURGE_REDUCTION_2CD4 < CAL_PURGE_REDUCTION_STEP_8BA4) {
        bVar3 = 0;
      }
    }
    else {
      bVar3 = PURGE_REDUCTION_2CD4 + CAL_PURGE_REDUCTION_STEP_8BA4;
      if (CARRY1(PURGE_REDUCTION_2CD4,CAL_PURGE_REDUCTION_STEP_8BA4)) {
        bVar3 = 0xff;
      }
      if (CAL_PURGE_REDUCTION_MAX_8BA3 < bVar3) {
        bVar3 = CAL_PURGE_REDUCTION_MAX_8BA3;
      }
    }
    PURGE_REDUCTION_2CD4 = bVar3;
  }
  uVar2 = 0;
  if ((PURGE_FLAGS_79 & 1) != 0) {
    _LIB_SCRATCH_30 = GET_DE_NORMALIZED();
    sVar5 = ENGINE_LOAD_BD - 0x200;
    if (ENGINE_LOAD_BD < 0x200) {
      sVar5 = 0;
    }
    LIB_INTERP2D_U8(sVar5);
    bVar4 = (byte)((ushort)extraout_A * (ushort)PURGE_BARO_FACTOR_2CD2 >> 8);
    bVar3 = bVar4 + (extraout_A >> 1);
    if (CARRY1(bVar4,extraout_A >> 1)) {
      bVar3 = 0xff;
    }
    uVar6 = CONCAT11(bVar3,PURGE_RAMP_2CD3);
    if (PURGE_RAMP_2CD3 != 0xff) {
      uVar6 = (ushort)bVar3 * (ushort)PURGE_RAMP_2CD3;
    }
    TMP_Y_SAVE_24 = extraout_A;
    uVar2 = (char)(uVar6 >> 8);
    if ((byte)-PURGE_REDUCTION_2CD4 != 0) {
      uVar2 = (char)((uVar6 >> 8) * (ushort)(byte)-PURGE_REDUCTION_2CD4 >> 8);
    }
  }
  PURGE_DUTY_RAW_2CCE = uVar2;
  LIB_CLAMP_A_X0MAX_X1MIN(&CAL_PURGE_DUTY_CLAMP_8E31);
  PURGE_DUTY_2CCF = extraout_A_00;
  return;
}


// ===== DEC_PURGE_START_DELAY_ED45 @ ed45

/* Every 65 ms decrement PURGE_START_DELAY_2CD5 to 0 [confirmed] */

void DEC_PURGE_START_DELAY_ED45(void)

{
  if (PURGE_START_DELAY_2CD5 != '\0') {
    PURGE_START_DELAY_2CD5 = PURGE_START_DELAY_2CD5 + -1;
  }
  return;
}


// ===== UPDATE_PURGE_RAMP_ED4F @ ed4f

/* Every 65 ms while purge enabled ($79.0) and ramp hold 2CD6 expired: PURGE_RAMP_2CD3 += CAL 8B9C
   (0x1B), saturating at 0xFF [strong] */

void UPDATE_PURGE_RAMP_ED4F(void)

{
  byte bVar1;
  
  if (((PURGE_FLAGS_79 & 1) != 0) && (PURGE_RAMP_HOLD_2CD6 == '\0')) {
    bVar1 = PURGE_RAMP_2CD3 + CAL_PURGE_RAMP_STEP_8B9C;
    if (CARRY1(PURGE_RAMP_2CD3,CAL_PURGE_RAMP_STEP_8B9C)) {
      bVar1 = 0xff;
    }
    PURGE_RAMP_2CD3 = bVar1;
  }
  return;
}


// ===== DEC_PURGE_HOLDOFF_ED66 @ ed66

/* Every 262 ms decrement PURGE_HOLDOFF_2CD7 (reloaded from CAL 8BA6 while idle-state $74.4 clear)
   to 0 [strong] */

void DEC_PURGE_HOLDOFF_ED66(void)

{
  if (PURGE_HOLDOFF_2CD7 != '\0') {
    PURGE_HOLDOFF_2CD7 = PURGE_HOLDOFF_2CD7 + -1;
  }
  return;
}


// ===== CALC_PURGE_BARO_FACTOR_ED70 @ ed70

/* BARO_B7 clamped 0x6D..0xCD, (x-0x6D)*8 -> 4-point table TBL 8BA8 (LIB_INTERP1D_U8) ->
   PURGE_BARO_FACTOR_2CD2 (0x80 = x1.0, all points 0x80 in this calibration); runs at init and slot
   8 [strong] */

void CALC_PURGE_BARO_FACTOR_ED70(void)

{
  byte bVar1;
  byte bVar2;
  undefined1 extraout_A;
  
  bVar1 = BARO_PRESSURE_B7;
  if (0xcd < BARO_PRESSURE_B7) {
    bVar1 = 0xcd;
  }
  bVar2 = bVar1 + 0x93;
  if (bVar1 < 0x6d) {
    bVar2 = 0;
  }
  LIB_INTERP1D_U8((ushort)bVar2 * 8,&TBL_PURGE_BARO_FACTOR_8BA8);
  PURGE_BARO_FACTOR_2CD2 = extraout_A;
  return;
}


// ===== RTI_PURGE_SOFT_PWM_ED8A @ ed8a

/* Called from RTI ISR (4.1 ms): 25-step software PWM (~102 ms period) of the purge solenoid on
   $1033 bit2 (active low, connector 2O); every 25 ticks loads PURGE_ON_STEPS_2CD0 =
   PURGE_DUTY_2CCF*25/256 or CAL 8BA7 (3 steps) when purge enabled and 0124/0125 nonzero; skipped in
   factory test mode (2CF6=A5) [strong] */

void RTI_PURGE_SOFT_PWM_ED8A(void)

{
  byte bVar1;
  
  if (FACTORY_TEST_MODE_2CF6 != -0x5b) {
    PURGE_PWM_STEP_2CD1 = PURGE_PWM_STEP_2CD1 + 1;
    if (0x18 < PURGE_PWM_STEP_2CD1) {
      if (((PURGE_FLAGS_79 & 1) == 0) ||
         (O2_B_RESPONSE_TIMER_0124 == '\0' && O2_A_RESPONSE_TIMER_0125 == '\0')) {
        PURGE_ON_STEPS_2CD0 =
             (char)((ushort)PURGE_DUTY_2CCF * 0x19 >> 8) -
             ((char)((ushort)PURGE_DUTY_2CCF * 0x19) >> 7);
      }
      else {
        PURGE_ON_STEPS_2CD0 = CAL_PURGE_FIXED_STEPS_8BA7;
      }
      PURGE_PWM_STEP_2CD1 = 0;
    }
    if (PURGE_PWM_STEP_2CD1 < PURGE_ON_STEPS_2CD0) {
      bVar1 = MCU_PORT_1033_PWMPINS_MUXSEL;
      MCU_PORT_1033_PWMPINS_MUXSEL = bVar1 & 0xfb;
    }
    else {
      bVar1 = MCU_PORT_1033_PWMPINS_MUXSEL;
      MCU_PORT_1033_PWMPINS_MUXSEL = bVar1 | 4;
    }
  }
  return;
}


// ===== INIT_11_EGR_INIT @ ede0

/* Power-on init of EGR servo: zero-position learner (2CC4=0x3D samples, sum 2CC1=0,
   EGR_ZERO_POS_2CC3=0), stuck timer 2CCD=CAL 8C60, tip-in/out factors 2CBF/2CC6=0x80, coolant
   factor (EF8C), EGR_POS_2CC0 = ADC_RESULT_BUF_3 ($98, EGR position sensor) or 0x10 if variant
   $5E.1 (no EGR) [strong] */

void INIT_11_EGR_INIT(void)

{
  EGR_ZERO_SAMPLE_CNT_2CC4 = 0x3d;
  EGR_ZERO_SUM_2CC1 = 0;
  EGR_ZERO_POS_2CC3 = 0;
  EGR_STUCK_TIMER_2CCD = CAL_EGR_STUCK_TIME_8C60;
  EGR_TRANSIENT_FACTOR_2CC6 = 0x80;
  EGR_TRANSIENT_HOLD_2CBF = 0x80;
  CALC_EGR_COOLANT_FACTOR_EF8C();
  EGR_POS_2CC0 = 0x10;
  if ((~VARIANT_CODE_STRAPS_5E & 2) == 0) {
    EGR_POS_2CC0 = ADC3_RAW_98;
  }
  return;
}


// ===== CALC_EGR_TARGET_EE0A @ ee0a

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Every 4.1 ms: TPS-delta tip-in/tip-out handling (TPS_DELTA $D4/$D5 vs CAL 8C66/8C67 -> 2CBF hold
   counter -> EGR_TRANSIENT_FACTOR_2CC6 = 0x80 / CAL 8C68 / CAL 8C69), learns EGR_ZERO_POS_2CC3 as
   mean of 61 samples after engine start ($43.4; out of 0x0A..0xF3 -> 0x24), base map MAP 8C6E
   ($53.3) or 8CF4 (load $BD-0x300 x rpm) -> EGR_MAP_2CC8, target EGR_TARGET_POS_2CC9 = 2CC3 +
   map*2CC7*2CC6 (0x80=1.0) when not idle/cranking/variant-off and $52.5 [strong] */

void CALC_EGR_TARGET_EE0A(void)

{
  undefined1 uVar1;
  undefined1 extraout_A;
  byte bVar2;
  byte extraout_A_00;
  undefined2 uVar3;
  short sVar4;
  
  if ((SYS_FLAGS_38 & 0x80) == 0) {
    if (EGR_TRANSIENT_HOLD_2CBF != 0x80) {
      if (EGR_TRANSIENT_HOLD_2CBF < 0x80) {
        EGR_TRANSIENT_HOLD_2CBF = EGR_TRANSIENT_HOLD_2CBF + 1;
      }
      else {
        EGR_TRANSIENT_HOLD_2CBF = EGR_TRANSIENT_HOLD_2CBF - 1;
      }
    }
    bVar2 = TPS_DELTA_PREV_D5 + 0x80;
    if ((char)bVar2 < '\0') {
      if ((((CAL_EGR_TIPOUT_DTPS_8C67 < (byte)-bVar2) && ((char)(TPS_DELTA_D4 + -0x80) < '\0')) &&
          (CAL_EGR_TIPOUT_DTPS_8C67 < (byte)-(TPS_DELTA_D4 + -0x80))) &&
         (EGR_TRANSIENT_HOLD_2CBF = 0x80 - CAL_EGR_TIPOUT_HOLD_8C6B, 0x80 < CAL_EGR_TIPOUT_HOLD_8C6B
         )) {
        EGR_TRANSIENT_HOLD_2CBF = 0;
      }
    }
    else if (((CAL_EGR_TIPIN_DTPS_8C66 < bVar2) && (-1 < (char)(TPS_DELTA_D4 + 0x80U))) &&
            ((CAL_EGR_TIPIN_DTPS_8C66 < (byte)(TPS_DELTA_D4 + 0x80U) &&
             (EGR_TRANSIENT_HOLD_2CBF = CAL_EGR_TIPIN_HOLD_8C6A + 0x80,
             0x7f < CAL_EGR_TIPIN_HOLD_8C6A)))) {
      EGR_TRANSIENT_HOLD_2CBF = 0xff;
    }
    EGR_TRANSIENT_FACTOR_2CC6 = 0x80;
    if (EGR_TRANSIENT_HOLD_2CBF != 0x80) {
      if (EGR_TRANSIENT_HOLD_2CBF < 0x80) {
        EGR_TRANSIENT_FACTOR_2CC6 = CAL_EGR_TIPOUT_FACTOR_8C69;
      }
      else {
        EGR_TRANSIENT_FACTOR_2CC6 = CAL_EGR_TIPIN_FACTOR_8C68;
      }
    }
  }
  else {
    EGR_TRANSIENT_HOLD_2CBF = 0x80;
    EGR_TRANSIENT_FACTOR_2CC6 = 0x80;
  }
  if ((~RPM_FLAGS_43 & 0x10) == 0) {
    EGR_ZERO_SAMPLE_CNT_2CC4 = '=';
    EGR_ZERO_SUM_2CC1 = 0;
    EGR_ZERO_POS_2CC3 = 0;
  }
  else if (EGR_ZERO_SAMPLE_CNT_2CC4 != '\0') {
    EGR_ZERO_SUM_2CC1 =
         CONCAT11((char)((ushort)EGR_ZERO_SUM_2CC1 >> 8) +
                  CARRY1((byte)EGR_ZERO_SUM_2CC1,EGR_POS_2CC0),
                  (byte)EGR_ZERO_SUM_2CC1 + EGR_POS_2CC0);
    EGR_ZERO_SAMPLE_CNT_2CC4 = EGR_ZERO_SAMPLE_CNT_2CC4 + -1;
    if (EGR_ZERO_SAMPLE_CNT_2CC4 == '\0') {
      uVar3 = LIB_DIV_X16_BY_A8();
      if ((((char)((ushort)uVar3 >> 8) != '\0') || ((byte)uVar3 < 10)) || (0xf3 < (byte)uVar3)) {
        uVar3 = 0x24;
      }
      EGR_ZERO_POS_2CC3 = (byte)uVar3;
    }
  }
  if ((~SYS_FLAGS_38 & 0x80) == 0) {
    uVar1 = 0;
    if ((((~RPM_FLAGS_40 & 4) == 0) && ((LOAD_FLAGS_4C & 0x40) != 0)) &&
       ((~LOAD_FLAGS_4C & 0x80) == 0)) {
      if ((MODE_FLAGS_53 & 8) == 0) {
        bVar2 = RPM_FLAGS_40 & 2;
      }
      else {
        bVar2 = RPM_FLAGS_40 & 1;
      }
      if (bVar2 != 0) {
        _LIB_SCRATCH_30 = GET_DE_NORMALIZED();
        sVar4 = ENGINE_LOAD_BD - 0x300;
        if (ENGINE_LOAD_BD < 0x300) {
          sVar4 = 0;
        }
        LIB_INTERP2D_U8(sVar4);
        uVar1 = extraout_A;
      }
    }
    EGR_MAP_2CC8 = uVar1;
    bVar2 = 0;
    if ((((~ENGINE_THROTTLE_STATE_FLAGS_57 & 0x80) == 0) && ((~ENGINE_FUEL_STATE_67 & 0x40) == 0))
       && (((~VARIANT_CODE_STRAPS_5E & 2) == 0 && ((VEHICLE_SPEED_FLAGS_52 & 0x20) != 0)))) {
      LIB_MUL_X16_A8_SHR8((ushort)EGR_COOLANT_FACTOR_2CC7 * (ushort)EGR_TRANSIENT_FACTOR_2CC6);
      LIB_ASLD2_SAT16();
      bVar2 = extraout_A_00;
    }
    EGR_TARGET_POS_2CC9 = bVar2 + EGR_ZERO_POS_2CC3;
    if (CARRY1(bVar2,EGR_ZERO_POS_2CC3)) {
      EGR_TARGET_POS_2CC9 = -1;
    }
  }
  return;
}


// ===== DIAG_EGR_STUCK_EF1D @ ef1d

/* Every 4.1 ms: EGR position-following check; while |error| 2CCA >= CAL 8C61 persists (stuck timer
   2CCD expires, ~1.2 s) snapshot position to 2CC5 and set EGR_FLAGS_78.7; cleared when position
   moves >= CAL 8C62; DTC_FLAGS_7E.4 (code 16 EGR) = $78.6 (sensor range fault) or $78.7 [strong] */

void DIAG_EGR_STUCK_EF1D(void)

{
  byte bVar1;
  
  if ((~SYS_FLAGS_38 & 0x80) != 0) {
    return;
  }
  if (((((EGR_ZERO_SAMPLE_CNT_2CC4 != '\0') || (EGR_POS_ERROR_2CCA < CAL_EGR_STUCK_ERR_8C61)) ||
       ((~LOAD_FLAGS_4C & 0x20) != 0)) ||
      (((~DTC_FLAGS_SENSOR_7E & 8) != 0 || ((BARO_FLAGS_51 & 2) == 0)))) ||
     ((VARIANT_CODE_STRAPS_5E & 2) != 0)) {
    EGR_STUCK_TIMER_2CCD = CAL_EGR_STUCK_TIME_8C60;
  }
  if ((EGR_FLAGS_78 & 0x80) != 0) {
    bVar1 = EGR_POS_SNAPSHOT_2CC5 - EGR_POS_2CC0;
    if (EGR_POS_SNAPSHOT_2CC5 < EGR_POS_2CC0) {
      bVar1 = -bVar1;
    }
    if (CAL_EGR_MOVE_THRESH_8C62 <= bVar1) {
      EGR_FLAGS_78 = EGR_FLAGS_78 & 0x7f;
      goto LAB_ef6d;
    }
  }
  if (EGR_STUCK_TIMER_2CCD == '\0') {
    if ((~EGR_FLAGS_78 & 0x80) == 0) {
      EGR_POS_SNAPSHOT_2CC5 = EGR_POS_2CC0;
    }
    EGR_FLAGS_78 = EGR_FLAGS_78 | 0x80;
  }
LAB_ef6d:
  if (((~EGR_FLAGS_78 & 0x40) == 0) && ((~EGR_FLAGS_78 & 0x80) == 0)) {
    DTC_FLAGS_SENSOR_7E = DTC_FLAGS_SENSOR_7E & 0xef;
  }
  else {
    DTC_FLAGS_SENSOR_7E = DTC_FLAGS_SENSOR_7E | 0x10;
  }
  return;
}


// ===== DEC_EGR_STUCK_TIMER_EF7E @ ef7e

/* Every 32.8 ms (engine turning) decrement EGR_STUCK_TIMER_2CCD to 0 [confirmed] */

void DEC_EGR_STUCK_TIMER_EF7E(void)

{
  if (((~SYS_FLAGS_38 & 0x80) == 0) && (EGR_STUCK_TIMER_2CCD != '\0')) {
    EGR_STUCK_TIMER_2CCD = EGR_STUCK_TIMER_2CCD + -1;
  }
  return;
}


// ===== CALC_EGR_COOLANT_FACTOR_EF8C @ ef8c

/* EGR_COOLANT_FACTOR_2CC7 = 0 below COOLANT_TEMP_B1 < CAL 8C63, CAL 8C65 (0x80) above CAL 8C64,
   linear in between; every 131 ms and at init [strong] */

void CALC_EGR_COOLANT_FACTOR_EF8C(void)

{
  undefined2 uVar1;
  
  uVar1 = 0;
  if (CAL_EGR_ECT_START_8C63 <= COOLANT_TEMP_B1) {
    uVar1 = CONCAT11(COOLANT_TEMP_B1,CAL_EGR_ECT_FACTOR_MAX_8C65);
    if (COOLANT_TEMP_B1 < CAL_EGR_ECT_FULL_8C64) {
      if (CAL_EGR_ECT_START_8C63 <= CAL_EGR_ECT_FULL_8C64) {
        uVar1 = LIB_DIV_X16_BY_A8((ushort)(byte)(COOLANT_TEMP_B1 - CAL_EGR_ECT_START_8C63) *
                                  (ushort)CAL_EGR_ECT_FACTOR_MAX_8C65);
        if ((char)((ushort)uVar1 >> 8) == '\0') goto LAB_efb1;
      }
      uVar1 = 0xff;
    }
  }
LAB_efb1:
  EGR_COOLANT_FACTOR_2CC7 = (char)uVar1;
  return;
}


// ===== UPDATE_EGR_SERVO_PWM_EFB5 @ efb5

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Every 4.1 ms: EGR position servo; range-checks EGR_POS_2CC0 (0x0A..0xF3, at idle only; 2 bad
   samples -> $78.6 fault, value 0xFF), error 2CCA=|pos-target|, direction $78.0 (1=open via
   vacuum), force-close $78.2; duty 0..25000 (EGR_DUTY_2CCB) from error with gain/deadband tables
   CAL 8E29 (vacuum) / 8E2D (vent) -> MCU_PWDTY1_106C (EGR vent solenoid) / MCU_PWDTY2_106D (EGR
   vacuum solenoid) scaled to 0..0xC3; engine stopped -> vent 100%, vacuum 0 [strong] */

ushort UPDATE_EGR_SERVO_PWM_EFB5(undefined1 param_1)

{
  char cVar1;
  undefined1 extraout_A;
  byte bVar2;
  ushort uVar3;
  undefined2 uVar4;
  undefined1 uVar6;
  short sVar5;
  byte *pbVar7;
  short sVar8;
  
  if (FACTORY_TEST_MODE_2CF6 == -0x5b) {
    return CONCAT11(FACTORY_TEST_MODE_2CF6,param_1);
  }
  if ((SYS_FLAGS_38 & 0x80) != 0) {
    _EGR_DUTY_2CCB = 25000;
    EGR_FLAGS_78 = EGR_FLAGS_78 & 0xfe | 4;
    uVar3 = 0xc300;
    goto LAB_f0ac;
  }
  EGR_POS_2CC0 = 0x10;
  if ((~VARIANT_CODE_STRAPS_5E & 2) == 0) {
    EGR_POS_2CC0 = ADC3_RAW_98;
  }
  if ((ENGINE_THROTTLE_STATE_FLAGS_57 & 0x80) != 0) {
    if ((MODE_FLAGS_53 & 8) == 0) {
      bVar2 = ~RPM_FLAGS_40 & 2;
    }
    else {
      bVar2 = ~RPM_FLAGS_40 & 1;
    }
    if (bVar2 == 0) {
      if ((EGR_POS_2CC0 < 10) || (0xf3 < EGR_POS_2CC0)) {
        if ((EGR_FLAGS_78 & 0x20) != 0) {
          EGR_FLAGS_78 = EGR_FLAGS_78 | 0x40;
        }
        EGR_FLAGS_78 = EGR_FLAGS_78 | 0x20;
        EGR_POS_2CC0 = 0xff;
      }
      else {
        EGR_FLAGS_78 = EGR_FLAGS_78 & 0x9f;
      }
    }
  }
  EGR_POS_ERROR_2CCA = EGR_POS_2CC0 - EGR_TARGET_POS_2CC9;
  if (EGR_POS_2CC0 < EGR_TARGET_POS_2CC9) {
    EGR_POS_ERROR_2CCA = -EGR_POS_ERROR_2CCA;
  }
  EGR_FLAGS_78 = EGR_FLAGS_78 & 0xfb;
  if (((EGR_ZERO_SAMPLE_CNT_2CC4 == '\0') && ((~EGR_FLAGS_78 & 0x40) == 0)) &&
     (EGR_TARGET_POS_2CC9 != EGR_ZERO_POS_2CC3)) {
    if ((((~ENGINE_THROTTLE_STATE_FLAGS_57 & 0x80) != 0) || ((~ENGINE_FUEL_STATE_67 & 0x40) != 0))
       || ((EGR_TARGET_POS_2CC9 < EGR_POS_2CC0 || ((VEHICLE_SPEED_FLAGS_52 & 0x20) == 0))))
    goto LAB_f047;
    EGR_FLAGS_78 = EGR_FLAGS_78 | 1;
    pbVar7 = &CAL_EGR_VAC_SERVO_8E29;
  }
  else {
    EGR_FLAGS_78 = EGR_FLAGS_78 | 4;
LAB_f047:
    EGR_FLAGS_78 = EGR_FLAGS_78 & 0xfe;
    pbVar7 = &CAL_EGR_VENT_SERVO_8E2D;
  }
  sVar8 = 25000;
  if (((~EGR_FLAGS_78 & 4) == 0) && (EGR_POS_ERROR_2CCA < *pbVar7)) {
    sVar8 = 0;
    cVar1 = EGR_POS_ERROR_2CCA - pbVar7[1];
    if ((pbVar7[1] <= EGR_POS_ERROR_2CCA && cVar1 != '\0') &&
       ((uVar4 = CONCAT11(cVar1,*pbVar7 - pbVar7[1]), pbVar7[1] <= *pbVar7 &&
        (_PTR_WORK_26 = *(short *)(pbVar7 + 2) << 1, _TMP_Y_SAVE_24 = uVar4, _PTR_WORK_26 < 0x61a9))
       )) {
      uVar6 = LIB_DIV_X16_BY_A8();
      LIB_MUL_X16_A8_24BIT();
      _TMP_Y_SAVE_24 = CONCAT11(extraout_A,DAT_0025);
      sVar8 = CONCAT11(uVar6,extraout_A) + _PTR_WORK_26;
    }
  }
  sVar5 = sVar8 << 1;
  if ((sVar8 < 0) ||
     ((((char)sVar5 < '\0' &&
       (bVar2 = (char)((ushort)sVar5 >> 8) + 1, sVar5 = (ushort)bVar2 << 8, bVar2 == 0)) ||
      (bVar2 = (byte)((ushort)sVar5 >> 8), 0xc2 < bVar2)))) {
    bVar2 = 0xc3;
  }
  _EGR_DUTY_2CCB = sVar8;
  if ((~EGR_FLAGS_78 & 1) == 0) {
    uVar3 = (ushort)bVar2 << 8;
  }
  else {
    uVar3 = (ushort)bVar2;
  }
LAB_f0ac:
  RAM106c = uVar3;
  return uVar3;
}


// ===== INIT_12_AC_DIAG_INIT @ f0c8

/* Power-on init: DTC_STORE_MASK_TIMER_2CEF=0x7A, AC_AFTERSTART_INHIBIT_2CE1=CAL 8D7F,
   PRC_TIMER_2CE3=CAL 8D78, VRIS timer (F1D3), previous-state bits $7A.3/.4/.5, code-flash index
   2CF1=0x17; if TEN grounded at power-up ($55.7) start lamp check DIAG_LAMP_TIMER_2CF0=0x4C and set
   $83.6 [strong] */

void INIT_12_AC_DIAG_INIT(void)

{
  DTC_STORE_MASK_TIMER_2CEF = 0x7a;
  AC_AFTERSTART_INHIBIT_2CE1 = CAL_AC_AFTERSTART_INHIBIT_8D7F;
  PRC_TIMER_2CE3 = CAL_PRC_DURATION_8D78;
  ARM_VRIS_TIMER_F1D3();
  if ((ENGINE_THROTTLE_STATE_FLAGS_57 & 0x80) == 0) {
    STATE_FLAGS_7A = STATE_FLAGS_7A & 0xef;
  }
  else {
    STATE_FLAGS_7A = STATE_FLAGS_7A | 0x10;
  }
  if ((THROTTLE_FLAGS_4F & 0x10) == 0) {
    STATE_FLAGS_7A = STATE_FLAGS_7A & 0xf7;
  }
  else {
    STATE_FLAGS_7A = STATE_FLAGS_7A | 8;
  }
  if ((((~ENGINE_STATE_FLAGS_58 & 0x80) == 0) && ((ENGINE_STATE_FLAGS_58 & 0x40) == 0)) ||
     ((~THROTTLE_FLAGS_4F & 8) == 0)) {
    STATE_FLAGS_7A = STATE_FLAGS_7A & 0xdf;
  }
  else {
    STATE_FLAGS_7A = STATE_FLAGS_7A | 0x20;
  }
  CODE_FLASH_INDEX_2CF1 = 0x17;
  if ((SWITCH_INPUTS_55 & 0x80) != 0) {
    DIAG_LAMP_TIMER_2CF0 = 0x4c;
    DIAG_LAMP_FLAGS_83 = DIAG_LAMP_FLAGS_83 | 0x40;
  }
  return;
}


// ===== DEC_AC_CUT_TIMERS_F11A @ f11a

/* Every 262 ms decrement A/C timers 2CE1 (after-start), 2CDA (tip-in cut), 2CDC (launch cut), 2CDD
   (overheat cut) and 2CDE (overheat re-arm, only when 2CDD=0) [confirmed] */

void DEC_AC_CUT_TIMERS_F11A(void)

{
  if (AC_AFTERSTART_INHIBIT_2CE1 != '\0') {
    AC_AFTERSTART_INHIBIT_2CE1 = AC_AFTERSTART_INHIBIT_2CE1 + -1;
  }
  if (AC_TIPIN_CUT_2CDA != '\0') {
    AC_TIPIN_CUT_2CDA = AC_TIPIN_CUT_2CDA + -1;
  }
  if (AC_LAUNCH_CUT_2CDC != '\0') {
    AC_LAUNCH_CUT_2CDC = AC_LAUNCH_CUT_2CDC + -1;
  }
  if (AC_OVERHEAT_CUT_2CDD != '\0') {
    AC_OVERHEAT_CUT_2CDD = AC_OVERHEAT_CUT_2CDD + -1;
  }
  if ((AC_OVERHEAT_CUT_2CDD == '\0') && (AC_OVERHEAT_REARM_2CDE != '\0')) {
    AC_OVERHEAT_REARM_2CDE = AC_OVERHEAT_REARM_2CDE + -1;
  }
  return;
}


// ===== DEC_AC_LAUNCH_WINDOW_F14D @ f14d

/* Every 32.8 ms decrement AC_LAUNCH_WINDOW_2CDB to 0 [confirmed] */

void DEC_AC_LAUNCH_WINDOW_F14D(void)

{
  if (AC_LAUNCH_WINDOW_2CDB != '\0') {
    AC_LAUNCH_WINDOW_2CDB = AC_LAUNCH_WINDOW_2CDB + -1;
  }
  return;
}


// ===== DEC_AC_LOAD_CUT_F157 @ f157

/* Every 65 ms decrement AC_LOAD_CUT_2CE2 to 0 [confirmed] */

void DEC_AC_LOAD_CUT_F157(void)

{
  if (AC_LOAD_CUT_2CE2 != '\0') {
    AC_LOAD_CUT_2CE2 = AC_LOAD_CUT_2CE2 + -1;
  }
  return;
}


// ===== UPDATE_VRIS_F161 @ f161

/* Every 8.2 ms: VRIS solenoids; index = highest RPM band bit of $41 (0..6) + 7 per throttle bits
   $4F.6/$4F.7 -> 3x7 table TBL 8D8D -> VRIS_MAP_VALUE_2CD9 (hi nibble, lo nibble used unless 2CD8
   window), 2-bit state -> pattern table F1CF (0C,08,04,00) written to PIA PB3:PB2 (active low;
   PB2=VRIS1 3J, PB3=VRIS2 provision 3I) [strong] */

void UPDATE_VRIS_F161(void)

{
  byte bVar1;
  byte bVar2;
  
  bVar1 = 6;
  if (((((~RPM_BAND_FLAGS_41 & 0x20) == 0) && (bVar1 = 5, (~RPM_BAND_FLAGS_41 & 0x10) == 0)) &&
      (bVar1 = 4, (~RPM_BAND_FLAGS_41 & 8) == 0)) &&
     (((bVar1 = 3, (~RPM_BAND_FLAGS_41 & 4) == 0 && (bVar1 = 2, (~RPM_BAND_FLAGS_41 & 2) == 0)) &&
      (bVar1 = 1, (~RPM_BAND_FLAGS_41 & 1) == 0)))) {
    bVar1 = 0;
  }
  bVar2 = bVar1;
  if (((THROTTLE_FLAGS_4F & 0x40) != 0) && (bVar2 = bVar1 + 7, (THROTTLE_FLAGS_4F & 0x80) != 0)) {
    bVar2 = bVar1 + 0xe;
  }
  VRIS_MAP_VALUE_2CD9 = (&TBL_VRIS_STATE_8D8D)[bVar2];
  TMP_Y_SAVE_24 = VRIS_MAP_VALUE_2CD9 >> 4;
  if (((VRIS_OVERRIDE_TIMER_2CD8 == '\0') || ((THROTTLE_FLAGS_4F & 2) == 0)) ||
     (bVar1 = 0, (VEHICLE_SPEED_FLAGS_52 & 0x10) != 0)) {
    bVar1 = VRIS_MAP_VALUE_2CD9;
  }
  bVar2 = PIA_PORTB_DDRB;
  PIA_PORTB_DDRB =
       (bVar2 & 0xf3) + (&TBL_VRIS_PB_PATTERN_F1CF)[(bVar1 | VRIS_MAP_VALUE_2CD9 >> 4) & 3];
  if (VRIS_OVERRIDE_TIMER_2CD8 != '\0') {
    VRIS_OVERRIDE_TIMER_2CD8 = VRIS_OVERRIDE_TIMER_2CD8 + -1;
  }
  return;
}


// ===== ARM_VRIS_TIMER_F1D3 @ f1d3

/* Main-loop: while switch input $53.0 set, load VRIS_OVERRIDE_TIMER_2CD8 with CAL 8D87 (=1);
   decremented in F161 [working] */

void ARM_VRIS_TIMER_F1D3(void)

{
  if ((MODE_FLAGS_53 & 1) != 0) {
    VRIS_OVERRIDE_TIMER_2CD8 = CAL_VRIS_OVERRIDE_TIME_8D87;
  }
  return;
}


// ===== SET_PIA_PB1_OFF_F1DE @ f1de

/* Every 8.2 ms force PIA PB1 (IC5:10) high = output off; PB1 is only toggled in factory test mode
   (spare/unused output in this variant) [working] */

void SET_PIA_PB1_OFF_F1DE(void)

{
  byte bVar1;
  
  bVar1 = PIA_PORTB_DDRB;
  PIA_PORTB_DDRB = bVar1 | 2;
  return;
}


// ===== UPDATE_AC_RELAY_F1E5 @ f1e5

/* Every 8.2 ms: A/C relay control on PIA PB0 (active low, connector L); request AC_REQUEST $57.3
   (from A/C switch PB6/$55.6); cut timers 2CE1 after start, 2CE2 load cut, 2CDA tip-in cut (CAL
   8D81), 2CDC launch cut (CAL 8D83/8D84 inside window 2CDB=CAL 8D82 after leaving idle), 2CDD/2CDE
   overheat cycle when $4B.2 (CAL 8D85/8D86); AC_ALLOWED $7A.7, relay on-delay 2CDF (CAL 8D79/7A/7B)
   and off-delay 2CE0 (CAL 8D7C/7D/7E) [strong] */

void UPDATE_AC_RELAY_F1E5(void)

{
  byte bVar1;
  bool bVar2;
  char cVar3;
  
  AC_ON_DELAY_SEL_2CE4 = CAL_AC_ON_DELAY_A_8D79;
  if (((~MODE_FLAGS_53 & 8) == 0) &&
     (AC_ON_DELAY_SEL_2CE4 = CAL_AC_ON_DELAY_B_8D7A, (~ENGINE_STATE_FLAGS_58 & 0x40) == 0)) {
    AC_ON_DELAY_SEL_2CE4 = CAL_AC_ON_DELAY_C_8D7B;
  }
  AC_OFF_DELAY_SEL_2CE5 = CAL_AC_OFF_DELAY_A_8D7C;
  if (((~MODE_FLAGS_53 & 8) == 0) &&
     (AC_OFF_DELAY_SEL_2CE5 = CAL_AC_OFF_DELAY_B_8D7D, (~ENGINE_STATE_FLAGS_58 & 0x40) == 0)) {
    AC_OFF_DELAY_SEL_2CE5 = CAL_AC_OFF_DELAY_C_8D7E;
  }
  cVar3 = '\0';
  if (((THROTTLE_FLAGS_4F & 8) == 0) ||
     (((~ENGINE_STATE_FLAGS_58 & 0x80) == 0 && ((ENGINE_STATE_FLAGS_58 & 0x40) == 0)))) {
LAB_f222:
    AC_TIPIN_CUT_2CDA = cVar3;
  }
  else if ((~STATE_FLAGS_7A & 0x20) == 0) {
    cVar3 = CAL_AC_TIPIN_CUT_8D81;
    goto LAB_f222;
  }
  cVar3 = '\0';
  if (((~ENGINE_THROTTLE_STATE_FLAGS_57 & 0x80) == 0) &&
     (((~ENGINE_STATE_FLAGS_58 & 0x80) != 0 || ((ENGINE_STATE_FLAGS_58 & 0x40) != 0)))) {
    if ((STATE_FLAGS_7A & 0x10) != 0) {
      cVar3 = CAL_AC_LAUNCH_WINDOW_8D82;
      goto LAB_f23a;
    }
  }
  else {
LAB_f23a:
    AC_LAUNCH_WINDOW_2CDB = cVar3;
  }
  cVar3 = '\0';
  if (((~ENGINE_THROTTLE_STATE_FLAGS_57 & 0x80) == 0) &&
     (((~ENGINE_STATE_FLAGS_58 & 0x80) != 0 || ((ENGINE_STATE_FLAGS_58 & 0x40) != 0)))) {
    if (((~STATE_FLAGS_7A & 8) != 0) ||
       (((THROTTLE_FLAGS_4F & 0x10) == 0 || (AC_LAUNCH_WINDOW_2CDB == '\0')))) goto LAB_f265;
    cVar3 = CAL_AC_LAUNCH_CUT_A_8D83;
    if ((~MODE_FLAGS_53 & 8) == 0) {
      cVar3 = CAL_AC_LAUNCH_CUT_B_8D84;
    }
  }
  AC_LAUNCH_CUT_2CDC = cVar3;
LAB_f265:
  if (((TEMP_A0_FLAGS_4B & 4) != 0) && (AC_OVERHEAT_REARM_2CDE == '\0')) {
    AC_OVERHEAT_CUT_2CDD = CAL_AC_OVERHEAT_CUT_8D85;
    AC_OVERHEAT_REARM_2CDE = CAL_AC_OVERHEAT_REARM_8D86;
  }
  if ((ENGINE_FUEL_STATE_67 & 1) != 0) {
    AC_AFTERSTART_INHIBIT_2CE1 = CAL_AC_AFTERSTART_INHIBIT_8D7F;
  }
  if (((~BARO_FLAGS_51 & 4) == 0) &&
     (((((~MODE_FLAGS_53 & 0x10) != 0 || ((~MODE_FLAGS_53 & 2) != 0)) ||
       ((MODE_FLAGS_53 & 0x40) != 0)) && ((MODE_FLAGS_53 & 0x20) != 0)))) {
    AC_LOAD_CUT_2CE2 = CAL_AC_LOAD_CUT_8D80;
  }
  if (((THROTTLE_FLAGS_4F & 8) == 0) ||
     (((~ENGINE_STATE_FLAGS_58 & 0x80) == 0 && ((~ENGINE_STATE_FLAGS_58 & 0x40) == 0)))) {
    STATE_FLAGS_7A = STATE_FLAGS_7A & 0xdf;
  }
  else {
    STATE_FLAGS_7A = STATE_FLAGS_7A | 0x20;
  }
  if (((AC_AFTERSTART_INHIBIT_2CE1 == '\0') && (AC_LOAD_CUT_2CE2 == '\0')) &&
     (((ENGINE_THROTTLE_STATE_FLAGS_57 & 8) != 0 &&
      (((AC_TIPIN_CUT_2CDA == '\0' && (AC_LAUNCH_CUT_2CDC == '\0')) &&
       (AC_OVERHEAT_CUT_2CDD == '\0')))))) {
    STATE_FLAGS_7A = STATE_FLAGS_7A | 0x80;
    bVar2 = true;
  }
  else {
    STATE_FLAGS_7A = STATE_FLAGS_7A & 0x7f;
    bVar2 = false;
  }
  if (bVar2) {
    if ((((~STATE_FLAGS_7A & 0x40) != 0) ||
        (cVar3 = AC_ON_DELAY_SEL_2CE4, AC_RELAY_OFF_DELAY_2CE0 != '\0')) &&
       (cVar3 = AC_RELAY_ON_DELAY_2CDF, AC_RELAY_ON_DELAY_2CDF != '\0')) {
      cVar3 = AC_RELAY_ON_DELAY_2CDF + -1;
    }
    AC_RELAY_ON_DELAY_2CDF = cVar3;
  }
  cVar3 = AC_OFF_DELAY_SEL_2CE5;
  if (((!(bool)(~bVar2 & 1)) && (cVar3 = '\0', AC_TIPIN_CUT_2CDA == '\0')) &&
     (cVar3 = AC_RELAY_OFF_DELAY_2CE0, AC_RELAY_OFF_DELAY_2CE0 != '\0')) {
    cVar3 = AC_RELAY_OFF_DELAY_2CE0 + -1;
  }
  AC_RELAY_OFF_DELAY_2CE0 = cVar3;
  if ((AC_RELAY_ON_DELAY_2CDF == '\0') && (cVar3 != '\0')) {
    bVar1 = PIA_PORTB_DDRB;
    PIA_PORTB_DDRB = bVar1 & 0xfe;
  }
  else {
    bVar1 = PIA_PORTB_DDRB;
    PIA_PORTB_DDRB = bVar1 | 1;
  }
  if ((ENGINE_THROTTLE_STATE_FLAGS_57 & 0x80) == 0) {
    STATE_FLAGS_7A = STATE_FLAGS_7A & 0xef;
  }
  else {
    STATE_FLAGS_7A = STATE_FLAGS_7A | 0x10;
  }
  if ((THROTTLE_FLAGS_4F & 0x10) == 0) {
    STATE_FLAGS_7A = STATE_FLAGS_7A & 0xf7;
  }
  else {
    STATE_FLAGS_7A = STATE_FLAGS_7A | 8;
  }
  if (bVar2) {
    STATE_FLAGS_7A = STATE_FLAGS_7A | 0x40;
  }
  else {
    STATE_FLAGS_7A = STATE_FLAGS_7A & 0xbf;
  }
  return;
}


// ===== UPDATE_PRC_SOLENOID_F344 @ f344

/* Every 8.2 ms: fuel-pressure-regulator control solenoid on PIA PB4 (active low, connector 3M, DTC
   25): ON after a hot start (coolant hot $4A.6, intake air hot $50.0) while PRC_TIMER_2CE3 (CAL
   8D78 x 2 s, reloaded during cranking $67.0) runs; off in TEN mode, in variant $5E.1 or when
   ($58.7/6 and ($47.6 or throttle $4F.5)) [strong] */

void UPDATE_PRC_SOLENOID_F344(void)

{
  byte bVar1;
  
  if ((ENGINE_FUEL_STATE_67 & 1) != 0) {
    PRC_TIMER_2CE3 = CAL_PRC_DURATION_8D78;
  }
  if ((((((~SWITCH_INPUTS_55 & 0x80) == 0) && ((~VARIANT_CODE_STRAPS_5E & 2) == 0)) &&
       ((COOLANT_THRESH_FLAGS_4A & 0x40) != 0)) &&
      (((IAT_FLAGS_50 & 1) != 0 && (PRC_TIMER_2CE3 != '\0')))) &&
     ((((~ENGINE_STATE_FLAGS_58 & 0x80) == 0 && ((ENGINE_STATE_FLAGS_58 & 0x40) == 0)) ||
      (((~RPM_FLAGS_47 & 0x40) == 0 && ((~THROTTLE_FLAGS_4F & 0x20) == 0)))))) {
    bVar1 = PIA_PORTB_DDRB;
    PIA_PORTB_DDRB = bVar1 & 0xef;
  }
  else {
    bVar1 = PIA_PORTB_DDRB;
    PIA_PORTB_DDRB = bVar1 | 0x10;
  }
  return;
}


// ===== DEC_PRC_TIMER_F382 @ f382

/* Every ~2 s decrement PRC_TIMER_2CE3 to 0 [confirmed] */

void DEC_PRC_TIMER_F382(void)

{
  if (PRC_TIMER_2CE3 != '\0') {
    PRC_TIMER_2CE3 = PRC_TIMER_2CE3 + -1;
  }
  return;
}


// ===== UPDATE_FAN_RELAYS_F38C @ f38c

/* Every 8.2 ms: three cooling-fan relay outputs with request bits FAN_FLAGS_7B (.0/.4/.16) and
   edge-triggered on-delay CAL 8D89 / off-delay CAL 8D8A: fan1 $1002 bit5 (active low) on fan-temp
   $4B.0 or ECT/fan-sensor faults $7E.0/$7E.5; fan2 $1002 bit4 (active high, DTC 67) on $4B.1,
   faults or A/C relay on; fan3 $1002 bit6 (active high); variant $5E.4 changes the fan2/3 logic; in
   TEN mode fans run when not in long idle; off while cranking [strong] */

void UPDATE_FAN_RELAYS_F38C(void)

{
  byte bVar1;
  char cVar2;
  char cVar3;
  
  if ((((~ENGINE_FUEL_STATE_67 & 1) == 0) &&
      ((((~TEMP_A0_FLAGS_4B & 1) != 0 || ((~DTC_FLAGS_SENSOR_7E & 1) != 0)) ||
       ((~DTC_FLAGS_SENSOR_7E & 0x20) != 0)))) ||
     (((SWITCH_INPUTS_55 & 0x80) != 0 && ((ENGINE_THROTTLE_STATE_FLAGS_57 & 0x80) == 0)))) {
    if ((~FAN_FLAGS_7B & 1) == 0) {
      FAN_FLAGS_7B = FAN_FLAGS_7B | 2;
    }
    FAN_FLAGS_7B = FAN_FLAGS_7B | 1;
    cVar3 = '\x01';
  }
  else {
    FAN_FLAGS_7B = FAN_FLAGS_7B & 0xfe;
    cVar3 = '\0';
  }
  if (cVar3 == -1) {
    if (FAN1_HOLD_2CEA != '\0') {
      FAN1_HOLD_2CEA = FAN1_HOLD_2CEA + -1;
    }
  }
  else {
    if ((((FAN_FLAGS_7B & 2) == 0) ||
        (FAN_FLAGS_7B = FAN_FLAGS_7B & 0xfd, cVar2 = CAL_FAN_ON_DELAY_8D89, FAN1_HOLD_2CEA != '\0'))
       && (cVar2 = FAN1_ON_DELAY_2CE9, FAN1_ON_DELAY_2CE9 != '\0')) {
      cVar2 = FAN1_ON_DELAY_2CE9 + -1;
    }
    FAN1_HOLD_2CEA = CAL_FAN_OFF_DELAY_8D8A;
    FAN1_ON_DELAY_2CE9 = cVar2;
  }
  if ((FAN1_HOLD_2CEA == '\0') || (FAN1_ON_DELAY_2CE9 != '\0')) {
    bVar1 = MCU_PORT_1002;
    MCU_PORT_1002 = bVar1 | 0x20;
  }
  else {
    bVar1 = MCU_PORT_1002;
    MCU_PORT_1002 = bVar1 & 0xdf;
  }
  if ((~VARIANT_CODE_STRAPS_5E & 0x10) == 0) {
    if (((SWITCH_INPUTS_55 & 0x80) != 0) && ((ENGINE_THROTTLE_STATE_FLAGS_57 & 0x80) == 0))
    goto LAB_f449;
    if ((~ENGINE_FUEL_STATE_67 & 1) != 0) goto LAB_f455;
    if ((((~TEMP_A0_FLAGS_4B & 2) != 0) || ((~DTC_FLAGS_SENSOR_7E & 0x20) != 0)) ||
       ((~DTC_FLAGS_SENSOR_7E & 1) != 0)) goto LAB_f449;
    if ((((~VARIANT_CONFIG_5D & 2) == 0) && (CAL_FAN2_AC_OPTION_8D88 == '\0')) &&
       (((VARIANT_CONFIG_5D & 1) == 0 || ((VARIANT_CODE_STRAPS_5E & 0xe) == 0)))) {
      if ((ENGINE_THROTTLE_STATE_FLAGS_57 & 1) != 0) goto LAB_f449;
    }
    else {
      bVar1 = PIA_PORTB_DDRB;
      if ((~bVar1 & 1) == 0) goto LAB_f449;
    }
LAB_f455:
    FAN_FLAGS_7B = FAN_FLAGS_7B & 0xfb;
    bVar1 = 0;
  }
  else {
    if ((((~ENGINE_FUEL_STATE_67 & 1) != 0) || (cVar3 != -1)) ||
       ((((TEMP_A0_FLAGS_4B & 2) == 0 || ((TEMP_A0_FLAGS_4B & 1) != 0)) &&
        (((~TEMP_A0_FLAGS_4B & 2) != 0 || (bVar1 = PIA_PORTB_DDRB, (~bVar1 & 1) != 0))))))
    goto LAB_f455;
LAB_f449:
    if ((~FAN_FLAGS_7B & 4) == 0) {
      FAN_FLAGS_7B = FAN_FLAGS_7B | 8;
    }
    FAN_FLAGS_7B = FAN_FLAGS_7B | 4;
    bVar1 = 1;
  }
  if ((bool)(~bVar1 & 1)) {
    if ((((FAN_FLAGS_7B & 8) == 0) ||
        (FAN_FLAGS_7B = FAN_FLAGS_7B & 0xf7, cVar2 = CAL_FAN_ON_DELAY_8D89, FAN2_HOLD_2CEC != '\0'))
       && (cVar2 = FAN2_ON_DELAY_2CEB, FAN2_ON_DELAY_2CEB != '\0')) {
      cVar2 = FAN2_ON_DELAY_2CEB + -1;
    }
    FAN2_HOLD_2CEC = CAL_FAN_OFF_DELAY_8D8A;
    FAN2_ON_DELAY_2CEB = cVar2;
  }
  else if (FAN2_HOLD_2CEC != '\0') {
    FAN2_HOLD_2CEC = FAN2_HOLD_2CEC + -1;
  }
  if ((FAN2_HOLD_2CEC == '\0') || (FAN2_ON_DELAY_2CEB != '\0')) {
    bVar1 = MCU_PORT_1002;
    MCU_PORT_1002 = bVar1 & 0xef;
  }
  else {
    bVar1 = MCU_PORT_1002;
    MCU_PORT_1002 = bVar1 | 0x10;
  }
  if ((~ENGINE_FUEL_STATE_67 & 1) == 0) {
    if ((~VARIANT_CODE_STRAPS_5E & 0x10) == 0) {
      if (((~TEMP_A0_FLAGS_4B & 1) == 0) && ((~DTC_FLAGS_SENSOR_7E & 1) == 0)) {
        bVar1 = ~DTC_FLAGS_SENSOR_7E & 0x20;
joined_r0xf4b1:
        if (bVar1 == 0) goto LAB_f4c1;
      }
      if ((~FAN_FLAGS_7B & 0x10) == 0) {
        FAN_FLAGS_7B = FAN_FLAGS_7B | 0x20;
      }
      FAN_FLAGS_7B = FAN_FLAGS_7B | 0x10;
      bVar1 = 1;
      goto LAB_f4c4;
    }
    if (cVar3 == -1) {
      bVar1 = ENGINE_THROTTLE_STATE_FLAGS_57 & 1;
      goto joined_r0xf4b1;
    }
  }
LAB_f4c1:
  FAN_FLAGS_7B = FAN_FLAGS_7B & 0xef;
  bVar1 = 0;
LAB_f4c4:
  if ((bool)(~bVar1 & 1)) {
    if ((((FAN_FLAGS_7B & 0x20) == 0) ||
        (FAN_FLAGS_7B = FAN_FLAGS_7B & 0xdf, cVar3 = CAL_FAN_ON_DELAY_8D89, FAN3_HOLD_2CEE != '\0'))
       && (cVar3 = FAN3_ON_DELAY_2CED, FAN3_ON_DELAY_2CED != '\0')) {
      cVar3 = FAN3_ON_DELAY_2CED + -1;
    }
    FAN3_HOLD_2CEE = CAL_FAN_OFF_DELAY_8D8A;
    FAN3_ON_DELAY_2CED = cVar3;
  }
  else if (FAN3_HOLD_2CEE != '\0') {
    FAN3_HOLD_2CEE = FAN3_HOLD_2CEE + -1;
  }
  if ((FAN3_HOLD_2CEE == '\0') || (FAN3_ON_DELAY_2CED != '\0')) {
    bVar1 = MCU_PORT_1002;
    MCU_PORT_1002 = bVar1 & 0xbf;
  }
  else {
    bVar1 = MCU_PORT_1002;
    MCU_PORT_1002 = bVar1 | 0x40;
  }
  return;
}


// ===== SET_SPARE_OUTPUTS_OFF_F504 @ f504

/* Every 16 ms force $1002 bits 2 and 3 high (outputs off); these two outputs are only toggled in
   factory test mode (unused in this variant) [working] */

void SET_SPARE_OUTPUTS_OFF_F504(void)

{
  byte bVar1;
  
  bVar1 = MCU_PORT_1002;
  MCU_PORT_1002 = bVar1 | 4;
  bVar1 = MCU_PORT_1002;
  MCU_PORT_1002 = bVar1 | 8;
  return;
}


// ===== UPDATE_PIA_PB5_OUTPUT_F511 @ f511

/* Every 4.1 ms: $7A.0 = sensors OK (no ECT/IAT/TPS/AFM/knock fault) and coolant above $48.6
   threshold; $7A.1 = injector group inhibit (18C/18D) or 2C0E active; PIA PB5 (IC800:7, active low)
   driven ON when $7A.1, else OFF when $7A.0 or $55.2 or !$55.3; load unidentified (possibly signal
   to A/T control unit) [working] */

void UPDATE_PIA_PB5_OUTPUT_F511(void)

{
  byte bVar1;
  char cVar2;
  
  if (((((~DTC_FLAGS_SENSOR_7E & 1) == 0) && ((~DTC_FLAGS_SENSOR_7E & 4) == 0)) &&
      ((~DTC_FLAGS_SENSOR_7E & 2) == 0)) &&
     ((((~DTC_FLAGS_ENGINE_7C & 0x80) == 0 && ((~DTC_FLAGS_ENGINE_7C & 0x10) == 0)) &&
      ((COOLANT_FLAGS_48 & 0x40) != 0)))) {
    STATE_FLAGS_7A = STATE_FLAGS_7A | 1;
    cVar2 = '\x01';
  }
  else {
    STATE_FLAGS_7A = STATE_FLAGS_7A & 0xfe;
    cVar2 = '\0';
  }
  if ((((INJ_GROUP_MODE_FLAGS_69 & 0x20) == 0) || (INJ_EVEN_GROUP_INHIBIT_18D == '\0')) &&
     ((((INJ_GROUP_MODE_FLAGS_69 & 8) == 0 || (INJ_ODD_GROUP_INHIBIT_18C == '\0')) &&
      (SPARK_RETARD_SHIFT_2C0E == '\0')))) {
    STATE_FLAGS_7A = STATE_FLAGS_7A & 0xfd;
    bVar1 = 0;
  }
  else {
    STATE_FLAGS_7A = STATE_FLAGS_7A | 2;
    bVar1 = 1;
  }
  if (((bool)(~bVar1 & 1)) ||
     (((cVar2 == -1 && ((~SWITCH_INPUTS_55 & 4) == 0)) && ((SWITCH_INPUTS_55 & 8) == 0)))) {
    bVar1 = PIA_PORTB_DDRB;
    PIA_PORTB_DDRB = bVar1 & 0xdf;
  }
  else {
    bVar1 = PIA_PORTB_DDRB;
    PIA_PORTB_DDRB = bVar1 | 0x20;
  }
  return;
}


// ===== STORE_DTC_MEMORY_F56F @ f56f

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Main loop: ORs current fault flags into battery-backed DTC memory with complement copies:
   $15|=$7C, $17|=$7E, $19|=$82 ($14/$16/$18 = complements); during the first 0x7A loops after reset
   (2CEF) or while $55.0 only $7C&0x6F and $7E&0x80 are stored [strong] */

void STORE_DTC_MEMORY_F56F(void)

{
  byte bVar1;
  
  if (DTC_STORE_MASK_TIMER_2CEF != '\0') {
    DTC_STORE_MASK_TIMER_2CEF = DTC_STORE_MASK_TIMER_2CEF + -1;
  }
  if (((~SWITCH_INPUTS_55 & 1) != 0) ||
     (TMP_Y_SAVE_24 = DTC_FLAGS_SENSOR_7E, bVar1 = DTC_FLAGS_ENGINE_7C,
     DTC_STORE_MASK_TIMER_2CEF != '\0')) {
    TMP_Y_SAVE_24 = DTC_FLAGS_SENSOR_7E & 0x80;
    bVar1 = DTC_FLAGS_ENGINE_7C & 0x6f;
  }
  _DTC_MEM_7C_INV_14 = CONCAT11(~(bVar1 | DTC_MEM_7C_15),bVar1 | DTC_MEM_7C_15);
  _DTC_MEM_7E_INV_16 = CONCAT11(~(TMP_Y_SAVE_24 | DTC_MEM_7E_17),TMP_Y_SAVE_24 | DTC_MEM_7E_17);
  _DTC_MEM_82_INV_18 = CONCAT11(~(DTC_FLAGS_O2_82 | DTC_MEM_82_19),DTC_FLAGS_O2_82 | DTC_MEM_82_19);
  return;
}


// ===== DEC_DIAG_LAMP_TIMERS_F5A7 @ f5a7

/* Every 65 ms decrement DIAG_LAMP_TIMER_2CF0 and CODE_FLASH_TIMER_2CF4 to 0 [confirmed] */

void DEC_DIAG_LAMP_TIMERS_F5A7(void)

{
  if (DIAG_LAMP_TIMER_2CF0 != '\0') {
    DIAG_LAMP_TIMER_2CF0 = DIAG_LAMP_TIMER_2CF0 + -1;
  }
  if (CODE_FLASH_TIMER_2CF4 != '\0') {
    CODE_FLASH_TIMER_2CF4 = CODE_FLASH_TIMER_2CF4 + -1;
  }
  return;
}


// ===== UPDATE_MIL_AND_MONITOR_F5BA @ f5ba

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Every 16 ms (not in factory test): MIL on PORTD bit1 and monitor output PWM34 MCU_PWDTY34_16_106E
   ($1033 bit3); lamp check/pause via 2CF0 on TEN or engine-start transitions; normal mode: engine
   stopped -> both on, running -> MIL = any DTC in masks F7EE, monitor = AFM fault or O2 state
   ($5F.1/$61.1 by $53.0); TEN mode: monitor = switch monitor (engine off) or O2 feedback
   proportional duty (running), MIL flashes stored codes (long 1.2 s tens, short 0.4 s ones, 4 s
   gap) via tables F7A6/F7F3 [strong] */

ushort UPDATE_MIL_AND_MONITOR_F5BA(void)

{
  byte bVar1;
  char cVar2;
  ushort uVar3;
  undefined2 uVar4;
  undefined1 uVar5;
  
  if ((SWITCH_INPUTS_55 & 0x80) == 0) {
    if ((~DIAG_LAMP_FLAGS_83 & 0x40) != 0) goto LAB_f5d0;
    if ((RPM_FLAGS_43 & 0x10) != 0) {
      bVar1 = ~DIAG_LAMP_FLAGS_83 & 0x20;
      goto joined_r0xf5cc;
    }
  }
  else {
    bVar1 = DIAG_LAMP_FLAGS_83 & 0x40;
joined_r0xf5cc:
    if (bVar1 == 0) {
LAB_f5d0:
      DIAG_LAMP_TIMER_2CF0 = 0x1e;
      _CODE_FLASH_TENS_2CF2 = 0;
      CODE_FLASH_TIMER_2CF4 = '\0';
      CODE_FLASH_INDEX_2CF1 = 0x17;
    }
  }
  if (DIAG_LAMP_TIMER_2CF0 != 0) {
    if (DIAG_LAMP_TIMER_2CF0 < 0x1f) {
      bVar1 = MCU_PORTD_1008;
      MCU_PORTD_1008 = bVar1 & 0xfd;
      uVar3 = 0;
    }
    else {
      bVar1 = MCU_PORTD_1008;
      MCU_PORTD_1008 = bVar1 | 2;
      uVar3 = 20000;
    }
    RAM106e = uVar3;
    goto LAB_f78d;
  }
  if ((~SWITCH_INPUTS_55 & 0x80) != 0) {
    if ((~RPM_FLAGS_43 & 0x10) == 0) {
      uVar3 = 20000;
      if (((((((~SWITCH_INPUTS_55 & 0x40) == 0) && ((~MODE_FLAGS_53 & 0x20) == 0)) &&
            ((~MODE_FLAGS_53 & 1) == 0)) &&
           ((((~MODE_FLAGS_53 & 2) == 0 && ((~MODE_FLAGS_53 & 0x10) == 0)) &&
            (((~MODE_FLAGS_53 & 0x40) == 0 &&
             (((~MODE_FLAGS_53 & 0x80) == 0 && ((~SWITCH_INPUTS_55 & 1) == 0)))))))) &&
          ((~ENGINE_STATE_FLAGS_58 & 0x40) == 0)) &&
         (((~ENGINE_STATE_FLAGS_58 & 0x80) == 0 && ((SWITCH_INPUTS_55 & 2) != 0)))) {
        uVar3 = 0;
      }
      RAM106e = uVar3;
    }
    else {
      uVar3 = LIB_MUL_X16_A8_SHR8();
      RAM106e = uVar3;
    }
    if ((DTC_FLAGS_ENGINE_7C & 1) == 0) {
      if (CODE_FLASH_TIMER_2CF4 == '\0') {
        if ((char)(_CODE_FLASH_TENS_2CF2 >> 8) == '\0') {
          if ((char)_CODE_FLASH_TENS_2CF2 == '\0') {
            uVar3 = (ushort)CODE_FLASH_INDEX_2CF1;
            do {
              TMP_Y_SAVE_24 = (char)uVar3 + 1;
              if (0x17 < TMP_Y_SAVE_24) {
                TMP_Y_SAVE_24 = 0;
              }
              if (((&TBL_DTC_FLASH_BITS_F7A6)[(byte)(TMP_Y_SAVE_24 * '\x03')] &
                  **(byte **)((short)&DAT_f7a7 + (ushort)(byte)(TMP_Y_SAVE_24 * '\x03'))) != 0) {
                uVar3 = *(ushort *)
                         ((short)&TBL_DTC_CODE_NUMBERS_F7F3 + (ushort)(byte)(TMP_Y_SAVE_24 << 1));
                CODE_FLASH_INDEX_2CF1 = TMP_Y_SAVE_24;
                _CODE_FLASH_TENS_2CF2 = uVar3;
                if ((char)(uVar3 >> 8) != '\0') goto LAB_f748;
                if ((char)uVar3 != '\0') goto LAB_f763;
                break;
              }
              uVar3 = (ushort)TMP_Y_SAVE_24;
            } while (TMP_Y_SAVE_24 != CODE_FLASH_INDEX_2CF1);
            bVar1 = MCU_PORTD_1008;
            MCU_PORTD_1008 = bVar1 & 0xfd;
            goto LAB_f78d;
          }
LAB_f763:
          uVar5 = MCU_PORTD_1008;
          uVar3 = CONCAT11(uVar5,6);
          if ((uVar3 & 0x200) != 0) {
            uVar3 = 6;
            cVar2 = CODE_FLASH_ONES_2CF3 + -1;
            _CODE_FLASH_TENS_2CF2 = CONCAT11(CODE_FLASH_TENS_2CF2,cVar2);
            if (cVar2 == '\0') {
              uVar3 = 0x3d;
            }
          }
        }
        else {
LAB_f748:
          uVar5 = MCU_PORTD_1008;
          uVar3 = CONCAT11(uVar5,0x12);
          if ((uVar3 & 0x200) != 0) {
            uVar3 = 6;
            cVar2 = CODE_FLASH_TENS_2CF2 + -1;
            _CODE_FLASH_TENS_2CF2 = CONCAT11(cVar2,CODE_FLASH_ONES_2CF3);
            if ((cVar2 == '\0') && (uVar3 = 0x18, CODE_FLASH_ONES_2CF3 == '\0')) {
              uVar3 = 0x3d;
            }
          }
        }
        CODE_FLASH_TIMER_2CF4 = (char)uVar3;
        bVar1 = MCU_PORTD_1008;
        uVar3 = CONCAT11(bVar1,CODE_FLASH_TIMER_2CF4);
        if ((bVar1 & 2) == 0) {
          bVar1 = MCU_PORTD_1008;
          MCU_PORTD_1008 = bVar1 | 2;
        }
        else {
          bVar1 = MCU_PORTD_1008;
          MCU_PORTD_1008 = bVar1 & 0xfd;
        }
      }
    }
    else {
      bVar1 = MCU_PORTD_1008;
      MCU_PORTD_1008 = bVar1 | 2;
    }
    goto LAB_f78d;
  }
  if ((~RPM_FLAGS_43 & 0x10) == 0) {
    uVar3 = 20000;
    RAM106e = 20000;
    bVar1 = MCU_PORTD_1008;
    MCU_PORTD_1008 = bVar1 | 2;
    goto LAB_f78d;
  }
  if ((~DTC_FLAGS_ENGINE_7C & 0x80) == 0) {
    bVar1 = O2_A_FLAGS_61;
    if ((~MODE_FLAGS_53 & 1) == 0) {
      bVar1 = O2_B_FLAGS_5F;
    }
    if ((~bVar1 & 2) != 0) goto LAB_f637;
    uVar4 = 0;
    DIAG_LAMP_FLAGS_83 = DIAG_LAMP_FLAGS_83 & 0x7f;
  }
  else {
LAB_f637:
    uVar4 = 20000;
    DIAG_LAMP_FLAGS_83 = DIAG_LAMP_FLAGS_83 | 0x80;
  }
  RAM106e = uVar4;
  uVar5 = (undefined1)uVar4;
  uVar3 = CONCAT11(DTC_FLAGS_ENGINE_7C & TBL_MIL_DTC_MASKS_F7EE,uVar5);
  if (((((DTC_FLAGS_ENGINE_7C & TBL_MIL_DTC_MASKS_F7EE) == 0) &&
       (uVar3 = CONCAT11(DTC_FLAGS_SENSOR_7E & DAT_f7ef,uVar5),
       (DTC_FLAGS_SENSOR_7E & DAT_f7ef) == 0)) &&
      (uVar3 = CONCAT11(DTC_ACTTEST_80 & DAT_f7f0,uVar5), (DTC_ACTTEST_80 & DAT_f7f0) == 0)) &&
     ((uVar3 = CONCAT11(DTC_ACTTEST_81 & DAT_f7f1,uVar5), (DTC_ACTTEST_81 & DAT_f7f1) == 0 &&
      (uVar3 = CONCAT11(DTC_FLAGS_O2_82 & DAT_f7f2,uVar5), (DTC_FLAGS_O2_82 & DAT_f7f2) == 0)))) {
    bVar1 = MCU_PORTD_1008;
    MCU_PORTD_1008 = bVar1 & 0xfd;
  }
  else {
    bVar1 = MCU_PORTD_1008;
    MCU_PORTD_1008 = bVar1 | 2;
  }
LAB_f78d:
  if ((RPM_FLAGS_43 & 0x10) == 0) {
    DIAG_LAMP_FLAGS_83 = DIAG_LAMP_FLAGS_83 & 0xdf;
  }
  else {
    DIAG_LAMP_FLAGS_83 = DIAG_LAMP_FLAGS_83 | 0x20;
  }
  if ((SWITCH_INPUTS_55 & 0x80) == 0) {
    DIAG_LAMP_FLAGS_83 = DIAG_LAMP_FLAGS_83 & 0xbf;
  }
  else {
    DIAG_LAMP_FLAGS_83 = DIAG_LAMP_FLAGS_83 | 0x40;
  }
  return uVar3;
}


// ===== INIT_13_ACTUATOR_CIRCUIT_TEST @ f823

/* Power-on output circuit check, only while TEN grounded ($1031.3=0), PIA PA0 low and no crank edge
   (TFLG1 IC1F): disables PWM1/2, drives all tested outputs ON, then switches one output off per
   step (JT_F947) and expects PIA PA4 monitor 0 at baseline / 1 per step; 2 failures set fault bit
   via F959 into $7C.0/$80/$81 (codes 25,26,28,29,34,67,41,46); ends via F91F [strong] */

void INIT_13_ACTUATOR_CIRCUIT_TEST(void)

{
  undefined2 uVar1;
  undefined1 uVar2;
  byte bVar3;
  
  uVar1 = HC11_TCNT_100E;
  PTR_WORK_26 = (byte)((ushort)uVar1 >> 8) & 0xfe;
  DTC_ACTTEST_80 = 0;
  DTC_ACTTEST_81 = 0;
  bVar3 = HC11_TCTL1_1020;
  HC11_TCTL1_1020 = bVar3 & 0xfc;
  bVar3 = MCU_PWEN_1063;
  MCU_PWEN_1063 = bVar3 & 0xfc;
  INIT_VARIANT_CONFIG_FROM_STRAPS();
  TMP_Y_SAVE_24 = '\0';
  DAT_0025 = 0;
  WATCHDOG_KICK_PIA_PB7();
  ACTTEST_WAIT_OR_ABORT_F96B();
  uVar2 = HC11_PORTA_1000;
  bVar3 = HC11_PORTA_1000;
  HC11_PORTA_1000 = bVar3 & 0xf7;
  bVar3 = PIA_PORTB_DDRB;
  PIA_PORTB_DDRB = bVar3 & 0xe3;
  bVar3 = MCU_PORT_1002;
  MCU_PORT_1002 = bVar3 | 0x10;
  bVar3 = MCU_PORT_1033_PWMPINS_MUXSEL;
  MCU_PORT_1033_PWMPINS_MUXSEL = bVar3 & 0xf8;
  ACTTEST_WAIT_OR_ABORT_F96B();
  (**(code **)((short)&JT_F947 + (ushort)(byte)(TMP_Y_SAVE_24 << 1)))();
  return;
}


// ===== ACTTEST_STEP0_BASELINE_F881 @ f881

/* JT_F947[0]: baseline step, only waits one period (all outputs on, PA4 expected low; failure ->
   $7C.0, MIL steady) [strong] */

void ACTTEST_STEP0_BASELINE_F881(void)

{
  ACTTEST_WAIT_OR_ABORT_F96B();
  return;
}


// ===== ACTTEST_STEP1_PRC_F885 @ f885

/* JT_F947[1]: PIA PB4 high = PRC solenoid off (DTC 25 -> $80.0); skipped for variant $5E.1 [strong]
    */

void ACTTEST_STEP1_PRC_F885(void)

{
  byte bVar1;
  undefined1 uVar2;
  undefined2 in_stack_00000000;
  
  bVar1 = PIA_PORTB_DDRB;
  PIA_PORTB_DDRB = bVar1 | 0x10;
  if ((~VARIANT_CODE_STRAPS_5E & 2) == 0) {
    return;
  }
  if (8 < (byte)(TMP_Y_SAVE_24 + 1)) {
    bVar1 = HC11_PORTA_1000;
    HC11_PORTA_1000 = bVar1 | 8;
    bVar1 = HC11_TCTL1_1020;
    HC11_TCTL1_1020 = bVar1 | 3;
    bVar1 = MCU_PWEN_1063;
    MCU_PWEN_1063 = bVar1 | 3;
    bVar1 = MCU_PORT_1002;
    MCU_PORT_1002 = bVar1 & 0xef;
    bVar1 = MCU_PORT_1033_PWMPINS_MUXSEL;
    MCU_PORT_1033_PWMPINS_MUXSEL = bVar1 | 4;
    bVar1 = PIA_PORTB_DDRB;
    PIA_PORTB_DDRB = bVar1 | 0xe;
    bVar1 = PIA_PORTB_DDRB;
    PIA_PORTB_DDRB = bVar1 & 0xef;
    return;
  }
  DAT_0025 = 0;
  TMP_Y_SAVE_24 = TMP_Y_SAVE_24 + 1;
  WATCHDOG_KICK_PIA_PB7(in_stack_00000000);
  ACTTEST_WAIT_OR_ABORT_F96B(1);
  uVar2 = 2;
  bVar1 = HC11_PORTA_1000;
  if ((bVar1 & 8) != 0) {
    uVar2 = 100;
  }
  bVar1 = HC11_PORTA_1000;
  HC11_PORTA_1000 = bVar1 & 0xf7;
  bVar1 = PIA_PORTB_DDRB;
  PIA_PORTB_DDRB = bVar1 & 0xe3;
  bVar1 = MCU_PORT_1002;
  MCU_PORT_1002 = bVar1 | 0x10;
  bVar1 = MCU_PORT_1033_PWMPINS_MUXSEL;
  MCU_PORT_1033_PWMPINS_MUXSEL = bVar1 & 0xf8;
  ACTTEST_WAIT_OR_ABORT_F96B(uVar2);
  (**(code **)((short)&JT_F947 + (ushort)(byte)(TMP_Y_SAVE_24 << 1)))();
  return;
}


// ===== ACTTEST_STEP2_PURGE_F894 @ f894

/* JT_F947[2]: $1033 bit2 high = purge solenoid off (DTC 26 -> $80.1) [strong] */

void ACTTEST_STEP2_PURGE_F894(void)

{
  byte bVar1;
  
  bVar1 = MCU_PORT_1033_PWMPINS_MUXSEL;
  MCU_PORT_1033_PWMPINS_MUXSEL = bVar1 | 4;
  return;
}


// ===== ACTTEST_STEP3_EGR_VAC_F89B @ f89b

/* JT_F947[3]: $1033 bit1 (PWM2 pin) high = EGR vacuum solenoid off (DTC 28 -> $80.2); skipped for
   variant $5E.1 [strong] */

void ACTTEST_STEP3_EGR_VAC_F89B(void)

{
  byte bVar1;
  undefined1 uVar2;
  undefined2 in_stack_00000000;
  
  bVar1 = MCU_PORT_1033_PWMPINS_MUXSEL;
  MCU_PORT_1033_PWMPINS_MUXSEL = bVar1 | 2;
  if ((~VARIANT_CODE_STRAPS_5E & 2) == 0) {
    return;
  }
  if (8 < (byte)(TMP_Y_SAVE_24 + 1)) {
    bVar1 = HC11_PORTA_1000;
    HC11_PORTA_1000 = bVar1 | 8;
    bVar1 = HC11_TCTL1_1020;
    HC11_TCTL1_1020 = bVar1 | 3;
    bVar1 = MCU_PWEN_1063;
    MCU_PWEN_1063 = bVar1 | 3;
    bVar1 = MCU_PORT_1002;
    MCU_PORT_1002 = bVar1 & 0xef;
    bVar1 = MCU_PORT_1033_PWMPINS_MUXSEL;
    MCU_PORT_1033_PWMPINS_MUXSEL = bVar1 | 4;
    bVar1 = PIA_PORTB_DDRB;
    PIA_PORTB_DDRB = bVar1 | 0xe;
    bVar1 = PIA_PORTB_DDRB;
    PIA_PORTB_DDRB = bVar1 & 0xef;
    return;
  }
  DAT_0025 = 0;
  TMP_Y_SAVE_24 = TMP_Y_SAVE_24 + 1;
  WATCHDOG_KICK_PIA_PB7(in_stack_00000000);
  ACTTEST_WAIT_OR_ABORT_F96B(1);
  uVar2 = 2;
  bVar1 = HC11_PORTA_1000;
  if ((bVar1 & 8) != 0) {
    uVar2 = 100;
  }
  bVar1 = HC11_PORTA_1000;
  HC11_PORTA_1000 = bVar1 & 0xf7;
  bVar1 = PIA_PORTB_DDRB;
  PIA_PORTB_DDRB = bVar1 & 0xe3;
  bVar1 = MCU_PORT_1002;
  MCU_PORT_1002 = bVar1 | 0x10;
  bVar1 = MCU_PORT_1033_PWMPINS_MUXSEL;
  MCU_PORT_1033_PWMPINS_MUXSEL = bVar1 & 0xf8;
  ACTTEST_WAIT_OR_ABORT_F96B(uVar2);
  (**(code **)((short)&JT_F947 + (ushort)(byte)(TMP_Y_SAVE_24 << 1)))();
  return;
}


// ===== ACTTEST_STEP4_EGR_VENT_F8AA @ f8aa

/* JT_F947[4]: $1033 bit0 (PWM1 pin) high = EGR vent solenoid off (DTC 29 -> $80.3); skipped for
   variant $5E.1 [strong] */

void ACTTEST_STEP4_EGR_VENT_F8AA(void)

{
  byte bVar1;
  undefined1 uVar2;
  undefined2 in_stack_00000000;
  
  bVar1 = MCU_PORT_1033_PWMPINS_MUXSEL;
  MCU_PORT_1033_PWMPINS_MUXSEL = bVar1 | 1;
  if ((~VARIANT_CODE_STRAPS_5E & 2) == 0) {
    return;
  }
  if (8 < (byte)(TMP_Y_SAVE_24 + 1)) {
    bVar1 = HC11_PORTA_1000;
    HC11_PORTA_1000 = bVar1 | 8;
    bVar1 = HC11_TCTL1_1020;
    HC11_TCTL1_1020 = bVar1 | 3;
    bVar1 = MCU_PWEN_1063;
    MCU_PWEN_1063 = bVar1 | 3;
    bVar1 = MCU_PORT_1002;
    MCU_PORT_1002 = bVar1 & 0xef;
    bVar1 = MCU_PORT_1033_PWMPINS_MUXSEL;
    MCU_PORT_1033_PWMPINS_MUXSEL = bVar1 | 4;
    bVar1 = PIA_PORTB_DDRB;
    PIA_PORTB_DDRB = bVar1 | 0xe;
    bVar1 = PIA_PORTB_DDRB;
    PIA_PORTB_DDRB = bVar1 & 0xef;
    return;
  }
  DAT_0025 = 0;
  TMP_Y_SAVE_24 = TMP_Y_SAVE_24 + 1;
  WATCHDOG_KICK_PIA_PB7(in_stack_00000000);
  ACTTEST_WAIT_OR_ABORT_F96B(1);
  uVar2 = 2;
  bVar1 = HC11_PORTA_1000;
  if ((bVar1 & 8) != 0) {
    uVar2 = 100;
  }
  bVar1 = HC11_PORTA_1000;
  HC11_PORTA_1000 = bVar1 & 0xf7;
  bVar1 = PIA_PORTB_DDRB;
  PIA_PORTB_DDRB = bVar1 & 0xe3;
  bVar1 = MCU_PORT_1002;
  MCU_PORT_1002 = bVar1 | 0x10;
  bVar1 = MCU_PORT_1033_PWMPINS_MUXSEL;
  MCU_PORT_1033_PWMPINS_MUXSEL = bVar1 & 0xf8;
  ACTTEST_WAIT_OR_ABORT_F96B(uVar2);
  (**(code **)((short)&JT_F947 + (ushort)(byte)(TMP_Y_SAVE_24 << 1)))();
  return;
}


// ===== ACTTEST_STEP5_IAC_F8B9 @ f8b9

/* JT_F947[5]: PORTA bit3 (OC5) high = IAC valve off, long settle wait 0x64 periods (DTC 34 ->
   $80.4) [strong] */

void ACTTEST_STEP5_IAC_F8B9(void)

{
  byte bVar1;
  
  bVar1 = HC11_PORTA_1000;
  HC11_PORTA_1000 = bVar1 | 8;
  ACTTEST_WAIT_OR_ABORT_F96B(100);
  return;
}


// ===== ACTTEST_STEP6_VRIS1_F8C5 @ f8c5

/* JT_F947[6]: PIA PB2 high = VRIS1 solenoid off (DTC 41 -> $81.1) [strong] */

void ACTTEST_STEP6_VRIS1_F8C5(void)

{
  byte bVar1;
  
  bVar1 = PIA_PORTB_DDRB;
  PIA_PORTB_DDRB = bVar1 | 4;
  return;
}


// ===== ACTTEST_STEP7_VRIS2_F8CC @ f8cc

/* JT_F947[7]: PIA PB3 high = VRIS2 solenoid off (DTC 46 -> $81.2) [strong] */

void ACTTEST_STEP7_VRIS2_F8CC(void)

{
  byte bVar1;
  
  bVar1 = PIA_PORTB_DDRB;
  PIA_PORTB_DDRB = bVar1 | 8;
  return;
}


// ===== ACTTEST_STEP8_FAN_RELAY_F8D3 @ f8d3

/* JT_F947[8]: $1002 bit4 low = fan relay off (DTC 67 -> $80.6) [strong] */

void ACTTEST_STEP8_FAN_RELAY_F8D3(void)

{
  byte bVar1;
  
  bVar1 = MCU_PORT_1002;
  MCU_PORT_1002 = bVar1 & 0xef;
  return;
}


// ===== ACTTEST_NEXT_STEP_F915 @ f915

/* Advance actuator-test step counter $24 (0..8), loop back to F83F, after step 8 fall into F91F
   [strong] */

void ACTTEST_NEXT_STEP_F915(void)

{
  byte bVar1;
  undefined1 uVar2;
  
  if (8 < (byte)(TMP_Y_SAVE_24 + 1)) {
    bVar1 = HC11_PORTA_1000;
    HC11_PORTA_1000 = bVar1 | 8;
    bVar1 = HC11_TCTL1_1020;
    HC11_TCTL1_1020 = bVar1 | 3;
    bVar1 = MCU_PWEN_1063;
    MCU_PWEN_1063 = bVar1 | 3;
    bVar1 = MCU_PORT_1002;
    MCU_PORT_1002 = bVar1 & 0xef;
    bVar1 = MCU_PORT_1033_PWMPINS_MUXSEL;
    MCU_PORT_1033_PWMPINS_MUXSEL = bVar1 | 4;
    bVar1 = PIA_PORTB_DDRB;
    PIA_PORTB_DDRB = bVar1 | 0xe;
    bVar1 = PIA_PORTB_DDRB;
    PIA_PORTB_DDRB = bVar1 & 0xef;
    return;
  }
  DAT_0025 = 0;
  TMP_Y_SAVE_24 = TMP_Y_SAVE_24 + 1;
  WATCHDOG_KICK_PIA_PB7();
  ACTTEST_WAIT_OR_ABORT_F96B(1);
  uVar2 = 2;
  bVar1 = HC11_PORTA_1000;
  if ((bVar1 & 8) != 0) {
    uVar2 = 100;
  }
  bVar1 = HC11_PORTA_1000;
  HC11_PORTA_1000 = bVar1 & 0xf7;
  bVar1 = PIA_PORTB_DDRB;
  PIA_PORTB_DDRB = bVar1 & 0xe3;
  bVar1 = MCU_PORT_1002;
  MCU_PORT_1002 = bVar1 | 0x10;
  bVar1 = MCU_PORT_1033_PWMPINS_MUXSEL;
  MCU_PORT_1033_PWMPINS_MUXSEL = bVar1 & 0xf8;
  ACTTEST_WAIT_OR_ABORT_F96B(uVar2);
  (**(code **)((short)&JT_F947 + (ushort)(byte)(TMP_Y_SAVE_24 << 1)))();
  return;
}


// ===== ACTTEST_RESTORE_OUTPUTS_F91F @ f91f

/* End of actuator test: restores outputs to normal idle state (PA3 high, TCTL1 OC5 set-on-compare,
   PWM1/2 re-enabled, $1002.4 low, $1033.2 high, PIA PB1..3 high, PB4 low) and returns [strong] */

void ACTTEST_RESTORE_OUTPUTS_F91F(void)

{
  byte bVar1;
  
  bVar1 = HC11_PORTA_1000;
  HC11_PORTA_1000 = bVar1 | 8;
  bVar1 = HC11_TCTL1_1020;
  HC11_TCTL1_1020 = bVar1 | 3;
  bVar1 = MCU_PWEN_1063;
  MCU_PWEN_1063 = bVar1 | 3;
  bVar1 = MCU_PORT_1002;
  MCU_PORT_1002 = bVar1 & 0xef;
  bVar1 = MCU_PORT_1033_PWMPINS_MUXSEL;
  MCU_PORT_1033_PWMPINS_MUXSEL = bVar1 | 4;
  bVar1 = PIA_PORTB_DDRB;
  PIA_PORTB_DDRB = bVar1 | 0xe;
  bVar1 = PIA_PORTB_DDRB;
  PIA_PORTB_DDRB = bVar1 & 0xef;
  return;
}


// ===== ACTTEST_WAIT_OR_ABORT_F96B @ f96b

/* Waits A periods of 512 TCNT ticks (kicking watchdog PB7); aborts the actuator test (pull return,
   clear $7C/$7E/$80/$81/$82, jump F91F) as soon as TEN is released ($1031.3=1), PIA PA0 high or a
   crank IC1 edge (TFLG1 bit2) occurs [strong] */

void ACTTEST_WAIT_OR_ABORT_F96B(undefined2 param_1)

{
  undefined2 uVar1;
  byte bVar2;
  undefined2 in_stack_00000000;
  
  DAT_0027 = (char)((ushort)param_1 >> 8);
  do {
    while( true ) {
      uVar1 = HC11_TCNT_100E;
      bVar2 = (byte)((ushort)uVar1 >> 8) & 0xfe;
      if (bVar2 == PTR_WORK_26) break;
      PTR_WORK_26 = bVar2;
      WATCHDOG_KICK_PIA_PB7();
      DAT_0027 = DAT_0027 + -1;
      if (DAT_0027 == '\0') {
        return;
      }
    }
    bVar2 = MCU_PORT_1031;
  } while ((((~bVar2 & 8) == 0) && (bVar2 = PIA_PORTA_DDRA, (~bVar2 & 1) == 0)) &&
          (bVar2 = MCU_TFLG1_1023, (bVar2 & 4) == 0));
  DTC_FLAGS_ENGINE_7C = 0;
  DTC_FLAGS_SENSOR_7E = 0;
  DTC_ACTTEST_80 = 0;
  DTC_ACTTEST_81 = 0;
  DTC_FLAGS_O2_82 = 0;
  ACTTEST_RESTORE_OUTPUTS_F91F(in_stack_00000000);
  return;
}


// ===== FACTORY_TEST_MODE_F9BD @ f9bd

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Every 16 ms: factory/EOL test mode; entry when TEN grounded + PA0 high + rpm<0x2000 + ECT ADC
   (and/or IAT ADC) < 7 for 8 calls -> FACTORY_TEST_STATE_2CF6=A5 (output test) / 5A (IAT grounded
   variant) or ROM_RAM_TEST_REQ_2CF7=A5 ($53.2); A5 at rpm 0: destructive ROM checksum (word sum
   8000-FFFF = AA55), RAM 0000-01FF and 2C00-2FFF pattern tests, result on MIL/monitor, then reset;
   output-test: selects one output (table FC7C) and one sensor value (pointer table FCC4) by switch
   pattern ($53/$55 vs FC58) and emits the value as pulse width on OC4 (injector A pin) [strong] */

byte * FACTORY_TEST_MODE_F9BD(void)

{
  code *pcVar1;
  bool bVar2;
  byte bVar3;
  ushort uVar4;
  byte bVar5;
  undefined2 uVar6;
  char cVar10;
  ushort uVar7;
  short sVar8;
  ushort *puVar9;
  undefined2 *puVar11;
  char *pcVar12;
  word *pwVar13;
  short *psVar14;
  byte *pbVar15;
  short sVar16;
  short sVar17;
  
  cVar10 = FACTORY_TEST_MODE_2CF6;
  if ((SWITCH_INPUTS_55 & 0x80) == 0) {
LAB_f9d2:
    FACTORY_TEST_MODE_2CF6 = '\0';
    ROM_RAM_TEST_REQ_2CF7 = '\0';
    FACTORY_TEST_ENTRY_CNT_2CF8 = 0;
    if (cVar10 == -0x5b) goto code_r0x8e5e;
  }
  else if (FACTORY_TEST_MODE_2CF6 == 'Z') {
    if ((~ENGINE_THROTTLE_STATE_FLAGS_57 & 0x20) != 0) goto LAB_f9d2;
  }
  else {
    if ((~SWITCH_INPUTS_55 & 1) == 0) goto LAB_f9d2;
    uVar7 = ENGINE_SPEED_DE;
    if (ENGINE_SPEED_DE < 0x2000) {
LAB_f9fe:
      cVar10 = (char)uVar7;
      FACTORY_TEST_ENTRY_CNT_2CF8 = 0;
    }
    else {
      cVar10 = (char)ENGINE_SPEED_DE;
      uVar7 = CONCAT11(ADC_MUX_X4_COOLANT_RAW_AB,cVar10);
      if ((6 < ADC_MUX_X4_COOLANT_RAW_AB) &&
         (((~SWITCH_INPUTS_55 & 2) != 0 ||
          (uVar7 = CONCAT11(ADC_MUX_X6_IAT_RAW_AF,cVar10), 6 < ADC_MUX_X6_IAT_RAW_AF))))
      goto LAB_f9fe;
    }
    if (FACTORY_TEST_ENTRY_CNT_2CF8 < 8) {
      FACTORY_TEST_ENTRY_CNT_2CF8 = FACTORY_TEST_ENTRY_CNT_2CF8 + 1;
    }
    else {
      cVar10 = -0x5b;
      if ((~MODE_FLAGS_53 & 4) == 0) {
        cVar10 = -0x5b;
        if (ADC_MUX_X6_IAT_RAW_AF < 7) {
          if ((~SWITCH_INPUTS_55 & 2) == 0) {
            cVar10 = 'Z';
            FACTORY_TEST_MODE_2CF6 = 'Z';
          }
        }
        else {
          FACTORY_TEST_MODE_2CF6 = -0x5b;
        }
      }
      else {
        ROM_RAM_TEST_REQ_2CF7 = -0x5b;
      }
    }
  }
  uVar7 = CONCAT11(ROM_RAM_TEST_REQ_2CF7,cVar10);
  if ((ROM_RAM_TEST_REQ_2CF7 != -0x5b) || (uVar7 = ENGINE_SPEED_DE, ENGINE_SPEED_DE != 0)) {
    pbVar15 = (byte *)CONCAT11(FACTORY_TEST_MODE_2CF6,(char)uVar7);
    if (FACTORY_TEST_MODE_2CF6 == -0x5b) {
      bVar5 = 0;
      pbVar15 = &TBL_FACTTEST_SELECT_FC58;
      do {
        if (((MODE_FLAGS_53 & DAT_fc7a) == *pbVar15) &&
           ((SWITCH_INPUTS_55 & DAT_fc7b) == pbVar15[1])) break;
        pbVar15 = pbVar15 + 2;
        bVar5 = bVar5 + 1;
      } while (bVar5 < 0x11);
      uVar7 = (ushort)(byte)(bVar5 << 2);
      bVar3 = MCU_PORTD_1008;
      MCU_PORTD_1008 = bVar3 & 0xfd ^ (&TBL_FACTTEST_OUTPUTS_FC7C)[uVar7];
      bVar3 = MCU_PORT_1002;
      MCU_PORT_1002 = (bVar3 & 0xaf | 0x2c) ^ (&UNK_fc7d)[uVar7];
      bVar3 = MCU_PORT_1033_PWMPINS_MUXSEL;
      MCU_PORT_1033_PWMPINS_MUXSEL = (bVar3 & 0xf7 | 7) ^ (&UNK_fc7e)[uVar7];
      bVar3 = PIA_PORTB_DDRB;
      PIA_PORTB_DDRB = (bVar3 | 0x3d) ^ *(byte *)(uVar7 - 0x381);
      bVar5 = bVar5 * '\x02';
      puVar9 = *(ushort **)(&TBL_FACTTEST_VALUES_FCC4 + bVar5);
      if ((((bVar5 == 0) || (bVar5 == 2)) || (bVar5 == 4)) || (bVar5 == 10)) {
        puVar9 = (ushort *)(*puVar9 >> 4);
      }
      else if (bVar5 == 0xe) {
        puVar9 = (ushort *)((ushort)*(byte *)puVar9 * 0x20);
      }
      else if (bVar5 == 0x1c) {
        uVar7 = CONCAT11(*(byte *)puVar9 << 1,*(byte *)puVar9 << 1) & 0x80ff;
        puVar9 = (ushort *)((ushort)(byte)((char)(uVar7 >> 8) + (char)uVar7 * '\x04') * 0x10);
      }
      else if (bVar5 == 0x1e) {
        puVar9 = (ushort *)((ushort)(*(byte *)puVar9 & 0xe0) * 0x10);
      }
      else if ((bVar5 != 0x20) && (bVar5 != 0x22)) {
        puVar9 = (ushort *)((ushort)*(byte *)puVar9 * 0x10);
      }
      _TMP_Y_SAVE_24 = (byte *)((short)puVar9 + 0x1db);
      pbVar15 = _TMP_Y_SAVE_24;
      if ((~ENGINE_STALL_IDLE_FLAGS_3D & 0x40) == 0) {
        bVar5 = HC11_TCTL1_1020;
        HC11_TCTL1_1020 = bVar5 & 0xfb;
        sVar8 = HC11_TCNT_100E;
        HC11_TOC4_101C = sVar8 + 6;
        sVar8 = HC11_TOC4_101C;
        pbVar15 = _TMP_Y_SAVE_24 + sVar8;
        bVar5 = HC11_TCTL1_1020;
        HC11_TCTL1_1020 = bVar5 | 4;
        HC11_TOC4_101C = pbVar15;
      }
    }
    return pbVar15;
  }
  RAM106e = 0;
  bVar5 = MCU_PORTD_1008;
  MCU_PORTD_1008 = bVar5 & 0xfd;
  if ((MODE_FLAGS_53 & 0x20) == 0) {
    sVar8 = 0;
    psVar14 = &ROM_CHECKSUM_START_8000;
    do {
      sVar8 = sVar8 + *psVar14;
      psVar14 = psVar14 + 1;
      if ((char)psVar14 == '\0') {
        bVar5 = PIA_PORTB_DDRB;
        if ((~bVar5 & 0x80) == 0) {
          bVar5 = PIA_PORTB_DDRB;
          PIA_PORTB_DDRB = bVar5 | 0x80;
        }
        else {
          bVar5 = PIA_PORTB_DDRB;
          PIA_PORTB_DDRB = bVar5 & 0x7f;
        }
      }
    } while (psVar14 != (short *)0x0);
    if (sVar8 == -0x55ab) {
      sVar8 = 0x55aa;
      do {
        psVar14 = (short *)0x0;
        do {
          *psVar14 = sVar8;
          psVar14 = psVar14 + 1;
          if ((char)psVar14 == '\0') {
            bVar5 = PIA_PORTB_DDRB;
            if ((~bVar5 & 0x80) == 0) {
              bVar5 = PIA_PORTB_DDRB;
              PIA_PORTB_DDRB = bVar5 | 0x80;
            }
            else {
              bVar5 = PIA_PORTB_DDRB;
              PIA_PORTB_DDRB = bVar5 & 0x7f;
            }
          }
        } while (psVar14 != (short *)0x200);
        pbVar15 = (byte *)0x0;
        do {
          bVar5 = (byte)((ushort)sVar8 >> 8);
          if ((bVar5 != *pbVar15) || ((byte)sVar8 != pbVar15[1])) {
            bVar5 = MCU_PORTD_1008;
            MCU_PORTD_1008 = bVar5 | 2;
            goto LAB_fb5d;
          }
          pbVar15 = pbVar15 + 2;
          if ((char)pbVar15 == '\0') {
            bVar3 = PIA_PORTB_DDRB;
            if ((~bVar3 & 0x80) == 0) {
              bVar3 = PIA_PORTB_DDRB;
              PIA_PORTB_DDRB = bVar3 | 0x80;
            }
            else {
              bVar3 = PIA_PORTB_DDRB;
              PIA_PORTB_DDRB = bVar3 & 0x7f;
            }
          }
        } while (pbVar15 != (byte *)0x200);
        bVar2 = -1 < sVar8;
        sVar8 = CONCAT11(~bVar5,~(byte)sVar8);
      } while (bVar2);
      sVar8 = 0x55aa;
      do {
        psVar14 = (short *)&SPARK_ADVANCE_TARGET_2C00;
        do {
          *psVar14 = sVar8;
          psVar14 = psVar14 + 1;
          if ((char)psVar14 == '\0') {
            bVar5 = PIA_PORTB_DDRB;
            if ((~bVar5 & 0x80) == 0) {
              bVar5 = PIA_PORTB_DDRB;
              PIA_PORTB_DDRB = bVar5 | 0x80;
            }
            else {
              bVar5 = PIA_PORTB_DDRB;
              PIA_PORTB_DDRB = bVar5 & 0x7f;
            }
          }
        } while (psVar14 != (short *)0x3000);
        pbVar15 = &SPARK_ADVANCE_TARGET_2C00;
        _TMP_Y_SAVE_24 = (byte *)0x3000;
        do {
          bVar5 = (byte)((ushort)sVar8 >> 8);
          if ((bVar5 != *pbVar15) || ((byte)sVar8 != pbVar15[1])) {
            RAM106e = 20000;
            goto LAB_fb5d;
          }
          pbVar15 = pbVar15 + 2;
          if ((char)pbVar15 == '\0') {
            bVar3 = PIA_PORTB_DDRB;
            if ((~bVar3 & 0x80) == 0) {
              bVar3 = PIA_PORTB_DDRB;
              PIA_PORTB_DDRB = bVar3 | 0x80;
            }
            else {
              bVar3 = PIA_PORTB_DDRB;
              PIA_PORTB_DDRB = bVar3 & 0x7f;
            }
          }
          _TMP_Y_SAVE_24 = pbVar15;
        } while (pbVar15 != (byte *)0x3000);
        bVar2 = -1 < sVar8;
        sVar8 = CONCAT11(~bVar5,~(byte)sVar8);
      } while (bVar2);
    }
    else {
      RAM106e = 20000;
      bVar5 = MCU_PORTD_1008;
      MCU_PORTD_1008 = bVar5 | 2;
    }
  }
  else if (SELFTEST_RESET_MARKER_2CF5 != -0x5b) {
    RAM106e = 20000;
  }
LAB_fb5d:
  sVar8 = 0;
  do {
    bVar5 = (char)((ushort)sVar8 >> 8) + 1;
    sVar8 = (ushort)bVar5 << 8;
    if (bVar5 == 0) {
      sVar8 = WATCHDOG_KICK_PIA_PB7();
    }
    bVar5 = MCU_PORT_1031;
  } while (((~bVar5 & 8) == 0) && (bVar5 = PIA_PORTA_DDRA, (~bVar5 & 1) != 0));
code_r0x8e5e:
  sVar16 = LoadStack(0x2eff);
  *(undefined2 *)(sVar16 + -2) = 0x8e64;
  INIT_1();
  *(undefined2 *)(sVar16 + -2) = 0x8e67;
  WATCHDOG_KICK_PIA_PB7();
  puVar11 = &DAT_0020;
  do {
    *puVar11 = 0;
    puVar11 = puVar11 + 1;
  } while (puVar11 != (undefined2 *)0x200);
  *(undefined2 *)(sVar16 + -2) = 0x8e85;
  WATCHDOG_KICK_PIA_PB7();
  uVar6 = 0;
  puVar11 = (undefined2 *)&SPARK_ADVANCE_TARGET_2C00;
  do {
    *puVar11 = uVar6;
    _TMP_Y_SAVE_24 = (byte *)puVar11;
    if (((char)puVar11 == '\0') && (((ushort)puVar11 & 0x100) != 0)) {
      *(undefined2 *)(sVar16 + -2) = 0x8e9d;
      WATCHDOG_KICK_PIA_PB7();
    }
    puVar11 = (undefined2 *)((short)_TMP_Y_SAVE_24 + 2);
  } while (puVar11 != (undefined2 *)0x3000);
  SELFTEST_RESET_MARKER_2CF5 = 0;
  if (_KAM_MAGIC_5AA5_0000 == -0x55ab) {
    pcVar12 = (char *)0x0;
    do {
      if ((*pcVar12 != -0x56) || (pcVar12[1] != 'U')) goto LAB_8ece;
      pcVar12 = pcVar12 + 2;
    } while (pcVar12 < &DAT_0020);
    SELFTEST_RESET_MARKER_2CF5 = 0xa5;
  }
LAB_8ece:
  *(undefined2 *)(sVar16 + -2) = 0x8ed1;
  CHECK_KEEP_ALIVE_RAM_96A4();
  *(undefined2 *)(sVar16 + -2) = 0x8ed4;
  WATCHDOG_KICK_PIA_PB7();
  *(undefined2 *)(sVar16 + -2) = 0x8ed7;
  INIT_ADC_MUX_SCAN();
  *(undefined2 *)(sVar16 + -2) = 0x8eda;
  INIT_05();
  *(undefined2 *)(sVar16 + -2) = 0x8edd;
  UPDATE_TPS_9E4F();
  *(undefined2 *)(sVar16 + -2) = 0x8ee0;
  INIT_07();
  *(undefined2 *)(sVar16 + -2) = 0x8ee3;
  INIT_08();
  *(undefined2 *)(sVar16 + -2) = 0x8ee6;
  INIT_09();
  *(undefined2 *)(sVar16 + -2) = 0x8ee9;
  INIT_10_PURGE_INIT();
  *(undefined2 *)(sVar16 + -2) = 0x8eec;
  INIT_11_EGR_INIT();
  *(undefined2 *)(sVar16 + -2) = 0x8eef;
  INIT_12_AC_DIAG_INIT();
  *(undefined2 *)(sVar16 + -2) = 0x8ef2;
  INIT_13_ACTUATOR_CIRCUIT_TEST();
  *(undefined2 *)(sVar16 + -2) = 0x8ef5;
  WATCHDOG_KICK_PIA_PB7();
  MCU_TFLG1_1023 = 0xff;
  MCU_TFLG2_1025 = 0xff;
  do {
    sVar17 = LoadStack(0x2eff);
    MAIN_LOOP_ALIVE_CNT_8F = 0;
    *(undefined2 *)(sVar17 + -2) = 0x8f06;
    SERVICE_COP_AND_VERIFY_REGS_955A();
    *(undefined2 *)(sVar17 + -2) = 0x8f0c;
    CHECK_KEEP_ALIVE_RAM_96A4();
    if ((TASK_FLAGS_39 & 4) != 0) {
      TASK_FLAGS_39 = TASK_FLAGS_39 & 0xfb;
      *(undefined2 *)(sVar17 + -2) = 0x8f18;
      SELECT_SPARK_MODE_6F();
      *(undefined2 *)(sVar17 + -2) = 0x8f1b;
      CALC_DWELL_TIME_START_2C3F();
      *(undefined2 *)(sVar17 + -2) = 0x8f1e;
      CALC_SPARK_SURGE_RETARD_2C29();
      *(undefined2 *)(sVar17 + -2) = 0x8f21;
      CALC_IDLE_SPEED_SPARK_CORR_2C0F();
      *(undefined2 *)(sVar17 + -2) = 0x8f24;
      UPDATE_SHIFT_RETARD_2C0E();
      *(undefined2 *)(sVar17 + -2) = 0x8f27;
      CALC_SPARK_ACCEL_RETARD_2C11();
      *(undefined2 *)(sVar17 + -2) = 0x8f2a;
      UPDATE_FUELCUT_RECOVERY_RETARD_2C10();
      *(undefined2 *)(sVar17 + -2) = 0x8f2d;
      CALC_SPARK_ADVANCE_LIMIT_2C09();
      *(undefined2 *)(sVar17 + -2) = 0x8f30;
      CALC_SPARK_ADVANCE_TARGET_2C00();
    }
    if ((TASK_FLAGS_39 & 2) != 0) {
      TASK_FLAGS_39 = TASK_FLAGS_39 & 0xfd;
      *(undefined2 *)(sVar17 + -2) = 0x8f3c;
      CALC_DWELL_TIME_RUN_2C3F();
    }
    *(undefined2 *)(sVar17 + -2) = 0x8f40;
    DISPATCH_RTI_TIMED_TASKS_91EB();
    if ((TASK_FLAGS_39 & 0x80) != 0) {
      TASK_FLAGS_39 = TASK_FLAGS_39 & 0x7f;
      *(undefined2 *)(sVar17 + -2) = 0x8f4c;
      DECAY_AFTERSTART_ENRICH();
      *(undefined2 *)(sVar17 + -2) = 0x8f4f;
      DECAY_ISC_IDLE_ENTRY_REDUCTION_2C96();
      *(undefined2 *)(sVar17 + -2) = 0x8f52;
      DECAY_ACCEL_COLD_GAIN();
      *(undefined2 *)(sVar17 + -2) = 0x8f55;
      DECAY_EVENT_ENRICH();
    }
    if (((TASK_FLAGS_39 & 0x40) != 0) &&
       (TASK_FLAGS_39 = TASK_FLAGS_39 & 0xbf, (SYS_FLAGS_38 & 2) != 0)) {
      *(undefined2 *)(sVar17 + -2) = 0x8f66;
      UPDATE_RPM_THRESHOLD_FLAGS_43_47();
    }
    if ((TASK_FLAGS_39 & 0x20) != 0) {
      TASK_FLAGS_39 = TASK_FLAGS_39 & 0xdf;
      *(undefined2 *)(sVar17 + -2) = 0x8f73;
      CALC_ENGINE_SPEED_SCALE_FROM_PERIOD_A09E();
      *(undefined2 *)(sVar17 + -2) = 0x8f76;
      UPDATE_LOAD_FLAGS_A940();
      if ((~SYS_FLAGS_38 & 2) == 0) {
        *(undefined2 *)(sVar17 + -2) = 0x8f7d;
        UPDATE_RPM_THRESHOLD_FLAGS_43_47();
      }
    }
    bVar3 = 0xff;
    bVar5 = 0xff;
    SYS_FLAGS_38 = 0xff;
    if ((undefined *)0xe34 < ENGINE_PERIOD_CURRENT_E9) {
      if ((undefined *)0xfa0 < ENGINE_PERIOD_CURRENT_E9) {
        if ((undefined *)0x115c < ENGINE_PERIOD_CURRENT_E9) {
          if ((undefined *)0x1388 < ENGINE_PERIOD_CURRENT_E9) {
            if ((undefined *)0x1652 < ENGINE_PERIOD_CURRENT_E9) {
              if ((undefined *)0x1a0b < ENGINE_PERIOD_CURRENT_E9) {
                if ((undefined *)0x1f40 < ENGINE_PERIOD_CURRENT_E9) {
                  if (&UNK_2710 < ENGINE_PERIOD_CURRENT_E9) {
                    bVar3 = 0;
                  }
                  bVar3 = bVar3 & 0xfd;
                }
                bVar3 = bVar3 & 0xfb;
              }
              bVar3 = bVar3 & 0xf7;
            }
            bVar3 = bVar3 & 0xef;
          }
          bVar3 = bVar3 & 0xdf;
        }
        bVar5 = bVar3 & 0xbf;
      }
      SYS_FLAGS_38 = bVar5 & 0x7f;
    }
    *(undefined2 *)(sVar17 + -2) = 0x8fc1;
    DISPATCH_RTI_TIMED_TASKS_91EB();
    if ((TASK_FLAGS_39 & 8) != 0) {
      TASK_FLAGS_39 = TASK_FLAGS_39 & 0xf7;
      *(undefined2 *)(sVar17 + -2) = 0x8fcd;
      CALC_AIR_CHARGE_9BF7();
      *(undefined2 *)(sVar17 + -2) = 0x8fd0;
      CALC_ENGINE_LOAD_9C2E();
      *(undefined2 *)(sVar17 + -2) = 0x8fd3;
      UPDATE_LOAD_FLAG_4C04();
      if (FACTORY_TEST_MODE_2CF6 != -0x5b) {
        *(undefined2 *)(sVar17 + -2) = 0x8fdd;
        CALC_FINAL_INJ_PULSE_WIDTHS();
      }
      *(undefined2 *)(sVar17 + -2) = 0x8fe0;
      CALC_ACCEL_ENRICH();
      *(undefined2 *)(sVar17 + -2) = 0x8fe3;
      CALC_DECEL_ENLEAN();
      *(undefined2 *)(sVar17 + -2) = 0x8fe6;
      CALC_TOTAL_FUEL_CORRECTIONS();
    }
    if ((TOF_EVENT_FLAG_3A & 0x80) != 0) {
      TOF_EVENT_FLAG_3A = TOF_EVENT_FLAG_3A & 0x7f;
    }
    *(undefined2 *)(sVar17 + -2) = 0x8ff4;
    DISPATCH_RTI_TIMED_TASKS_91EB();
    uVar6 = HC11_TCNT_100E;
    bVar5 = (byte)((ushort)uVar6 >> 8) & 0xf0;
    if (bVar5 != TCNT_SLICE_LAST_85) {
      TCNT_SLICE_LAST_85 = bVar5;
      *(undefined2 *)(sVar17 + -2) = 0x9005;
      UPDATE_START_BLANKING_A449();
      *(undefined2 *)(sVar17 + -2) = 0x9008;
      UPDATE_REV_LIMIT_FLAGS_3F();
      *(undefined2 *)(sVar17 + -2) = 0x900b;
      UPDATE_LOAD_FLAGS_4C01_4C10();
      *(undefined2 *)(sVar17 + -2) = 0x900e;
      UPDATE_IGN_MODE_AND_SYNC_A0EF();
      *(undefined2 *)(sVar17 + -2) = 0x9011;
      UPDATE_TPS_9E4F();
      *(undefined2 *)(sVar17 + -2) = 0x9014;
      READ_DEBOUNCE_SWITCH_INPUTS();
      *(undefined2 *)(sVar17 + -2) = 0x9017;
      UPDATE_AFTER_START_TIMER_019E();
      *(undefined2 *)(sVar17 + -2) = 0x901a;
      UPDATE_IDLE_AND_SWITCH_STATE_FLAGS();
      *(undefined2 *)(sVar17 + -2) = 0x901d;
      LEARN_IDLE_TPS_9EA7();
      *(undefined2 *)(sVar17 + -2) = 0x9020;
      CALC_AIRFLOW_FROM_AFM_9AD7();
      *(undefined2 *)(sVar17 + -2) = 0x9023;
      UPDATE_CRANK_PULSE_METHOD_69B1();
      *(undefined2 *)(sVar17 + -2) = 0x9026;
      UPDATE_PRIME_PULSE_REQUEST();
      *(undefined2 *)(sVar17 + -2) = 0x9029;
      CALC_FUELCUT_RPM_THRESHOLD();
      *(undefined2 *)(sVar17 + -2) = 0x902c;
      ASYNC_INJ_TIPIN_PULSE();
      *(undefined2 *)(sVar17 + -2) = 0x902f;
      UPDATE_FUEL_MODE_67();
      *(undefined2 *)(sVar17 + -2) = 0x9032;
      ASYNC_INJ_PRIME_PULSE();
      *(undefined2 *)(sVar17 + -2) = 0x9035;
      UPDATE_BANK_FUEL_CUT_TEST();
      if ((ENGINE_FUEL_STATE_67 & 1) != 0) {
        *(undefined2 *)(sVar17 + -2) = 0x903c;
        CALC_INJ_DEAD_TIME();
      }
      *(undefined2 *)(sVar17 + -2) = 0x903f;
      DISPATCH_RTI_TIMED_TASKS_91EB();
      *(undefined2 *)(sVar17 + -2) = 0x9042;
      ASYNC_INJ_START_PRIME();
      *(undefined2 *)(sVar17 + -2) = 0x9045;
      ASYNC_INJ_ACCEL_PULSE();
      *(undefined2 *)(sVar17 + -2) = 0x9048;
      UPDATE_EVENT_ENRICH();
      *(undefined2 *)(sVar17 + -2) = 0x904b;
      UPDATE_LOAD_SWITCH_ENRICH();
      *(undefined2 *)(sVar17 + -2) = 0x904e;
      UPDATE_O2_FEEDBACK_ENABLE_FLAGS();
      *(undefined2 *)(sVar17 + -2) = 0x9051;
      CALC_O2_FB_CORR_BDF();
      *(undefined2 *)(sVar17 + -2) = 0x9054;
      UPDATE_O2_FEEDBACK_BANK2_158();
      *(undefined2 *)(sVar17 + -2) = 0x9057;
      UPDATE_O2_FB_HOLD();
      *(undefined2 *)(sVar17 + -2) = 0x905a;
      SET_O2_FB_RESTORE_TIMER_191();
      *(undefined2 *)(sVar17 + -2) = 0x905d;
      TRIGGER_SHIFT_RETARD_WINDOW_2C48();
      *(undefined2 *)(sVar17 + -2) = 0x9060;
      UPDATE_SURGE_RETARD_GAIN_2C1D();
      *(undefined2 *)(sVar17 + -2) = 0x9063;
      TRIGGER_ACCEL_RETARD_2C1E();
      *(undefined2 *)(sVar17 + -2) = 0x9066;
      ARM_VRIS_TIMER_F1D3();
      *(undefined2 *)(sVar17 + -2) = 0x9069;
      STORE_DTC_MEMORY_F56F();
      *(undefined2 *)(sVar17 + -2) = 0x906c;
      DISPATCH_RTI_TIMED_TASKS_91EB();
      cVar10 = HC11_TCNT_100E._0_1_;
      sVar8 = (ushort)(byte)(cVar10 - LOOP_TIME_TCNT_LAST_89) + LOOP_TIME_ACCU_8A;
      LOOP_TIME_COUNT_8C = LOOP_TIME_COUNT_8C + 1;
      LOOP_TIME_ACCU_8A = sVar8;
      if (7 < LOOP_TIME_COUNT_8C) {
        LOOP_TIME_COUNT_8C = 0;
        LOOP_TIME_ACCU_8A = 0;
        _LOOP_TIME_SUM8_8D = sVar8;
      }
      SCHED_TICK_COUNTER_86 = SCHED_TICK_COUNTER_86 + 1;
      uVar7 = (ushort)SCHED_TICK_COUNTER_86;
      pwVar13 = &SCHED_SLOT_TABLE_90A1;
      while (uVar4 = uVar7 & 1, uVar7 = uVar7 >> 1, uVar4 != 0) {
        pwVar13 = pwVar13 + 1;
      }
      pcVar1 = (code *)*pwVar13;
      LOOP_TIME_TCNT_LAST_89 = cVar10;
      *(undefined2 *)(sVar17 + -2) = 0x909b;
      (*pcVar1)();
      *(undefined2 *)(sVar17 + -2) = 0x909e;
      DISPATCH_RTI_TIMED_TASKS_91EB();
    }
  } while( true );
}


// ===== LIB_CLAMP_A_X0MAX_X1MIN @ fcec

/* A = clamp(A, min=X[1], max=X[0]) [confirmed] */

void LIB_CLAMP_A_X0MAX_X1MIN(void)

{
  return;
}


// ===== LIB_HYST_BAND_FLAG @ fcf9

/* Hysteresis band check of A against X[0]..X[1], sets/clears flag mask B in $30/$31, returns A=X[2]
   (no direct caller) [strong] */

void LIB_HYST_BAND_FLAG(byte param_1,byte param_2,byte *param_3)

{
  if ((param_1 < *param_3) || (param_3[1] < param_1)) {
    if ((param_2 & DAT_0031._0_1_) == 0) {
      DAT_0031._0_1_ = param_2 | DAT_0031._0_1_;
    }
    else {
      LIB_SCRATCH_30 = param_2 | LIB_SCRATCH_30;
    }
  }
  else {
    DAT_0031._1_1_ = ~param_2;
    LIB_SCRATCH_30 = (byte)DAT_0031 & LIB_SCRATCH_30;
    DAT_0031._0_1_ = (byte)DAT_0031 & DAT_0031._0_1_;
  }
  return;
}


// ===== LIB_HYST_THRESHOLD_BITS @ fd21

/* Loop over threshold pairs at X, compares $32, builds bit mask in $30; count in $31 [strong] */

void LIB_HYST_THRESHOLD_BITS(void)

{
  bool bVar1;
  char cVar2;
  
  do {
    LIB_SCRATCH_30 = LIB_SCRATCH_30 << 1;
    cVar2 = DAT_0031._0_1_ + -1;
    bVar1 = DAT_0031._0_1_ != '\0';
    DAT_0031._0_1_ = cVar2;
  } while (bVar1 && cVar2 != '\0');
  return;
}


// ===== LIB_HYST_THRESHOLD_BITS_ALT @ fd49

/* Alternate entry into LIB_HYST_THRESHOLD_BITS (no direct caller) [strong] */

void LIB_HYST_THRESHOLD_BITS_ALT(void)

{
  DAT_0031._0_1_ = 0;
  LIB_HYST_THRESHOLD_BITS();
  return;
}


// ===== LIB_MUL_X16_A8_SHR8 @ fd94

/* D = (X * A) >> 8 [confirmed] */

short LIB_MUL_X16_A8_SHR8(undefined2 param_1,ushort param_2)

{
  byte bVar1;
  undefined1 auStack_3 [2];
  byte bStack_1;
  
  bVar1 = (byte)((ushort)param_1 >> 8);
  _auStack_3 = CONCAT21(param_2,bVar1);
  return ((stack0xfffe >> 8) * (stack0xfffe & 0xff) >> 8) + (ushort)bVar1 * (param_2 >> 8);
}


// ===== LIB_MUL_X16_A8_24BIT @ fd9f

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* X:A = X * A (24-bit result, X = high 16 bits) [confirmed] */

undefined2 LIB_MUL_X16_A8_24BIT(ushort param_1,byte param_2)

{
  short sVar1;
  undefined1 uVar2;
  
  sVar1 = (param_1 >> 8) * (ushort)param_2;
  uVar2 = (undefined1)sVar1;
  _LIB_SCRATCH_30 = CONCAT11(uVar2,param_2);
  return CONCAT11(uVar2,(char)((ushort)sVar1 >> 8));
}


// ===== LIB_MUL_D16_X16 @ fdb1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* 16x16 multiply D*X, upper bits returned in X:A (scratch $30-$33) [strong] */

undefined2 LIB_MUL_D16_X16(ushort param_1,ushort param_2)

{
  short sVar1;
  undefined1 uVar2;
  
  _LIB_SCRATCH_30 = CONCAT22(param_1,param_2);
  sVar1 = (DAT_0031 >> 8) * (DAT_0031 & 0xff);
  _LIB_SCRATCH_30 = CONCAT22(param_1,sVar1);
  sVar1 = ((param_1 & 0xff) * (param_2 & 0xff) >> 8) + (param_1 >> 8) * (param_2 & 0xff) + sVar1;
  uVar2 = (undefined1)sVar1;
  _LIB_SCRATCH_30 = CONCAT13(uVar2,_DAT_0031);
  return CONCAT11(uVar2,(char)((ushort)sVar1 >> 8));
}


// ===== LIB_MUL_X_BY_FACTOR_SAT_A @ fdd9

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* X * correction factor in D (A biased by 0x80), saturates to 0xFFFF [strong] */

short LIB_MUL_X_BY_FACTOR_SAT_A(undefined2 param_1,ushort param_2)

{
  byte bVar1;
  byte bVar2;
  ushort uVar3;
  short sVar4;
  
  bVar2 = (byte)((ushort)param_1 >> 8);
  bVar1 = bVar2 + 0x80;
  unique0x1000000e = param_2;
  if (bVar2 < 0x80) {
    register0x0000 = param_2 >> 1;
  }
  _LIB_SCRATCH_30 = CONCAT11(bVar1,(char)param_2);
  uVar3 = ((ushort)bVar1 * (param_2 & 0xff) >> 8) + (ushort)bVar1 * (param_2 >> 8) >> 1;
  sVar4 = uVar3 + register0x0000;
  if (CARRY2(uVar3,register0x0000)) {
    sVar4 = -1;
  }
  return sVar4;
}


// ===== LIB_MUL_X_BY_FACTOR_SAT_B @ fdf9

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Variant of LIB_MUL_X_BY_FACTOR_SAT_A, saturates to 0xFFFF [strong] */

short LIB_MUL_X_BY_FACTOR_SAT_B(undefined2 param_1,ushort param_2)

{
  byte bVar1;
  byte bVar2;
  short sVar3;
  ushort uVar4;
  
  bVar2 = (byte)((ushort)param_1 >> 8);
  bVar1 = bVar2 + 0x80;
  unique0x1000000e = param_2;
  if (bVar2 < 0x80) {
    register0x0000 = 0;
  }
  _LIB_SCRATCH_30 = CONCAT11(bVar1,(char)param_2);
  uVar4 = ((ushort)bVar1 * (param_2 & 0xff) >> 8) + (ushort)bVar1 * (param_2 >> 8);
  sVar3 = uVar4 + register0x0000;
  if (CARRY2(uVar4,register0x0000)) {
    sVar3 = -1;
  }
  return sVar3;
}


// ===== LIB_DIV_X16_BY_A8 @ fe19

/* D = X / A (IDIV), 0 on divide by zero [confirmed] */

ushort LIB_DIV_X16_BY_A8(ushort param_1,ushort param_2)

{
  return param_2 / (param_1 >> 8);
}


// ===== LIB_AXIS_NORMALIZE @ fe23

/* Table header at X-3 = [max,min,scale]: A=(clamp(A)-min)*scale -> A=index, B=fraction [confirmed]
    */

short LIB_AXIS_NORMALIZE(undefined2 param_1,short param_2)

{
  byte bVar1;
  
  bVar1 = (byte)((ushort)param_1 >> 8);
  if (*(byte *)(param_2 + -3) < bVar1) {
    bVar1 = *(byte *)(param_2 + -3);
  }
  if (bVar1 < *(byte *)(param_2 + -2)) {
    bVar1 = *(byte *)(param_2 + -2);
  }
  return (ushort)(byte)(bVar1 - *(char *)(param_2 + -2)) * (ushort)*(byte *)(param_2 + -1);
}


// ===== LIB_TABLE1D_U8_NOINTERP @ fe3f

/* LIB_AXIS_NORMALIZE then A = X[index] (no direct caller) [confirmed] */

void LIB_TABLE1D_U8_NOINTERP(void)

{
  LIB_AXIS_NORMALIZE();
  return;
}


// ===== LIB_TABLE1D_U8_HDR @ fe47

/* LIB_AXIS_NORMALIZE then LIB_INTERP1D_U8 [confirmed] */

short LIB_TABLE1D_U8_HDR(short param_1)

{
  char cVar1;
  ushort uVar2;
  short sVar3;
  byte *pbVar4;
  
  uVar2 = LIB_AXIS_NORMALIZE();
  LIB_SCRATCH_30 = (char)uVar2;
  pbVar4 = (byte *)((uVar2 >> 8) + param_1);
  if (LIB_SCRATCH_30 == '\0') {
    sVar3 = (ushort)*pbVar4 << 8;
  }
  else {
    cVar1 = pbVar4[1] - *pbVar4;
    uVar2 = CONCAT11(cVar1,LIB_SCRATCH_30);
    if (pbVar4[1] < *pbVar4) {
      uVar2 = CONCAT11(-cVar1,-LIB_SCRATCH_30);
      pbVar4 = pbVar4 + 1;
    }
    sVar3 = (uVar2 >> 8) * (uVar2 & 0xff);
    sVar3 = CONCAT11((char)((ushort)sVar3 >> 8) + *pbVar4,(char)sVar3);
  }
  return sVar3;
}


// ===== LIB_INTERP1D_U8 @ fe4a

/* A=index, B=fraction/256, X=table: A = X[i] + (X[i+1]-X[i])*B/256 [confirmed] */

short LIB_INTERP1D_U8(ushort param_1,short param_2)

{
  char cVar1;
  ushort uVar2;
  short sVar3;
  byte *pbVar4;
  
  LIB_SCRATCH_30 = (char)param_1;
  pbVar4 = (byte *)((param_1 >> 8) + param_2);
  if (LIB_SCRATCH_30 == '\0') {
    sVar3 = (ushort)*pbVar4 << 8;
  }
  else {
    cVar1 = pbVar4[1] - *pbVar4;
    uVar2 = CONCAT11(cVar1,LIB_SCRATCH_30);
    if (pbVar4[1] < *pbVar4) {
      uVar2 = CONCAT11(-cVar1,-LIB_SCRATCH_30);
      pbVar4 = pbVar4 + 1;
    }
    sVar3 = (uVar2 >> 8) * (uVar2 & 0xff);
    sVar3 = CONCAT11((char)((ushort)sVar3 >> 8) + *pbVar4,(char)sVar3);
  }
  return sVar3;
}


// ===== LIB_INTERP1D_U8_STEP32 @ fe63

/* A clamped to 0xE0, axis step 0x20 (8 breakpoints), then LIB_INTERP1D_U8 [confirmed] */

void LIB_INTERP1D_U8_STEP32(undefined2 param_1)

{
  byte bVar1;
  
  bVar1 = (byte)((ushort)param_1 >> 8);
  if (0xe0 < bVar1) {
    bVar1 = 0xe0;
  }
  LIB_INTERP1D_U8((ushort)bVar1 * 8);
  return;
}


// ===== GET_DE_NORMALIZED @ fe6f

/* D = (clamp($00DE, 0x200..0x1C00) - 0x200) / 2 [confirmed] */

ushort GET_DE_NORMALIZED(void)

{
  ushort uVar1;
  ushort uVar2;
  
  uVar1 = ENGINE_SPEED_DE;
  if (0x1c00 < ENGINE_SPEED_DE) {
    uVar1 = 0x1c00;
  }
  uVar2 = uVar1 - 0x200;
  if (uVar1 < 0x200) {
    uVar2 = 0;
  }
  return uVar2 >> 1;
}


// ===== LIB_INTERP1D_U16_BY_COOLANT_B1 @ fe83

/* 16-bit table lookup over COOLANT_TEMP_B1 (clamped 0xE0, step 0x20) [confirmed] */

ushort LIB_INTERP1D_U16_BY_COOLANT_B1(short param_1)

{
  byte bVar4;
  undefined2 uVar1;
  short sVar2;
  ushort uVar3;
  ushort *puVar5;
  
  bVar4 = COOLANT_TEMP_B1;
  if (0xe0 < COOLANT_TEMP_B1) {
    bVar4 = 0xe0;
  }
  LIB_SCRATCH_30 = (char)((ushort)bVar4 << 3);
  puVar5 = (ushort *)((ushort)(byte)((char)(((ushort)bVar4 << 3) >> 8) << 1) + param_1);
  if (LIB_SCRATCH_30 == '\0') {
    uVar3 = *puVar5;
  }
  else {
    sVar2 = puVar5[1] - *puVar5;
    if (puVar5[1] < *puVar5) {
      uVar1 = LIB_MUL_X16_A8_SHR8(CONCAT11(LIB_SCRATCH_30,(char)puVar5),
                                  CONCAT11(-((char)-(char)sVar2 != '\0') -
                                           (char)((ushort)sVar2 >> 8),-(char)sVar2));
      sVar2 = CONCAT11(-((char)-(char)uVar1 != '\0') - (char)((ushort)uVar1 >> 8),-(char)uVar1);
    }
    else {
      sVar2 = LIB_MUL_X16_A8_SHR8(CONCAT11(LIB_SCRATCH_30,(char)puVar5),sVar2);
    }
    uVar3 = sVar2 + *puVar5;
  }
  return uVar3;
}


// ===== LIB_INTERP1D_U16 @ fe8f

/* A=index, B=fraction, X=table of words: D = X[i] + (X[i+1]-X[i])*B/256 [confirmed] */

ushort LIB_INTERP1D_U16(undefined2 param_1,short param_2)

{
  undefined2 uVar1;
  short sVar2;
  ushort uVar3;
  ushort *puVar4;
  
  LIB_SCRATCH_30 = (char)param_1;
  puVar4 = (ushort *)((ushort)(byte)((char)((ushort)param_1 >> 8) << 1) + param_2);
  if (LIB_SCRATCH_30 == '\0') {
    uVar3 = *puVar4;
  }
  else {
    sVar2 = puVar4[1] - *puVar4;
    if (puVar4[1] < *puVar4) {
      uVar1 = LIB_MUL_X16_A8_SHR8(CONCAT11(LIB_SCRATCH_30,(char)puVar4),
                                  CONCAT11(-((char)-(char)sVar2 != '\0') -
                                           (char)((ushort)sVar2 >> 8),-(char)sVar2));
      sVar2 = CONCAT11(-((char)-(char)uVar1 != '\0') - (char)((ushort)uVar1 >> 8),-(char)uVar1);
    }
    else {
      sVar2 = LIB_MUL_X16_A8_SHR8(CONCAT11(LIB_SCRATCH_30,(char)puVar4),sVar2);
    }
    uVar3 = sVar2 + *puVar4;
  }
  return uVar3;
}


// ===== LIB_FILTER16 @ febf

/* First-order filter/blend: if $30 != 0, D = D -/+ ((D - X[0]) * $30 / 256) [strong] */

ushort LIB_FILTER16(ushort param_1,ushort *param_2)

{
  short sVar1;
  undefined2 uVar2;
  
  if (LIB_SCRATCH_30 != '\0') {
    sVar1 = param_1 - *param_2;
    DAT_0031 = param_1;
    if (param_1 < *param_2) {
      sVar1 = LIB_MUL_X16_A8_SHR8(CONCAT11(LIB_SCRATCH_30,(char)param_2),
                                  CONCAT11(-((char)-(char)sVar1 != '\0') -
                                           (char)((ushort)sVar1 >> 8),-(char)sVar1));
    }
    else {
      uVar2 = LIB_MUL_X16_A8_SHR8(CONCAT11(LIB_SCRATCH_30,(char)param_2),sVar1);
      sVar1 = CONCAT11(-((char)-(char)uVar2 != '\0') - (char)((ushort)uVar2 >> 8),-(char)uVar2);
    }
    param_1 = sVar1 + DAT_0031;
  }
  return param_1;
}


// ===== LIB_INTERP2D_U8 @ fee3

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* 2D map bilinear interpolation (8-bit), X axis/Y axis indices in A/$30, table header before X
   [strong] */

short LIB_INTERP2D_U8(ushort param_1,short param_2)

{
  undefined1 uVar4;
  ushort uVar1;
  undefined2 uVar2;
  short sVar3;
  byte *pbVar5;
  short sVar6;
  
  pbVar5 = (byte *)(param_2 + -1);
  if (*(byte *)(param_2 + -2) <= (byte)(param_1 >> 8)) {
    param_1 = (ushort)*(byte *)(param_2 + -2) << 8;
  }
  if (*pbVar5 <= (byte)(_LIB_SCRATCH_30 >> 8)) {
    _LIB_SCRATCH_30 = (ushort)*pbVar5 << 8;
  }
  DAT_0033 = (undefined1)param_1;
  DAT_0034 = (ushort)(byte)(*pbVar5 + 1) * (param_1 >> 8) + param_2;
  DAT_0031._1_1_ = (undefined1)(_LIB_SCRATCH_30 >> 8);
  uVar4 = (undefined1)_LIB_SCRATCH_30;
  uVar1 = LIB_INTERP1D_U8((byte)(*pbVar5 + 1) + DAT_0034);
  sVar6 = DAT_0034;
  DAT_0034 = uVar1;
  _LIB_SCRATCH_30 = LIB_INTERP1D_U8(CONCAT11((undefined1)DAT_0031,uVar4));
  sVar3 = _LIB_SCRATCH_30 - DAT_0034;
  if (_LIB_SCRATCH_30 < DAT_0034 || sVar3 == 0) {
    sVar3 = LIB_MUL_X16_A8_SHR8(CONCAT11(DAT_0033,(char)sVar6),
                                CONCAT11(-((char)-(char)sVar3 != '\0') - (char)((ushort)sVar3 >> 8),
                                         -(char)sVar3));
  }
  else {
    uVar2 = LIB_MUL_X16_A8_SHR8(CONCAT11(DAT_0033,(char)sVar6),sVar3);
    sVar3 = CONCAT11(-((char)-(char)uVar2 != '\0') - (char)((ushort)uVar2 >> 8),-(char)uVar2);
  }
  return sVar3 + _LIB_SCRATCH_30;
}


// ===== LIB_STEP_LIMIT @ ff3e

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Step/rate limiter helper using flags in $30/$31 and limits at X[0]/X[1] [working] */

void LIB_STEP_LIMIT(char param_1)

{
  char cVar1;
  
  cVar1 = DAT_0031._0_1_;
  if (LIB_SCRATCH_30 == '\0') {
    if (DAT_0031._0_1_ == '\0') {
      return;
    }
    if ((char)(param_1 + -1) < '\0') {
      _LIB_SCRATCH_30 = (undefined1 *)0x100;
    }
    return;
  }
  _LIB_SCRATCH_30 = (undefined1 *)((ushort)_LIB_SCRATCH_30 & 0xff);
  if (cVar1 != '\0') {
    return;
  }
  if (-1 < (char)(param_1 + '\x01')) {
    _LIB_SCRATCH_30 = &LOAD_THR_RPM_0101;
  }
  return;
}


// ===== LIB_LSRD5_SAT8 @ ff78

/* D >>= 5, B = 0xFF if A != 0 [confirmed] */

ushort LIB_LSRD5_SAT8(ushort param_1)

{
  byte bVar1;
  ushort uVar2;
  
  uVar2 = param_1 >> 5;
  bVar1 = (byte)(param_1 >> 0xd);
  if (bVar1 != 0) {
    uVar2 = CONCAT11(bVar1,0xff);
  }
  return uVar2;
}


// ===== LIB_LSRD2_SAT8 @ ff7b

/* D >>= 2, B = 0xFF if A != 0 [confirmed] */

ushort LIB_LSRD2_SAT8(ushort param_1)

{
  byte bVar1;
  ushort uVar2;
  
  uVar2 = param_1 >> 2;
  bVar1 = (byte)(param_1 >> 10);
  if (bVar1 != 0) {
    uVar2 = CONCAT11(bVar1,0xff);
  }
  return uVar2;
}


// ===== LIB_LSRD5 @ ff85

/* D >>= 5 [confirmed] */

ushort LIB_LSRD5(ushort param_1)

{
  return param_1 >> 5;
}


// ===== LIB_LSRD3 @ ff87

/* D >>= 3 [confirmed] */

ushort LIB_LSRD3(ushort param_1)

{
  return param_1 >> 3;
}


// ===== LIB_ASRD7 @ ff8b

/* Signed D >>= 7 (no direct caller, entries inside chain) [confirmed] */

byte LIB_ASRD7(char param_1,byte param_2)

{
  return (byte)((byte)((byte)((byte)((byte)((byte)(param_2 >> 1 | param_1 << 7) >> 1 |
                                           (param_1 >> 1) << 7) >> 1 | (param_1 >> 2) << 7) >> 1 |
                             (param_1 >> 3) << 7) >> 1 | (param_1 >> 4) << 7) >> 1 |
               (param_1 >> 5) << 7) >> 1 | (param_1 >> 6) << 7;
}


// ===== LIB_ASLD3_SAT16 @ ff9a

/* D <<= 3 saturating to 0xFFFF [confirmed] */

short LIB_ASLD3_SAT16(short param_1)

{
  byte bVar1;
  
  if (((param_1 < 0) || (bVar1 = (byte)((ushort)param_1 >> 8), (bVar1 & 0x7f) >> 6 == 1)) ||
     (param_1 = param_1 << 3, (bVar1 & 0x3f) >> 5 != 0)) {
    param_1 = -1;
  }
  return param_1;
}


// ===== LIB_ASLD2_SAT16 @ ff9d

/* D <<= 2 saturating to 0xFFFF [confirmed] */

short LIB_ASLD2_SAT16(short param_1)

{
  short sVar1;
  
  if ((param_1 < 0) || (sVar1 = param_1 << 2, ((byte)((ushort)param_1 >> 8) & 0x7f) >> 6 != 0)) {
    sVar1 = -1;
  }
  return sVar1;
}


// ===== INC_EVENT_AGE_COUNTERS_2CF9 @ ffa7

/* Saturating increment of 3 age counters at $2CF9..$2CFB (interrupt-safe) [confirmed] */

void INC_EVENT_AGE_COUNTERS_2CF9(void)

{
  char cVar1;
  char cVar2;
  char *pcVar3;
  
  pcVar3 = &VSS_PULSE_AGE_2CF9;
  for (cVar1 = '\x03'; cVar1 != '\0'; cVar1 = cVar1 + -1) {
    cVar2 = *pcVar3 + '\x01';
    if (cVar2 == '\0') {
      cVar2 = *pcVar3;
    }
    *pcVar3 = cVar2;
    pcVar3 = pcVar3 + 1;
  }
  return;
}


