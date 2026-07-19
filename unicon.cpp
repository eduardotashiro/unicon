#include <driver/i2s.h>
#include <math.h>

// Pinos I2S
#define I2S_BCK   26
#define I2S_WS    25
#define I2S_DOUT  22

#define SAMPLE_RATE     44100
#define BEEP_FREQ       4000    // frequência do beep em Hz
#define BEEP_DURATION   500     // duração do beep em ms
#define INTERVAL        2000    // intervalo entre beeps em ms

void setupI2S() {
  i2s_config_t config = {
    .mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_TX),
    .sample_rate = SAMPLE_RATE,
    .bits_per_sample = I2S_BITS_PER_SAMPLE_16BIT,
    .channel_format = I2S_CHANNEL_FMT_RIGHT_LEFT,
    .communication_format = (i2s_comm_format_t)(I2S_COMM_FORMAT_STAND_I2S),
    .intr_alloc_flags = ESP_INTR_FLAG_LEVEL1,
    .dma_buf_count = 8,
    .dma_buf_len = 64,
    .use_apll = false,
    .tx_desc_auto_clear = true
  };

  i2s_pin_config_t pins = {
    .bck_io_num = I2S_BCK,
    .ws_io_num = I2S_WS,
    .data_out_num = I2S_DOUT,
    .data_in_num = I2S_PIN_NO_CHANGE
  };

  i2s_driver_install(I2S_NUM_0, &config, 0, NULL);
  i2s_set_pin(I2S_NUM_0, &pins);
}

void playBeep() {
  const int numSamples = (SAMPLE_RATE * BEEP_DURATION) / 1000;
  int16_t sample;
  size_t bytesWritten;

  for (int i = 0; i < numSamples; i++) {
    // Gera onda senoidal
sample = (int16_t)(sin(2.0 * PI * BEEP_FREQ * i / SAMPLE_RATE) * 30000);

    int16_t stereoSample[2] = { sample, sample }; // canal esquerdo e direito
    i2s_write(I2S_NUM_0, stereoSample, sizeof(stereoSample), &bytesWritten, portMAX_DELAY);
  }
}

void setup() {
  Serial.begin(115200);
  setupI2S();
  Serial.println("I2S configurado. Iniciando teste de beep a cada 3s...");
}

void loop() {
  Serial.println("Beep!");
  playBeep();
  delay(INTERVAL - BEEP_DURATION);
}