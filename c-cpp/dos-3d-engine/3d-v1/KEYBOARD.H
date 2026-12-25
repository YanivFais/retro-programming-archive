#ifndef __KEYBOARD_INT___H
#define __KEYBOARD_INT___H

#ifndef __cplusplus
	 #error TIME TO USE C++
#endif

#define ESC 0x01
#define BACK  0x0e
#define CTRL 0x1d
#define LSHIFT 0x2a
#define CAPS 0x3a
#define F1  0x3b
#define F2  0x3c
#define F3  0x3d
#define F4  0x3e
#define F5  0x3f
#define F6  0x40
#define F7  0x41
#define F8  0x42
#define F9  0x43
#define F10  0x44
#define F11  0xd9
#define F12  0xda
#define SCRL  0x46
#define TAB  0x0f
#define ENTER 0x1c
#define RSHIFT 0x36
#define PRINT 0x37
#define ALT  0x38
#define HOME  0x47
#define UP  0x48
#define PGUP 0x49
#define MIN  0x4a
#define LEFT  0x4b
#define MIDDLE  0x4c
#define RIGHT  0x4d
#define PLUS  0x4e
#define MINOS 0x0c
#define END  0x4f
#define DOWN  0x50
#define PGDN  0x51
#define INS 0x52
#define DEL  0x53
#define NUM  0x45

#include <stdio.h>
#include <dos.h>

	volatile char Key[128], WasKey[128];

	void interrupt NewKbdInt(...);
	void interrupt ( *OldKbdInt)(...);
	void InitKeyboard(void);
	void RestoreKeyboard(void);
	void ClearWasKey(void);
	unsigned char ScanOf(char Char2Scan);

void interrupt NewKbdInt(...)
{
	Key[inportb(0x60) % 128] = (inportb(0x60) < 128);
	if (inportb(0x60) < 128) WasKey[inportb(0x60)] = 1;
	OldKbdInt();
	pokeb(0x0040,0x001a,peekb(0x0040,0x001c));
	asm sti;
}

void InitKeyboard(void)
{
	for (unsigned char cnt=0;cnt <128;cnt++)
	{
		Key[cnt] = 0;
		WasKey[cnt] = 0;
	}
	OldKbdInt = getvect(0x09);
	setvect(0x09, (NewKbdInt));
	asm sti;
}

void RestoreKeyboard(void)
{
	setvect(0x09, OldKbdInt);
	asm sti;
}

void ClearWasKey(void)
{
	for (unsigned char cnt = 0 ; cnt <= 127;WasKey[cnt] = 0);
}

unsigned char ScanOf(char Char2Scan)
{
	unsigned char temp;
	temp = 0;
	switch (Char2Scan) {
		case  '!', '1': temp = 0x02; break;
		case 	'@', '2': temp = 0x03; break;
		case 	'#', '3': temp = 0x04; break;
		case 	'$', '4': temp = 0x05; break;
		case 	'%', '5': temp = 0x06; break;
		case 	'^', '6': temp = 0x07; break;
		case 	'&', '7': temp = 0x08; break;
		case 	'*', '8': temp = 0x09; break;
		case 	'(', '9': temp = 0x0a; break;
		case 	')', '0': temp = 0x0b; break;
		case 	'_', '-': temp = 0x0c; break;
		case 	'+', '=': temp = 0x0d; break;
		case 	'a','A': temp = 0x1e; break;
		case 	's','S': temp = 0x1f; break;
		case 	'd','D': temp = 0x20; break;
		case 	'f','F': temp = 0x21; break;
		case 	'g','G': temp = 0x22; break;
		case 	'h','H': temp = 0x23; break;
		case 	'j','J': temp = 0x24; break;
		case 	'k','K': temp = 0x25; break;
		case 	'l','L': temp = 0x26; break;
		case 	':', ';': temp = 0x27; break;
		case 	'"', '\'': temp = 0x28; break;
		case 	'~', '`': temp = 0x29; break;
		case 	' ': temp = 0x39; break;
		case 	'q','Q': temp = 0x10; break;
		case 	'w','W': temp = 0x11; break;
		case 	'e','E': temp = 0x12; break;
		case 	'r','R': temp = 0x13; break;
		case 	't','T': temp = 0x14; break;
		case 	'y','Y': temp = 0x15; break;
		case 	'u','U': temp = 0x16; break;
		case 	'i','I': temp = 0x17; break;
		case 	'o','O': temp = 0x18; break;
		case 	'p','P': temp = 0x19; break;
		case 	'{', '[': temp = 0x1a; break;
		case 	'}', ']': temp = 0x1b; break;
		case 	'|', '\\': temp = 0x2b; break;
		case 	'z','Z': temp = 0x2c; break;
		case 	'x','X': temp = 0x2d; break;
		case 	'c','C': temp = 0x2e; break;
		case 	'v','V': temp = 0x2f; break;
		case 	'b','B': temp = 0x30; break;
		case 	'n','N': temp = 0x31; break;
		case 	'm','M': temp = 0x32; break;
		case 	'<', ',': temp = 0x33; break;
		case 	'>', '.': temp = 0x34; break;
		case 	'?', '/': temp = 0x35; break;
	}
	return temp;
}

#endif