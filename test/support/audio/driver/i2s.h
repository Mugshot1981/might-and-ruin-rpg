#pragma once
#include <stdint.h>
#include <stddef.h>
using i2s_mode_t=int;
enum {I2S_MODE_MASTER=1,I2S_MODE_TX=2,I2S_BITS_PER_SAMPLE_16BIT=16,I2S_CHANNEL_FMT_RIGHT_LEFT=0,I2S_COMM_FORMAT_STAND_I2S=0,I2S_NUM_0=0,I2S_PIN_NO_CHANGE=-1,ESP_OK=0};
struct i2s_config_t{int mode,sample_rate,bits_per_sample,channel_format,communication_format,intr_alloc_flags,dma_buf_count,dma_buf_len;bool use_apll;int tx_desc_auto_clear,fixed_mclk;};
struct i2s_pin_config_t{int mck_io_num,bck_io_num,ws_io_num,data_out_num,data_in_num;};
int i2s_driver_install(int,const i2s_config_t*,int,void*);
int i2s_set_pin(int,const i2s_pin_config_t*);
int i2s_driver_uninstall(int);
int i2s_zero_dma_buffer(int);
int i2s_write(int,const void*,size_t,size_t*,uint32_t);
