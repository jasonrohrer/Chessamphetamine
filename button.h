/*
  Include in your C code wherever like so:

      #include "button.h"

  Include exactly once, in one .c file, like so, to compile in the
  implementation:

      #define BUTTON_IMPLEMENTATION
      #include "button.h"

*/

#ifndef BUTTON_H_INCLUDED
#define BUTTON_H_INCLUDED



void buttonGlobalInit( int  inButtonHoveSound );



/* base sprite required
   hover and pressed sprite can be -1

   inDrawBaseUnderHover means hover sprite will be drawn on top of base sprite

   both action handles are maxigin-registered handles
   
   inPointerActionHandle  is a registered action that should trigger the button
                          when the pointer is over it, or -1.
                          
   inActionHandle         is a registered action that should trigger the button,
                          or -1

   inHintPos              0 for center, -1 for left, 1 for right
                          (Can also use -2 or 2, etc., to push farther
                           left or right.)
   
   inHintInTopLayer       1 to use maxigin_drawAddButtonHint
                          0 to use maxigin_drawButtonHintSprite directly
*/
int buttonInit( int   inBaseSprite,
                int   inHoverSprite,
                int   inPressedSprite,
                char  inDrawBaseUnderHover,
                int   inCenterX,
                int   inCenterY,
                char  inSticky,
                int   inPointerActionHandle,
                int   inActionHandle,
                char  inHintPos,
                int   inTipKey,
                char  inHintInTopLayer );




void buttonDraw( int  inButtonHandle );


void buttonDrawDisabled( int  inButtonHandle );


/* must be called every step, since the button has no
   internal stepping  to check for events */
char buttonIsNewPressed( int  inButtonHandle );

char buttonIsHover( int  inButtonHandle );


char buttonIsStuck( int  inButtonHandle );



/* only affects sticky buttons */
void buttonReset( int  inButtonHandle );

void buttonGetPos( int   inButtonHandle,
                   int  *outX,
                   int  *outY );


/* same function as inVertPosToggle in tipDisplaySet */
void buttonSetVertTipPos( int   inButtonHandle,
                          char  inVertPosToggle );



#endif



#ifdef  BUTTON_IMPLEMENTATION

#ifndef BUTTON_IMPLEMENTATION_INCLUDED
#define BUTTON_IMPLEMENTATION_INCLUDED




#include "memoryRegister.h"
#include "tipDisplay.h"



typedef struct Button {
        int   baseSprite;
        int   hoverSprite;
        int   pressedSprite;

        char  baseUnderHover;
        
        int   centerX;
        int   centerY;
        char  sticky;
        int   pointerActionHandle;
        int   actionHandle;

        char  sawUnpressed;

        char  pressed;
        char  hover;

        char  hintPos;

        int   tipKey;

        char  hintInTopLayer;

        char  vertTipPos;
        
    } Button;

#define MAX_NUM_BUTTONS  20


static  Button  buttonRecords[ MAX_NUM_BUTTONS ];

static  int     numButtons        =   0;

static  int     buttonHoverSound  =  -1;



void buttonGlobalInit( int  inButtonHoveSound ) {
    buttonHoverSound = inButtonHoveSound;
    }



int buttonInit( int   inBaseSprite,
                int   inHoverSprite,
                int   inPressedSprite,
                char  inDrawBaseUnderHover,
                int   inCenterX,
                int   inCenterY,
                char  inSticky,
                int   inPointerActionHandle,
                int   inActionHandle,
                char  inHintPos,
                int   inTipKey,
                char  inHintInTopLayer ) {

    Button  *b;
    int      newHandle;
    
    if( numButtons >= MAX_NUM_BUTTONS ) {
        mingin_log( "Too many buttons registered via buttons.h\n" );
        return -1;
        }

    newHandle = numButtons;
    numButtons ++;

    b  = &( buttonRecords[ newHandle ] );

    b->baseSprite          = inBaseSprite;
    b->hoverSprite         = inHoverSprite;
    b->pressedSprite       = inPressedSprite;
    b->baseUnderHover      = inDrawBaseUnderHover;
    b->centerX             = inCenterX;
    b->centerY             = inCenterY;
    b->sticky              = inSticky;
    b->pointerActionHandle = inPointerActionHandle;
    b->actionHandle        = inActionHandle;
    b->hintPos             = inHintPos;
    b->tipKey              = inTipKey;
    b->hintInTopLayer      = inHintInTopLayer;
    
    b->pressed      = 0;
    b->hover        = 0;
    b->sawUnpressed = 0;
    b->vertTipPos   = 0;

    REGISTER_VAL_MEM( b->pressed );
    REGISTER_VAL_MEM( b->hover );
    REGISTER_VAL_MEM( b->sawUnpressed );

    return newHandle;
    }



void buttonGetPos( int   inButtonHandle,
                   int  *outX,
                   int  *outY ) {

    Button  *b;
    
    *outX = 0;
    *outY = 0;
    
    if( inButtonHandle == -1 ) {
        return;
        }

    b = &( buttonRecords[ inButtonHandle ] );

    *outX = b->centerX;
    *outY = b->centerY;
    }



void buttonDraw( int  inButtonHandle ) {

    Button  *b;
    int      s   =  -1;

    if( inButtonHandle == -1 ) {
        return;
        }

    b = &( buttonRecords[ inButtonHandle ] );


    if( b->pressed
        &&
        b->pressedSprite != -1 ) {
        
        s = b->pressedSprite;
        }
    else if( b->hover
        &&
        b->hoverSprite != -1 ) {

        s = b->hoverSprite;
        }
    else {
        s = b->baseSprite;
        }
    

    if( s != -1 ) {

        maxigin_drawResetColor();

        
        if( s == b->hoverSprite
            &&
            b->baseUnderHover ) {
            
            maxigin_drawSprite( b->baseSprite,
                                b->centerX,
                                b->centerY );
            }
        
        
        maxigin_drawSprite( s,
                            b->centerX,
                            b->centerY );

        if( b->hover
            &&
            b->hoverSprite == -1 ) {

            /* no hover sprite, draw brighter instead */

            maxigin_drawToggleAdditive( 1 );

            maxigin_drawSetAlpha( 92 );
            
            maxigin_drawSprite( s,
                                b->centerX,
                                b->centerY );
            
            maxigin_drawResetColor();
            
            maxigin_drawToggleAdditive( 0 );
            }
        

        if( b->actionHandle != -1 ) {
            
            int  spriteW;
            int  spriteH;
            int  yOffset  = 0;
            
            maxigin_getSpriteDimensions( s,
                                         &spriteW,
                                         &spriteH );

            if( b->hintPos == 0 ) {
                /* move center hint down a bit */
                yOffset = 7;
                }

            if( b->hintInTopLayer ) {
                maxigin_drawAddButtonHint(
                    b->actionHandle,
                    b->centerX + b->hintPos * ( spriteW / 2  - 3 ),
                    b->centerY + spriteH / 2 - 9 + yOffset );
                }
            else {
                maxigin_drawButtonHintSprite(
                    b->actionHandle,
                    b->centerX + b->hintPos * ( spriteW / 2  - 3 ),
                    b->centerY + spriteH / 2 - 9 + yOffset );
                }
            }
        }
    }



void buttonDrawDisabled( int  inButtonHandle ) {

    Button        *b;
    unsigned char  dark  =  128;
    
    if( inButtonHandle == -1 ) {
        return;
        }

    b = &( buttonRecords[ inButtonHandle ] );

    maxigin_drawSetColor( dark,
                          dark,
                          dark,
                          255 );

    maxigin_drawSprite( b->baseSprite,
                        b->centerX,
                        b->centerY );
    }



static char pointerInButton( Button  *b ) {

    return maxigin_isPointerInsideSprite( b->baseSprite,
                                          b->centerX,
                                          b->centerY );
    }



char buttonIsHover( int  inButtonHandle ) {
    Button  *b;
    if( inButtonHandle == -1 ) {
        return 0;
        }

    b = &( buttonRecords[ inButtonHandle ] );

    return pointerInButton( b );
    }



char buttonIsNewPressed( int  inButtonHandle ) {
    
    Button  *b;
    char     pressedNow     =  0;
    char     pressedBefore;
    
    if( inButtonHandle == -1 ) {
        return 0;
        }

    b = &( buttonRecords[ inButtonHandle ] );

    pressedBefore = b->pressed;

    if( ! b->sawUnpressed
        &&
        b->actionHandle != -1
        &&
        ! maxigin_isButtonDown( b->actionHandle ) ) {
        
        b->sawUnpressed = 1;
        }
    
    
    if( b->actionHandle != -1
        &&
        b->sawUnpressed
        &&
        maxigin_isButtonDown( b->actionHandle ) ) {

        pressedNow = 1;
        }
    else if( b->pointerActionHandle != -1
             &&
             maxigin_isButtonDown( b->pointerActionHandle ) ) {

        if( pointerInButton( b ) ) {
            
            pressedNow = 1;
            }
        }
    else {
        char  old  =  b->hover;
        
        if( pointerInButton( b ) ) {
            b->hover = 1;
            }
        else {
            b->hover = 0;
            }
        if( b->hover
            &&
            ! old ) {
            maxigin_playSoundEffect( buttonHoverSound,
                                     256 );
            }
        }

    if( pressedNow ) {
        b->pressed = 1;
        b->hover   = 0;
        }
    else {
        if( ! b->sticky ) {
            b->pressed = 0;
            }
        }

    if( pointerInButton( b ) ) {
        tipDisplaySet( b->tipKey,
                       -1,
                       -1,
                       1,
                       b->vertTipPos,
                       0 );
        }

    return b->pressed
           &&
           ! pressedBefore;
    }



void buttonReset( int  inButtonHandle ) {
    
    Button  *b;

    if( inButtonHandle == -1 ) {
        return;
        }

    b = &( buttonRecords[ inButtonHandle ] );

    b->pressed = 0;
    b->sawUnpressed = 0;
    }


char buttonIsStuck( int  inButtonHandle ) {

    Button  *b;

    if( inButtonHandle == -1 ) {
        return 0;
        }

    b = &( buttonRecords[ inButtonHandle ] );
    
    if( b->pressed
        &&
        b->sticky ) {
        return 1;
        }
    return 0;
    }



void buttonSetVertTipPos( int   inButtonHandle,
                          char  inVertPosToggle ) {
    Button  *b;

    if( inButtonHandle == -1 ) {
        return;
        }

    b = &( buttonRecords[ inButtonHandle ] );

    b->vertTipPos = inVertPosToggle;
    }

    



#endif



#endif
