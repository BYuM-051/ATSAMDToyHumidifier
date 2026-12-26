# FireBeetle Board-M0 · DFR0652 핀 MUX

**V1.0 회로도 · ATSAMD21G18A · 48핀 · DFRobot SAMD 0.0.5**

[보드 앞·뒷면](DFR0652-Pinout.png) · [전원 위치](DFR0652-Power-Pinout.png) · [회로도](DFR0652-Schematic-v1.0.pdf) · [MCU 원본 표 7-1](SAM-D21-DS40001882G.pdf#page=29)

## 터치 패드 후보

한 전극당 한 핀을 쓰는 **자기 정전용량 방식**은 PTC의 **Y 라인**을 쓴다. X 라인은 상호 정전용량 방식에서 구동 전극으로 사용한다. Y 번호는 Arduino 핀 번호나 ADC 채널 번호와 별개다.

| 우선순위 | 보드 핀 → MCU → PTC | 선택 조건 |
| --- | --- | --- |
| 우선 검토 | **A1 → PB08 → Y14**, **A5 → PB02 → Y8** | V1.0 회로도에서 별도 온보드 부하나 GDI 연결이 없다. |
| DAC 미사용 시 | A0 → PA02 → Y0 | 아날로그 출력과 동시 사용하지 않는다. |
| GDI 미사용 시 검토 | A3 → PA04 → Y2, A4 → PA05 → Y3, D9 → PA07 → Y5 | FPC에 병렬 배선돼 있다. 패드와 배선의 기생 용량을 실물에서 확인한다. |
| 기본 제외 | A2 → PB09 → Y15, AREF → PA03 → Y1 | 각각 배터리 측정용 분압기와 기준전압용 커패시터가 연결돼 있다. |
| 일반 헤더 미인출 | D8 → PA06 → Y4, PB03 → Y9 | D8은 내장 RGB LED 입력과 연결된다. PB03은 회로도상 외부 헤더로 나오지 않는다. |

## 보드 배선과 핀 번호

P1과 P3은 회로도 커넥터 번호이며 U5는 MCU 패키지의 물리 핀 번호다. Arduino 열은 설치된 코어의 `g_APinDescription` 인덱스다. **D0/D1과 RX/TX는 서로 다른 UART**다. X1/X2 실크는 GDI 사용자 연결용이며 PTC 채널 이름과 무관하다.

| 보드 | Arduino | 연결 | 포트 | U5 | PTC (B) | 공유 회로 |
| --- | --- | --- | --- | --- | --- | --- |
| D0/RX1 | 0 | P1-18 | PA11 | 16 | X3 | Serial1 RX |
| D1/TX1 | 1 | P1-17 | PA10 | 15 | X2 | Serial1 TX |
| D2 | 2 | P1-16 | PA08 | 13 | X0 | GDI INT · NMI |
| D3 | 3 | P1-15 | PA09 | 14 | X1 | GDI SDCS |
| D4 | 4 | 패드 | PA14 | 23 | — | K1 버튼 · R15 220Ω |
| D5 | 5 | P1-14 | PA15 | 24 | — | GDI CS |
| D6 | 6 | P1-13 | PA20 | 29 | X8 | GDI RES |
| D7 | 7 | P1-12 | PA21 | 30 | X9 | GDI DC |
| D8 | 8 | 내부 | PA06 | 11 | Y4 | LED4 내장 WS2812B DIN |
| D9 | 9 | P1-11 | PA07 | 12 | Y5 | GDI BLK |
| D10 | 10 | P3-14 | PA18 | 27 | X6 | GDI BUSY/TE |
| D11 | 11 | P3-13 | PA16 | 25 | X4 | — |
| D12 | 12 | P3-12 | PA19 | 28 | X7 | — |
| D13 | 13 | P3-11 | PA17 | 26 | X5 | LED3 · R12 |
| A0 | 24 | P3-10 | PA02 | 3 | Y0 | DAC 출력과 공유 |
| A1 | 25 | P3-9 | PB08 | 7 | Y14 | — |
| A2 | 26 | P3-8 | PB09 | 8 | Y15 | R5/R14 배터리 분압 |
| A3 | 27 | P3-7 | PA04 | 9 | Y2 | GDI TCS |
| A4 | 28 | P3-6 | PA05 | 10 | Y3 | GDI FCS |
| A5 | 29 | P3-5 | PB02 | 47 | Y8 | — |
| AREF | 15 | P1-3 | PA03 | 4 | Y1 | VREF · C13 100nF |
| SDA | 16 | P1-10 | PA22 | 31 | X10 | Wire · GDI · 10kΩ 풀업 |
| SCL | 17 | P1-9 | PA23 | 32 | X11 | Wire · GDI · 10kΩ 풀업 |
| MI/MISO | 18 | P1-8 | PA12 | 21 | — | SPI · U4 플래시 · GDI |
| MO/MOSI | 21 | P1-7 | PB10 | 19 | — | SPI · U4 플래시 · GDI |
| SCK | 20 | P1-6 | PB11 | 20 | — | SPI · U4 플래시 · GDI |
| RX | 36 | P3-3 | PB23 | 38 | — | Serial2 RX |
| TX | 35 | P3-4 | PB22 | 37 | — | Serial2 TX |
| CS | 32 | 내부 | PA28 | 41 | — | U4 플래시 CS |
| USB-DM | 33 | USB | PA24 | 33 | — | USB D− |
| USB-DP | 34 | USB | PA25 | 34 | — | USB D+ |
| PB03 | 30 | 미인출 | PB03 | 48 | Y9 | U5 핀 48 · 외부 헤더 없음 |

## 주변장치 선택 A–H

일반 GPIO는 `PMUXEN=0`이다. 주변장치는 `PMUXEN=1`과 해당 PMUX 값을 사용한다. A–H는 순서대로 0–7이며, **PTC는 B(1)** 다. 한 물리 핀에 표시된 기능은 대체 선택지다. 같은 B 안의 ADC·PTC·DAC 등은 해당 주변장치 설정까지 확인한다.

- `S3.0`은 SERCOM3/PAD[0], `TCC0.2`는 TCC0/WO[2], `INT6`은 EIC/EXTINT[6]이다. 같은 EXTINT 번호는 같은 인터럽트 채널을 공유한다.
- `ADC4`는 ADC/AIN[4]다. PTC 열도 B에 속한다. E/F는 MCU의 하드웨어 출력 경로이며 Arduino의 기본 PWM 지원 여부와 다를 수 있다.
- 48핀 하드웨어 I²C 가능 핀은 PA08/09, PA12/13, PA16/17, PA22/23이다. PA13은 헤더에 없고 PA12는 플래시와 공유한다. 기본 Wire는 PA22/23의 C 기능이다.
- PA30/31은 SWCLK/SWDIO, PA00/01은 32.768 kHz 크리스털에 연결된다. G18A는 TC3–5와 TCC0–2를 사용한다. 제품군 공통 표의 TC6·TC7·TCC3는 제외했다.

| 보드 | 포트 | A | B 아날로그 | B PTC | C | D | E | F | G | H |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| D0/RX1 | PA11 | INT11 | ADC19 | X3 | S0.3 | S2.3 | TCC1.1 | TCC0.3 | I2S_FS0 | GCLK5 |
| D1/TX1 | PA10 | INT10 | ADC18 | X2 | S0.2 | S2.2 | TCC1.0 | TCC0.2 | I2S_SCK0 | GCLK4 |
| D2 | PA08 | NMI | ADC16 | X0 | S0.0 | S2.0 | TCC0.0 | TCC1.2 | I2S_SD1 | — |
| D3 | PA09 | INT9 | ADC17 | X1 | S0.1 | S2.1 | TCC0.1 | TCC1.3 | I2S_MCK0 | — |
| D4 | PA14 | INT14 | — | — | S2.2 | S4.2 | TC3.0 | TCC0.4 | — | GCLK0 |
| D5 | PA15 | INT15 | — | — | S2.3 | S4.3 | TC3.1 | TCC0.5 | — | GCLK1 |
| D6 | PA20 | INT4 | — | X8 | S5.2 | S3.2 | — | TCC0.6 | I2S_SCK0 | GCLK4 |
| D7 | PA21 | INT5 | — | X9 | S5.3 | S3.3 | — | TCC0.7 | I2S_FS0 | GCLK5 |
| D8 | PA06 | INT6 | ADC6, AC2 | Y4 | — | S0.2 | TCC1.0 | — | — | — |
| D9 | PA07 | INT7 | ADC7, AC3 | Y5 | — | S0.3 | TCC1.1 | — | I2S_SD0 | — |
| D10 | PA18 | INT2 | — | X6 | S1.2 | S3.2 | TC3.0 | TCC0.2 | — | AC_CMP0 |
| D11 | PA16 | INT0 | — | X4 | S1.0 | S3.0 | TCC2.0 | TCC0.6 | — | GCLK2 |
| D12 | PA19 | INT3 | — | X7 | S1.3 | S3.3 | TC3.1 | TCC0.3 | I2S_SD0 | AC_CMP1 |
| D13 | PA17 | INT1 | — | X5 | S1.1 | S3.1 | TCC2.1 | TCC0.7 | — | GCLK3 |
| A0 | PA02 | INT2 | ADC0, DAC VOUT | Y0 | — | — | — | — | — | — |
| A1 | PB08 | INT8 | ADC2 | Y14 | — | S4.0 | TC4.0 | — | — | — |
| A2 | PB09 | INT9 | ADC3 | Y15 | — | S4.1 | TC4.1 | — | — | — |
| A3 | PA04 | INT4 | ADC4, AC0, ADC VREFB | Y2 | — | S0.0 | TCC0.0 | — | — | — |
| A4 | PA05 | INT5 | ADC5, AC1 | Y3 | — | S0.1 | TCC0.1 | — | — | — |
| A5 | PB02 | INT2 | ADC10 | Y8 | — | S5.0 | — | — | — | — |
| AREF | PA03 | INT3 | ADC1, ADC/DAC VREFA | Y1 | — | — | — | — | — | — |
| SDA | PA22 | INT6 | — | X10 | S3.0 | S5.0 | TC4.0 | TCC0.4 | — | GCLK6 |
| SCL | PA23 | INT7 | — | X11 | S3.1 | S5.1 | TC4.1 | TCC0.5 | USB_SOF_1KHZ | GCLK7 |
| MI/MISO | PA12 | INT12 | — | — | S2.0 | S4.0 | TCC2.0 | TCC0.6 | — | AC_CMP0 |
| MO/MOSI | PB10 | INT10 | — | — | — | S4.2 | TC5.0 | TCC0.4 | I2S_MCK1 | GCLK4 |
| SCK | PB11 | INT11 | — | — | — | S4.3 | TC5.1 | TCC0.5 | I2S_SCK1 | GCLK5 |
| RX | PB23 | INT7 | — | — | — | S5.3 | — | — | — | GCLK1 |
| TX | PB22 | INT6 | — | — | — | S5.2 | — | — | — | GCLK0 |
| CS | PA28 | INT8 | — | — | — | — | — | — | — | GCLK0 |
| USB-DM | PA24 | INT12 | — | — | S3.2 | S5.2 | TC5.0 | TCC1.2 | USB_DM | — |
| USB-DP | PA25 | INT13 | — | — | S3.3 | S5.3 | TC5.1 | TCC1.3 | USB_DP | — |
| PB03 | PB03 | INT3 | ADC11 | Y9 | — | S5.1 | — | — | — | — |

## 대조 자료

- [DFRobot DFR0652](https://wiki.dfrobot.com/dfr0652/) 및 V1.0 회로도 U5, P1–P3, R5/R14, LED3/LED4. P3-1은 회로도에 VUSB, 배치도에 VIN으로 표시된다. 전원 연결 전 실물 리비전을 확인한다.
- [Microchip DS40001882G](https://ww1.microchip.com/downloads/en/DeviceDoc/SAM-D21DA1-Family-Data-Sheet-DS40001882G.pdf#page=29) 표 2-1(p. 14), 표 7-1의 SAMD2xG 열과 각주(pp. 29–31), 표 7-5(p. 33), [PTC 동작 설명](https://developerhelp.microchip.com/xwiki/bin/view/products/mcu-mpu/32bit-mcu/sam/samd21-mcu-overview/peripherals/ptc-overview/).
- 프로젝트 SDK의 DFRobot SAMD 0.0.5 `variants/arduino_mzero/variant.cpp`, `variant.h` 및 CMSIS-Atmel 1.2.0 `samd21/include/pio/samd21g18a.h`. PTC 채널은 MCU 데이터시트로 보완했다.
- 이 표는 설계 검토용이다. 프로젝트의 GPIO 할당과 센서 보정은 아직 확정하지 않았다.
