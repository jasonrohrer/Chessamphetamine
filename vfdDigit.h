/*
  Include in your C code wherever like so:

      #include "vfdDigit.h"

  Include exactly once, in one .c file, like so, to compile in the
  implementation:

      #define VFD_DIGIT_IMPLEMENTATION
      #include "vfdDigit.h"

*/

#ifndef VFD_DIGIT_H_INCLUDED
#define VFD_DIGIT_H_INCLUDED


typedef enum{ VFD_BLUE,
              VFD_GREEN,
              VFD_ORANGE,
              VFD_NUM_STYLES } VFDStyle;


void vfdDigitInit( void );


void vfdDigitDraw( int  inDigit,
                   int  inCenterX,
                   int  inCenterY );


void vfdDigitDrawLetter( char  inLetter,
                         int   inCenterX,
                         int   inCenterY );


void vfdDigitDrawNumber( int  inNumber,
                         int  inNumDigits,
                         int  inCenterX,
                         int  inCenterY );

void vfdDrawRuble( int  inCenterX,
                   int  inCenterY );

void vfdDrawDollar( int  inCenterX,
                    int  inCenterY );

/* defaults to VFD_BLUE */
void vfdSetStyle( VFDStyle  inStyle );


/* defaults to off, where dim segments drawn behind lit segments

   if on, dim segments are not drawn */
void vfdToggleGlowOnly( char  inGlowOnly );




#endif



#ifdef  VFD_DIGIT_IMPLEMENTATION

#ifndef VFD_DIGIT_IMPLEMENTATION_INCLUDED
#define VFD_DIGIT_IMPLEMENTATION_INCLUDED


#define  NUM_SEGMENTS  7

static  int   vfdSegmentSprites[ VFD_NUM_STYLES ][ NUM_SEGMENTS ];
static  int   vfdDimSprite;
static  int   vfdRubleSprite;
static  int   vfdDollarSprite;
static  int   vfdCurrentStyle   =  0;
static  char  vfdGlowOnly       =  0;



static  const char  *vfdBankSuffix[ VFD_NUM_STYLES ]  =  { ".tga",
                                                           "g.tga",
                                                           "o.tga" };


/* x, then y, from center */
static  int  vfdSegmentOffsets[ NUM_SEGMENTS ][ 2 ] = { {  2, -7 },
                                                        {  6, -3 },
                                                        {  0,  0 },
                                                        { -3, -4 },
                                                        {  4,  4 },
                                                        { -1,  7 },
                                                        { -5,  4 } };


/* maps digits from 0..9 to which segments are on */
static  char  vfdDigitMapping [ 10  ][ NUM_SEGMENTS ] =
                 { { 1, 1, 0, 1, 1, 1, 1 },
                   { 0, 1, 0, 0, 1, 0, 0 },
                   { 1, 1, 1, 0, 0, 1, 1 },
                   { 1, 1, 1, 0, 1, 1, 0 },
                   { 0, 1, 1, 1, 1, 0, 0 },
                   { 1, 0, 1, 1, 1, 1, 0 },
                   { 1, 0, 1, 1, 1, 1, 1 },
                   { 1, 1, 0, 0, 1, 0, 0 },
                   { 1, 1, 1, 1, 1, 1, 1 },
                   { 1, 1, 1, 1, 1, 0, 0 } };

  

/* maps non-extended ASCII characters to which segments are on
   not all characters in ASCII table supported (some may be blank) */
static  char  vfdLetterMapping[ 127 ][ NUM_SEGMENTS ];

#define MAKE_VFD_LETTER_MAPPING( inChar, \
                                 inOn0, inOn1, inOn2, inOn3, \
                                 inOn4, inOn5, inOn6 ) \
           vfdLetterMapping[ inChar ][ 0 ] = inOn0; \
           vfdLetterMapping[ inChar ][ 1 ] = inOn1; \
           vfdLetterMapping[ inChar ][ 2 ] = inOn2; \
           vfdLetterMapping[ inChar ][ 3 ] = inOn3; \
           vfdLetterMapping[ inChar ][ 4 ] = inOn4; \
           vfdLetterMapping[ inChar ][ 5 ] = inOn5; \
           vfdLetterMapping[ inChar ][ 6 ] = inOn6;



void vfdDigitInit( void ) {

    int  i;
    int  b;
    int  c;
    

    vfdDimSprite = maxigin_initSprite( "vfdDim.tga" );

    for( b = 0;
         b < VFD_NUM_STYLES;
         b   ++ ) {

        for( i = 0;
             i < NUM_SEGMENTS;
             i   ++ ) {

            const char  *fileName  =
                maxigin_stringConcat3( "vfdSegment",
                                       maxigin_intToString( i + 1 ),
                                       vfdBankSuffix[ b ] );

            vfdSegmentSprites[ b ][ i ] = maxigin_initSprite( fileName );

            maxigin_initMakeGlowSprite( vfdSegmentSprites[ b ][ i ],
                                        4,
                                        2 );
            }
        }
    

    for( c = 0;
         c < 127;
         c   ++ ) {
        
        for( i = 0;
             i < NUM_SEGMENTS;
             i   ++ ) {

            vfdLetterMapping[ c ][ i ] = 0;
            }
        }
    MAKE_VFD_LETTER_MAPPING( ' ', 0, 0, 0, 0, 0, 0, 0 );
    MAKE_VFD_LETTER_MAPPING( 'A', 1, 1, 1, 1, 1, 0, 1 );
    MAKE_VFD_LETTER_MAPPING( 'B', 0, 0, 1, 1, 1, 1, 1 );
    MAKE_VFD_LETTER_MAPPING( 'C', 1, 0, 0, 1, 0, 1, 1 );
    MAKE_VFD_LETTER_MAPPING( 'D', 0, 1, 1, 0, 1, 1, 1 );
    MAKE_VFD_LETTER_MAPPING( 'E', 1, 0, 1, 1, 0, 1, 1 );
    MAKE_VFD_LETTER_MAPPING( 'F', 1, 0, 1, 1, 0, 0, 1 );
    MAKE_VFD_LETTER_MAPPING( 'G', 1, 1, 1, 1, 1, 1, 0 );
    MAKE_VFD_LETTER_MAPPING( 'H', 0, 1, 1, 1, 1, 0, 1 );
    MAKE_VFD_LETTER_MAPPING( 'I', 0, 1, 0, 0, 1, 0, 0 );
    MAKE_VFD_LETTER_MAPPING( 'J', 0, 1, 0, 0, 1, 1, 1 );
    MAKE_VFD_LETTER_MAPPING( 'L', 0, 0, 0, 1, 0, 1, 1 );
    MAKE_VFD_LETTER_MAPPING( 'N', 1, 1, 0, 1, 1, 0, 1 );
    MAKE_VFD_LETTER_MAPPING( 'O', 1, 1, 0, 1, 1, 1, 1 );
    MAKE_VFD_LETTER_MAPPING( 'P', 1, 1, 1, 1, 0, 0, 1 );
    MAKE_VFD_LETTER_MAPPING( 'Q', 1, 1, 1, 1, 1, 0, 0 );
    MAKE_VFD_LETTER_MAPPING( 'R', 0, 0, 1, 0, 0, 0, 1 );
    MAKE_VFD_LETTER_MAPPING( 'S', 1, 0, 1, 1, 1, 1, 0 );
    MAKE_VFD_LETTER_MAPPING( 'U', 0, 1, 0, 1, 1, 1, 1 );
    MAKE_VFD_LETTER_MAPPING( 'Y', 0, 1, 1, 1, 1, 1, 0 );
    MAKE_VFD_LETTER_MAPPING( 'Z', 1, 1, 1, 0, 0, 1, 1 );

    /* lower case letters just copy upper case letters */
    for( c =  'A';
         c <= 'Z';
         c    ++ ) {

        for( i = 0;
             i < NUM_SEGMENTS;
             i   ++ ) {

            vfdLetterMapping[ c + 32 ][ i ] = vfdLetterMapping[ c ][ i ];
            }
        }

    vfdRubleSprite = maxigin_initSprite( "vfdRuble.tga" );

    vfdDollarSprite = maxigin_initSprite( "vfdDollar.tga" );

    maxigin_initMakeGlowSprite( vfdRubleSprite,
                                4,
                                2 );
    maxigin_initMakeGlowSprite( vfdDollarSprite,
                                4,
                                2 );
    }


static void vfdSegmentDraw( int  inSegmentNumber,
                            int  inCenterX,
                            int  inCenterY ) {
    if( vfdGlowOnly ) {
        maxigin_drawSpriteGlowOnly(
            vfdSegmentSprites[ vfdCurrentStyle ][ inSegmentNumber ],
            inCenterX + vfdSegmentOffsets[ inSegmentNumber ][ 0 ],
            inCenterY + vfdSegmentOffsets[ inSegmentNumber ][ 1 ] );
        }
    else {

        maxigin_drawSprite(
            vfdSegmentSprites[ vfdCurrentStyle ][ inSegmentNumber ],
            inCenterX + vfdSegmentOffsets[ inSegmentNumber ][ 0 ],
            inCenterY + vfdSegmentOffsets[ inSegmentNumber ][ 1 ] );
        }
    }



static void vfdDrawFromMapping( int   inCenterX,
                                int   inCenterY,
                                char  inMapping[][ NUM_SEGMENTS ],
                                int   inMapIndex ) {

    int  i;

    maxigin_drawResetColor();

    if( ! vfdGlowOnly ) {
        maxigin_drawSetAlpha( 92 );


        maxigin_drawSprite( vfdDimSprite,
                            inCenterX,
                            inCenterY );

        maxigin_drawSetAlpha( 255 );
        }
    
    
    for( i = 0;
         i < NUM_SEGMENTS;
         i   ++ ) {

        if( inMapping[ inMapIndex ][ i ] ) {

            vfdSegmentDraw( i,
                            inCenterX,
                            inCenterY );
            }
        }
    }



void vfdDigitDraw( int  inDigit,
                   int  inCenterX,
                   int  inCenterY ) {

    vfdDrawFromMapping( inCenterX,
                        inCenterY,
                        vfdDigitMapping,
                        inDigit );
    }



void vfdDigitDrawLetter( char  inLetter,
                         int   inCenterX,
                         int   inCenterY ) {


    vfdDrawFromMapping( inCenterX,
                        inCenterY,
                        vfdLetterMapping,
                        inLetter );
    }



void vfdDigitDrawNumber( int  inNumber,
                         int  inNumDigits,
                         int  inCenterX,
                         int  inCenterY ) {

    int   maxPlace    =  1;
    int   i;
    char  anyNonZero  =  0;
    int   totalSpacing;
    int   curX;
    int   spacing     =  15;
    
    for( i = 0;
         i < inNumDigits - 1;
         i   ++ ) {
        maxPlace *= 10;
        }

    totalSpacing = ( inNumDigits-1 ) * spacing;
    
    curX = inCenterX - totalSpacing / 2;

    for( i = 0;
         i < inNumDigits;
         i   ++ ) {

        int  digit  =  inNumber / maxPlace;

        if( digit > 0 ) {
            anyNonZero = 1;
            }

        if( digit > 9 ) {
            /* number passed in overflows the max place we can support
               just cap the last digit at 9 */
            digit = 9;
            }

        /* don't draw leading 0's, but always draw at least one 0
           if the number itself is 0 */
        if( i < inNumDigits - 1
            &&
            digit == 0
            &&
            ! anyNonZero ) {
            
            maxigin_drawSetAlpha( 92 );

            maxigin_drawSprite( vfdDimSprite,
                                curX,
                                inCenterY );
            }
        else {
            vfdDigitDraw( digit,
                          curX,
                          inCenterY );
            }

        /* if our digit was capped, this will cause remaining digits
           to be overflowed as well...  I.e... 1234  will map to 999
           if we only have 3 digits */
        inNumber -= digit * maxPlace;

        maxPlace /= 10;
        
        
        curX += spacing;
        }
        
    }



void vfdDrawRuble( int  inCenterX,
                   int  inCenterY ) {
    maxigin_drawResetColor();

    maxigin_drawSprite( vfdRubleSprite,
                        inCenterX,
                        inCenterY );
    }


void vfdDrawDollar( int  inCenterX,
                    int  inCenterY ) {
    maxigin_drawResetColor();

    maxigin_drawSprite( vfdDollarSprite,
                        inCenterX,
                        inCenterY );
    }



void vfdSetStyle( VFDStyle  inStyle ) {
    vfdCurrentStyle = inStyle;
    }



void vfdToggleGlowOnly( char  inGlowOnly ) {
    vfdGlowOnly = inGlowOnly;
    }



#endif



#endif
