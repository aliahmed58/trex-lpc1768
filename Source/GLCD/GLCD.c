/* Includes ------------------------------------------------------------------*/
#include "GLCD.h"
#include "AsciiLib.h"
#include "game.h"
#include "sprite.h"
#include <stdint.h>

/* Private variables ---------------------------------------------------------*/
static uint8_t LCD_Code;

/* Private define ------------------------------------------------------------*/
#define ILI9320 0   /* 0x9320 */
#define ILI9325 1   /* 0x9325 */
#define ILI9328 2   /* 0x9328 */
#define ILI9331 3   /* 0x9331 */
#define SSD1298 4   /* 0x8999 */
#define SSD1289 5   /* 0x8989 */
#define ST7781 6    /* 0x7783 */
#define LGDP4531 7  /* 0x4531 */
#define SPFD5408B 8 /* 0x5408 */
#define R61505U 9   /* 0x1505 0x0505 */
#define HX8346A 10  /* 0x0046 */
#define HX8347D 11  /* 0x0047 */
#define HX8347A 12  /* 0x0047 */
#define LGDP4535 13 /* 0x4535 */
#define SSD2119 14  /* 3.5 LCD 0x9919 */

/*******************************************************************************
 * Function Name  : Lcd_Configuration
 * Description    : Configures LCD Control lines
 * Input          : None
 * Output         : None
 * Return         : None
 * Attention		 : None
 *******************************************************************************/
static void LCD_Configuration(void) {
  /* Configure the LCD Control pins */

  /* EN = P0.19 , LE = P0.20 , DIR = P0.21 , CS = P0.22 , RS = P0.23 , RS =
   * P0.23 */
  /* RS = P0.23 , WR = P0.24 , RD = P0.25 , DB[0.7] = P2.0...P2.7 , DB[8.15]=
   * P2.0...P2.7 */
  LPC_GPIO0->FIODIR |= 0x03f80000;
  LPC_GPIO0->FIOSET = 0x03f80000;
}

/*******************************************************************************
 * Function Name  : LCD_Send
 * Description    : LCD写数据
 * Input          : - byte: byte to be sent
 * Output         : None
 * Return         : None
 * Attention		 : None
 *******************************************************************************/
static __attribute__((always_inline)) void LCD_Send(uint16_t byte) {
  LPC_GPIO2->FIODIR |= 0xFF; /* P2.0...P2.7 Output */
  LCD_DIR(1)                 /* Interface A->B */
  LCD_EN(0)                  /* Enable 2A->2B */
  LPC_GPIO2->FIOPIN = byte;  /* Write D0..D7 */
  LCD_LE(1)
  LCD_LE(0)                      /* latch D0..D7	*/
  LPC_GPIO2->FIOPIN = byte >> 8; /* Write D8..D15 */
}

/*******************************************************************************
 * Function Name  : wait_delay
 * Description    : Delay Time
 * Input          : - nCount: Delay Time
 * Output         : None
 * Return         : None
 * Return         : None
 * Attention		 : None
 *******************************************************************************/
static void wait_delay(int count) {
  while (count--)
    ;
}

/*******************************************************************************
 * Function Name  : LCD_Read
 * Description    : LCD读数据
 * Input          : - byte: byte to be read
 * Output         : None
 * Return         : 返回读取到的数据
 * Attention		 : None
 *******************************************************************************/
static __attribute__((always_inline)) uint16_t LCD_Read(void) {
  uint16_t value;

  LPC_GPIO2->FIODIR &= ~(0xFF);              /* P2.0...P2.7 Input */
  LCD_DIR(0);                                /* Interface B->A */
  LCD_EN(0);                                 /* Enable 2B->2A */
  wait_delay(30);                            /* delay some times */
  value = LPC_GPIO2->FIOPIN0;                /* Read D8..D15 */
  LCD_EN(1);                                 /* Enable 1B->1A */
  wait_delay(30);                            /* delay some times */
  value = (value << 8) | LPC_GPIO2->FIOPIN0; /* Read D0..D7 */
  LCD_DIR(1);
  return value;
}

/*******************************************************************************
 * Function Name  : LCD_WriteIndex
 * Description    : LCD写寄存器地址
 * Input          : - index: 寄存器地址
 * Output         : None
 * Return         : None
 * Attention		 : None
 *******************************************************************************/
static __attribute__((always_inline)) void LCD_WriteIndex(uint16_t index) {
  LCD_CS(0);
  LCD_RS(0);
  LCD_RD(1);
  LCD_Send(index);
  wait_delay(22);
  LCD_WR(0);
  wait_delay(1);
  LCD_WR(1);
  LCD_CS(1);
}

/*******************************************************************************
 * Function Name  : LCD_WriteData
 * Description    : LCD写寄存器数据
 * Input          : - index: 寄存器数据
 * Output         : None
 * Return         : None
 * Attention		 : None
 *******************************************************************************/
static __attribute__((always_inline)) void LCD_WriteData(uint16_t data) {
  LCD_CS(0);
  LCD_RS(1);
  LCD_Send(data);
  LCD_WR(0);
  wait_delay(1);
  LCD_WR(1);
  LCD_CS(1);
}

/*******************************************************************************
 * Function Name  : LCD_ReadData
 * Description    : 读取控制器数据
 * Input          : None
 * Output         : None
 * Return         : 返回读取到的数据
 * Attention		 : None
 *******************************************************************************/
static __attribute__((always_inline)) uint16_t LCD_ReadData(void) {
  uint16_t value;

  LCD_CS(0);
  LCD_RS(1);
  LCD_WR(1);
  LCD_RD(0);
  value = LCD_Read();

  LCD_RD(1);
  LCD_CS(1);

  return value;
}

/*******************************************************************************
 * Function Name  : LCD_WriteReg
 * Description    : Writes to the selected LCD register.
 * Input          : - LCD_Reg: address of the selected register.
 *                  - LCD_RegValue: value to write to the selected register.
 * Output         : None
 * Return         : None
 * Attention		 : None
 *******************************************************************************/
static __attribute__((always_inline)) void LCD_WriteReg(uint16_t LCD_Reg,
                                                        uint16_t LCD_RegValue) {
  /* Write 16-bit Index, then Write Reg */
  LCD_WriteIndex(LCD_Reg);
  /* Write 16-bit Reg */
  LCD_WriteData(LCD_RegValue);
}

/*******************************************************************************
 * Function Name  : LCD_WriteReg
 * Description    : Reads the selected LCD Register.
 * Input          : None
 * Output         : None
 * Return         : LCD Register Value.
 * Attention		 : None
 *******************************************************************************/
static __attribute__((always_inline)) uint16_t LCD_ReadReg(uint16_t LCD_Reg) {
  uint16_t LCD_RAM;

  /* Write 16-bit Index (then Read Reg) */
  LCD_WriteIndex(LCD_Reg);
  /* Read 16-bit Reg */
  LCD_RAM = LCD_ReadData();
  return LCD_RAM;
}

/*******************************************************************************
 * Function Name  : LCD_SetCursor
 * Description    : Sets the cursor position.
 * Input          : - Xpos: specifies the X position.
 *                  - Ypos: specifies the Y position.
 * Output         : None
 * Return         : None
 * Attention		 : None
 *******************************************************************************/
static void LCD_SetCursor(uint16_t Xpos, uint16_t Ypos) {
#if (DISP_ORIENTATION == 90) || (DISP_ORIENTATION == 270)

  uint16_t temp = Xpos;

  Xpos = Ypos;
  Ypos = (MAX_X - 1) - temp;

#elif (DISP_ORIENTATION == 0) || (DISP_ORIENTATION == 180)

#endif

  switch (LCD_Code) {
  default: /* 0x9320 0x9325 0x9328 0x9331 0x5408 0x1505 0x0505 0x7783 0x4531
              0x4535 */
    LCD_WriteReg(0x0020, Xpos);
    LCD_WriteReg(0x0021, Ypos);
    break;

  case SSD1298: /* 0x8999 */
  case SSD1289: /* 0x8989 */
    LCD_WriteReg(0x004e, Xpos);
    LCD_WriteReg(0x004f, Ypos);
    break;

  case HX8346A: /* 0x0046 */
  case HX8347A: /* 0x0047 */
  case HX8347D: /* 0x0047 */
    LCD_WriteReg(0x02, Xpos >> 8);
    LCD_WriteReg(0x03, Xpos);

    LCD_WriteReg(0x06, Ypos >> 8);
    LCD_WriteReg(0x07, Ypos);

    break;
  case SSD2119: /* 3.5 LCD 0x9919 */
    break;
  }
}

/*******************************************************************************
 * Function Name  : LCD_Delay
 * Description    : Delay Time
 * Input          : - nCount: Delay Time
 * Output         : None
 * Return         : None
 * Return         : None
 * Attention		 : None
 *******************************************************************************/
static void delay_ms(uint16_t ms) {
  uint16_t i, j;
  for (i = 0; i < ms; i++) {
    for (j = 0; j < 1141; j++)
      ;
  }
}

/*******************************************************************************
 * Function Name  : LCD_Initializtion
 * Description    : Initialize TFT Controller.
 * Input          : None
 * Output         : None
 * Return         : None
 * Attention		 : None
 *******************************************************************************/
void LCD_Initialization(void) {
  uint16_t DeviceCode;

  LCD_Configuration();
  delay_ms(100);
  DeviceCode = LCD_ReadReg(0x0000); /* Read Screen ID	*/

  if (DeviceCode == 0x9325 || DeviceCode == 0x9328) {
    LCD_Code = ILI9325;
    LCD_WriteReg(0x00e7, 0x0010);
    LCD_WriteReg(0x0000, 0x0001); /* start internal osc */
    LCD_WriteReg(0x0001, 0x0100);
    LCD_WriteReg(0x0002, 0x0700); /* power on sequence */
    LCD_WriteReg(0x0003,
                 (1 << 12) | (1 << 5) | (1 << 4) | (0 << 3)); /* importance */
    LCD_WriteReg(0x0004, 0x0000);
    LCD_WriteReg(0x0008, 0x0207);
    LCD_WriteReg(0x0009, 0x0000);
    LCD_WriteReg(0x000a, 0x0000); /* display setting */
    LCD_WriteReg(0x000c, 0x0001); /* display setting */
    LCD_WriteReg(0x000d, 0x0000);
    LCD_WriteReg(0x000f, 0x0000);
    /* Power On sequence */
    LCD_WriteReg(0x0010, 0x0000);
    LCD_WriteReg(0x0011, 0x0007);
    LCD_WriteReg(0x0012, 0x0000);
    LCD_WriteReg(0x0013, 0x0000);
    delay_ms(50); /* delay 50 ms */
    LCD_WriteReg(0x0010, 0x1590);
    LCD_WriteReg(0x0011, 0x0227);
    delay_ms(50); /* delay 50 ms */
    LCD_WriteReg(0x0012, 0x009c);
    delay_ms(50); /* delay 50 ms */
    LCD_WriteReg(0x0013, 0x1900);
    LCD_WriteReg(0x0029, 0x0023);
    LCD_WriteReg(0x002b, 0x000e);
    delay_ms(50); /* delay 50 ms */
    LCD_WriteReg(0x0020, 0x0000);
    LCD_WriteReg(0x0021, 0x0000);
    delay_ms(50); /* delay 50 ms */
    LCD_WriteReg(0x0030, 0x0007);
    LCD_WriteReg(0x0031, 0x0707);
    LCD_WriteReg(0x0032, 0x0006);
    LCD_WriteReg(0x0035, 0x0704);
    LCD_WriteReg(0x0036, 0x1f04);
    LCD_WriteReg(0x0037, 0x0004);
    LCD_WriteReg(0x0038, 0x0000);
    LCD_WriteReg(0x0039, 0x0706);
    LCD_WriteReg(0x003c, 0x0701);
    LCD_WriteReg(0x003d, 0x000f);
    delay_ms(50); /* delay 50 ms */
    LCD_WriteReg(0x0050, 0x0000);
    LCD_WriteReg(0x0051, 0x00ef);
    LCD_WriteReg(0x0052, 0x0000);
    LCD_WriteReg(0x0053, 0x013f);
    LCD_WriteReg(0x0060, 0xa700);
    LCD_WriteReg(0x0061, 0x0001);
    LCD_WriteReg(0x006a, 0x0000);
    LCD_WriteReg(0x0080, 0x0000);
    LCD_WriteReg(0x0081, 0x0000);
    LCD_WriteReg(0x0082, 0x0000);
    LCD_WriteReg(0x0083, 0x0000);
    LCD_WriteReg(0x0084, 0x0000);
    LCD_WriteReg(0x0085, 0x0000);

    LCD_WriteReg(0x0090, 0x0010);
    LCD_WriteReg(0x0092, 0x0000);
    LCD_WriteReg(0x0093, 0x0003);
    LCD_WriteReg(0x0095, 0x0110);
    LCD_WriteReg(0x0097, 0x0000);
    LCD_WriteReg(0x0098, 0x0000);
    /* display on sequence */
    LCD_WriteReg(0x0007, 0x0133);

    LCD_WriteReg(0x0020, 0x0000); /* 行首址0 */
    LCD_WriteReg(0x0021, 0x0000); /* 列首址0 */
  }

  delay_ms(50); /* delay 50 ms */
}

/*******************************************************************************
 * Function Name  : LCD_Clear
 * Description    : 将屏幕填充成指定的颜色，如清屏，则填充 0xffff
 * Input          : - Color: Screen Color
 * Output         : None
 * Return         : None
 * Attention		 : None
 *******************************************************************************/
void LCD_Clear(uint16_t Color) {
  uint32_t index;

  if (LCD_Code == HX8347D || LCD_Code == HX8347A) {
    LCD_WriteReg(0x02, 0x00);
    LCD_WriteReg(0x03, 0x00);

    LCD_WriteReg(0x04, 0x00);
    LCD_WriteReg(0x05, 0xEF);

    LCD_WriteReg(0x06, 0x00);
    LCD_WriteReg(0x07, 0x00);

    LCD_WriteReg(0x08, 0x01);
    LCD_WriteReg(0x09, 0x3F);
  } else {
    LCD_SetCursor(0, 0);
  }

  LCD_WriteIndex(0x0022);
  for (index = 0; index < MAX_X * MAX_Y; index++) {
    LCD_WriteData(Color);
  }
}

/******************************************************************************
 * Function Name  : LCD_BGR2RGB
 * Description    : RRRRRGGGGGGBBBBB 改为 BBBBBGGGGGGRRRRR 格式
 * Input          : - color: BRG 颜色值
 * Output         : None
 * Return         : RGB 颜色值
 * Attention		 : 内部函数调用
 *******************************************************************************/
static uint16_t LCD_BGR2RGB(uint16_t color) {
  uint16_t r, g, b, rgb;

  b = (color >> 0) & 0x1f;
  g = (color >> 5) & 0x3f;
  r = (color >> 11) & 0x1f;

  rgb = (b << 11) + (g << 5) + (r << 0);

  return (rgb);
}

/******************************************************************************
 * Function Name  : LCD_GetPoint
 * Description    : 获取指定座标的颜色值
 * Input          : - Xpos: Row Coordinate
 *                  - Xpos: Line Coordinate
 * Output         : None
 * Return         : Screen Color
 * Attention		 : None
 *******************************************************************************/
uint16_t LCD_GetPoint(uint16_t Xpos, uint16_t Ypos) {
  uint16_t dummy;

  LCD_SetCursor(Xpos, Ypos);
  LCD_WriteIndex(0x0022);

  switch (LCD_Code) {
  case ST7781:
  case LGDP4531:
  case LGDP4535:
  case SSD1289:
  case SSD1298:
    dummy = LCD_ReadData(); /* Empty read */
    dummy = LCD_ReadData();
    return dummy;
  case HX8347A:
  case HX8347D: {
    uint8_t red, green, blue;

    dummy = LCD_ReadData(); /* Empty read */

    red = LCD_ReadData() >> 3;
    green = LCD_ReadData() >> 2;
    blue = LCD_ReadData() >> 3;
    dummy = (uint16_t)((red << 11) | (green << 5) | blue);
  }
    return dummy;

  default: /* 0x9320 0x9325 0x9328 0x9331 0x5408 0x1505 0x0505 0x9919 */
    dummy = LCD_ReadData(); /* Empty read */
    dummy = LCD_ReadData();
    return LCD_BGR2RGB(dummy);
  }
}

/******************************************************************************
 * Function Name  : LCD_SetPoint
 * Description    : 在指定座标画点
 * Input          : - Xpos: Row Coordinate
 *                  - Ypos: Line Coordinate
 * Output         : None
 * Return         : None
 * Attention		 : None
 *******************************************************************************/
void LCD_SetPoint(uint16_t Xpos, uint16_t Ypos, uint16_t point) {
  if (Xpos >= MAX_X || Ypos >= MAX_Y) {
    return;
  }
  LCD_SetCursor(Xpos, Ypos);
  LCD_WriteReg(0x0022, point);
}

void LCD_WriteRow(uint16_t x0, uint16_t y0, uint16_t len, uint16_t *buffer) {
  uint16_t i;
  LCD_SetCursor(x0, y0);
  LCD_WriteIndex(0x0022);
  for (i = 0; i < len; i++) {
    LCD_WriteData(buffer[i]);
  }
}

void LCD_BlitHorizontalLine(uint16_t start_x, uint16_t end_x, uint16_t y) {
  if (start_x > end_x) {
    return;
  }
  if (y >= SCREEN_HEIGHT) {
    y = SCREEN_HEIGHT - 1;
  }
  if (end_x >= SCREEN_WIDTH) {
    end_x = SCREEN_WIDTH - 1;
  }

  // TODO: can move this out and make a const
  static uint16_t grnd_buffer[SCREEN_WIDTH];
  uint32_t        i;
  for (i = 0; i < SCREEN_WIDTH; i++) {
    grnd_buffer[i] = LINE_COLOR;
  }
  LCD_WriteRow(start_x, y, (uint16_t)(end_x - start_x + 1), grnd_buffer);
}

void LCD_BlitSprite(int x, int y, const SpriteRect *sprite_rect,
                    uint16_t mask) {
  static uint16_t row_buffer[MAX_SPRITE_W];
  if (!sprite_rect || sprite_rect->w == 0 || sprite_rect->h == 0)
    return;
  if (sprite_rect->w > MAX_SPRITE_W)
    return;
  if (x >= SCREEN_WIDTH || y >= SCREEN_HEIGHT)
    return;
  if (x + (int)sprite_rect->w <= 0 || y + (int)sprite_rect->h <= 0)
    return;

  if ((uint32_t)sprite_rect->x + sprite_rect->w > SPRITE_SHEET_WIDTH ||
      (uint32_t)sprite_rect->y + sprite_rect->h > SPRITE_SHEET_HEIGHT) {
    return;
  }

  uint16_t dst_x = (x < 0) ? 0 : (uint16_t)x;
  uint16_t skip_x = (x < 0) ? (uint16_t)(-x) : 0;
  uint16_t draw_w = sprite_rect->w - skip_x;
  if (dst_x + draw_w > SCREEN_WIDTH) {
    draw_w = (uint16_t)(SCREEN_WIDTH - dst_x);
  }

  uint8_t erase_mode = (mask == SPRITE_SHEET_CHROMA_KEY);

  for (uint16_t row = 0; row < sprite_rect->h; row++) {
    int dst_y_i = y + (int)row;
    if (dst_y_i < 0)
      continue;
    if (dst_y_i >= SCREEN_HEIGHT)
      break;

    uint16_t dst_y = (uint16_t)dst_y_i;
    uint32_t src_row = (uint32_t)SPRITE_SHEET_ROW_BYTES * (sprite_rect->y + row);

    for (uint16_t col = 0; col < draw_w; col++) {
      uint16_t src_x = (uint16_t)(sprite_rect->x + skip_x + col);
      uint8_t byte_val = sprite_sheet[src_row + (src_x >> 3)];
      /* MSB-first packing: bit 7 is x%8 == 0; swap to (src_x & 7) if LSB-first */
      uint8_t bit = (byte_val >> (7 - (src_x & 7))) & 1u;
      uint16_t bg = (dst_y == GROUND_Y) ? Black : BACKGROUND_COLOR;

      if (erase_mode || bit == SPRITE_SHEET_CHROMA_KEY) {
        row_buffer[col] = bg;
      } else {
        row_buffer[col] = (bit != 0u) ? Black : White;
      }
    }

    LCD_WriteRow(dst_x, dst_y, draw_w, row_buffer);
  }
}

void LCD_BlitChar(uint16_t x, uint16_t y, char a) {
  if (x >= SCREEN_WIDTH || y > SCREEN_HEIGHT) {
    return;
  }
  // get char offset 0-26 on our sprite
  // A-Z
  uint16_t y_offset = 0;
  uint16_t x_offset;
  if (a >= 'A' && a <= 'Z') {
    x_offset = (uint16_t)(a - 'A');
  }
  // a-z
  else if (a >= 'a' && a <= 'z') {
    x_offset = (uint16_t)(a - 'a');
  } else if (a >= '0' && a <= '9') {
    x_offset = (uint16_t)(a - '0');
    y_offset = 1;
  } else {
    return;
  }
  SpriteRect rect = {.w = CHAR_W,
                     .h = CHAR_H,
                     .x = x_offset * (CHAR_W + 1),
                     .y = y_offset * (CHAR_H + 1)};

  LCD_BlitSprite((int)x, (int)y, &rect, 0xFFFF);
}

void LCD_BlitString(uint16_t x, uint16_t y, const char *str) {
  if (x >= SCREEN_WIDTH || y >= SCREEN_HEIGHT) {
    return;
  }

  if (!str) {
    return;
  }

  uint16_t x_offset = 0;

  while (*str != '\0') {
    if (x_offset + x >= SCREEN_WIDTH) {
      break;
    }
    if (*str != ' ') {
      LCD_BlitChar(x_offset + x, y, *str);
    }
    x_offset += CHAR_W;
    str++;
  }
}

/******************************************************************************
 * Function Name  : LCD_DrawLine
 * Description    : Bresenham's line algorithm
 * Input          : - x1: X-coordinate of point A
 *                  - y1: Y-coordinate of point A
 *				   - x2: X-coordinate of point B
 *				   - y2: Y-coordinate of point B
 *				   - color: line color
 * Output         : None
 * Return         : None
 * Attention		 : None
 *******************************************************************************/
void LCD_DrawLine(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1,
                  uint16_t color) {
  short dx,
      dy; /* Define the variable values ​​to be added to the X and Y axes */
  short temp; /* Start point, end point, size comparison, and the intermediate
                 variable used when swapping data. */

  if (x0 > x1) /* If the start point is greater than the end point on the
                  X-axis, swap the data. */
  {
    temp = x1;
    x1 = x0;
    x0 = temp;
  }
  if (y0 > y1) /* If the start point is greater than the end point on the
                  Y-axis, swap the data. */
  {
    temp = y1;
    y1 = y0;
    y0 = temp;
  }

  dx = x1 - x0; /* Increment in the X-axis direction */
  dy = y1 - y0; /* Increment in the Y-axis direction */

  if (dx == 0) /* No increment on the X-axis; draw a vertical line. */
  {
    do {
      LCD_SetPoint(x0, y0,
                   color); /* Display point by point; draw a vertical line. */
      y0++;
    } while (y1 >= y0);
    return;
  }
  if (dy ==
      0) /* No increment on the Y-axis; draw a horizontal straight line. */
  {
    do {
      LCD_SetPoint(x0, y0,
                   color); /* Display point by point; draw a horizontal line. */
      x0++;
    } while (x1 >= x0);
    return;
  }
  /* Bresenham's line-drawing algorithm */
  if (dx > dy) /* Close to the X-axis */
  {
    temp = 2 * dy - dx; /* Calculate the position of the next point */
    while (x0 != x1) {
      LCD_SetPoint(x0, y0, color); /* Draw the starting point */
      x0++;                        /* Add 1 to the X-axis */
      if (temp > 0) /* Determine the position of the point after next. */
      {
        y0++; /* the adjacent point to the upper right, i.e., (x0+1, y0+1) */
        temp += 2 * dy - 2 * dx;
      } else {
        temp += 2 * dy; /* Determine the position of the point after next. */
      }
    }
    LCD_SetPoint(x0, y0, color);
  } else {
    temp = 2 * dx - dy; /* Close to the Y-axis */
    while (y0 != y1) {
      LCD_SetPoint(x0, y0, color);
      y0++;
      if (temp > 0) {
        x0++;
        temp += 2 * dy - 2 * dx;
      } else {
        temp += 2 * dy;
      }
    }
    LCD_SetPoint(x0, y0, color);
  }
}

/******************************************************************************
 * Function Name  : PutChar
 * Description    : Display a character at any position on the LCD screen.
 * Input          : - Xpos: horizontal coordinate
 *                  - Ypos: vertical coordinate
 *				   - ASCI: displayed characters
 *				   - charColor: character color
 *				   - bkColor: background color
 * Output         : None
 * Return         : None
 * Attention		 : None
 *******************************************************************************/
void PutChar(uint16_t Xpos, uint16_t Ypos, uint8_t ASCI, uint16_t charColor,
             uint16_t bkColor) {
  uint16_t i, j;
  uint8_t  buffer[16], tmp_char;
  GetASCIICode(buffer, ASCI); /* retrieve glyph data */
  for (i = 0; i < 16; i++) {
    tmp_char = buffer[i];
    for (j = 0; j < 8; j++) {
      if (((tmp_char >> (7 - j)) & 0x01) == 0x01) {
        LCD_SetPoint(Xpos + j, Ypos + i, charColor); /* character color */
      } else {
        LCD_SetPoint(Xpos + j, Ypos + i, bkColor); /* background color */
      }
    }
  }
}

/******************************************************************************
 * Function Name  : GUI_Text
 * Description    : 在指定座标显示字符串
 * Input          : - Xpos: 行座标
 *                  - Ypos: 列座标
 *				   - str: 字符串
 *				   - charColor: 字符颜色
 *				   - bkColor: 背景颜色
 * Output         : None
 * Return         : None
 * Attention		 : None
 *******************************************************************************/
void GUI_Text(uint16_t Xpos, uint16_t Ypos, uint8_t *str, uint16_t Color,
              uint16_t bkColor) {
  uint8_t TempChar;
  do {
    TempChar = *str++;
    PutChar(Xpos, Ypos, TempChar, Color, bkColor);
    if (Xpos < MAX_X - 8) {
      Xpos += 8;
    } else if (Ypos < MAX_Y - 16) {
      Xpos = 0;
      Ypos += 16;
    } else {
      Xpos = 0;
      Ypos = 0;
    }
  } while (*str != 0);
}

/*********************************************************************************************************
      END FILE
*********************************************************************************************************/
