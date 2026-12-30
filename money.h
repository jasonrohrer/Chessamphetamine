/*
  Include in your C code wherever like so:

      #include "money.h"

  Include exactly once, in one .c file, like so, to compile in the
  implementation:

      #define MONEY_IMPLEMENTATION
      #include "money.h"

*/

#ifndef MONEY_H_INCLUDED
#define MONEY_H_INCLUDED


void moneyInit( int  inStartVal,
                int  inSpendSound,
                int  inUnusedDrawSound );


void moneyAdd( int  inValToAdd );

void moneyAddDelayed( int  inValToAdd );


int moneyGetNextLevelAllowance( void );



void moneyAddCapture( ChessPiece  inPiece );

int  moneyGetTotal( void );


/* will wait until all added money and delayed money is done
   before releasing bonus */
void moneyAddUnusedDraws( int  inNumUnused );


int moneyGetBailout( int  inLevelNumber );

void moneyAddBailout( int  inLevelNumber );
void moneyReleaseBailout( void );


void moneyAddWages( int  inLevelNumber );
void moneyReleaseWages( void );


/* adds captured money value that is delayed until later */
void moneyAddCaptureDelayed( ChessPiece  inPiece );


void moneyReleaseDelayed( void );



void moneyDraw( int  inPosX,
                int  inPosY );



void moneyDrawCoin( int            inPosX,
                    int            inPosY,
                    unsigned char  inFade );



void moneyStep( void );


/* returns 1 if all money adding animations are settled and done */
char moneyIsSettled( void );


void moneyForce( int  inVal );


char moneyGetSubMessageShowing( void );


void moneyPlayCoinSound( void );


void moneyFlashCannotAfford( void );



#endif



#ifdef  MONEY_IMPLEMENTATION

#ifndef MONEY_IMPLEMENTATION_INCLUDED
#define MONEY_IMPLEMENTATION_INCLUDED


#define  MONEY_DIGITS   3
#define  MONEY_MAX_VAL  999


#include "chess.h"
#include "arraySizeCheck.h"
#include "memoryRegister.h"
#include "numbers.h"
#include "util.h"
#include "colors.h"



#define  EXTRA_BONUS_PER_UNUSED_DRAW  1


/*
  how much money you get for capturing a given piece
  pawns are 1
  non-pawns are 3
  except for king, which is 6
*/
#define NON_PAWN_CAPTURE_VALUE  3

/* for definition of PIECE_CAPTURE_MONEY_LIST */

#include "pieceSpecs.h"
#include "vfdDigit.h"
#include "tipDisplay.h"
#include "speed.h"


static int pieceCaptureMoney[] = {
    MAKE_CHESS_ARRAY( PIECE_CAPTURE_MONEY_LIST )
    };

CHECK_CHESS_ARRAY( pieceCaptureMoney,
                   PIECE_CAPTURE_MONEY_LIST );



static  int   coinSprite;
static  int   coinFrameSprite;
static  int   coinFrameGlintSprite;

static  int   coinSound;
static  int   unusedDrawSound;
static  int   spendSound;

static  int   moneyVal;
static  int   moneyToAdd             =    0;
static  int   delayedMoneyToAdd      =    0;

static  int   unusedDraws            =    0;
static  char  unusedDrawsShowing     =    0;

static  int   unusedDrawPreSteps     =    0;
static  int   unusedDrawPostSteps    =    0;

static  int   moneyLabeledAdd        =    0;
static  char  moneyLabeledShowing    =    0;
static  int   moneyLabeledColor      =    0;
static  int   moneyLabeledLang       =    0;

static  int   moneyAddProgress;
static  int   moneyAddProgressMax    =  100;
static  char  moneyProgressMidPeak   =    0;

static  char  moneyFlashRed          =    0;
static  int   moneyFlashRedProgess   =    0;


static  int   lang_unusedDraws;
static  int   lang_bailout;
static  int   lang_wages;


void moneyInit( int  inStartVal,
                int  inSpendSound,
                int  inUnusedDrawSound ) {

    lang_unusedDraws = maxigin_initTranslationKey( "unusedDraws" );
    lang_bailout     = maxigin_initTranslationKey( "bailout"     );
    lang_wages       = maxigin_initTranslationKey( "wages"     );
        
    coinSprite = maxigin_initSprite( "coin.tga" );

    if( coinSprite != -1 ) {
        maxigin_initMakeGlowSprite( coinSprite,
                                    4,
                                    2 );
        }

    coinFrameSprite = maxigin_initSprite( "coinFrame.tga" );
    coinFrameGlintSprite = maxigin_initSprite( "coinFrameGlint.tga" );

    moneyVal = inStartVal;

    moneyAddProgress = 0;
    moneyProgressMidPeak = 0;

    coinSound = maxigin_initSoundEffect( "coin_sd_4.wav" );
    unusedDrawSound = inUnusedDrawSound;

    spendSound = inSpendSound;
    
    REGISTER_VAL_MEM( moneyVal );
    REGISTER_VAL_MEM( moneyToAdd );
    REGISTER_VAL_MEM( moneyAddProgress );
    REGISTER_VAL_MEM( moneyProgressMidPeak );

    REGISTER_VAL_MEM( unusedDraws );
    REGISTER_VAL_MEM( unusedDrawsShowing );

    REGISTER_VAL_MEM( moneyLabeledAdd );
    REGISTER_VAL_MEM( moneyLabeledShowing );
    REGISTER_VAL_MEM( moneyLabeledColor );
    REGISTER_VAL_MEM( moneyLabeledLang );

    REGISTER_VAL_MEM( moneyFlashRed );
    REGISTER_VAL_MEM( moneyFlashRedProgess );
    }



void moneyForce( int  inVal ) {
    moneyVal = inVal;
    moneyToAdd = 0;
    delayedMoneyToAdd = 0;
    }
    


void moneyDrawCoin( int            inPosX,
                    int            inPosY,
                    unsigned char  inFade ) {
    
    colorsApplyMoneyColor();

    maxigin_drawSetAlpha( inFade );
    
    maxigin_drawSprite( coinSprite,
                        inPosX,
                        inPosY );
    }


void moneyDraw( int  inPosX,
                int  inPosY ) {
    
    unsigned char  glowFade   =    0;
    int            glintFade  =  255;
    char           red        =    0;
    
    if( moneyAddProgress > 0 ) {

        glowFade = (unsigned char)parabola( moneyAddProgress,
                                            moneyAddProgressMax,
                                            255 );
        }
    else if( moneyFlashRedProgess > 0 ) {
        /* double flash */
        int  halfMax  =  moneyAddProgressMax / 2;

        if( moneyFlashRedProgess > halfMax ) {
            /* second flash */
            glowFade = (unsigned char)parabola( moneyFlashRedProgess - halfMax,
                                                halfMax,
                                                255 );
            }
        else {
            /* first flash */
            glowFade = (unsigned char)parabola( moneyFlashRedProgess,
                                                halfMax,
                                                255 );
            }
        
        red = 1;
        }
        
    

    maxigin_drawResetColor();

    maxigin_drawSprite( coinFrameSprite,
                        inPosX,
                        inPosY );

    colorsApply( COLOR_MONEY );

    maxigin_drawSetAlpha( 92 );
    
    maxigin_drawSprite( coinSprite,
                        inPosX,
                        inPosY );


    if( glowFade > 127 ) {
        
        glintFade = ( ( 255 - glowFade ) * 255 ) / 127;
        }

    glintFade = 255;
    
    
    if( glintFade > 0 ) {
        maxigin_drawResetColor();
        maxigin_drawSetAlpha( (unsigned char)glintFade );
        maxigin_drawSprite( coinFrameGlintSprite,
                            inPosX + 4,
                            inPosY - 4 );
        }


    if( glowFade > 0 ) {
        if( red ) {
            colorsApply( COLOR_CANNOT_AFFORD );
            }
        else {
            colorsApplyMoneyColor();
            }
        
        maxigin_drawSetAlpha( glowFade );

        maxigin_drawSprite( coinSprite,
                            inPosX,
                            inPosY );
        maxigin_drawSetAlpha( glowFade / 2 );
        maxigin_drawSpriteGlowOnly( coinSprite,
                                    inPosX,
                                    inPosY );
        }


    vfdDrawDollar( inPosX + 16,
                   inPosY - 5 );

    vfdSetStyle( VFD_GREEN );
    
    vfdDigitDrawNumber( moneyVal,
                        MONEY_DIGITS,
                        inPosX + 39,
                        inPosY + 1 );
    }



void moneyStep( void ) {

    int  r  = speedGetStepsPerSecond();

    if( moneyLabeledShowing
        &&
        moneyToAdd == 0
        &&
        moneyAddProgress == 0 ) {

        /* final bounce for last bit of bailout/wages/etc. is done */

        moneyLabeledShowing = 0;
        }

    if( moneyLabeledShowing ) {
        tipDisplaySet( moneyLabeledLang,
                       moneyLabeledAdd,
                       -1,
                       2,
                       0,
                       0 );
        }
    

    if( moneyToAdd == 0
        &&
        moneyAddProgress == 0
        &&
        unusedDraws == 0
        &&
        ! moneyFlashRed
        &&
        moneyFlashRedProgess == 0
        &&
        ! unusedDrawsShowing ) {
        return;
        }

    
    if( moneyFlashRed
        ||
        moneyFlashRedProgess != 0 ) {
        
        moneyFlashRedProgess += ( 3 * 60 ) / r;

        if( moneyFlashRedProgess >= moneyAddProgressMax ) {
            moneyFlashRedProgess = 0;
            moneyFlashRed = 0;
            }
        }
    
        
    if( moneyToAdd != 0
        ||
        moneyAddProgress != 0 ) {
        
        moneyAddProgress += ( 10 * 60 ) / r;

        if( ! moneyProgressMidPeak
            &&
            moneyAddProgress >= moneyAddProgressMax / 2 ) {

            if( moneyToAdd > 0 ) {
                
                int  moneyAdded  =  0;

                if( moneyToAdd >= 20 ) {
                    moneyAdded  = 10;
                    moneyVal   += moneyAdded;
                    moneyToAdd -= moneyAdded;
                    
                    }
                else if( moneyToAdd >= 8 ) {
                    moneyAdded  = 5;
                    moneyVal   += moneyAdded;
                    moneyToAdd -= moneyAdded;
                
                    }
                else {
                    moneyAdded  = 1;
                    moneyVal   += moneyAdded;
                    moneyToAdd -= moneyAdded;
                
                    }

                if( moneyLabeledShowing ) {
                    
                    if( moneyLabeledAdd > 0 ) {
                        moneyLabeledAdd -= moneyToAdd;
                        if( moneyLabeledAdd < 0 ) {
                            moneyLabeledAdd = 0;
                            }
                        }

                    if( moneyToAdd == 0
                        &&
                        moneyLabeledAdd > 0 ) {
                        /* done adding delayed bailout money, clear it */
                        moneyLabeledAdd = 0;
                        }
                    }

                moneyPlayCoinSound();
                }
            else {
                if( moneyToAdd <= -20 ) {
                    moneyVal   -= 10;
                    moneyToAdd += 10;

                    maxigin_playSoundEffect( spendSound,
                                             512 );
                    }
                else if( moneyToAdd <= -8 ) {
                    moneyVal   -= 5;
                    moneyToAdd += 5;
                
                    maxigin_playSoundEffect( spendSound,
                                             384 );
                    }
                else {
                    moneyVal -= 1;

                    moneyToAdd += 1;
                
                    maxigin_playSoundEffect( spendSound,
                                             256 );
                    }
                }

            moneyProgressMidPeak = 1;
            }
        else if( moneyProgressMidPeak
                 &&
                 moneyAddProgress >= moneyAddProgressMax ) {
            /* start next increment */
            moneyProgressMidPeak = 0;
            moneyAddProgress = 0;
            }
        }
    

    if( ( unusedDraws > 0
          ||
          unusedDrawsShowing )
        &&
        moneyToAdd == 0
        &&
        delayedMoneyToAdd == 0
        &&
        moneyLabeledAdd == 0 ) {

        int  stepDur  =  ( r * 15 ) / 60;

        if( unusedDraws > 0
            &&
            unusedDrawPreSteps < stepDur ) {
            
            unusedDrawPreSteps ++;

            if( ! unusedDrawsShowing
                &&
                unusedDrawPreSteps >= 0 ) {
                /* just crossed the threshold where we should show it */
                unusedDrawsShowing = 1;

                /* rewind back to negative, now that it's showing, to
                   give the user a chance to see it before the first decrement,
                   and hold this a bit longer */
                unusedDrawPreSteps = - 2 * stepDur;
                }

            if( unusedDrawPreSteps >= stepDur ) {
                maxigin_playSoundEffect( unusedDrawSound,
                                 512 );
                unusedDraws --;
                
                unusedDrawPostSteps = 1;
                }
            }
        else if( unusedDrawPostSteps > 0
                 &&
                 unusedDrawPostSteps < stepDur ) {
            unusedDrawPostSteps ++;
            
            if( unusedDrawPostSteps >= stepDur ) {

                moneyToAdd += EXTRA_BONUS_PER_UNUSED_DRAW;
                unusedDrawPostSteps = 0;
                unusedDrawPreSteps = 0;
                }
            }
        }

    if( unusedDrawsShowing
        &&
        unusedDrawPostSteps == 0
        &&
        moneyToAdd == 0
        &&
        moneyAddProgress == 0
        &&
        unusedDraws == 0 ) {

        /* completely done adding money for unused draws */
        unusedDrawsShowing = 0;
        }

    if( unusedDrawsShowing ) {
        tipDisplaySet( lang_unusedDraws,
                       unusedDraws,
                       -1,
                       2,
                       1,
                       0 );
        }
    

    if( moneyVal > MONEY_MAX_VAL ) {
        moneyVal = MONEY_MAX_VAL;
        }
    
    }



void moneyAdd( int  inValToAdd ) {
    moneyToAdd += inValToAdd;
    }



void moneyAddDelayed( int  inValToAdd ) {
    delayedMoneyToAdd += inValToAdd;
    }


int moneyGetTotal( void ) {
    
    int  total  =   moneyVal + moneyToAdd + delayedMoneyToAdd;

    if( moneyLabeledAdd != 0
        &&
        ! moneyLabeledShowing ) {

        /* hidden labeled money is coming very soon */
        total += moneyLabeledShowing;
        }
    
    return total;
    }




static int getCaptureValue( ChessPiece  inPiece ) {
    
    ChessPiece  c    =  inPiece & CHESS_COLOR_MASK;
    ChessPiece  t    =  inPiece & CHESS_TYPE_MASK;
    
    if( c == CHESS_BLACK ) {
        return pieceCaptureMoney[ t ];
        }
    return 0;
    }



void moneyAddCapture( ChessPiece inPiece ) {
    moneyToAdd += getCaptureValue( inPiece );
    }



void moneyAddCaptureDelayed( ChessPiece inPiece ) {
    delayedMoneyToAdd += getCaptureValue( inPiece );
    }



void moneyReleaseDelayed( void ) {
    moneyToAdd += delayedMoneyToAdd;
    delayedMoneyToAdd = 0;
    }



char moneyIsSettled( void ) {
    if( moneyToAdd == 0
        &&
        moneyAddProgress == 0 ) {
        return 1;
        }
    return 0;
    }



void moneyAddUnusedDraws( int  inNumUnused ) {
    
    int  r        =  speedGetStepsPerSecond();
    int  stepDur  =  ( r * 15 ) / 60;

    if( EXTRA_BONUS_PER_UNUSED_DRAW == 0 ) {
        /* nothing to add */
        return;
        }
    unusedDrawPreSteps  =  - stepDur;
    unusedDrawPostSteps =   0;

    /* hide them at first, until first pre-step becomes positive */
    unusedDrawsShowing = 0;
    
    
    unusedDraws += inNumUnused;
    }


char moneyGetSubMessageShowing( void ) {
    /* return 1 if they are showing now or going to be showing soon */
    
    return
        unusedDraws > 0
        ||
        unusedDrawsShowing
        ||
        moneyLabeledShowing > 0;
    }


int moneyGetBailout( int  inLevelNumber ) {

    int  val  =  10 + inLevelNumber;

    if( val > 25 ) {
        return 25;
        }
    return val;
    }


void moneyAddBailout( int  inLevelNumber ) {

    moneyLabeledAdd = moneyGetBailout( inLevelNumber );


    moneyLabeledShowing = 0;

    moneyLabeledColor = COLOR_BAILOUT;
    moneyLabeledLang = lang_bailout;
    }



static void moneyReleaseLabeled( void ) {
    if( moneyLabeledAdd > 0 ) {
        moneyToAdd += moneyLabeledAdd;
        moneyLabeledShowing = 1;
        }
    }



void moneyReleaseBailout( void ) {
    moneyReleaseLabeled();
    }



void moneyAddWages( int  inLevelNumber ) {

    moneyLabeledAdd = 8 + inLevelNumber;

    /* wages are 8 on level 0, and reach 15 by level 7,
       but are capped at 15 per level */
    if( moneyLabeledAdd > 15 ) {
        moneyLabeledAdd = 15;
        }

    /* starting on level 10, wages taper off back down to 0 */
    if( inLevelNumber > 9 ) {
        moneyLabeledAdd -= inLevelNumber -  9;

        if( moneyLabeledAdd < 0 ) {
            moneyLabeledAdd = 0;
            }
        }

    moneyLabeledShowing = 0;

    moneyLabeledColor = COLOR_WAGES;
    moneyLabeledLang = lang_wages;
    }



void moneyReleaseWages( void ) {
    moneyReleaseLabeled();
    }



int moneyGetNextLevelAllowance( void ) {
    
    /* fixed at 5 for now */
    return 5;
    }



void moneyPlayCoinSound( void ) {
    maxigin_playSoundEffect( coinSound,
                             256 );
    }


void moneyFlashCannotAfford( void ) {
    moneyFlashRed = 1;
    }



#endif



#endif
