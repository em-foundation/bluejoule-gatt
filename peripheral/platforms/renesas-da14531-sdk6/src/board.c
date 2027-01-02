#include "arch.h"
#include "gpio.h"
#include "user_periph_setup.h"

#if DEVELOPMENT_DEBUG
void GPIO_reservations(void)
{
    RESERVE_GPIO(SPI_EN, SPI_EN_PORT, SPI_EN_PIN, PID_SPI_EN);
}
#endif

void periph_init(void)
{
    patch_func();

    /* Keep the Pro kit's SPI flash deselected while the application runs. */
    GPIO_ConfigurePin(SPI_EN_PORT, SPI_EN_PIN, OUTPUT, PID_SPI_EN, true);
    GPIO_set_pad_latch_en(true);
}

