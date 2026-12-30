/*
  Include in your C code wherever like so:

      #include "postMatchReport.h"

  Include exactly once, in one .c file, like so, to compile in the
  implementation:

      #define POST_MATCH_REPORT_IMPLEMENTATION
      #include "postMatchReport.h"

*/

#ifndef POST_MATCH_REPORT_H_INCLUDED
#define POST_MATCH_REPORT_H_INCLUDED


void postMatchReportInit( void );

char postMatchReportStep( int  inMoneyMissSound,
                          int  inClickSound );

void postMatchReportDraw( int  inCenterX,
                          int  inCenterY );

void postMatchReportReset( void );

void postMatchReportAddCapture( ChessPiece  inPiece );

void postMatchReportAddUnusedRedraws( int  inNumRedraws );

void postMatchReportAddBailout( int  inAmount );

int postMatchReportGetTotal( void );


#endif



#ifdef  POST_MATCH_REPORT_IMPLEMENTATION

#ifndef POST_MATCH_REPORT_IMPLEMENTATION_INCLUDED
#define POST_MATCH_REPORT_IMPLEMENTATION_INCLUDED


#include "numbers.h"
#include "money.h"


static  int  reportPanelSprite      =  -1;
static  int  reportDotSprite        =  -1;
static  int  reportCursorSprite     =  -1;

static  int  reportCheckmate        =   0;

static  int  reportNumCaptured      =   0;
static  int  reportCaptured         =   0;

static  int  reportNumRedraws       =   0;
static  int  reportRedraws          =   0;

static  int  reportBailout          =   0;

static  int  reportTotal            =   0;

static  int  reportPerCapture       =   2;
static  int  reportPerRedraw        =   1;
static  int  reportPerCheckmate     =   6;

static  int  reportTotalSound       =  -1;

static  int  lang_reportCheckmate;
static  int  lang_reportCapture;
static  int  lang_reportCaptures;
static  int  lang_reportRedraw;
static  int  lang_reportRedraws;
static  int  lang_reportBailout;
static  int  lang_reportTotal;


/* steps up to 500 to go through all 5 phases */
static  int  reportProgress         =    0;
static  int  reportBetweenProgress  =  100;


void postMatchReportInit( void ) {

    reportPanelSprite = maxigin_initSprite( "postMatchPanel.tga" );

    maxigin_initMakeGlowSprite( reportPanelSprite,
                                4,
                                2 );

    maxigin_initMakeDropShadowSprite(
        reportPanelSprite,
        4,
        2,
        255,
        255,
        100,
        0,
        50,
        0 );

    reportDotSprite = maxigin_initSprite( "postMatchDot.tga" );

    maxigin_initMakeGlowSprite( reportDotSprite,
                                4,
                                2 );

    reportCursorSprite = maxigin_initSprite( "postMatchCursor.tga" );

    maxigin_initMakeGlowSprite( reportCursorSprite,
                                4,
                                2 );

    reportTotalSound = maxigin_initSoundEffect( "reportTotal_sd_29.wav" );

    lang_reportCheckmate = maxigin_initTranslationKey( "reportCheckmate" );
    lang_reportCapture   = maxigin_initTranslationKey( "reportCapture" );
    lang_reportCaptures  = maxigin_initTranslationKey( "reportCaptures" );
    lang_reportRedraw    = maxigin_initTranslationKey( "reportRedraw" );
    lang_reportRedraws   = maxigin_initTranslationKey( "reportRedraws" );
    lang_reportBailout   = maxigin_initTranslationKey( "reportBailout" );
    lang_reportTotal     = maxigin_initTranslationKey( "reportTotal" );
    
    REGISTER_VAL_MEM( reportCheckmate );
    REGISTER_VAL_MEM( reportNumCaptured );
    REGISTER_VAL_MEM( reportCaptured );
    REGISTER_VAL_MEM( reportNumRedraws );
    REGISTER_VAL_MEM( reportRedraws );
    REGISTER_VAL_MEM( reportBailout );
    REGISTER_VAL_MEM( reportTotal );
    
    REGISTER_VAL_MEM( reportProgress );
    REGISTER_VAL_MEM( reportBetweenProgress );
    }


/* count value of -1 skipped */
static void drawReportLine( int  inLangKey,
                            int  inStartX,
                            int  inStartY,
                            int  inProgress,
                            int  inCountValue,
                            int  inMoneyValue,
                            int  inNumCols ) {

    int  textStartX   =  inStartX + 5;
    int  dotsEndX     =  inStartX + 135;
    int  dotsStartX;
    int  textLen      =  maxigin_measureLangText( inLangKey );
    int  dotsSpan;
    int  dotW         =  10;
    int  numDots;
    int  i;
    int  clipStart    =  inStartX - 17;
    int  clipEnd      =  clipStart + ( 179 * inProgress ) / 100;
    

    (void)inProgress;

    maxigin_drawPushClipRectangle(
        clipStart,
        clipEnd,
        -1,
        -1 );

    maxigin_drawResetColor();
    

    numbersToggleBorder( 0 );
    
    if( inLangKey == lang_reportTotal ) {
        textStartX += 31;
        inStartY   +=  7;
        }
    dotsSpan = dotsEndX - ( textStartX + textLen + 5 );

    numDots = dotsSpan / dotW;

    dotsStartX = dotsEndX - dotW * numDots;

    if( inCountValue >= 0 ) {

        numberDraw( inCountValue,
                    inStartX,
                    inStartY,
                    1 );
        }

    if( inLangKey == lang_reportBailout ) {
        colorsApply( COLOR_BAILOUT );
        }
    else if( inLangKey == lang_reportCheckmate ) {
        colorsApply( COLOR_CHECKMATE_REPORT );
        }
        
    maxigin_drawLangText( inLangKey,
                          textStartX,
                          inStartY,
                          MAXIGIN_LEFT );
    for( i = 0;
         i < numDots;
         i   ++ ) {
        maxigin_drawSprite( reportDotSprite,
                            dotsStartX + i * dotW,
                            inStartY );
        }

    colorsApplyMoneyColor();

    numberDrawTextDollarsLeft( "",
                               inStartX + 152 - 7 * inNumCols,
                               inStartY,
                               1 );

    numberDraw( inMoneyValue,
                inStartX + 156,
                inStartY,
                1 );
    
    numbersToggleBorder( 1 );

    maxigin_drawPopClipRectangle();

    if( inProgress > 0
        &&
        inProgress < 100 ) {
        
        maxigin_drawResetColor();
        
        maxigin_drawSprite( reportCursorSprite,
                            clipEnd,
                            inStartY );
        }

    }



static int getPhaseProg( int  inPhaseLevel ) {
    int  prog  =  reportProgress - inPhaseLevel * 100;

    if( prog > 100 ) {
        prog = 100;
        }
    if( prog < 0 ) {
        prog = 0;
        }
    return prog;
    }



void postMatchReportDraw( int  inCenterX,
                          int  inCenterY ) {

    int  xStart   =  inCenterX - 73;
    int  yStart   =  inCenterY - 24;
    int  prog;
    int  ySep     =  14;
    int  numCols  =   1;

    if( reportCheckmate >= 10
        ||
        reportCaptured >= 10
        ||
        reportRedraws >= 10
        ||
        reportBailout >= 10
        ||
        reportTotal >= 10 ) {
        
        numCols = 2;
        }
    
    
    maxigin_drawResetColor();

    maxigin_drawSprite( reportPanelSprite,
                        inCenterX,
                        inCenterY );

    maxigin_setLanguageFontIndex( 1 );

    if( reportCheckmate > 0 ) {
        prog = getPhaseProg( 0 );

        drawReportLine( lang_reportCheckmate,
                        xStart,
                        yStart,
                        prog,
                        -1,
                        reportCheckmate,
                        numCols );

        yStart += ySep;
        }

    
    prog = getPhaseProg( 1 );

    if( prog > 0 ) {

        int  key  =  lang_reportCaptures;

        if( reportNumCaptured == 1 ) {
            key = lang_reportCapture;
            }
        
        drawReportLine( key,
                        xStart,
                        yStart,
                        prog,
                        reportNumCaptured,
                        reportCaptured,
                        numCols );
        yStart += ySep;
        }
    
    prog = getPhaseProg( 2 );

    if( prog > 0 ) {

        int  key  =  lang_reportRedraws;

        if( reportNumRedraws == 1 ) {
            key = lang_reportRedraw;
            }
        
        drawReportLine( key,
                        xStart,
                        yStart,
                        prog,
                        reportNumRedraws,
                        reportRedraws,
                        numCols );
        yStart += ySep;
        }

    if( reportBailout > 0 ) {

        prog = getPhaseProg( 3 );

        if( prog > 0 ) {

            drawReportLine( lang_reportBailout,
                            xStart,
                            yStart,
                            prog,
                            -1,
                            reportBailout,
                            numCols );
            yStart += ySep;
            }
        }

    prog = getPhaseProg( 4 );

    if( prog > 0 ) {

        drawReportLine( lang_reportTotal,
                        xStart,
                        yStart,
                        prog,
                        -1,
                        reportTotal,
                        numCols );
        }
    

    maxigin_setLanguageFontIndex( 0 );
    }



char postMatchReportStep( int  inMoneyMissSound,
                          int  inClickSound ) {
    
    int  r           =  mingin_getStepsPerSecond();
    int  prevPhase;
    int  prevProg;

    if( reportProgress >= 500 ) {

        if( reportTotal == 0 ) {
            maxigin_playSoundEffect( inMoneyMissSound,
                                     256 );
            }
        return 1;
        }
    
    if( reportBetweenProgress < 100 ) {

        reportBetweenProgress += ( 10 * 60 ) / r;

        if( reportBetweenProgress > 100 ) {
            reportBetweenProgress = 100;
            }
        return 0;
        }
    
    /* figure out which phase we should be in next */

    if( reportProgress == 0
        &&
        reportCheckmate == 0 ) {
        
        reportProgress += 100;
        }

    if( 0 ) {

        /* for now, skip doing this, b/c we will show 0 values for these */

        if( reportProgress == 100
            &&
            reportCaptured == 0 ) {

            reportProgress += 100;
            }

        if( reportProgress == 200
            &&
            reportRedraws == 0 ) {

            reportProgress += 100;
            }
        }

    if( reportProgress == 300
        &&
        reportBailout == 0 ) {
        
        reportProgress += 100;
        }

    prevProg = reportProgress;
    
    prevPhase = reportProgress / 100;

    reportProgress += ( 5 * 60 ) / r;

    if( reportProgress / 20 > prevProg / 20 ) {
        maxigin_playSoundEffect( inClickSound,
                                 256 );
        }

    if( reportProgress / 100 > prevPhase ) {

        /* crossed phase boundary */
        reportProgress = ( reportProgress / 100 ) * 100;

        reportBetweenProgress = 0;

        switch( prevPhase ) {
            case 0:
                moneyPlayCoinSound();
                break;
            case 1:
                if( reportCaptured > 0 ) {
                    moneyPlayCoinSound();
                    }
                else {
                    maxigin_playSoundEffect( inMoneyMissSound,
                                             256 );
                    }
                break;
            case 2:
                if( reportRedraws > 0 ) {
                    moneyPlayCoinSound();
                    }
                else {
                    maxigin_playSoundEffect( inMoneyMissSound,
                                             256 );
                    }
                break;
            case 3:
                moneyPlayCoinSound();
                break;
            case 4:
                if( reportTotal > 0 ) {
                    maxigin_playSoundEffect( reportTotalSound,
                                             512 );
                    }
                else {
                    maxigin_playSoundEffect( inMoneyMissSound,
                                             256 );
                    }
                break;
            }
        }

    return 0;
    }


static void reportComputeTotal( void ) {
    reportTotal =
        reportCheckmate + reportCaptured + reportRedraws + reportBailout;
    }



void postMatchReportAddCapture( ChessPiece  inPiece ) {

    ChessPiece  c  =  inPiece & CHESS_COLOR_MASK;
    ChessPiece  t  =  inPiece & CHESS_TYPE_MASK;

    if( c != CHESS_BLACK ) {
        return;
        }

    if( t == king ) {
        reportCheckmate += reportPerCheckmate;
        }
    else {
        reportNumCaptured ++;
        reportCaptured += reportPerCapture;
        }

    reportComputeTotal();
    }
        


void postMatchReportAddUnusedRedraws( int  inNumRedraws ) {
    reportNumRedraws += inNumRedraws;

    reportRedraws += reportPerRedraw * inNumRedraws;

    reportComputeTotal();
    }



void postMatchReportAddBailout( int  inAmount ) {
    reportBailout += inAmount;

    reportComputeTotal();
    }



void postMatchReportReset( void ) {
    reportCheckmate   = 0;
    reportNumCaptured = 0;
    reportCaptured    = 0;
    reportBailout     = 0;
    reportNumRedraws  = 0;
    reportRedraws     = 0;

    reportComputeTotal();

    reportProgress = 0;

    /* start at 100, so there's no between delay before first phase */
    reportBetweenProgress = 100;
    }



int postMatchReportGetTotal( void ) {
    return reportTotal;
    }



#endif



#endif

