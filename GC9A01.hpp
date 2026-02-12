/***************************************************

  Adapted for pico/pico_w from:

  STM32 Support added by Jaret Burkett at OSHlab.com

  This is our library for the Adafruit  ILI9488 Breakout and Shield
  ----> http://www.adafruit.com/products/1651

  Check out the links above for our tutorials and wiring diagrams
  These displays use SPI to communicate, 4 or 5 pins are required to
  interface (RST is optional)
  Adafruit invests time and resources providing this open source code,
  please support Adafruit and open-source hardware by purchasing
  products from Adafruit!

  Written by Limor Fried/Ladyada for Adafruit Industries.
  MIT license, all text above must be included in any redistribution
 ****************************************************/

#ifndef _GC9A01H_
#define _GC9A01H_

#include "stdlib.h"
#include "stdio.h"
#include "hardware/spi.h"
#include "ch1115/ER_OLEDM1_CH1115_graphics.hpp"

// #define GC9A01_TFTWIDTH 320
// #define GC9A01_TFTHEIGHT 480

// #define GC9A01_NOP 0x00
// #define GC9A01_SWRESET 0x01
// #define GC9A01_RDDID 0x04
// #define GC9A01_RDDST 0x09

// #define GC9A01_SLPIN 0x10
// #define GC9A01_SLPOUT 0x11
// #define GC9A01_PTLON 0x12
// #define GC9A01_NORON 0x13

// #define GC9A01_RDMODE 0x0A
// #define GC9A01_RDMADCTL 0x0B
// #define GC9A01_RDPIXFMT 0x0C
// #define GC9A01_RDIMGFMT 0x0D
// #define GC9A01_RDSELFDIAG 0x0F

// #define GC9A01_INVOFF 0x20
// #define GC9A01_INVON 0x21
// #define GC9A01_GAMMASET 0x26
// #define GC9A01_DISPOFF 0x28
// #define GC9A01_DISPON 0x29

// #define GC9A01_CASET 0x2A
// #define GC9A01_PASET 0x2B
// #define GC9A01_RAMWR 0x2C
// #define GC9A01_RAMRD 0x2E

// #define GC9A01_PTLAR 0x30
// #define GC9A01_VSCRDEF 0x33
// #define GC9A01_MADCTL 0x36
// #define GC9A01_VSCRSADD 0x37
// #define GC9A01_PIXFMT 0x3A

// #define GC9A01_IFMODE 0xB0

// #define GC9A01_FRMCTR1 0xB1
// #define GC9A01_FRMCTR2 0xB2
// #define GC9A01_FRMCTR3 0xB3
// #define GC9A01_INVCTR 0xB4
// #define GC9A01_DFUNCTR 0xB6

// #define GC9A01_PWCTR1 0xC0
// #define GC9A01_PWCTR2 0xC1
// #define GC9A01_PWCTR3 0xC2
// #define GC9A01_PWCTR4 0xC3
// #define GC9A01_PWCTR5 0xC4
// #define GC9A01_VMCTR1 0xC5
// #define GC9A01_VMCTR2 0xC7

// #define GC9A01_RDID1 0xDA
// #define GC9A01_RDID2 0xDB
// #define GC9A01_RDID3 0xDC
// #define GC9A01_RDID4 0xDD

// #define GC9A01_GMCTRP1 0xE0
// #define GC9A01_GMCTRN1 0xE1

// #define GC9A01_SETIMAGE 0xE9

// #define GC9A01_ADJUST_CONTROL_3  0xF7
// /*
// #define GC9A01_PWCTR6  0xFC

// */

// // Color definitions
// #define GC9A01_BLACK 0x0000       /*   0,   0,   0 */
// #define GC9A01_NAVY 0x000F        /*   0,   0, 128 */
// #define GC9A01_DARKGREEN 0x03E0   /*   0, 128,   0 */
// #define GC9A01_DARKCYAN 0x03EF    /*   0, 128, 128 */
// #define GC9A01_MAROON 0x7800      /* 128,   0,   0 */
// #define GC9A01_PURPLE 0x780F      /* 128,   0, 128 */
// #define GC9A01_OLIVE 0x7BE0       /* 128, 128,   0 */
// #define GC9A01_LIGHTGREY 0xC618   /* 192, 192, 192 */
// #define GC9A01_DARKGREY 0x7BEF    /* 128, 128, 128 */
// #define GC9A01_BLUE 0x001F        /*   0,   0, 255 */
// #define GC9A01_GREEN 0x07E0       /*   0, 255,   0 */
// #define GC9A01_CYAN 0x07FF        /*   0, 255, 255 */
// #define GC9A01_RED 0xF800         /* 255,   0,   0 */
// #define GC9A01_MAGENTA 0xF81F     /* 255,   0, 255 */
// #define GC9A01_YELLOW 0xFFE0      /* 255, 255,   0 */
// #define GC9A01_WHITE 0xFFFF       /* 255, 255, 255 */
// #define GC9A01_ORANGE 0xFD20      /* 255, 165,   0 */
// #define GC9A01_GREENYELLOW 0xAFE5 /* 173, 255,  47 */
// #define GC9A01_PINK 0xF81F



#define GC9A01A_TFTWIDTH 240  ///< Display width in pixels
#define GC9A01A_TFTHEIGHT 240 ///< Display height in pixels

#define GC9A01A_SWRESET 0x01   ///< Software Reset (maybe, not documented)
#define GC9A01A_RDDID 0x04     ///< Read display identification information
#define GC9A01A_RDDST 0x09     ///< Read Display Status
#define GC9A01A_SLPIN 0x10     ///< Enter Sleep Mode
#define GC9A01A_SLPOUT 0x11    ///< Sleep Out
#define GC9A01A_PTLON 0x12     ///< Partial Mode ON
#define GC9A01A_NORON 0x13     ///< Normal Display Mode ON
#define GC9A01A_INVOFF 0x20    ///< Display Inversion OFF
#define GC9A01A_INVON 0x21     ///< Display Inversion ON
#define GC9A01A_DISPOFF 0x28   ///< Display OFF
#define GC9A01A_DISPON 0x29    ///< Display ON
#define GC9A01A_CASET 0x2A     ///< Column Address Set
#define GC9A01A_RASET 0x2B     ///< Row Address Set
#define GC9A01A_RAMWR 0x2C     ///< Memory Write
#define GC9A01A_PTLAR 0x30     ///< Partial Area
#define GC9A01A_VSCRDEF 0x33   ///< Vertical Scrolling Definition
#define GC9A01A_TEOFF 0x34     ///< Tearing Effect Line OFF
#define GC9A01A_TEON 0x35      ///< Tearing Effect Line ON
#define GC9A01A_MADCTL 0x36    ///< Memory Access Control
#define GC9A01A_VSCRSADD 0x37  ///< Vertical Scrolling Start Address
#define GC9A01A_IDLEOFF 0x38   ///< Idle mode OFF
#define GC9A01A_IDLEON 0x39    ///< Idle mode ON
#define GC9A01A_COLMOD 0x3A    ///< Pixel Format Set
#define GC9A01A_CONTINUE 0x3C  ///< Write Memory Continue
#define GC9A01A_TEARSET 0x44   ///< Set Tear Scanline
#define GC9A01A_GETLINE 0x45   ///< Get Scanline
#define GC9A01A_SETBRIGHT 0x51 ///< Write Display Brightness
#define GC9A01A_SETCTRL 0x53   ///< Write CTRL Display
#define GC9A01A1_POWER7 0xA7   ///< Power Control 7
#define GC9A01A_TEWC 0xBA      ///< Tearing effect width control
#define GC9A01A1_POWER1 0xC1   ///< Power Control 1
#define GC9A01A1_POWER2 0xC3   ///< Power Control 2
#define GC9A01A1_POWER3 0xC4   ///< Power Control 3
#define GC9A01A1_POWER4 0xC9   ///< Power Control 4
#define GC9A01A_RDID1 0xDA     ///< Read ID 1
#define GC9A01A_RDID2 0xDB     ///< Read ID 2
#define GC9A01A_RDID3 0xDC     ///< Read ID 3
#define GC9A01A_FRAMERATE 0xE8 ///< Frame rate control
#define GC9A01A_SPI2DATA 0xE9  ///< SPI 2DATA control
#define GC9A01A_INREGEN2 0xEF  ///< Inter register enable 2
#define GC9A01A_GAMMA1 0xF0    ///< Set gamma 1
#define GC9A01A_GAMMA2 0xF1    ///< Set gamma 2
#define GC9A01A_GAMMA3 0xF2    ///< Set gamma 3
#define GC9A01A_GAMMA4 0xF3    ///< Set gamma 4
#define GC9A01A_IFACE 0xF6     ///< Interface control
#define GC9A01A_INREGEN1 0xFE  ///< Inter register enable 1

// Color definitions
#define GC9A01A_BLACK 0x0000       ///<   0,   0,   0
#define GC9A01A_NAVY 0x000F        ///<   0,   0, 123
#define GC9A01A_DARKGREEN 0x03E0   ///<   0, 125,   0
#define GC9A01A_DARKCYAN 0x03EF    ///<   0, 125, 123
#define GC9A01A_MAROON 0x7800      ///< 123,   0,   0
#define GC9A01A_PURPLE 0x780F      ///< 123,   0, 123
#define GC9A01A_OLIVE 0x7BE0       ///< 123, 125,   0
#define GC9A01A_LIGHTGREY 0xC618   ///< 198, 195, 198
#define GC9A01A_DARKGREY 0x7BEF    ///< 123, 125, 123
#define GC9A01A_BLUE 0x001F        ///<   0,   0, 255
#define GC9A01A_GREEN 0x07E0       ///<   0, 255,   0
#define GC9A01A_CYAN 0x07FF        ///<   0, 255, 255
#define GC9A01A_RED 0xF800         ///< 255,   0,   0
#define GC9A01A_MAGENTA 0xF81F     ///< 255,   0, 255
#define GC9A01A_YELLOW 0xFFE0      ///< 255, 255,   0
#define GC9A01A_WHITE 0xFFFF       ///< 255, 255, 255
#define GC9A01A_ORANGE 0xFD20      ///< 255, 165,   0
#define GC9A01A_GREENYELLOW 0xAFE5 ///< 173, 255,  41
#define GC9A01A_PINK 0xFC18        ///< 255, 130, 198

//
// Colour palette index to work with the ERMCH1115_graphics class, which uses 8 but colour. This will
// map a set of up to 256 colour indexes to 16 colour values for ILI9844
//
// Static look up table in GC9A01.cpp - update this list and table to add new colours
//
#define GC9A01_BLACK_INDEX 0
#define GC9A01_NAVY_INDEX 1
#define GC9A01_DARKGREEN_INDEX 2
#define GC9A01_DARKCYAN_INDEX 3
#define GC9A01_MAROON_INDEX 4
#define GC9A01_PURPLE_INDEX 5
#define GC9A01_OLIVE_INDEX 6
#define GC9A01_LIGHTGREY_INDEX 7
#define GC9A01_DARKGREY_INDEX 8
#define GC9A01_BLUE_INDEX 9
#define GC9A01_GREEN_INDEX 10
#define GC9A01_CYAN_INDEX 11
#define GC9A01_RED_INDEX 12
#define GC9A01_MAGENTA_INDEX 13
#define GC9A01_YELLOW_INDEX 14
#define GC9A01_WHITE_INDEX 15
#define GC9A01_ORANGE_INDEX 16
#define GC9A01_GREENYELLOW_INDEX 17
#define GC9A01_PINK_INDEX 18


class GC9A01 : public ERMCH1115_graphics
{

public:
  GC9A01(spi_inst_t *spiinst, int8_t _CS, int8_t _DC, int8_t _MOSI, int8_t _SCLK,
          int8_t _RST, int8_t _MISO);

  void Clear () {fillScreen(0xFF);};
  void DisplayOn () {};
  void BacklightOn () {};

  void begin(void);
  void setAddrWindow(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1);
  void setScrollArea(uint16_t topFixedArea, uint16_t bottomFixedArea);
  void scrollOff();
  void dispOnOff(bool bOn);
  void scroll(uint16_t pixels);
  void pushColor(uint16_t color, bool isContinue);
  void pushColors(uint16_t *data, uint8_t len, bool first);
  void drawImage(const uint8_t *img, uint16_t x, uint16_t y, uint16_t w, uint16_t h);
  void drawImage(const uint8_t *img, uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint8_t zero_colour);

 // Draw a rectangle
  void drawRect(int16_t x, int16_t y,
								int16_t w, int16_t h,
								uint16_t color, uint8_t line_width);
  
  void fillScreen(uint16_t color);
  void drawPixel(int16_t x, int16_t y, uint16_t color);
  void drawFastVLine(int16_t x, int16_t y, int16_t h, uint16_t color, uint8_t line_width);
  void drawFastHLine(int16_t x, int16_t y, int16_t w, uint16_t color, uint8_t line_width);
  void fillRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color);
  void setRotation(uint8_t r);
  void invertDisplay(bool i);
  uint16_t color565(uint8_t r, uint8_t g, uint8_t b);

  void drawPixel(int16_t x, int16_t y, uint8_t color);

  /* These are not for current use, 8-bit protocol only! */
  uint8_t readdata(void);
  uint8_t readcommand8(uint8_t reg, uint8_t index = 0);
  /*
  uint16_t readcommand16(uint8_t);
  uint32_t readcommand32(uint8_t);
  void     dummyclock(void);
  */

  void writecommand(uint8_t c);
  void write16BitColor(uint16_t color);
  void write8BitColor(uint8_t color);
  void writedata(uint8_t d);
  void writedata(const uint8_t * buff, unsigned int len);
  void commandList(uint8_t *addr);
  uint8_t spiread(void);

  unsigned int GetWidth () { return m_width;};
  unsigned int GetHeight () { return m_height;};

private:
  void spiwrite(uint8_t);
  void spiwrite(const uint8_t * buf, unsigned int len);

  spi_inst_t *m_spi_inst;
  uint8_t m_tabcolor;
  int8_t m_cs, m_dc, m_rst, m_mosi, m_miso, m_sclk;
  unsigned int m_height;
  unsigned int m_width;
  unsigned int m_rotation;
};
#endif
