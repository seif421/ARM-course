#include "NVIC.h"
#include "tm4c123gh6pm_registers.h"


/* Function to enable an IRQ */


void NVIC_EnableIRQ(NVIC_IRQType IRQ_Num) {
    if (IRQ_Num <= 31) {
        NVIC_EN0_REG = (1 << IRQ_Num);
    }
    else if (IRQ_Num <= 63) {
        NVIC_EN1_REG = (1 << (IRQ_Num - 32));
    }
    /* Add more ranges if needed for your microcontroller */
}

/* Function to disable an IRQ */
void NVIC_DisableIRQ(NVIC_IRQType IRQ_Num) {
    if (IRQ_Num <= 31) {
        NVIC_DIS0_REG = (1 << IRQ_Num);
    }
    else if (IRQ_Num <= 63) {
        NVIC_DIS1_REG = (1 << (IRQ_Num - 32));
    }
}

//remove the (//) from the function in test 2




void NVIC_SetPriorityIRQ(NVIC_IRQType IRQ_Num, NVIC_IRQPriorityType IRQ_Priority) {
    uint8 reg_num = IRQ_Num / 4;
    uint8 byte_offset = (IRQ_Num % 4) * 8 + 5;  // Priority bits are [7:5] of each byte

    volatile uint32* pri_reg = &NVIC_PRI0_REG + reg_num;
    *pri_reg = (*pri_reg & ~(0x7 << byte_offset)) | ((IRQ_Priority & 0x7) << byte_offset);
}

/* Function to enable a system exception */


/* Function to set priority for a system exception */
void NVIC_SetPriorityException(NVIC_ExceptionType Exception_Num,
                              NVIC_ExceptionPriorityType Exception_Priority) {
    uint32 priority = (Exception_Priority & 0x7) << 5;  // Priority uses bits [7:5]

    switch(Exception_Num) {
        case EXCEPTION_MEM_FAULT_TYPE:
            NVIC_SYSTEM_PRI1_REG = (NVIC_SYSTEM_PRI1_REG & ~MEM_FAULT_PRIORITY_MASK) |
                                  (priority << MEM_FAULT_PRIORITY_BITS_POS);
            break;
        case EXCEPTION_BUS_FAULT_TYPE:
            NVIC_SYSTEM_PRI1_REG = (NVIC_SYSTEM_PRI1_REG & ~BUS_FAULT_PRIORITY_MASK) |
                                  (priority << BUS_FAULT_PRIORITY_BITS_POS);
            break;
        case EXCEPTION_USAGE_FAULT_TYPE:
            NVIC_SYSTEM_PRI1_REG = (NVIC_SYSTEM_PRI1_REG & ~USAGE_FAULT_PRIORITY_MASK) |
                                  (priority << USAGE_FAULT_PRIORITY_BITS_POS);
            break;
        case EXCEPTION_SVC_TYPE:
            NVIC_SYSTEM_PRI2_REG = (NVIC_SYSTEM_PRI2_REG & ~SVC_PRIORITY_MASK) |
                                  (priority << SVC_PRIORITY_BITS_POS);
            break;
        case EXCEPTION_DEBUG_MONITOR_TYPE:
            NVIC_SYSTEM_PRI1_REG = (NVIC_SYSTEM_PRI1_REG & ~DEBUG_MONITOR_PRIORITY_MASK) |
                                  (priority << DEBUG_MONITOR_PRIORITY_BITS_POS);
            break;
        case EXCEPTION_PEND_SV_TYPE:
            NVIC_SYSTEM_PRI3_REG = (NVIC_SYSTEM_PRI3_REG & ~PENDSV_PRIORITY_MASK) |
                                  (priority << PENDSV_PRIORITY_BITS_POS);
            break;
        case EXCEPTION_SYSTICK_TYPE:
            NVIC_SYSTEM_PRI3_REG = (NVIC_SYSTEM_PRI3_REG & ~SYSTICK_PRIORITY_MASK) |
                                  (priority << SYSTICK_PRIORITY_BITS_POS);
            break;
        default:
            /* Reset, NMI and HardFault have fixed priorities */
            break;
    }
}

void NVIC_EnableException(NVIC_ExceptionType Exception_Num) {
    switch(Exception_Num) {
        case EXCEPTION_MEM_FAULT_TYPE:
            NVIC_SYSTEM_SYSHNDCTRL |= MEM_FAULT_ENABLE_MASK;
            break;
        case EXCEPTION_BUS_FAULT_TYPE:
            NVIC_SYSTEM_SYSHNDCTRL |= BUS_FAULT_ENABLE_MASK;
            break;
        case EXCEPTION_USAGE_FAULT_TYPE:
            NVIC_SYSTEM_SYSHNDCTRL |= USAGE_FAULT_ENABLE_MASK;
            break;
        default:
            /* Other exceptions are always enabled */
            break;
    }
}

void NVIC_DisableException(NVIC_ExceptionType Exception_Num) {
    switch(Exception_Num) {
        case EXCEPTION_MEM_FAULT_TYPE:
            NVIC_SYSTEM_SYSHNDCTRL &= ~MEM_FAULT_ENABLE_MASK;
            break;
        case EXCEPTION_BUS_FAULT_TYPE:
            NVIC_SYSTEM_SYSHNDCTRL &= ~BUS_FAULT_ENABLE_MASK;
            break;
        case EXCEPTION_USAGE_FAULT_TYPE:
            NVIC_SYSTEM_SYSHNDCTRL &= ~USAGE_FAULT_ENABLE_MASK;
            break;
        default:
            /* Other exceptions cannot be disabled */
            break;
    }
}
