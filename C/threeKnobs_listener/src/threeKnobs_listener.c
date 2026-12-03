/*
    author: Henry Centeno
    description:
        Listen to the knobs
*/

#include "lpuart_server/lpuart_server.h"

typedef struct pwm_t{
    uint32_t deltaTime;
    float freq;
    float dc;
}PWM_T;

void knob_handler(const uint8_t *data, uint8_t length){
    if(length != sizeof(PWM_T)){
        return;
    }

    PWM_T pwm;
    memcpy(&pwm, data, sizeof(pwm));

    printf("deltaTime: %d\n", pwm.deltaTime);
    printf("Freq: %.02f\n", pwm.freq);
    printf("DC: %.02f\n", pwm.dc);
}

int main(void){
    int port = init_lpuart_server();
    if(port < 0){
        perror("open");
        return 1;
    }

    run_lpuart_server(port, knob_handler);
    close_lpuart_server(port);

    return 0;
}
