//Author: Margret Steele
//Class: CpE 213
//Date: 12/4/12

#include <reg52.h>
#include <stdio.h>

sbit mybit         = P1^7; //arbitrary bit
sbit printerror    = P1^6; //Flag to print error
sbit printinvalid  = P1^5; //Flag to print invalid pin message

//HI/LOW bytes used to music generation with Timer 0
unsigned char HIBYTE;
unsigned char LOWBYTE;

//Default PIN, could be changed by user 
char mypin[5] = { '5','5','5','5' };
//PIN entered
char enteredpin[5];

//Counters for various output/inputs
unsigned char pincount     = 0;
unsigned char errorcount   = 0;
unsigned char invalidcount = 0;

//Messages to output
char errormessage[31] = "Warning: There is an intruder!";
char invalidpin  [31] = "Invalid PIN entry. Try again. ";

//music functions
void aNote();
void bNote();
void cNote();
void dNote();
void delay();
void playSong();

//interrupt vector table
void ISR_X0() interrupt 0  //stopping/starting squarewave
{
	TR0 = ~TR0;
}

void ISR_T0() interrupt 1 //squarewave generation
{
	TH0   = HIBYTE;
	TL0   = LOWBYTE;
	mybit = ~mybit; //toggle bit
}

void ISR_serial() interrupt 4
{
	if( TI == 1 )
	{
		TI = 0;
		//If we should be printing the error 
		//and we haven't finished outputing the error message
		if( printerror == 1 && errorcount <= 30 )
		{
			SBUF = errormessage[errorcount];
			errorcount = errorcount + 1;	
		}
		//else if we should be printing the invalid message
		//and we haven't finished outputing the invalid message
		else if( printinvalid == 1 && invalidcount <= 30 )
		{
			SBUF = invalidpin[invalidcount];
			invalidcount = invalidcount + 1;	
		}
	}
	//Recieving data
	else if( RI == 1)
	{
		RI = 0;
		TR0 = 0;
		errorcount = 0;
		invalidcount = 0;
		printerror = 0;
		printinvalid = 0;
		//check and see if they have entered all 4 characters
		if( pincount < 4 )
		{
			enteredpin[pincount] = SBUF;
			pincount = pincount + 1;
		}
	}
}

int main()
{
	//setting flags
	printerror   = 0;
	printinvalid = 0;
	
	//setting interrupts
	IE   = 0x83;
	
	//Timer stuff
	TMOD = 0x21; 
	TH1  = -3;               
	TR1  = 1;
	TR0  = 1;
	TI   = 1;
	
	//play song
	aNote();
	delay();
	
	bNote();
	delay();
	
	cNote();
	delay();
	
	dNote();
	delay();
	
	aNote();
	delay();
	
	bNote();
	delay();
	
	bNote();
	delay();
	
	aNote();
	delay();
	
	TR0 = 0;

	//Welcome  message
	printf("Welcome to the alarm system. Please enter your PIN.\n\n");

	//Serial port stuff
	SCON = 0x50;
	TI = 0;
	ES = 1;
	
	//Buzzer timer settings
	HIBYTE  = 0xFF;
	LOWBYTE = 0x9C; 
	
	while(1)
	{
		//if they have entered the PIN
		if( pincount == 4)
		{
			//Does it match?
			if( enteredpin[0] == mypin[0] && enteredpin[1] == mypin[1] && enteredpin[2] == mypin[2] && enteredpin[3] == mypin[3] )
			{
				TR0 = 1;
				pincount = 0;
				printerror = 1;
				TI = 1;
			}
			//No it does not
			else 
			{
				TR0 = 0;
				pincount = 0;
				printinvalid = 1;
				TI = 1;
			}
		}
	}
	return 0;
}

//notes to be played
void aNote()
{
	HIBYTE  = 0xFB;
	LOWBYTE = 0x90;
	return;
}

void bNote()
{
	HIBYTE  = 0xFC;
	LOWBYTE = 0x0C;
	return;
}
	
void cNote()
{
	HIBYTE  = 0xFC;
	LOWBYTE = 0x45;
	return;
}

void dNote()
{
	HIBYTE  = 0xFC;
	LOWBYTE = 0xAD;
	return;
}

//delay framework for playing song
void delay()
{
	unsigned int i = 0;
	unsigned int j = 0;
	
	TH0 = HIBYTE;
	TL0 = LOWBYTE;
	TR0 = 1;
	
	while( i < 65000 )
	{ 
		while( j < 65000 )
		{
			j++;
		}
		i++;
  }
	TR0 = 0;
	return;
}