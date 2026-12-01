// Included by OpenBLT flash.c. First 16KB is the bootloader, the app gets the rest (config lives in FRAM)
static const tFlashSector flashLayout[] =
{
  { 0x08004000, 0x04000 },
  { 0x08008000, 0x08000 },
  { 0x08010000, 0x10000 },
  { 0x08020000, 0x10000 },
  { 0x08030000, 0x10000 },
};
