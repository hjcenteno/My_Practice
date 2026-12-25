/*
    author: Henry Centeno
    description:
        Debugger for the pwm_generator project in Embedded_Projects
*/

#include "lpuart_server/lpuart_server.h"
#include <string.h>

static struct{
    float freq;
    float dutyCycle;
}pwm_generator;

void pwmListener(const uint8_t *data, uint8_t length){
    if(length != sizeof(pwm_generator)){
        return;
    }

    memcpy(&pwm_generator, data, sizeof(pwm_generator));
    printf("##############################\n");
    printf("freq: %.02f\nDuty Cycle: %.02f\n", pwm_generator.freq, pwm_generator.dutyCycle);
    printf("##############################");
}

int main(void){
    int port = init_lpuart_server();
    if(port < 0){
        perror("open");
        return 1;
    }
    run_lpuart_server(port, pwmListener);
    close_lpuart_server(port);

    return 0;
}