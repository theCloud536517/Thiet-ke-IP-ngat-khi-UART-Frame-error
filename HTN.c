#include <stdio.h>
#include "platform.h"
#include "xil_printf.h"
#include "xparameters.h"
#include "xintc.h"
#include "xil_exception.h"


#define INTC_DEVICE_ID          XPAR_INTC_0_DEVICE_ID

#define FRAME_ERROR_INTR_ID     0

XIntc Intc;
volatile int error_count = 0;

void FrameError_Handler(void *CallbackRef);
int SetupInterruptSystem(XIntc *IntcInstancePtr);

int main() {
    init_platform();

    print("--------------------------------------------------\n\r");
    print("   HE THONG PHAT HIEN LOI UART FRAME (ARTY A7)    \n\r");
    print("--------------------------------------------------\n\r");
    print("Trang thai: Dang khoi tao ngat...\n\r");

    int Status = SetupInterruptSystem(&Intc);
    if (Status != XST_SUCCESS) {
        print("THAT BAI: Khong the khoi tao Interrupt Controller.\n\r");
        return XST_FAILURE;
    }

    print("THANH CONG: He thong da san sang!\n\r");
    print("--------------------------------------------------\n\r");

    while (1) {

    }

    cleanup_platform();
    return 0;
}

void FrameError_Handler(void *CallbackRef) {
    error_count++;

    xil_printf("\r\n[ALERT!] Phat hien FRAME ERROR lan thu %d", error_count);
    xil_printf("\r\n         -> Ly do: Stop Bit sai (Logic 0) do sai Baudrate.");

    XIntc_Acknowledge(&Intc, FRAME_ERROR_INTR_ID);
}

int SetupInterruptSystem(XIntc *IntcInstancePtr) {
    int Status;
    Status = XIntc_Initialize(IntcInstancePtr, INTC_DEVICE_ID);
    if (Status != XST_SUCCESS) {
        return XST_FAILURE;
    }

    Status = XIntc_Connect(IntcInstancePtr, FRAME_ERROR_INTR_ID,
                           (XInterruptHandler)FrameError_Handler,
                           (void *)0);
    if (Status != XST_SUCCESS) {
        return XST_FAILURE;
    }

    Status = XIntc_Start(IntcInstancePtr, XIN_REAL_MODE);
    if (Status != XST_SUCCESS) {
        return XST_FAILURE;
    }

    XIntc_Enable(IntcInstancePtr, FRAME_ERROR_INTR_ID);

    Xil_ExceptionInit();
    Xil_ExceptionRegisterHandler(XIL_EXCEPTION_ID_INT,
                                 (Xil_ExceptionHandler)XIntc_InterruptHandler,
                                 IntcInstancePtr);
    Xil_ExceptionEnable();

    return XST_SUCCESS;
}
