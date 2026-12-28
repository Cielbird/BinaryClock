# Binary Clock

See the project [here](https://cielbird.github.io/projects/binary-clock/)

This project depends on the stm32-ws2812 drivers, which can be added with a simple `git clone` :

```sh
git clone https://github.com/lbthomsen/stm32-ws2812
```

Use a ST-Link V2 programmer, connecting it to the pins as follows:
```
- NRST -> RST
- SWD_DIO -> SWDIO
- SWD_CLK -> SWCLK
- GND -> GND
```

Use STM32CubeIDE and STM32CubeMX as needed to program the board. 
