# Empty C Example
This example project shows an empty configuration that can be used as a starting point to add components and functionality.

2.4. Giải thích chương trình 

 

1. Application Layer 

Mã nguồn: app_lcd.c/.h. 

1. Hàm chuyển đổi chuỗi ký tự thành ma trận  
EMSTATUS GLIB_drawStringOnLine( GLIB_Context_t *pContext,  
                                const char *pString,  
                                uint8_t line, 
                                GLIB_Align_t align,  
                                int32_t xOffset,  
                                int32_t yOffset,  
                                bool opaque ) 
Ví dụ: 
GLIB_drawStringOnLine( &glibContext, 
                        "LAB 3 SPI", 
                        currentLine++, 
                        GLIB_ALIGN_LEFT, 
                        5, 
                        5, 
                        true); 

2. Hàm truyền dữ liệu đến Memory LCD-TFT qua SPI 
EMSTATUS DMD_updateDisplay(void) 

Ví dụ: 
DMD_updateDisplay(); 

➔ Hàm DMD_updateDisplay() chưa thể hoạt động vì Memory LCD-TFT driver chưa 

hoàn tất. Đây là vấn đề cần giải quyết trong bài thực hành này. 
2. Middle Layer 

GLIB là thư viện đồ họa có thể được sử dụng để vẽ pixel, hình dạng, văn bản hoặc bitmap. 
GLIB xử lý màn hình dưới dạng ma trận pixel. Ma trận này được hiển thị với GLIB thông 
qua API có tên DMD (Dot Matrix Display) [5].  

Mã nguồn: Bao gồm các file có dạng glib_*.c/.h và dmd*.c/.h. 

3. Driver Layer 

Mã nguồn: Bao gồm các file có dạng lcd_*.c/.h. 

3.1. Các hàm chính liên quan đến SPI driver trong file lcd_spi.c/.h: 

1. Hàm khởi tạo SPI  
sl_status_t sli_memlcd_spi_init(sli_memlcd_spi_handle_t *handle, int 
baudrate, USART_ClockMode_TypeDef mode) 
{ 
  USART_InitSync_TypeDef init = USART_INITSYNC_DEFAULT; 
  USART_TypeDef *usart = handle->usart; 
 
  int usart_index = USART_NUM(usart); 
  // take note if another driver has enable RX 
  uint32_t rxpen = GPIO->USARTROUTE[usart_index].ROUTEEN & 
_GPIO_USART_ROUTEEN_RXPEN_MASK; 
 
 
  sl_clock_manager_enable_bus_clock(SL_BUS_CLOCK_GPIO); 
  sl_clock_manager_enable_bus_clock(handle->clock); 
 
  GPIO_PinModeSet((GPIO_Port_TypeDef)handle->clk_port, handle-
>clk_pin, gpioModePushPull, 0); 
  GPIO_PinModeSet((GPIO_Port_TypeDef)handle->mosi_port, handle-
>mosi_pin, gpioModePushPull, 0); 
 
  init.baudrate = baudrate; 
  init.clockMode = mode; 
  init.msbf = true; 
 
  USART_InitSync(usart, &init); 
 
  GPIO->USARTROUTE[usart_index].TXROUTE = (handle->mosi_port << 
_GPIO_USART_TXROUTE_PORT_SHIFT) 
                                          | (handle->mosi_pin << 
_GPIO_USART_TXROUTE_PIN_SHIFT); 
  GPIO->USARTROUTE[usart_index].CLKROUTE = (handle->clk_port << 
_GPIO_USART_CLKROUTE_PORT_SHIFT) 
                                           | (handle->clk_pin << 
_GPIO_USART_CLKROUTE_PIN_SHIFT); 
  GPIO->USARTROUTE[usart_index].ROUTEEN = GPIO_USART_ROUTEEN_TXPEN | 
GPIO_USART_ROUTEEN_CLKPEN | rxpen; 

 
  return SL_STATUS_OK; 
} 
 
 

2. Hàm truyền SPI  
sl_status_t sli_memlcd_spi_tx(sli_memlcd_spi_handle_t *handle, const 
void *data, unsigned len) 

3. Hàm chờ cho quá trình truyền kết thúc 
void sli_memlcd_spi_wait(sli_memlcd_spi_handle_t *handle) 
 

3.2.Các hàm chính liên quan đến Memory LCD-TFT driver trong file lcd.c/.h. 

1. Hàm cấu hình liên quan đến hàm khởi tạo SPI 
sl_status_t lcd_configure(struct sl_memlcd_t *device) 

2. Hàm power on 
sl_status_t lcd_power_on(const struct sl_memlcd_t *device, bool on) 

3. Hàm xóa 
sl_status_t lcd_clear(const struct sl_memlcd_t *device) 
{ 
  uint16_t cmd; 
 
  /* Set SCS */ 
  GPIO_PinOutSet(SL_MEMLCD_SPI_CS_PORT, SL_MEMLCD_SPI_CS_PIN); 
 
  /* SCS setup time */ 
  sl_udelay_wait(device->setup_us); 
 
  /* Send command */ 
  cmd = CMD_ALL_CLEAR; 
  sli_memlcd_spi_tx(&spi_handle, &cmd, 2); 
  sli_memlcd_spi_wait(&spi_handle); 
 
  /* SCS hold time */ 
  sl_udelay_wait(device->hold_us); 
 
  /* Clear SCS */ 
  GPIO_PinOutClear(SL_MEMLCD_SPI_CS_PORT, SL_MEMLCD_SPI_CS_PIN); 
 
  return SL_STATUS_OK;  
} 

4. Hàm truyền của LCD driver 
sl_status_t lcd_tx( const struct sl_memlcd_t *device,  
                      const void *data,  
                      unsigned int row_start,  
                      unsigned int row_count); 
   Transmit a number of rows to the memory LCD display. 
  
  @param[in] device 
    Memory LCD display device. 
  
  @param[in] data 
    Pointer to the pixel matrix buffer to draw. The format of the 
buffer 
    depends on the color mode of the memory LCD display. 
  
  @param[in] row_start 
    Start row on the display where to start drawing. First row is 0. 
  
  @param[in] row_count 
    Number of rows to draw. 
  
  @return 
    SL_STATUS_OK if there are no errors.