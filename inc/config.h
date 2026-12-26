#ifndef CONFIG_H
#define CONFIG_H

#define DSP_ANODE_1 3
#define DSP_ANODE_2 4 
#define DSP_PIN_A 5
#define DSP_PIN_B 6
#define DSP_PIN_C 7
#define DSP_PIN_D 8
#define DSP_PIN_E 10
#define DSP_PIN_F 9
#define DSP_PIN_G 11

#define ENC_PIN_A 0
#define ENC_PIN_B 1

#define DSP_ANODES_MASK (1u << DSP_ANODE_1) | (1u << DSP_ANODE_2)
#define DSP_CATHODES_MASK (1u << DSP_PIN_A) | (1u << DSP_PIN_B) | (1u << DSP_PIN_C) | \
                          (1u << DSP_PIN_D) | (1u << DSP_PIN_E) | (1u << DSP_PIN_F) | \
                          (1u << DSP_PIN_G)

#endif