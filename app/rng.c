#include "rng.h"
#include "hal_adc.h"
#include "hal_time.h"
#include <string.h>
#include <stdint.h>

static uint32_t rng_state; 
static uint32_t sram_noise_word;
uint8_t k = 2;


static uint32_t collect_entropy(void) {
    uint32_t seed = 0; 

    for (int n = 0; n < 8; n++) { 
        //adc (темп.датчик)
        uint16_t val = hal_adc_read_random();
        uint8_t bn = val & ((1 << k) - 1);
        hal_delay_ms(1);
    
        // Timer jitter
        uint32_t t = hal_time_us();
        uint8_t cn =  t & ((1 << k) - 1);
        hal_delay_ms(1);

        //SRAM
        uint8_t dn = (sram_noise_word >> n) & ((1 << k) - 1);

        uint8_t en = bn ^ cn ^ dn;
        seed |= ((uint32_t)en) << n;
        return seed ? seed : 0xA5A5A5A5u;
    }
}

void rng_init(void) {
    uint32_t seed = collect_entropy();
    rng_state = seed;
}

void rng_reseed(void) {
    uint32_t new_seed = collect_entropy();
    rng_state ^= new_seed;  
    if (rng_state == 0) rng_state = 0xA5A5A5A5u;
}

uint32_t rng_u32(void) {
    // xorshift32
    rng_state ^= rng_state << 13;
    rng_state ^= rng_state >> 17;
    rng_state ^= rng_state << 5;
    return rng_state;
}

void rng_bytes(uint8_t *dst, size_t n) {
    for (size_t i = 0; i < n; i += 4) {
        uint32_t v = rng_u32();
        size_t copy = (n - i >= 4) ? 4 : (n - i); 
        memcpy(&dst[i], &v, copy);
    }
}
