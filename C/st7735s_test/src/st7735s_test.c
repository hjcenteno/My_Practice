/*
    author: Henry Centeno
    description:
        This is to test if the logic of the st7735s cmd reader works as intended
*/

#include "lpuart_server/lpuart_server.h"

//print the bytes being read.
void st7735_cmd_handler(const uint8_t *data, uint8_t length){
    /*
        since the only thing the mcu will be transmitting are bytes, then 
        the only lenght that should be read in is should be just 1 byte
    */
    if(length != sizeof(uint8_t)){
        return;
    }

    //the data is just one byte, 
    printf("%#x\n", *data);
}

int main(void){
    int port = init_lpuart_server();
    if(port < 0){
        perror("open");
        return 1;
    }

    run_lpuart_server(port, st7735_cmd_handler);
    close_lpuart_server(port);
    
    return 0;
}