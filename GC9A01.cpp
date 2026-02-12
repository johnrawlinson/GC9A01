/***************************************************
  STM32 Support added by Jaret Burkett at OSHlab.com

  This is our library for the Adafruit GC9A01 Breakout and Shield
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

// Use the 8 bit color mode - it's faster as there are two pixels per byte in the SPI interface
#define ILI9844_8COLOUR

#include <stdio.h>
#include "pico/stdlib.h"
#include "pico/binary_info.h"
#include "GC9A01.hpp"

#include <limits.h>
#include "hardware/spi.h"

// Color palette
static const uint16_t s_Colour_Palette[] = {
    GC9A01A_BLACK,
    GC9A01A_NAVY,
    GC9A01A_DARKGREEN,
    GC9A01A_DARKCYAN,
    GC9A01A_MAROON,
    GC9A01A_PURPLE,
    GC9A01A_OLIVE,
    GC9A01A_LIGHTGREY,
    GC9A01A_DARKGREY,
    GC9A01A_BLUE,
    GC9A01A_GREEN,
    GC9A01A_CYAN,
    GC9A01A_RED,
    GC9A01A_MAGENTA,
    GC9A01A_YELLOW,
    GC9A01A_WHITE,
    GC9A01A_ORANGE,
    GC9A01A_GREENYELLOW,
    GC9A01A_PINK};



/*
Bit 7 (MY): Row Address Order (Mirror Y)
Bit 6 (MX): Column Address Order (Mirror X)
Bit 5 (MV): Row/Column Exchange (Rotation)
Bit 4 (ML): Vertical Refresh Order
Bit 3 (RGB): RGB/BGR Color Order (0=RGB, 1=BGR)
Bit 2 (MH): Horizontal Refresh Order 
*/
#define MADCTL_MY 0x80  ///< Bottom to top
#define MADCTL_MX 0x40  ///< Right to left
#define MADCTL_MV 0x20  ///< Reverse Mode
#define MADCTL_ML 0x10  ///< LCD refresh Bottom to top
#define MADCTL_RGB 0x00 ///< Red-Green-Blue pixel order
#define MADCTL_BGR 0x08 ///< Blue-Green-Red pixel order
#define MADCTL_MH 0x04  ///< LCD refresh right to left

#define COLOR_MODE          0x3A
#define COLOR_MODE__12_BIT  0x03
#define COLOR_MODE__16_BIT  0x05
#define COLOR_MODE__18_BIT  0x06


GC9A01::GC9A01(spi_inst_t *spiinst, int8_t cs, int8_t dc, int8_t mosi,
                 int8_t sclk, int8_t rst, int8_t miso) : ERMCH1115_graphics (GC9A01A_TFTWIDTH, GC9A01A_TFTHEIGHT)
{
  m_spi_inst = spiinst;
  m_cs = cs;
  m_dc = dc;
  m_mosi = mosi;
  m_miso = miso;
  m_sclk = sclk;
  m_rst = rst;
  m_width = GC9A01A_TFTWIDTH;
  m_height = GC9A01A_TFTHEIGHT;

  if (m_rst > 0)
  {
    gpio_init(m_rst);
    gpio_set_dir(m_rst, true);
    gpio_pull_up(m_rst);
  }
  if (m_dc > 0)
  {
    gpio_init(m_dc);
    gpio_set_dir(m_dc, true);
    gpio_pull_up (m_dc);
  }

  uint br = spi_init(m_spi_inst, 100000000);
  printf("Data rate set to %d\n\r", br);
  gpio_set_function(m_mosi, GPIO_FUNC_SPI);
  gpio_set_function(m_sclk, GPIO_FUNC_SPI);
  gpio_set_function(m_miso, GPIO_FUNC_SPI);
  gpio_set_function(m_cs, GPIO_FUNC_SPI);

  gpio_put(m_rst, false);

  spi_set_format(m_spi_inst, 8, SPI_CPOL_0, SPI_CPHA_0, SPI_MSB_FIRST);
}

void GC9A01::spiwrite (const uint8_t * buf, unsigned int len)
{
  int w = spi_write_blocking(m_spi_inst, buf, len);
  if (w <= 0)
  {
    printf("spi_write_blocking returned %d", w);
  }
}

void GC9A01::spiwrite (uint8_t c)
{
  spiwrite(&c, 1);
}

void GC9A01::writecommand(uint8_t c)
{
  // DC high is data, low is command
  gpio_put(m_dc, false);
  spiwrite(c);
  gpio_put(m_dc, true);
  //printf("Write command %x\n", c);
}

void GC9A01::writedata(uint8_t c)
{
  gpio_put(m_dc, true);
  spiwrite(c);
  //printf("Write data %x\n", c);
}

void GC9A01::writedata(const uint8_t * buff, unsigned int len)
{
  gpio_put(m_dc, true);
  spiwrite (buff, len);
}

// Rather than a bazillion writecommand() and writedata() calls, screen
// initialization commands and arguments are organized in these tables
// stored in PROGMEM.  The table may look bulky, but that's mostly the
// formatting -- storage-wise this is hundreds of bytes more compact
// than the equivalent code.  Companion function follows.
#define DELAY 0x80

// Companion code to the above tables.  Reads and issues
// a series of LCD commands stored in PROGMEM byte array.
void GC9A01::commandList(uint8_t *addr)
{

}

void GC9A01::begin(void)
{

  // toggle RST low to reset
  if (m_rst > 0)
  {
    gpio_put(m_rst, true);
    sleep_ms(5);
    gpio_put(m_rst, false);
    sleep_ms(20);
    gpio_put(m_rst, true);
    sleep_ms(150);
  }

//
// Lifted directly from the Arduino example
//
    writecommand(0xEF);
    
    writecommand(0xEB);
    writedata(0x14);
    
    writecommand(0xFE);
    writecommand(0xEF);
    
    writecommand(0xEB);
    writedata(0x14);
    
    writecommand(0x84);
    writedata(0x40);
    
    writecommand(0x85);
    writedata(0xFF);
    
    writecommand(0x86);
    writedata(0xFF);
    
    writecommand(0x87);
    writedata(0xFF);
    
    writecommand(0x88);
    writedata(0x0A);
    
    writecommand(0x89);
    writedata(0x21);
    
    writecommand(0x8A);
    writedata(0x00);
    
    writecommand(0x8B);
    writedata(0x80);
    
    writecommand(0x8C);
    writedata(0x01);
    
    writecommand(0x8D);
    writedata(0x01);
    
    writecommand(0x8E);
    writedata(0xFF);
    
    writecommand(0x8F);
    writedata(0xFF);
    
    
    writecommand(0xB6);
    writedata(0x00);
    writedata(0x00);
    
    writecommand(0x36);
    
#if ORIENTATION == 0
    writedata(0x18);
#elif ORIENTATION == 1
    writedata(0x28);
#elif ORIENTATION == 2
    writedata(0x48);
#else
    writedata(0x88);
#endif
    
    writecommand(COLOR_MODE);
    writedata(COLOR_MODE__16_BIT);
    
    writecommand(0x90);
    writedata(0x08);
    writedata(0x08);
    writedata(0x08);
    writedata(0x08);
    
    writecommand(0xBD);
    writedata(0x06);
    
    writecommand(0xBC);
    writedata(0x00);
    
    writecommand(0xFF);
    writedata(0x60);
    writedata(0x01);
    writedata(0x04);
    
    writecommand(0xC3);
    writedata(0x13);
    writecommand(0xC4);
    writedata(0x13);
    
    writecommand(0xC9);
    writedata(0x22);
    
    writecommand(0xBE);
    writedata(0x11);
    
    writecommand(0xE1);
    writedata(0x10);
    writedata(0x0E);
    
    writecommand(0xDF);
    writedata(0x21);
    writedata(0x0c);
    writedata(0x02);
    
    writecommand(0xF0);
    writedata(0x45);
    writedata(0x09);
    writedata(0x08);
    writedata(0x08);
    writedata(0x26);
    writedata(0x2A);
    
    writecommand(0xF1);
    writedata(0x43);
    writedata(0x70);
    writedata(0x72);
    writedata(0x36);
    writedata(0x37);
    writedata(0x6F);
    
    writecommand(0xF2);
    writedata(0x45);
    writedata(0x09);
    writedata(0x08);
    writedata(0x08);
    writedata(0x26);
    writedata(0x2A);
    
    writecommand(0xF3);
    writedata(0x43);
    writedata(0x70);
    writedata(0x72);
    writedata(0x36);
    writedata(0x37);
    writedata(0x6F);
    
    writecommand(0xED);
    writedata(0x1B);
    writedata(0x0B);
    
    writecommand(0xAE);
    writedata(0x77);
    
    writecommand(0xCD);
    writedata(0x63);
    
    writecommand(0x70);
    writedata(0x07);
    writedata(0x07);
    writedata(0x04);
    writedata(0x0E);
    writedata(0x0F);
    writedata(0x09);
    writedata(0x07);
    writedata(0x08);
    writedata(0x03);
    
    writecommand(0xE8);
    writedata(0x34);
    
    writecommand(0x62);
    writedata(0x18);
    writedata(0x0D);
    writedata(0x71);
    writedata(0xED);
    writedata(0x70);
    writedata(0x70);
    writedata(0x18);
    writedata(0x0F);
    writedata(0x71);
    writedata(0xEF);
    writedata(0x70);
    writedata(0x70);
    
    writecommand(0x63);
    writedata(0x18);
    writedata(0x11);
    writedata(0x71);
    writedata(0xF1);
    writedata(0x70);
    writedata(0x70);
    writedata(0x18);
    writedata(0x13);
    writedata(0x71);
    writedata(0xF3);
    writedata(0x70);
    writedata(0x70);
    
    writecommand(0x64);
    writedata(0x28);
    writedata(0x29);
    writedata(0xF1);
    writedata(0x01);
    writedata(0xF1);
    writedata(0x00);
    writedata(0x07);
    
    writecommand(0x66);
    writedata(0x3C);
    writedata(0x00);
    writedata(0xCD);
    writedata(0x67);
    writedata(0x45);
    writedata(0x45);
    writedata(0x10);
    writedata(0x00);
    writedata(0x00);
    writedata(0x00);
    
    writecommand(0x67);
    writedata(0x00);
    writedata(0x3C);
    writedata(0x00);
    writedata(0x00);
    writedata(0x00);
    writedata(0x01);
    writedata(0x54);
    writedata(0x10);
    writedata(0x32);
    writedata(0x98);
    
    writecommand(0x74);
    writedata(0x10);
    writedata(0x85);
    writedata(0x80);
    writedata(0x00);
    writedata(0x00);
    writedata(0x4E);
    writedata(0x00);
    
    writecommand(0x98);
    writedata(0x3e);
    writedata(0x07);
    
    writecommand(0x35);
    writecommand(0x21);
    
    writecommand(0x11);
    sleep_ms(120);
    writecommand(0x29);
    sleep_ms(20);
}

void GC9A01::setScrollArea(uint16_t topFixedArea, uint16_t bottomFixedArea)
{
  writecommand(GC9A01A_VSCRDEF); // Vertical scroll definition
  writedata(topFixedArea >> 8);
  writedata(topFixedArea);
  writedata((m_height - topFixedArea - bottomFixedArea) >> 8);
  writedata(m_height - topFixedArea - bottomFixedArea);
  writedata(bottomFixedArea >> 8);
  writedata(bottomFixedArea);
}

void GC9A01::scroll(uint16_t pixels)
{
  writecommand(GC9A01A_VSCRSADD); // Vertical scrolling start address
  writedata(pixels >> 8);
  writedata(pixels);
}

void GC9A01::scrollOff()
{
  writecommand(GC9A01A_NORON);
}

void GC9A01::dispOnOff(bool bOn)
{
  if (bOn)
  {
    writecommand(GC9A01A_DISPON);
  }
  else
  {
    writecommand(GC9A01A_DISPOFF);
  }
}

void GC9A01::setAddrWindow(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1)
{

  writecommand(GC9A01A_CASET); // Column addr set
  writedata(x0 >> 8);
  writedata(x0 & 0xFF); // XSTART
  writedata(x1 >> 8);
  writedata(x1 & 0xFF); // XEND

  writecommand(GC9A01A_RASET); // Row addr set
  writedata(y0 >> 8);
  writedata(y0 & 0xff); // YSTART
  writedata((((y1-y0)*2)+y0) >> 8);
  writedata((((y1-y0)*2)+y0) & 0xff); // YEND

  //writecommand(GC9A01A_RAMWR); // write to RAM
}

void GC9A01::drawImage(const uint8_t *img, uint16_t x, uint16_t y, uint16_t w, uint16_t h)
{
  drawImage (img, x, y, w, h, 0xff);
}

void GC9A01::drawImage(const uint8_t *img, uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint8_t zero_colour)
{

  // rudimentary clipping (drawChar w/big text requires this)
  if ((x >= m_width) || (y >= m_height))
    return;
  if ((x + w - 1) >= m_width)
    w = m_width - x;
  if ((y + h - 1) >= m_height)
    h = m_height - y;

  setAddrWindow(x, y, x + w - 1, y + h - 1);

  // uint8_t hi = color >> 8, lo = color;

  gpio_put(m_dc, true);
  uint8_t linebuff[w + 1];
  uint8_t pixels = w * h;
  // uint16_t count = 0;
  uint32_t count = 0;
  writecommand(GC9A01A_RAMWR);
  for (uint16_t i = 0; i < h; i++)
  {
    uint16_t pixcount = 0;
    for (uint16_t o = 0; o < w; o++)
    {
      uint8_t color_index = img[count];
      count++;

      if (color_index == zero_colour)
      {
        write16BitColor(GC9A01A_WHITE);
      }
      else
      {
        write16BitColor(GC9A01A_BLACK);
      }

      pixcount++;
    } // for row
  } // for col

}

void GC9A01::pushColor(uint16_t color, bool isContinue)
{
  gpio_put(m_dc, false);

  // spiwrite(color >> 8);
  // spiwrite(color);
  // spiwrite(0); // added for 24 bit
  if (isContinue)
  {
    //writecommand(GC9A01A_CONTINUE);
  }
  else
  {
    writecommand(GC9A01A_RAMWR);
  }
  write16BitColor(color);
}

void GC9A01::pushColors(uint16_t *data, uint8_t len, bool first)
{
  uint16_t color;
  uint8_t lencount = len;

  if (first == true)
  { // Issue GRAM write command only on first call
    gpio_put(m_dc, true);
  }
  bool isContinue = false;
  while (lencount--)
  {
    color = *data++;
    pushColor(color, isContinue);
    isContinue = true;
  }
}

void GC9A01::write16BitColor(uint16_t color)
{
  gpio_put(m_dc, true);
  spiwrite((color >> 8) & 0xff);
  spiwrite(color & 0xff);
}

void GC9A01::write8BitColor(uint8_t color)
{
  writedata(color);
}

void  GC9A01::drawPixel(int16_t x, int16_t y, uint16_t color)
{

  if ((x < 0) || (x >= m_width) || (y < 0) || (y >= m_height))
    return;

  setAddrWindow(x, y, x + 1, y + 1);

  pushColor(color, false);

}

void  GC9A01::drawPixel(int16_t x, int16_t y, uint8_t color)
{
  //
  // This is the virtual override for ERMCH1115_graphics that uses an 8 bit value for colour
  // We'll map this to a 16bit value in a palette for this GC9A01 class
  //

  if (color < (sizeof(s_Colour_Palette) / sizeof(uint16_t)))
  {
    uint16_t sixteenbitcolour = s_Colour_Palette[color];
    drawPixel (x, y, sixteenbitcolour);
  }
}

// Draw a rectangle
void GC9A01::drawRect(int16_t x, int16_t y,
								int16_t w, int16_t h,
								uint16_t color, uint8_t line_width) 
{
	drawFastHLine(x, y, w, color, line_width);
	drawFastHLine(x, y+h-1, w, color, line_width);
	drawFastVLine(x, y, h, color, line_width);
	drawFastVLine(x+w-1, y, h, color, line_width);
}

void GC9A01::drawFastVLine(int16_t x, int16_t y, int16_t h, uint16_t color, uint8_t line_width)
{

  // Rudimentary clipping
  if ((x >= m_width) || (y >= m_height))
    return;

  if ((y + h - 1) >= m_height)
    h = m_height - y;

  setAddrWindow(x, y, x + line_width - 1, y + h - 1);
  gpio_put(m_dc, true);

  uint16_t index = h;

#ifdef ILI9844_8COLOUR
  index = index * line_width/2;
#else
  index = index * line_width;
#endif

  while (index--)
  {
    // spiwrite(hi);
    // spiwrite(lo);
    // spiwrite(0); // added for 24 bit
#ifdef ILI9844_8COLOUR
    write8BitColor(color);
#else
    write16BitColor(color);
#endif
  }
}

void GC9A01::drawFastHLine(int16_t x, int16_t y, int16_t w,
                            uint16_t color, uint8_t line_width)
{

  // Rudimentary clipping
  if ((x >= m_width) || (y >= m_height))
    return;
  if ((x + w - 1) >= m_width)
    w = m_width - x;
  setAddrWindow(x, y, x + w - 1, y + line_width - 1);

  gpio_put(m_dc, true);

  uint16_t index;
#ifdef ILI9844_8COLOUR
  index = w/2;
#else
  index = w;
#endif

  index = index * line_width;

  while (index--)
  {
    // spiwrite(hi);
    // spiwrite(lo);
    // spiwrite(0); // added for 24 bit
#ifdef ILI9844_8COLOUR
    write8BitColor(color);
#else    
    write16BitColor(color);
#endif
  }
}

void GC9A01::fillScreen(uint16_t color)
{
  //fillRect(0, 0, m_width, m_height, color);
  fillRect(0, 0, 240, 480, color);
}

// fill a rectangle
void GC9A01::fillRect(int16_t x, int16_t y, int16_t w, int16_t h,
                       uint16_t color)
{

  // rudimentary clipping (drawChar w/big text requires this)
  if ((x >= m_width) || (y >= m_height))
    return;
/*
  if ((x + w - 1) >= m_width)
    w = m_width - x;
  if ((y + h - 1) >= m_height)
    h = m_height - y;
*/

  setAddrWindow(x, y, x + w - 1, y + h - 1);

  gpio_put(m_dc, true);
  bool isFirst = true;
  for (y = h; y > 0; y--)
  {
    for (x = w; x > 0; x--)
    {
      // spiwrite(hi);
      // spiwrite(lo);
      // spiwrite(0); // added for 24 bit
      if (isFirst)
      {
        writecommand(GC9A01A_RAMWR);
        isFirst = false;
      }
      else
      {
        //writecommand(GC9A01A_CONTINUE);
      }
      write16BitColor(color);
      x--;
    }

  }
}

// Pass 8-bit (each) R,G,B, get back 16-bit packed color
uint16_t GC9A01::color565(uint8_t r, uint8_t g, uint8_t b)
{
  return ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3);
}

void GC9A01::setRotation(uint8_t m)
{

  writecommand(GC9A01A_MADCTL);
/*
  writedata(m);
    m_width = GC9A01A_TFTWIDTH;
    m_height = GC9A01A_TFTHEIGHT;
  return;
*/
  m_rotation = m % 4; // can't be higher than 3
  switch (m_rotation)
  {
  case 0:
    writedata(MADCTL_ML | MADCTL_BGR);
    m_width = GC9A01A_TFTWIDTH;
    m_height = GC9A01A_TFTHEIGHT;
    break;
  case 1:
    writedata(MADCTL_MV | MADCTL_BGR);
    m_width = GC9A01A_TFTHEIGHT;
    m_height = GC9A01A_TFTWIDTH;
    break;
  case 2:
    writedata(MADCTL_MX | MADCTL_BGR);
    m_height = GC9A01A_TFTHEIGHT;
    break;
  case 3:
    writedata(MADCTL_MX | MADCTL_MV | MADCTL_ML | MADCTL_BGR);
    m_width = GC9A01A_TFTHEIGHT;
    m_height = GC9A01A_TFTWIDTH;
    break;
  }
}

void GC9A01::invertDisplay(bool i)
{

  writecommand(i ? GC9A01A_INVON : GC9A01A_INVOFF);
}

////////// stuff not actively being used, but kept for posterity

uint8_t GC9A01::spiread(void)
{
  uint8_t r = 0;

  spi_read_blocking(m_spi_inst, 0x00, &r, 1);

  return r;
}

uint8_t GC9A01::readdata(void)
{

  uint8_t r = spiread();

  return r;
}

uint8_t GC9A01::readcommand8(uint8_t c, uint8_t index)
{

  spiwrite(0xD9); // woo sekret command?
  spiwrite(0x10 + index);

  spiwrite(c);
  uint8_t r = spiread();

  return r;
}

/*

 uint16_t GC9A01::readcommand16(uint8_t c) {
 gpio_put(m_dc, LOW);
 if (_cs)
 digitalWrite(_cs, LOW);

 spiwrite(c);
 pinMode(_sid, INPUT); // input!
 uint16_t r = spiread();
 r <<= 8;
 r |= spiread();
 if (_cs)
 digitalWrite(_cs, HIGH);

 pinMode(_sid, OUTPUT); // back to output
 return r;
 }

 uint32_t GC9A01::readcommand32(uint8_t c) {
 gpio_put(m_dc, LOW);
 if (_cs)
 digitalWrite(_cs, LOW);
 spiwrite(c);
 pinMode(_sid, INPUT); // input!

 dummyclock();
 dummyclock();

 uint32_t r = spiread();
 r <<= 8;
 r |= spiread();
 r <<= 8;
 r |= spiread();
 r <<= 8;
 r |= spiread();
 if (_cs)
 digitalWrite(_cs, HIGH);

 pinMode(_sid, OUTPUT); // back to output
 return r;
 }

 */
