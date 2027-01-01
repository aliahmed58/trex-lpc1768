/* Includes ------------------------------------------------------------------*/
#include "lcd.h"
#include "game.h"
#include "sprite.h"
#include <stdint.h>

#include "lcd.h"
#include "util.h"
#include <stddef.h>

// Mask for LCD data
#define LCD_DATA_MASK 0xFF

// Configure LCD control pins
static void LcdConfig(void) {
    LPC_PINCON->PINSEL1 &= ~0x03FFF000;
	LPC_GPIO0->FIODIR |= 0x03F80000;
	LPC_GPIO0->FIOSET = 0x03F80000;
}

// Send data to LCD
static void LcdSend(uint16_t data) {
	LPC_GPIO2->FIODIR |= LCD_DATA_MASK;

	LCD_DIR(1);
	LCD_EN(0);
    
    LPC_GPIO2->FIOCLR = 0xFF;
    LPC_GPIO2->FIOSET = data & 0xFF;

	LCD_LE(1);
    LCD_LE(0);
    
    LPC_GPIO2->FIOCLR = 0xFF;
    LPC_GPIO2->FIOSET = (data >> 8) & 0xFF;
}

// Approximate delay in cycles
static void WaitCycle(volatile int count) {
	while (count--);
}

// Read data from LCD
static uint16_t LcdRead(void) {
	uint16_t value;

	LPC_GPIO2->FIODIR &= ~LCD_DATA_MASK;

	LCD_DIR(0);
	LCD_EN(0);
	WaitCycle(30);

	value = LPC_GPIO2->FIOPIN0;

	LCD_EN(1);
	WaitCycle(30);

	value = (value << 8) | LPC_GPIO2->FIOPIN0;

	LCD_DIR(1);

	return value;
}

// Write register index
static void LcdWriteIndex(uint16_t index) {
	LCD_CS(0);
	LCD_RS(0);
	LCD_RD(1);

	LcdSend(index);
	WaitCycle(22);

	LCD_WR(0);
	WaitCycle(1);
	LCD_WR(1);

	LCD_CS(1);
}

// Write register data
static void LcdWriteData(uint16_t data) {
	LCD_CS(0);
	LCD_RS(1);

	LcdSend(data);

	LCD_WR(0);
	WaitCycle(1);
	LCD_WR(1);

	LCD_CS(1);
}

// Read register data
static uint16_t LcdReadData(void) {
	uint16_t value;

	LCD_CS(0);
	LCD_RS(1);
	LCD_WR(1);
	LCD_RD(0);

	value = LcdRead();

	LCD_RD(1);
	LCD_CS(1);

	return value;
}

// Write LCD register
static void LcdWriteReg(uint16_t reg, uint16_t value) {
	LcdWriteIndex(reg);
	LcdWriteData(value);
}

// Read LCD register
static uint16_t LcdReadReg(uint16_t reg) {
	LcdWriteIndex(reg);
	return LcdReadData();
}

// Set LCD cursor position
static void LcdSetCursor(uint16_t x, uint16_t y) {
	LcdWriteReg(0x0020, x);
	LcdWriteReg(0x0021, y);
}

// Approximate delay in milliseconds
static void WaitMs(uint16_t ms) {
	volatile uint16_t i;
	volatile uint16_t j;

	for (i = 0; i < ms; i++) {
		for (j = 0; j < 1141; j++);
	}
}

void LCD_Initialization(void) {
	uint16_t deviceCode;

	// Configure LCD control pins
	LcdConfig();
	WaitMs(100);

	// Get device code
	deviceCode = LcdReadReg(0x0000);
	
	// Ensure device code matches
	if(deviceCode != 0x9325 && deviceCode != 0x9328) return;

	// Setup LCD
	LcdWriteReg(0x00E7, 0x0010);
	LcdWriteReg(0x0000, 0x0001);
	LcdWriteReg(0x0001, 0x0100);
	LcdWriteReg(0x0002, 0x0700);
	LcdWriteReg(0x0003, 0x1030);
	LcdWriteReg(0x0004, 0x0000);
	LcdWriteReg(0x0008, 0x0207);
	LcdWriteReg(0x0009, 0x0000);
	LcdWriteReg(0x000A, 0x0000);
	LcdWriteReg(0x000C, 0x0001);
	LcdWriteReg(0x000D, 0x0000);
	LcdWriteReg(0x000F, 0x0000);

	// Power-on sequence
	LcdWriteReg(0x0010, 0x0000);
	LcdWriteReg(0x0011, 0x0007);
	LcdWriteReg(0x0012, 0x0000);
	LcdWriteReg(0x0013, 0x0000);
	WaitMs(50);

	LcdWriteReg(0x0010, 0x1590);
	LcdWriteReg(0x0011, 0x0227);
	WaitMs(50);

	LcdWriteReg(0x0012, 0x009C);
	WaitMs(50);

	LcdWriteReg(0x0013, 0x1900);
	LcdWriteReg(0x0029, 0x0023);
	LcdWriteReg(0x002B, 0x000E);
	WaitMs(50);

	LcdWriteReg(0x0020, 0x0000);
	LcdWriteReg(0x0021, 0x0000);
	WaitMs(50);

	// Display configuration
	LcdWriteReg(0x0030, 0x0007);
	LcdWriteReg(0x0031, 0x0707);
	LcdWriteReg(0x0032, 0x0006);
	LcdWriteReg(0x0035, 0x0704);
	LcdWriteReg(0x0036, 0x1F04);
	LcdWriteReg(0x0037, 0x0004);
	LcdWriteReg(0x0038, 0x0000);
	LcdWriteReg(0x0039, 0x0706);
	LcdWriteReg(0x003C, 0x0701);
	LcdWriteReg(0x003D, 0x000F);
	WaitMs(50);

	// Display window
	LcdWriteReg(0x0050, 0x0000);
	LcdWriteReg(0x0051, 0x00EF);
	LcdWriteReg(0x0052, 0x0000);
	LcdWriteReg(0x0053, 0x013F);

	LcdWriteReg(0x0060, 0xA700);
	LcdWriteReg(0x0061, 0x0001);
	LcdWriteReg(0x006A, 0x0000);

	// Panel control
	LcdWriteReg(0x0080, 0x0000);
	LcdWriteReg(0x0081, 0x0000);
	LcdWriteReg(0x0082, 0x0000);
	LcdWriteReg(0x0083, 0x0000);
	LcdWriteReg(0x0084, 0x0000);
	LcdWriteReg(0x0085, 0x0000);

	LcdWriteReg(0x0090, 0x0010);
	LcdWriteReg(0x0092, 0x0000);
	LcdWriteReg(0x0093, 0x0003);
	LcdWriteReg(0x0095, 0x0110);
	LcdWriteReg(0x0097, 0x0000);
	LcdWriteReg(0x0098, 0x0000);

	// Turn display on
	LcdWriteReg(0x0007, 0x0133);

	LcdWriteReg(0x0020, 0x0000);
	LcdWriteReg(0x0021, 0x0000);
}

void LCD_Clear(uint16_t col) {
	// Cursor to top
	LcdSetCursor(0,0); 
	
	// Clear screen
	LcdWriteIndex(0x0022);
	uint32_t index;
	for(index = 0; index < MAX_X * MAX_Y; index++) {
		LcdWriteData(col);
	}
}


/******************************************************************************
 * Function Name  : LCD_BGR2RGB
 * Description    : RRRRRGGGGGGBBBBB ?? BBBBBGGGGGGRRRRR ??
 * Input          : - color: BRG ???
 * Output         : None
 * Return         : RGB ???
 * Attention		 : ??????
 *******************************************************************************/
static uint16_t LCD_BGR2RGB(uint16_t color) {
  uint16_t r, g, b, rgb;

  b = (color >> 0) & 0x1f;
  g = (color >> 5) & 0x3f;
  r = (color >> 11) & 0x1f;

  rgb = (b << 11) + (g << 5) + (r << 0);

  return (rgb);
}


void LCD_WriteRow(uint16_t x0, uint16_t y0, uint16_t len, uint16_t *buffer) {
  uint16_t i;
  LcdSetCursor(x0, y0);
  LcdWriteIndex(0x0022);
  for (i = 0; i < len; i++) {
    LcdWriteData(buffer[i]);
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
    grnd_buffer[i] = FG_COLOR;
  }
  LCD_WriteRow(start_x, y, (uint16_t)(end_x - start_x + 1), grnd_buffer);
}

void LCD_BlitSprite(int x, int y, const SpriteRect *sprite_rect,
                    uint16_t mask) {
  
  int src_x_off = 0;
  int src_y_off = 0;
  int draw_w = sprite_rect->w;
  int draw_h = sprite_rect->h;

  if (x < 0) {
    src_x_off = -x;
    draw_w += x; /* x is negative, so this shrinks draw_w */
    x = 0;
  }
  if (y < 0) {
    src_y_off = -y;
    draw_h += y; /* y is negative, so this shrinks draw_h */
    y = 0;
  }
  if (x + draw_w > SCREEN_WIDTH) {
    draw_w = SCREEN_WIDTH - x;
  }
  if (y + draw_h > SCREEN_HEIGHT) {
    draw_h = SCREEN_HEIGHT - y;
  }
  if (draw_w <= 0 || draw_h <= 0) {
    return;
  }

  uint16_t buffer[MAX_SPRITE_W];
  uint32_t stride = SPRITE_SHEET_WIDTH / SPRITE_PIXELS_PER_BYTE;
  int clear_mode = (mask == 0xFFFF);

  int byte_w = CEIL_DIV(sprite_rect->w, SPRITE_PIXELS_PER_BYTE);
  int row, col, i;
  for (row = 0; row < draw_h; row ++) {
    uint32_t src_y = (uint32_t)(sprite_rect->y + row + src_y_off);
    uint32_t src_row = src_y * stride;

    for (col = 0; col < draw_w; col ++) {
      uint16_t color;
      if (clear_mode) {
        color = BG_COLOR;
      } else {
        uint32_t src_x = (uint32_t)(sprite_rect->x + src_x_off + col);
        uint8_t byte4pixel = sprite_data[src_row + (src_x >> 2)];
        uint8_t code = (byte4pixel >> ((src_x & 3) * SPRITE_BITS_PER_PIXEL)) & 0x03U;
        color = sprite_palette[code];
      }
      if ((row + y) == GROUND_Y) {
        color = FG_COLOR;
      }
      buffer[col] = color;
    }
    LCD_WriteRow(x, row + y, draw_w, buffer);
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

  LCD_BlitSprite((int)x, (int)y, &rect, 0);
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
    x_offset += CHAR_W + CHAR_GAP;
    str++;
  }
}

/* w must be <= MAX_SPRITE_W */
void LCD_ClearRect(int x, int y, int w, int h) {
  uint16_t buffer[MAX_SPRITE_W];
  int x0 = MAX(x, 0);
  int y0 = MAX(y, 0);
  int x1 = MIN(x + w, SCREEN_WIDTH);
  int y1 = MIN(y + h, SCREEN_HEIGHT);

  if (x0 >= x1 || y0 >= y1) {
    return;
  }
  int row;
  for (row = y0; row < y1; row++) {
    /* assumes GROUND_Y is a screen row */
    uint16_t color = (row == GROUND_Y) ? LINE_COLOR : BG_COLOR;
    int i;
    for (i = 0; i < x1 - x0; i++) {
      buffer[i] = color;
    }
    LCD_WriteRow(x0, row, x1 - x0, buffer);
  }
}

/* Clears the parts of the old rect that the new rect doesn't cover. */
void LCD_ClearExposed(int ox, int oy, int ow, int oh,
                             int nx, int ny, int nw, int nh) {
  int top = MAX(oy, ny);
  int bottom = MIN(oy + oh, ny + nh);

  if (top >= bottom || MAX(ox, nx) >= MIN(ox + ow, nx + nw)) {
    LCD_ClearRect(ox, oy, ow, oh); /* no overlap */
    return;
  }
  LCD_ClearRect(ox, oy, ow, top - oy);                         /* above */
  LCD_ClearRect(ox, bottom, ow, oy + oh - bottom);             /* below */
  LCD_ClearRect(ox, top, nx - ox, bottom - top);               /* left */
  LCD_ClearRect(nx + nw, top, ox + ow - nx - nw, bottom - top); /* right */
}

/*********************************************************************************************************
      END FILE
*********************************************************************************************************/
