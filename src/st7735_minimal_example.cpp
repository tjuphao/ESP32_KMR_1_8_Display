//**********************************************************************************
//include library code
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include <SPI.h>

//***********************************************************************************

/*

DISPLAY  ESP32 ACEBOTT ESP32 MAX 3.0 Controller Board
side     side      

LED-     GND
LED+     5V / VIN ( best troug some resistor like 15 Om )

SCL      22 // Default SCL pin for ESP32 of ACEBOTT ESP32 MAX 3.0 Controller Board
SDA      21 // Default SDA pin for ESP32 of ACEBOTT ESP32 MAX 3.0 Controller Board

CS       5 // could be any
A0       4 // could be any
RST      2 // could be any

VCC      3.3V
GND      GND 
*/

//define pins of TFT screen
#define TFT_CS     5
#define TFT_RST    2 
#define TFT_DC     4

#define TFT_SCLK   22
#define TFT_MOSI   21

void testdrawtext( const char *text, uint16_t color );
void testlines( uint16_t color );
void testfastlines( uint16_t color1, uint16_t color2 );
void testdrawrects( uint16_t color );
void testfillrects( uint16_t color1, uint16_t color2 );
void testfillcircles( uint8_t radius, uint16_t color );
void testdrawcircles( uint8_t radius, uint16_t color );
void testtriangles();
void testroundrects();
void tftPrintTest();
void mediabuttons();


Adafruit_ST7735 tft = Adafruit_ST7735( TFT_CS, TFT_DC, TFT_MOSI, TFT_SCLK, TFT_RST );
float p = 3.1415926;

namespace
{
	struct Spark
	{
		float x;
		float y;
		float vx;
		float vy;
		int16_t previousX;
		int16_t previousY;
		bool active;
	};

	struct Firework
	{
		float rocketX;
		float rocketY;
		float rocketPreviousY;
		float rocketVelocity;
		int16_t burstX;
		int16_t burstY;
		uint16_t color;
		uint8_t age;
		bool exploded;
		Spark sparks[14];
	};

	constexpr uint8_t kSparkCount = 14;

	uint16_t randomFireworkColor()
	{
		const uint16_t colors[] = {
			ST7735_RED,
			ST7735_YELLOW,
			ST7735_GREEN,
			ST7735_CYAN,
			ST7735_MAGENTA,
			ST7735_WHITE
		};
		return colors[random( 0, sizeof( colors ) / sizeof( colors[0] ) )];
	}

	void spawnFirework( Firework &firework )
	{
		firework.rocketX = random( 18, tft.width() - 18 );
		firework.rocketY = tft.height() - 2;
		firework.rocketPreviousY = firework.rocketY;
		firework.rocketVelocity = 3.0f + static_cast<float>( random( 0, 20 ) ) / 10.0f;
		firework.color = randomFireworkColor();
		firework.age = 0;
		firework.exploded = false;
		firework.burstX = static_cast<int16_t>( firework.rocketX );
		firework.burstY = static_cast<int16_t>( firework.rocketY );

		for( uint8_t i = 0; i < kSparkCount; ++i )
		{
			firework.sparks[i].active = false;
		}
	}

	void explodeFirework( Firework &firework )
	{
		firework.exploded = true;
		firework.age = 0;
		firework.burstX = static_cast<int16_t>( firework.rocketX );
		firework.burstY = static_cast<int16_t>( firework.rocketY );

		for( uint8_t i = 0; i < kSparkCount; ++i )
		{
			const float angle = static_cast<float>( i ) * 0.45f;
			const float speed = 0.8f + static_cast<float>( random( 0, 20 ) ) / 20.0f;
			Spark &spark = firework.sparks[i];
			spark.x = firework.rocketX;
			spark.y = firework.rocketY;
			spark.vx = cosf( angle ) * speed;
			spark.vy = sinf( angle ) * speed - 0.6f;
			spark.previousX = firework.burstX;
			spark.previousY = firework.burstY;
			spark.active = true;
		}
	}
}
//***********************************************************************************
void setup( void )
{
	Serial.begin( 115200 );//initialise serial communication at 115200 bps
	Serial.print( "ST7735 TFT grafics test" );
	tft.initR( INITR_BLACKTAB );//initialize a ST7735S chip, black tab  
	Serial.println( "Initializing..." );
	uint16_t time = millis();
	tft.fillScreen( ST7735_BLACK );
	time = millis() - time;
	Serial.println( time, DEC );
	delay( 500 );
	tft.fillScreen( ST7735_BLACK ); //large block of text
	testdrawtext( "Lorem ipsum dolor sit amet, consectetur adipiscing elit. Curabitur adipiscing ante sed nibh tincidunt feugiat. Maecenas enim massa, fringilla sed malesuada et, malesuada sit amet turpis. Sed porttitor neque ut ante pretium vitae malesuada nunc bibendum. Nullam aliquet ultrices massa eu hendrerit. Ut sed nisi lorem. In vestibulum purus a tortor imperdiet posuere. ", ST7735_WHITE );
	delay( 1000 );

	// tft print function!
	tftPrintTest();
	delay( 4000 );

#if 0
	// a single pixel
	tft.drawPixel( tft.width()/2, tft.height()/2, ST7735_GREEN );
	delay( 500 );

	// line draw test
	testlines( ST7735_YELLOW );
	delay( 500 );

	// optimized lines
	testfastlines( ST7735_RED, ST7735_BLUE );
	delay( 500 );

	testdrawrects( ST7735_GREEN );
	delay( 500 );

	testfillrects( ST7735_YELLOW, ST7735_MAGENTA );
	delay( 500 );

	tft.fillScreen( ST7735_BLACK );
	testfillcircles( 10, ST7735_BLUE );
	testdrawcircles( 10, ST7735_WHITE );
	delay( 500 );

	testroundrects();
	delay( 500 );

	testtriangles();
	delay( 500 );

	mediabuttons();
	delay( 500 );
#endif    

	Serial.println( "done" );
	randomSeed( micros() );
	delay( 1000 );
}

void loop()
{
#if 0    
	tft.invertDisplay( true );
	delay( 500 );
	tft.invertDisplay( false );
	delay( 500 );
#endif
	static Firework firework = {};
	static bool initialized = false;

	if( !initialized )
	{
		tft.fillScreen( ST7735_BLACK );
		spawnFirework( firework );
		initialized = true;
	}

	if( !firework.exploded )
	{
		tft.drawPixel( static_cast<int16_t>( firework.rocketX ), static_cast<int16_t>( firework.rocketPreviousY ), ST7735_BLACK );
		firework.rocketPreviousY = firework.rocketY;
		firework.rocketY -= firework.rocketVelocity;
		firework.rocketVelocity *= 0.985f;
		tft.drawPixel( static_cast<int16_t>( firework.rocketX ), static_cast<int16_t>( firework.rocketY ), firework.color );

		if( firework.rocketY < random( 22, 60 ) )
		{
			tft.drawPixel( static_cast<int16_t>( firework.rocketX ), static_cast<int16_t>( firework.rocketY ), ST7735_BLACK );
			explodeFirework( firework );
		}
	}
	else
	{
		for( uint8_t i = 0; i < kSparkCount; ++i )
		{
			Spark &spark = firework.sparks[i];
			if( !spark.active )
			{
				continue;
			}

			tft.drawPixel( spark.previousX, spark.previousY, ST7735_BLACK );

			spark.x += spark.vx;
			spark.y += spark.vy;
			spark.vy += 0.10f;

			const int16_t drawX = static_cast<int16_t>( spark.x );
			const int16_t drawY = static_cast<int16_t>( spark.y );
			spark.previousX = drawX;
			spark.previousY = drawY;

			if( drawX < 0 || drawX >= tft.width() || drawY < 0 || drawY >= tft.height() )
			{
				spark.active = false;
				continue;
			}

			uint16_t sparkColor = firework.color;
			if( firework.age > 10 )
			{
				sparkColor = ST7735_WHITE;
			}
			if( firework.age > 20 )
			{
				sparkColor = ST7735_YELLOW;
			}

			tft.drawPixel( drawX, drawY, sparkColor );
		}

		++firework.age;
		if( firework.age > 28 )
		{
			spawnFirework( firework );
		}
	}

	delay( 35 );
}

void testlines( uint16_t color )
{
	tft.fillScreen( ST7735_BLACK );
	for( int16_t x=0; x < tft.width(); x+=6 )
	{
		tft.drawLine( 0, 0, x, tft.height()-1, color );
	}
	for( int16_t y=0; y < tft.height(); y+=6 )
	{
		tft.drawLine( 0, 0, tft.width()-1, y, color );
	}

	tft.fillScreen( ST7735_BLACK );
	for( int16_t x=0; x < tft.width(); x+=6 )
	{
		tft.drawLine( tft.width()-1, 0, x, tft.height()-1, color );
	}
	for( int16_t y=0; y < tft.height(); y+=6 )
	{
		tft.drawLine( tft.width()-1, 0, 0, y, color );
	}

	tft.fillScreen( ST7735_BLACK );
	for( int16_t x=0; x < tft.width(); x+=6 )
	{
		tft.drawLine( 0, tft.height()-1, x, 0, color );
	}
	for( int16_t y=0; y < tft.height(); y+=6 )
	{
		tft.drawLine( 0, tft.height()-1, tft.width()-1, y, color );
	}

	tft.fillScreen( ST7735_BLACK );
	for( int16_t x=0; x < tft.width(); x+=6 )
	{
		tft.drawLine( tft.width()-1, tft.height()-1, x, 0, color );
	}
	for( int16_t y=0; y < tft.height(); y+=6 )
	{
		tft.drawLine( tft.width()-1, tft.height()-1, 0, y, color );
	}
}

void testdrawtext( const char *text, uint16_t color )
{
	tft.setCursor( 0, 0 );
	tft.setTextColor( color );
	tft.setTextWrap( true );
	tft.print( text );
}

void testfastlines( uint16_t color1, uint16_t color2 )
{
	tft.fillScreen( ST7735_BLACK );
	for( int16_t y=0; y < tft.height(); y+=5 )
	{
		tft.drawFastHLine( 0, y, tft.width(), color1 );
	}
	for( int16_t x=0; x < tft.width(); x+=5 )
	{
		tft.drawFastVLine( x, 0, tft.height(), color2 );
	}
}

void testdrawrects( uint16_t color )
{
	tft.fillScreen( ST7735_BLACK );
	for( int16_t x=0; x < tft.width(); x+=6 )
	{
		tft.drawRect( tft.width()/2 -x/2, tft.height()/2 -x/2, x, x, color );
	}
}

void testfillrects( uint16_t color1, uint16_t color2 )
{
	tft.fillScreen( ST7735_BLACK );
	for( int16_t x=tft.width()-1; x > 6; x-=6 )
	{
		tft.fillRect( tft.width()/2 -x/2, tft.height()/2 -x/2, x, x, color1 );
		tft.drawRect( tft.width()/2 -x/2, tft.height()/2 -x/2, x, x, color2 );
	}
}

void testfillcircles( uint8_t radius, uint16_t color )
{
	for( int16_t x=radius; x < tft.width(); x+=radius*2 )
	{
		for( int16_t y=radius; y < tft.height(); y+=radius*2 )
		{
			tft.fillCircle( x, y, radius, color );
		}
	}
}

void testdrawcircles( uint8_t radius, uint16_t color )
{
	for( int16_t x=0; x < tft.width()+radius; x+=radius*2 )
	{
		for( int16_t y=0; y < tft.height()+radius; y+=radius*2 )
		{
			tft.drawCircle( x, y, radius, color );
		}
	}
}

void testtriangles()
{
	tft.fillScreen( ST7735_BLACK );
	int color = 0xF800;
	int t;
	int w = tft.width()/2;
	int x = tft.height()-1;
	int y = 0;
	int z = tft.width();
	for( t = 0; t <= 15; t++ )
	{
		tft.drawTriangle( w, y, y, x, z, x, color );
		x-=4;
		y+=4;
		z-=4;
		color+=100;
	}
}

void testroundrects()
{
	tft.fillScreen( ST7735_BLACK );
	int color = 100;
	int i;
	int t;
	for( t = 0; t <= 4; t+=1 )
	{
		int x = 0;
		int y = 0;
		int w = tft.width()-2;
		int h = tft.height()-2;
		for( i = 0; i <= 16; i+=1 )
		{
			tft.drawRoundRect( x, y, w, h, 5, color );
			x+=2;
			y+=3;
			w-=4;
			h-=6;
			color+=1100;
		}
		color+=100;
	}
}

void tftPrintTest()
{
	tft.setTextWrap( false );
	tft.fillScreen( ST7735_BLACK );
	tft.setCursor( 0, 30 );
	tft.setTextColor( ST7735_RED );
	tft.setTextSize( 1 );
	tft.println( "Hello World!" );
	tft.setTextColor( ST7735_YELLOW );
	tft.setTextSize( 2 );
	tft.println( "Hello World!" );
	tft.setTextColor( ST7735_GREEN );
	tft.setTextSize( 3 );
	tft.println( "Hello World!" );
	tft.setTextColor( ST7735_BLUE );
	tft.setTextSize( 4 );
	tft.print( 1234.567 );
	delay( 1500 );
	tft.setCursor( 0, 0 );
	tft.fillScreen( ST7735_BLACK );
	tft.setTextColor( ST7735_WHITE );
	tft.setTextSize( 0 );
	tft.println( "Hello World!" );
	tft.setTextSize( 1 );
	tft.setTextColor( ST7735_GREEN );
	tft.print( p, 6 );
	tft.println( " Want pi?" );
	tft.println( " " );
	tft.print( 8675309, HEX ); // print 8,675,309 out in HEX!
	tft.println( " Print HEX!" );
	tft.println( " " );
	tft.setTextColor( ST7735_WHITE );
	tft.println( "Sketch has been" );
	tft.println( "running for: " );
	tft.setTextColor( ST7735_MAGENTA );
	tft.print( millis() / 1000 );
	tft.setTextColor( ST7735_WHITE );
	tft.print( " seconds." );
}

void mediabuttons()
{
	// play
	tft.fillScreen( ST7735_BLACK );
	tft.fillRoundRect( 25, 10, 78, 60, 8, ST7735_WHITE );
	tft.fillTriangle( 42, 20, 42, 60, 90, 40, ST7735_RED );
	delay( 500 );
	// pause
	tft.fillRoundRect( 25, 90, 78, 60, 8, ST7735_WHITE );
	tft.fillRoundRect( 39, 98, 20, 45, 5, ST7735_GREEN );
	tft.fillRoundRect( 69, 98, 20, 45, 5, ST7735_GREEN );
	delay( 500 );
	// play color
	tft.fillTriangle( 42, 20, 42, 60, 90, 40, ST7735_BLUE );
	delay( 50 );
	// pause color
	tft.fillRoundRect( 39, 98, 20, 45, 5, ST7735_RED );
	tft.fillRoundRect( 69, 98, 20, 45, 5, ST7735_RED );
	// play color
	tft.fillTriangle( 42, 20, 42, 60, 90, 40, ST7735_GREEN );
}
