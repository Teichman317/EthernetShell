#ifndef _ENCODERS_H_
#define _ENCODERS_H_


#include <avr/io.h>
#include <stdint.h>


#define ENCODER_COUNT   (11)

// NAV_SRC_ENCODER
#define ENCODER1_DDR    (DDRE)
#define ENCODER1_PIN    (PINE)
#define ENCODER1_PORT   (PORTE)
#define ENCODER1_MASK   (0xC0)
#define ENCODER1_SHIFT  (6)

// NAV_OBS_ENCODER
#define ENCODER2_DDR    (DDRE)
#define ENCODER2_PIN    (PINE)
#define ENCODER2_PORT   (PORTE)
#define ENCODER2_MASK   (0x03)
#define ENCODER2_SHIFT  (0)

// BRG1_ENCODER
#define ENCODER3_DDR    (DDRE)
#define ENCODER3_PIN    (PINE)
#define ENCODER3_PORT   (PORTE)
#define ENCODER3_MASK   (0x30)
#define ENCODER3_SHIFT  (4)

// BRG2_ENCODER
#define ENCODER4_DDR   (DDRC)
#define ENCODER4_PIN   (PINC)
#define ENCODER4_PORT  (PORTC)
#define ENCODER4_MASK  (0x0C)
#define ENCODER4_SHIFT (2)

// REF_SEL_ENCODER
#define ENCODER5_DDR   (DDRC)
#define ENCODER5_PIN   (PINC)
#define ENCODER5_PORT  (PORTC)
#define ENCODER5_MASK  (0x03)
#define ENCODER5_SHIFT (0)

// REF_ADJ_ENCODER
#define ENCODER6_DDR   (DDRF)
#define ENCODER6_PIN   (PINF)
#define ENCODER6_PORT  (PORTF)
#define ENCODER6_MASK  (0x03)
#define ENCODER6_SHIFT (0)

// P_SYNC_RALT_ENCODER
#define ENCODER7_DDR   (DDRF)
#define ENCODER7_PIN   (PINF)
#define ENCODER7_PORT  (PORTF)
#define ENCODER7_MASK  (0x0C)
#define ENCODER7_SHIFT (2)

// P_SYNC_ALTP_ENCODER
#define ENCODER8_DDR   (DDRD)
#define ENCODER8_PIN   (PIND)
#define ENCODER8_PORT  (PORTD)
#define ENCODER8_MASK  (0x30)
#define ENCODER8_SHIFT (4)

// P_SYNC_ALT_ENCODER
#define ENCODER9_DDR   (DDRD)
#define ENCODER9_PIN   (PIND)
#define ENCODER9_PORT  (PORTD)
#define ENCODER9_MASK  (0xC0)
#define ENCODER9_SHIFT (6)

// P_SYNC_IAS_ENCODER
#define ENCODER10_DDR   (DDRF)
#define ENCODER10_PIN   (PINF)
#define ENCODER10_PORT  (PORTF)
#define ENCODER10_MASK  (0xC0)
#define ENCODER10_SHIFT (6)

// P_SYNC_HDG_ENCODER
#define ENCODER11_DDR   (DDRC)
#define ENCODER11_PIN   (PINC)
#define ENCODER11_PORT  (PORTC)
#define ENCODER11_MASK  (0x30)
#define ENCODER11_SHIFT (4)


#define NAV_SRC_ENCODER     (1)
#define NAV_OBS_ENCODER     (2)
#define BRG1_ENCODER        (3)
#define BRG2_ENCODER        (4)
#define REF_SEL_ENCODER     (5)
#define REF_ADJ_ENCODER     (6)
#define P_SYNC_RALT_ENCODER (7)
#define P_SYNC_ALTP_ENCODER (8)
#define P_SYNC_ALT_ENCODER  (9)
#define P_SYNC_IAS_ENCODER  (10)
#define P_SYNC_HDG_ENCODER  (11)


/* Prototypes */

void initEncoders(void);
uint8_t invertEncoder(uint8_t);
void readEncoders(uint8_t []);
void updateEncoders(void);
int8_t compareGreycodes(uint8_t, uint8_t);


#endif // _ENCODERS_H_
