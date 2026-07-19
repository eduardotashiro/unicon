#include <driver/i2s.h>
#include <math.h>

#define I2S_BCK   26
#define I2S_WS    25
#define I2S_DOUT  22

#define SAMPLE_RATE 44100

void setupI2S() {
  i2s_config_t config = {
    .mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_TX),
    .sample_rate = SAMPLE_RATE,
    .bits_per_sample = I2S_BITS_PER_SAMPLE_16BIT,
    .channel_format = I2S_CHANNEL_FMT_RIGHT_LEFT,
    .communication_format = I2S_COMM_FORMAT_STAND_I2S,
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

void playTone(float freq, int duration) {

  int totalSamples = SAMPLE_RATE * duration / 1000;

  size_t bytesWritten;

  for (int i = 0; i < totalSamples; i++) {

    int16_t sample = (int16_t)(
      sin(2.0 * PI * freq * i / SAMPLE_RATE) * 25000
    );

    int16_t stereo[2] = { sample, sample };

    i2s_write(
      I2S_NUM_0,
      stereo,
      sizeof(stereo),
      &bytesWritten,
      portMAX_DELAY
    );
  }
}

void setup() {
  Serial.begin(115200);
  setupI2S();
  Serial.println("Iniciando...");
}

void loop() {

  playTone(262, 300); // Dó
  delay(40);

  playTone(294, 300); // Ré
  delay(40);

  playTone(330, 300); // Mi
  delay(40);

  playTone(349, 300); // Fá
  delay(40);

  playTone(392, 300); // Sol
  delay(40);

  playTone(440, 300); // Lá
  delay(40);

  playTone(494, 300); // Si
  delay(40);

  playTone(523, 600); // Dó

  delay(2000);
}