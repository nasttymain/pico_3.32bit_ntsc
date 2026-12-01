## pico 3.32bit NTSC
本リポジトリは、RP2040/2350 から、PIOと抵抗DACを用いてNTSCベースバンド信号を出力するプロジェクトです。
解像度360x240で、約50色のカラーグラフィックを表示できます。

## Gallery
![demo screen](docs/pico_cvbs_basic_demo.jpg)
*demo screen*

![demo screen](docs/pico_cvbs_font_demo.jpg)
*font demo screen*

![lorem ipsum in monochrome mode](docs/monochrome_mode_lorem.png)
*monochrome mode demo*

## Required Resources
* 1 x PIO Block. 1 x sm.
* 2 DMA Channels
* DMA IRQ 0
* Framebuffers consume 100KB of RAM
* $\rm{clk\_sys} must be $157.5 [\rm{MHz}]$
* 4 consecutive GPIO pins

## About Resistor DAC
* 750Ω to GP16
* 1500Ω (= 2 series of 750Ω) to GP17
* 750Ω to GP18
* 375Ω (= 2 parallels of 750Ω) to GP19

then tie all of them up and connect to the hot pin

connect RCA's GND pin just to Pico's GND

## Difference Between precise NTSC standard
* $f_{sc} = 3579545.\dot4\dot5 [\rm{Hz}]$
  * $\rm{clk\_ sys} = 157.5 [\rm{MHz}]$ . $f_{sc} = \rm{clk\_sys} / 44$
* ~~ $f_H = f_{sc} / 228 \approx 15.69976 [\rm{KHz}]$ ~~ now $f_H$ is $f_{sc} / 227.5$ , which is now correct ntsc signal!
* $f_v = f_H / 262.5 \approx 59.94 [\rm{Hz}]$ , which is also correct timing now.
* Signal levels
  * $-40[\rm{IRE}]$ corresponds to $0 [\rm{V}]$
