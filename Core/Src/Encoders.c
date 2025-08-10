#include "Encoders.h"


uint8_t encoderPositions[ENCODER_COUNT + 1]  = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
uint8_t previousGreycodes[ENCODER_COUNT + 1] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };


inline void initEncoders(void)
{
  ENCODER1_DDR  &= ~ENCODER1_MASK;
  ENCODER1_PORT |= ENCODER1_MASK;

  ENCODER2_DDR  &= ~ENCODER2_MASK;
  ENCODER2_PORT |= ENCODER2_MASK;

  ENCODER3_DDR  &= ~ENCODER3_MASK;
  ENCODER3_PORT |= ENCODER3_MASK;

  ENCODER4_DDR  &= ~ENCODER4_MASK;
  ENCODER4_PORT |= ENCODER4_MASK;

  ENCODER5_DDR  &= ~ENCODER5_MASK;
  ENCODER5_PORT |= ENCODER5_MASK;

  ENCODER6_DDR  &= ~ENCODER6_MASK;
  ENCODER6_PORT |= ENCODER6_MASK;

  ENCODER7_DDR  &= ~ENCODER7_MASK;
  ENCODER7_PORT |= ENCODER7_MASK;

  ENCODER8_DDR  &= ~ENCODER8_MASK;
  ENCODER8_PORT |= ENCODER8_MASK;

  ENCODER9_DDR  &= ~ENCODER9_MASK;
  ENCODER9_PORT |= ENCODER9_MASK;

  ENCODER10_DDR  &= ~ENCODER10_MASK;
  ENCODER10_PORT |= ENCODER10_MASK;

  ENCODER11_DDR  &= ~ENCODER11_MASK;
  ENCODER11_PORT |= ENCODER11_MASK;


  readEncoders(previousGreycodes);

} // initEncoders(void)


inline uint8_t invertEncoder(uint8_t greycode)
{
  greycode = (((greycode & 0x01) << 1) | ((greycode & 0x02) >> 1));

  return greycode;

} // uint8_t invertEncoder(uint8_t)


inline void readEncoders(uint8_t greycodes[])
{
  greycodes[NAV_SRC_ENCODER]     = (uint8_t)((~ENCODER1_PIN & ENCODER1_MASK) >> ENCODER1_SHIFT);
  greycodes[NAV_OBS_ENCODER]     = invertEncoder((uint8_t)((~ENCODER2_PIN & ENCODER2_MASK) >> ENCODER2_SHIFT));
  greycodes[BRG1_ENCODER]        = invertEncoder((uint8_t)((~ENCODER3_PIN & ENCODER3_MASK) >> ENCODER3_SHIFT));
  greycodes[BRG2_ENCODER]        = (uint8_t)((~ENCODER4_PIN & ENCODER4_MASK) >> ENCODER4_SHIFT);
  greycodes[REF_SEL_ENCODER]     = (uint8_t)((~ENCODER5_PIN & ENCODER5_MASK) >> ENCODER5_SHIFT);
  greycodes[REF_ADJ_ENCODER]     = invertEncoder((uint8_t)((~ENCODER6_PIN & ENCODER6_MASK) >> ENCODER6_SHIFT));
  greycodes[P_SYNC_RALT_ENCODER] = invertEncoder((uint8_t)((~ENCODER7_PIN & ENCODER7_MASK) >> ENCODER7_SHIFT));
  greycodes[P_SYNC_ALTP_ENCODER] = invertEncoder((uint8_t)((~ENCODER8_PIN & ENCODER8_MASK) >> ENCODER8_SHIFT));
  greycodes[P_SYNC_ALT_ENCODER]  = invertEncoder((uint8_t)((~ENCODER9_PIN & ENCODER9_MASK) >> ENCODER9_SHIFT));
  greycodes[P_SYNC_IAS_ENCODER]  = invertEncoder((uint8_t)((~ENCODER10_PIN & ENCODER10_MASK) >> ENCODER10_SHIFT));
  greycodes[P_SYNC_HDG_ENCODER]  = (uint8_t)((~ENCODER11_PIN & ENCODER11_MASK) >> ENCODER11_SHIFT);

} // readEncoders(uint8_t [])


inline void updateEncoders(void)
{
  uint8_t currentGreycodes[ENCODER_COUNT + 1];


  readEncoders(currentGreycodes);

  for (uint8_t index = 1; (index <= ENCODER_COUNT); index++)
  {
    encoderPositions[index] += compareGreycodes(previousGreycodes[index], currentGreycodes[index]);

    previousGreycodes[index] = currentGreycodes[index];
  }

} // updateEncoders(void)


inline int8_t compareGreycodes(uint8_t previousGreycode, uint8_t currentGreycode)
{
  int8_t direction = 0;


  switch (previousGreycode)
  {
    case 0x00 :
      if (currentGreycode == 0x02) direction = 1;
      else if (currentGreycode == 0x01) direction = -1;
      break;
    case 0x02 :
      if (currentGreycode == 0x03) direction = 1;
      else if (currentGreycode == 0x00) direction = -1;
      break;
    case 0x03 :
      if (currentGreycode == 0x01) direction = 1;
      else if (currentGreycode == 0x02) direction = -1;
      break;
    case 0x01 :
      if (currentGreycode == 0x00) direction = 1;
      else if (currentGreycode == 0x03) direction = -1;
      break;
  }

  return direction;

} // int8_t compareGreycodes(uint8_t, uint8_t)
