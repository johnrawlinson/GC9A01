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

#define MADCTL_MY 0x80  ///< Bottom to top
#define MADCTL_MX 0x40  ///< Right to left
#define MADCTL_MV 0x20  ///< Reverse Mode
#define MADCTL_ML 0x10  ///< LCD refresh Bottom to top
#define MADCTL_RGB 0x00 ///< Red-Green-Blue pixel order
#define MADCTL_BGR 0x08 ///< Blue-Green-Red pixel order
#define MADCTL_MH 0x04  ///< LCD refresh right to left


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
}

void GC9A01::writedata(uint8_t c)
{
  gpio_put(m_dc, true);
  spiwrite(c);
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

// clang-format off
// Initialization sequence came from some early code provided by the
// manufacturer. Many of these registers are undocumented, some might
// be unnecessary, just playing along...
static const uint8_t initcmd[] = {
  GC9A01A_INREGEN2, 0,
  0xEB, 1, 0x14, // ?
  GC9A01A_INREGEN1, 0,
  GC9A01A_INREGEN2, 0,
  0xEB, 1, 0x14, // ?
  0x84, 1, 0x40, // ?
  0x85, 1, 0xFF, // ?
  0x86, 1, 0xFF, // ?
  0x87, 1, 0xFF, // ?
  0x88, 1, 0x0A, // ?
  0x89, 1, 0x21, // ?
  0x8A, 1, 0x00, // ?
  0x8B, 1, 0x80, // ?
  0x8C, 1, 0x01, // ?
  0x8D, 1, 0x01, // ?
  0x8E, 1, 0xFF, // ?
  0x8F, 1, 0xFF, // ?
  0xB6, 2, 0x00, 0x00, // ?
  GC9A01A_MADCTL, 1, MADCTL_MX | MADCTL_BGR,
  GC9A01A_COLMOD, 1, 0x05,
  0x90, 4, 0x08, 0x08, 0x08, 0x08, // ?
  0xBD, 1, 0x06, // ?
  0xBC, 1, 0x00, // ?
  0xFF, 3, 0x60, 0x01, 0x04, // ?
  GC9A01A1_POWER2, 1, 0x13,
  GC9A01A1_POWER3, 1, 0x13,
  GC9A01A1_POWER4, 1, 0x22,
  0xBE, 1, 0x11, // ?
  0xE1, 2, 0x10, 0x0E, // ?
  0xDF, 3, 0x21, 0x0c, 0x02, // ?
  GC9A01A_GAMMA1, 6, 0x45, 0x09, 0x08, 0x08, 0x26, 0x2A,
  GC9A01A_GAMMA2, 6, 0x43, 0x70, 0x72, 0x36, 0x37, 0x6F,
  GC9A01A_GAMMA3, 6, 0x45, 0x09, 0x08, 0x08, 0x26, 0x2A,
  GC9A01A_GAMMA4, 6, 0x43, 0x70, 0x72, 0x36, 0x37, 0x6F,
  0xED, 2, 0x1B, 0x0B, // ?
  0xAE, 1, 0x77, // ?
  0xCD, 1, 0x63, // ?
  // Unsure what this line (from manufacturer's boilerplate code) is
  // meant to do, but users reported issues, seems to work OK without:
  //0x70, 9, 0x07, 0x07, 0x04, 0x0E, 0x0F, 0x09, 0x07, 0x08, 0x03, // ?
  GC9A01A_FRAMERATE, 1, 0x34,
  0x62, 12, 0x18, 0x0D, 0x71, 0xED, 0x70, 0x70, // ?
            0x18, 0x0F, 0x71, 0xEF, 0x70, 0x70,
  0x63, 12, 0x18, 0x11, 0x71, 0xF1, 0x70, 0x70, // ?
            0x18, 0x13, 0x71, 0xF3, 0x70, 0x70,
  0x64, 7, 0x28, 0x29, 0xF1, 0x01, 0xF1, 0x00, 0x07, // ?
  0x66, 10, 0x3C, 0x00, 0xCD, 0x67, 0x45, 0x45, 0x10, 0x00, 0x00, 0x00, // ?
  0x67, 10, 0x00, 0x3C, 0x00, 0x00, 0x00, 0x01, 0x54, 0x10, 0x32, 0x98, // ?
  0x74, 7, 0x10, 0x85, 0x80, 0x00, 0x00, 0x4E, 0x00, // ?
  0x98, 2, 0x3e, 0x07, // ?
  GC9A01A_TEON, 0,
  GC9A01A_INVON, 0,
  GC9A01A_SLPOUT, 0x80, // Exit sleep
  GC9A01A_DISPON, 0x80, // Display on
  0x00                  // End of list
};

  uint8_t cmd, x, numArgs;
  const uint8_t *addr = initcmd;
  while ((cmd = *addr++) > 0) {
    x = *addr++;
    numArgs = x & 0x7F;
    //sendCommand(cmd, addr, numArgs);
    writecommand(cmd);
    writedata(addr, numArgs);
    addr += numArgs;
    if (x & 0x80)
      sleep_ms(150);
  }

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
  writedata(y1 >> 8);
  writedata(y1 & 0xff); // YEND

  writecommand(GC9A01A_RAMWR); // write to RAM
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

#ifdef ILI9844_8COLOUR

  uint8_t linebuff[w + 1];
  uint8_t pixels = w * h;
  // uint16_t count = 0;
  uint32_t count = 0;
  for (uint16_t i = 0; i < h; i++)
  {
    uint16_t pixcount = 0;
    for (uint16_t o = 0; o < w; o+=2)
    {
      uint8_t b1 = img[count];
      count+=2;

      // In 8bit colour mode the GC9A01 packs two pixels of 3bit (RGB)
      // into each byte sent to the device.
      // RRRGGGBB
      //   RGBRGB
      linebuff[pixcount] = 0;
      linebuff[pixcount] |= (0x20 & (b1 >> 2)); // R
      linebuff[pixcount] |= (0x10 & (b1 >> 0)); // G
      linebuff[pixcount] |= (0x08 & (b1 << 2)); // B

      if (b1 & 0x80)
      {
        linebuff[pixcount] |= (0x04 & (b1 >> 4)); // R
      }
      if (b1 & 0x10)
      {
        linebuff[pixcount] |= (0x02 & (b1 >> 2)); // G
      }
      if (b1 & 0x02)
      {
        linebuff[pixcount] |= (0x01 & (b1 >> 0)); // B
      }
      pixcount++;
    } // for row

    spiwrite (linebuff, w/2);

  } // for col
#else
  uint8_t linebuff[w * 3 + 1];
  uint16_t pixels = w * h;
  // uint16_t count = 0;
  uint32_t count = 0;
  for (uint16_t i = 0; i < h; i++)
  {
    uint16_t pixcount = 0;
    for (uint16_t o = 0; o < w; o++)
    {
      uint8_t b1 = img[count];
      count++;
      linebuff[pixcount] = b1 & 0xE0;
      pixcount++;
      linebuff[pixcount] = (b1 << 3) & 0xE0;
      pixcount++;
      linebuff[pixcount] = (b1 << 5) & 0xE0;
      pixcount++;
    } // for row

    spiwrite (linebuff, w * 3);

  } // for col
#endif
}

void GC9A01::pushColor(uint16_t color)
{
  gpio_put(m_dc, true);

  // spiwrite(color >> 8);
  // spiwrite(color);
  // spiwrite(0); // added for 24 bit
  write16BitColor(color);
}

void GC9A01::pushColors(uint16_t *data, uint8_t len, bool first)
{
  uint16_t color;
  uint8_t buff[len * 3 + 1];
  uint16_t count = 0;
  uint8_t lencount = len;

  if (first == true)
  { // Issue GRAM write command only on first call
    gpio_put(m_dc, true);
  }
  while (lencount--)
  {
    color = *data++;
    buff[count] = (((color & 0xF800) >> 11) * 255) / 31;
    count++;
    buff[count] = (((color & 0x07E0) >> 5) * 255) / 63;
    count++;
    buff[count] = ((color & 0x001F) * 255) / 31;
    count++;
  }

  for (uint16_t b = 0; b < len * 3; b++)
  {
    spiwrite(buff[b]);
  }
}

void GC9A01::write16BitColor(uint16_t color)
{
  uint8_t r = (color & 0xF800) >> 11;
  uint8_t g = (color & 0x07E0) >> 5;
  uint8_t b = color & 0x001F;

  r = (r * 255) / 31;
  g = (g * 255) / 63;
  b = (b * 255) / 31;

  spiwrite(r);
  spiwrite(g);
  spiwrite(b);
}

void GC9A01::write8BitColor(uint8_t color)
{
  spiwrite(color);
}

void  GC9A01::drawPixel(int16_t x, int16_t y, uint16_t color)
{

  if ((x < 0) || (x >= m_width) || (y < 0) || (y >= m_height))
    return;

  setAddrWindow(x, y, x + 1, y + 1);

  gpio_put(m_dc, true);

  // spiwrite(color >> 8);
  // spiwrite(color);
  // spiwrite(0); // added for 24 bit
#ifdef ILI9844_8COLOUR
  write8BitColor(color);
#else
  write16BitColor(color);
#endif
}

void  GC9A01::drawPixel(int16_t x, int16_t y, uint8_t color)
{
  //
  // This is the virtual override for ERMCH1115_graphics that uses an 8 bit value for colour
  // We'll map this to a 16bit value in a palette for this GC9A01 class
  //
#ifdef ILI9844_8COLOUR

    if ((x < 0) || (x >= m_width) || (y < 0) || (y >= m_height))
      return;

    setAddrWindow(x, y, x + 1, y + 1);

    gpio_put(m_dc, true);

    uint8_t data[2];
    data[0] = color;
    spiwrite(data, 1);

    //write8BitColor(color);

#else
  if (color < (sizeof(s_Colour_Palette) / sizeof(uint16_t)))
  {
    uint16_t sixteenbitcolour = s_Colour_Palette[color];
    drawPixel (x, y, sixteenbitcolour);
  }
#endif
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
  fillRect(0, 0, m_width, m_height, color);
}

// fill a rectangle
void GC9A01::fillRect(int16_t x, int16_t y, int16_t w, int16_t h,
                       uint16_t color)
{

  // rudimentary clipping (drawChar w/big text requires this)
  if ((x >= m_width) || (y >= m_height))
    return;
  if ((x + w - 1) >= m_width)
    w = m_width - x;
  if ((y + h - 1) >= m_height)
    h = m_height - y;

  setAddrWindow(x, y, x + w - 1, y + h - 1);

  gpio_put(m_dc, true);
  printf("Start\n\r");
  for (y = h; y > 0; y--)
  {
    for (x = w; x > 0; x--)
    {
      // spiwrite(hi);
      // spiwrite(lo);
      // spiwrite(0); // added for 24 bit
#ifdef ILI9844_8COLOUR
      write8BitColor(color);
      x--;
#else
      write16BitColor(color);
#endif
    }

  }
  printf("End\n\r");
}

// Pass 8-bit (each) R,G,B, get back 16-bit packed color
uint16_t GC9A01::color565(uint8_t r, uint8_t g, uint8_t b)
{
  return ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3);
}

#define MADCTL_MY 0x80
#define MADCTL_MX 0x40
#define MADCTL_MV 0x20
#define MADCTL_ML 0x10
#define MADCTL_RGB 0x00
#define MADCTL_BGR 0x08
#define MADCTL_MH 0x04

void GC9A01::setRotation(uint8_t m)
{

  writecommand(GC9A01A_MADCTL);
  m_rotation = m % 4; // can't be higher than 3
  switch (m_rotation)
  {
  case 0:
    writedata(MADCTL_MX | MADCTL_BGR);
    m_width = GC9A01A_TFTWIDTH;
    m_height = GC9A01A_TFTHEIGHT;
    break;
  case 1:
    writedata(MADCTL_MV | MADCTL_BGR);
    m_width = GC9A01A_TFTHEIGHT;
    m_height = GC9A01A_TFTWIDTH;
    break;
  case 2:
    writedata(MADCTL_MY | MADCTL_BGR);
    m_width = GC9A01A_TFTWIDTH;
    m_height = GC9A01A_TFTHEIGHT;
    break;
  case 3:
    writedata(MADCTL_MX | MADCTL_MY | MADCTL_MV | MADCTL_BGR);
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
