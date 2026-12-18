
#include "gameSize.h"


#include "maxigin.h"




#include "allGameHeaders.h"

#include "simTest.h"



enum GameUserAction {
    SPIN,
    MOUSE_CLICK,
    ACTION,
    DRAW,
    DECK,
    SHOP_LOCK,
    SPEED,
    TOGGLE_MOVE_LOG,
    ADVANCE_MOVE_LOG,
    BACK_MOVE_LOG,
    SHIFT,
    CTRL,
    TAB,
    RAND_COLORS,
    ROT_COLORS_0,
    ROT_COLORS_1,
    ROT_COLORS_2,
    ROT_COLORS_ALL,
    PRINT_COLORS,
    DECK_NEXT,
    DECK_PREV,
    UNLOCK_VIEW,
    UNLOCK_CLEAR_A,
    UNLOCK_CLEAR_B 
    };



static  char  saveCorrupted                  =    0;
static  int   autoQuitFrameCount             =    0;
static  int   autoQuitStepsPerSecond;

static  char  actionHeldDown                 =    0;

static  int   woodGrainSprite                =   -1;
static  int   difficultyTagSprite            =   -1;
static  int   shopWipeLineSprite             =   -1;
static  int   draftLimitLineSprite           =   -1;

static  int   buttonHintStrip                =   -1;

static  int   plunkSound                     =   -1;
static  int   thunkSound                     =   -1;
static  int   examinePieceSound              =   -1;
static  int   pickFailedSound                =   -1;
static  int   deckAllSameSound               =   -1;
static  int   redrawSound                    =   -1;

static  int   checkmateGood                  =   -1;
static  int   checkmateBad                   =   -1;
static  int   overrunSound                   =   -1;

static  int   boardSlideSound                =   -1;

static  int   spinFrameSprite                =   -1;
static  int   spinUnpressedSprite            =   -1;
static  int   spinPressedSprite              =   -1;
static  int   spinButtonX                    =  MAXIGIN_GAME_NATIVE_W - 46;
static  int   spinButtonY                    =  MAXIGIN_GAME_NATIVE_H - 15;
static  char  spinButtonHover                =    0;
static  int   readyCountScreenSprite         =   -1;
static  int   readyCountScreenLightedSprite  =   -1;
static  int   spentWindowOffsetY             =   58;
static  int   readyWindowOffsetY             =   25;

static  int   pieceInfoScreenSprite          =   -1;
static  int   pieceInfoScreenGridSprite      =   -1;
static  int   levelScreenSprite              =   -1;
static  int   levelScreenLightedSprite       =   -1;
static  int   moneyWindowSprite              =   -1;
static  int   moneyWindowX                   =  MAXIGIN_GAME_NATIVE_W - 29;
static  int   moneyWindowY                   =  MAXIGIN_GAME_NATIVE_H / 2 - 107;

static  int   drawsLeftWindowSprite          =   -1;
static  int   drawsLeftGlintSprite           =   -1;
static  int   drawsLeftWindowOffsetX         =   28;
static  int   drawsLeftWindowOffsetY         =   -2;

static  int   drawsLeft                      =    0;
static  int   baseNumDraws                   =    4;
static  char  bonusDraw                      =    1;

static  int   drawButton                     =   -1;
static  int   drawButtonPosY                 =  MAXIGIN_GAME_NATIVE_H - 10;
static  int   drawButtonPosX                 =   21;

static  int   deckButton                     =   -1;
static  int   deckButtonPosY                 =  MAXIGIN_GAME_NATIVE_H / 2 - 25;
static  int   deckButtonPosX                 =   21;

static  int   fourthRowButton                =   -1;

static  int   infoLightsX                    =   50;
static  int   unlocksX                       =   51;
static  int   unlocksY                       =   55;

static  char  redrawRemoveRunning            =    0;
static  char  redrawAddRunning               =    0;
static  int   redrawProgressMax              =  100;

static  int   logoSprite                     =   -1;
static  int   logoSubSprite                  =   -1;
static  int   microdoseSprite                =   -1;
static  int   microdoseSpriteA               =   -1;
static  int   microdoseSpriteB               =   -1;
static  int   microdoseSpriteC               =   -1;
static  int   jasonBylineSprite              =   -1;
static  int   tomBylineSprite                =   -1;
static  int   smallCapsFont                  =   -1;


static  int            lang_quit;
static  int            lang_musicVolume;
static  int            lang_effectsVolume;
static  int            lang_fullscreen;

static  int            lang_action;
static  int            lang_draw;
static  int            lang_deck;
static  int            lang_commit;
static  int            lang_spin;
static  int            lang_unlockView;
static  int            lang_shopLock;
static  int            lang_speed;

static  int            lang_drawInstruct;
static  int            lang_level;
static  int            lang_gameOverInstruct;
static  int            lang_welcomeInstruct;
static  int            lang_cashOutInstruct;
static  int            lang_swapInstructA;
static  int            lang_swapInstructB;
static  int            lang_nextPieceInstruct;
static  int            lang_battleInstruct;
static  int            lang_moneyTipA;
static  int            lang_moneyTipB;
static  int            lang_moneyTipBs;
static  int            lang_drawsTipA;
static  int            lang_drawsTipB;
static  int            lang_drawsTipBs;
static  int            lang_drawsBonusTipB;
static  int            lang_readyTipA;
static  int            lang_readyTipB;
static  int            lang_readyTipBs;
static  int            lang_spentTipA;
static  int            lang_spentTipB;
static  int            lang_spentTipBs;


static  int            lang_readyCount;
static  int            lang_discardCount;

static  int            lang_corrupted[ 3 ];
static  int            lang_questDes[ NUM_NEXT_QUEST_LEVELS + 1 ];

static  BoardState     boardState;
static  Captured       postMoveCaptured;
static  BoardState     postMoveState;
static  Move           boardMove;
static  AnimProgress   moveProgress;

static  char           boardMarkers[ BH ][ BW ];
static  int            boardMarkersDownCount    =  0;
static  char           boardMarkersHidden       =  0;

static  DrawBoardLift  redrawLift;
static  DrawBoardLift  redrawSmoothLift;

static  char           moveMade                 =  0;
static  char           chessGameOver            =  0;

static  int            noScoreMoveCount         =  0;
static  int            statesTested             =  0;
static  int            movePickTime             =  0;


static int            endMessageSprites[ 3 ]  = { -1,
                                                  -1,
                                                  -1 };


#define               OVERRUN_COLOR_FLAG              256
    
static  int            endMessageColor              =  CHESS_WHITE;
static  int            endMessageIndex              =   -1;
static  int            explodingEndMessageProgress  =   -1;
static  int            explodingEndMessageMax       =  512;
static  unsigned char  endMessageFade               =    0;
static  int            endMessagePreFadeSteps       =    0;

static  int            winnerMessageSpread          =   -1;
static  int            winnerMessageSpreadScale     =   10;

static  unsigned char  countGlowFadeMax             =  126;
static  unsigned char  readyCountGlowFade           =    0;
static  unsigned char  discardCountGlowFade         =    0;


static char           spinning                    =  0;
static char           spinningPaused              =  0;
static char           spinSeenUnpressed           =  1;

static char           showingMoveLog              =  0;
static char           moveLogButtonDown           =  1;
static int            moveLogProgress             =  0;
static char           moveLogAdvDown              =  0;
static char           moveLogBackDown             =  0;

static long           stepSec                     =  0;
static long           stepMSec                    =  0;


static  int            boardCenterX;
static  int            boardCenterY;
static  int            boardSlideUp                 =    0;
static  int            boardSlideUpMax              =  100;
static  int            shopSlideUp                  =    0;

static  char           shopShowing                  =    0;
static  char           shopDone                     =    0;
static  char           sideBoardShowing             =    0;
static  char           sideBoardRedrawDone          =    0;
static  char           sideBoardRedrawBlocked       =    0;
static  char           deckViewShowing              =    0;
static  char           deckViewDone                 =    0;
static  char           pickToKeepShowing            =    0;
static  char           pickToKeepDone               =    0;

static  char           reportShowing                =    0;
static  char           reportShowGo                 =    0;
static  char           reportDone                   =    0;
static  int            reportSlideUp                =  100;

static  ChessPiece     infoPanelPiece               =  noPiece;
static  ChessPiece     infoPanelLastPiece           =  noPiece;
static  unsigned char  infoPanelFade                =    0;
static  char           sideBoardHadController       =    0;
static  char           heartsGainWaiting            =    0;
static  char           infoPanelPieceFromSideboard  =    0;

static  int            preSideBoardX                =   -1;
static  int            preSideBoardY                =   -1;

static  unsigned char  sideBoardDestSpotFade        =    0;

static  int            swapLineSprites    [ 4 ];
static  int            swapLineVertSprites[ 3 ];
static  int            swapLineStemSprite;
static  int            nextLineVertSprites[ 3 ];


static  int            successfulSwapCount          =    0;

static  int            logoBaseSprite               =   -1;
static  int            logoPulseSprite              =   -1;
static  int            logoPulseGlintSprite         =   -1;

static  unsigned char  logoFade                     =    0;
static  int            logoGlintXPos                =    0;
static  char           logoGlintSpeed               =    1;


/* 0 for no mark
   1 for move
   2 for capture */
static char           infoPanelPieceMoveMarkers[ BH ][ BW ];


#define  INFO_HIGHLIGHT_BUFFER_SIZE  5
static  int            infoRow [ INFO_HIGHLIGHT_BUFFER_SIZE ];
static  int            infoCol [ INFO_HIGHLIGHT_BUFFER_SIZE ];
static  unsigned char  infoFade[ INFO_HIGHLIGHT_BUFFER_SIZE ];
static  int            curInfoIndex                 =   0;
static  int            curInfoPickedWithController  =   0;

static  int            currentLevel                 =   0;

static  char           gameOver                     =   0;

static  int            startingMoney                =   8;

static  int            draftingPieces               =   0;
static  int            numPiecesPlaced              =   0;

static  int            levelForUnlock               =  -1;

static  char           fourthRowOn                  =   0;



static void clearDrawMarkers( void ) {
    int  y;
    int  x;

    for( y = 0;
         y < BH;
         y ++ ) {
        
        for( x = 0;
             x < BW;
             x ++ ) {

            boardMarkers[y][x] = 0;
            }
        }
    boardMarkersDownCount = 0;
    }



static void clearInfoPanelPieceMoveMarkers( void ) {
    int  y;
    int  x;

    for( y = 0;
         y < BH;
         y ++ ) {
        
        for( x = 0;
             x < BW;
             x ++ ) {
            infoPanelPieceMoveMarkers[y][x] = 0;
            }
        }
    }



static void setInfoPanelPieceMoveMarkers( void ) {

    static  unsigned char  rows    [ BN ];
    static  unsigned char  cols    [ BN ];
    static  Captured       captured[ BN ];
    static  BoardState     states  [ BN ];
    
    int  x;
    int  y;
    int  numMoves;
    int  i;

    clearInfoPanelPieceMoveMarkers();

    if( infoPanelPiece == noPiece ) {
        return;
        }

    x = infoCol[ curInfoIndex ];
    y = infoRow[ curInfoIndex ];


    numMoves = getPiecePossibleMoves( &boardState,
                                      y,
                                      x,
                                      0,
                                      rows,
                                      cols,
                                      captured,
                                      states );

    infoPanelPieceMoveMarkers[ y ][ x ] = 1;
    
    for( i = 0;
         i < numMoves;
         i ++ ) {

        int  c;

        infoPanelPieceMoveMarkers[ rows[i] ][ cols[i] ] = 1;

        for( c = 0;
             c < captured[i].num;
             c ++ ) {

            infoPanelPieceMoveMarkers[ captured[i].pieces[c].row ]
                                     [ captured[i].pieces[c].col ] = 2;
            }
        }
    }


static char isNewGameWaiting( void ) {
    return gameOver
           &&
           ! redrawRemoveRunning
           &&
           ! redrawAddRunning;
    }



static char isSpinPressedDown( void ) {

    if( maxigin_isButtonDown( SPIN ) ) {
        return 1;
        }
    else if( maxigin_isButtonDown( MOUSE_CLICK )
             &&
             maxigin_isPointerInsideSprite( spinUnpressedSprite,
                                            spinButtonX,
                                            spinButtonY ) ) {
        return 1;
        }
    
    return 0;
    }



static void drawWinnerSpread( unsigned char  inFade ) {

    int  i;
    int  d   =  winnerMessageSpread / winnerMessageSpreadScale;

    maxigin_drawToggleAdditive( 1 );

    for( i = 1;
         i < 4;
         i   ++ ) {

        inFade /= 2;

        maxigin_drawSetAlpha( inFade );

        maxigin_drawSprite( endMessageSprites[ endMessageIndex ],
                            boardCenterX,
                            boardCenterY + i * ( d + 30 ) );
        maxigin_drawSprite( endMessageSprites[ endMessageIndex ],
                            boardCenterX,
                            boardCenterY - i * ( d + 30 ) );
        }
    
    maxigin_drawToggleAdditive( 0 );

    maxigin_drawSetAlpha( inFade );
    }



static void drawDraftLimitLine( void ) {
    if( ! spinning
        &&
        draftingPieces
        &&
        ! chessGameOver
        &&
        ! deckViewShowing
        &&
        ! pickToKeepShowing ) {

        int  yOffset  =  24;
        

        if( ! unlocksGetFourthRowToggleAvailable() ) {
            return;
            }

        if( fourthRowOn ) {
            yOffset -= BOARD_SQUARE_SIZE;
            }

        colorsApplyWhitePieceColor();
        maxigin_drawSetAlpha( 192 );
        
        maxigin_drawSprite( draftLimitLineSprite,
                            boardCenterX,
                            boardCenterY + yOffset );
        }
    }



static char draftingCanGo( void ) {
    return draftingPieces
           &&
           ( numPiecesPlaced > 1
             ||
             drawsLeft == 0 );
    }



void maxiginGame_getNativePixels( unsigned char  *inRGBBuffer ) {
    
    int   numPixels           =  MAXIGIN_GAME_NATIVE_W * MAXIGIN_GAME_NATIVE_H;
    int   p;
    int   i;
    int   infoPanelX          =  MAXIGIN_GAME_NATIVE_W - 38;
    int   infoPanelY          =  boardCenterY - 20;
    char  blockTipDisplay     =  0;
    char  spinUnpressedDrawn  =  0;

    /* do this every draw step so it works during playback */
    if( spinning
        ||
        endMessageFade > 0 ) {
        int  factor  =  speedLeverGetSlowDownFactor();

        maxigin_setSoundSlowdownFactor( factor );
        }
    else {
        maxigin_setSoundSlowdownFactor( 1 );
        }
    
    
    /* step colors here, instead of in step function,
       so that changes to color map are noticed even during playback */
    colorsStep();

    colorsSetPage( unlocksGetDifficulty() );

    maxigin_drawResetColor();

    maxigin_drawSprite( woodGrainSprite,
                        MAXIGIN_GAME_NATIVE_W / 2,
                        MAXIGIN_GAME_NATIVE_H / 2 );

    maxigin_drawSetTextHighlighColor( colorsGetRed( COLOR_GAS_PLASMA_TEXT ),
                                      colorsGetGreen( COLOR_GAS_PLASMA_TEXT ),
                                      colorsGetBlue( COLOR_GAS_PLASMA_TEXT ),
                                      255,
                                      3 );

    maxigin_drawSetAlpha( 255 );
    
    /* black background */
    if(0)for( p = 0; p<numPixels; p++ ) {
        int pix = p * 3;

        inRGBBuffer[pix]     = 0;
        inRGBBuffer[pix + 1] = 0;
        inRGBBuffer[pix + 2] = 0;
        }

    
    maxigin_drawResetColor();

    if( saveCorrupted ) {

        /* display message with count-down to quit */
        maxigin_setLanguageFontIndex( 1 );
        
        maxigin_drawLangText(
            lang_corrupted[0],
            MAXIGIN_GAME_NATIVE_W / 2,
            MAXIGIN_GAME_NATIVE_H / 2,
            MAXIGIN_CENTER );
        
        maxigin_drawLangText(
            lang_corrupted[1],
            MAXIGIN_GAME_NATIVE_W / 2,
            MAXIGIN_GAME_NATIVE_H / 2 + 20,
            MAXIGIN_CENTER );
        
        maxigin_drawLangText(
            lang_corrupted[2],
            MAXIGIN_GAME_NATIVE_W / 2,
            MAXIGIN_GAME_NATIVE_H / 2 + 40,
            MAXIGIN_CENTER );

        numberDraw( autoQuitFrameCount / autoQuitStepsPerSecond,
                    MAXIGIN_GAME_NATIVE_W / 2,
                    MAXIGIN_GAME_NATIVE_H / 2 + 60,
                    1 );
        
        maxigin_setLanguageFontIndex( 0 );

        return;
        }
    




    if( ! showingMoveLog ) {
        /* level display overlaps with move log display */

        int  numPos   =  infoLightsX + 5;
        int  screenY  =  deckButtonPosY - 84;
        int  aboveH;
        int  belowH;
        
        maxigin_drawResetColor();

        

        maxigin_drawSprite( levelScreenSprite,
                            deckButtonPosX + 9,
                            screenY );
        
        maxigin_drawSetAlpha( 64 );
        maxigin_drawSpriteGlowOnly( levelScreenLightedSprite,
                                    deckButtonPosX + 9,
                                    screenY );
        
        colorsApply( COLOR_LCD_TEXT );
        
        maxigin_setLanguageFontIndex( 1 );

        maxigin_measureLangTextVertical( lang_level,
                                         &aboveH,
                                         &belowH );
        maxigin_drawLangText(
            lang_level,
            deckButtonPosX - 15,
            screenY - belowH + aboveH,
            MAXIGIN_LEFT );
        
        maxigin_setLanguageFontIndex( 0 );

        numbersToggleBorder( 0 );
        
        numberDraw( currentLevel,
                    numPos,
                    screenY - 1,
                    1 );
        numbersToggleBorder( 1 );

        /* now over-glow, above level text */
        maxigin_drawResetColor();
        maxigin_drawSetAlpha( 64 );
        
        maxigin_drawSpriteGlowOnly( levelScreenLightedSprite,
                                    deckButtonPosX + 9,
                                    screenY );
        }



    maxigin_drawResetColor();

    maxigin_drawSprite( readyCountScreenSprite,
                        deckButtonPosX,
                        deckButtonPosY - readyWindowOffsetY );

    maxigin_drawSprite( readyCountScreenSprite,
                        deckButtonPosX,
                        deckButtonPosY - spentWindowOffsetY );

    /* underlying glow of back-lit LCD panels */
    maxigin_drawSetAlpha( 64 );
    maxigin_drawSpriteGlowOnly( readyCountScreenLightedSprite,
                                deckButtonPosX,
                                deckButtonPosY - readyWindowOffsetY );

    maxigin_drawSpriteGlowOnly( readyCountScreenLightedSprite,
                                deckButtonPosX,
                                deckButtonPosY - spentWindowOffsetY );

    if( readyCountGlowFade > 0 ) {
        /* extra glow intensity if ready count jumping up after
           reshuffle */

        maxigin_drawSetAlpha( readyCountGlowFade );

        maxigin_drawSpriteGlowOnly( readyCountScreenLightedSprite,
                                    deckButtonPosX,
                                    deckButtonPosY - readyWindowOffsetY );
        }
    
    
    if( ! gameOver ) {

        int  displayBounceR  =  0;
        int  displayBounceD  =  0;

        if( readyCountGlowFade > 0 ) {

            int  bounceTime = countGlowFadeMax - readyCountGlowFade;

            /* three bounces */
            while( bounceTime > 42 ) {
                bounceTime -= 42;
                }

            displayBounceR = parabola( bounceTime,
                                       42,
                                       4 );
            }

        if( discardCountGlowFade > 0 ) {

            int  bounceTime = countGlowFadeMax - discardCountGlowFade;

            /* three bounces */
            while( bounceTime > 42 ) {
                bounceTime -= 42;
                }

            displayBounceD = parabola( bounceTime,
                                       42,
                                       4 );
            }
        

        colorsApply( COLOR_LCD_TEXT );

        numbersToggleBorder( 0 );

        /* first, ready count */
        numberDrawCenter( playerDeckGetReadyCount(),
                          deckButtonPosX,
                          deckButtonPosY - 30 - displayBounceR,
                          1 );
        
        
        maxigin_setLanguageFontIndex( 1 );

        maxigin_drawLangText( lang_readyCount,
                              deckButtonPosX,
                              deckButtonPosY - 20 - displayBounceR,
                              MAXIGIN_CENTER );

        

        /* next, discard count */
        
        numberDrawCenter( playerDeckGetDiscardCount(),
                          deckButtonPosX,
                          deckButtonPosY - 63 - displayBounceD,
                          1 );
        

        maxigin_drawLangText( lang_discardCount,
                              deckButtonPosX,
                              deckButtonPosY - 53 - displayBounceD,
                              MAXIGIN_CENTER );
        

        numbersToggleBorder( 1 );
        
        maxigin_setLanguageFontIndex( 0 );
        
        maxigin_drawResetColor();

        if( readyCountGlowFade > 0 ) {

            maxigin_drawToggleAdditive( 1 );

            maxigin_drawSetAlpha( readyCountGlowFade );
            
            maxigin_drawSprite( readyCountScreenSprite,
                                deckButtonPosX,
                                deckButtonPosY - 26 );
            maxigin_drawResetColor();

            maxigin_drawToggleAdditive( 0 );
            }

        if( discardCountGlowFade > 0 ) {

            maxigin_drawToggleAdditive( 1 );

            maxigin_drawSetAlpha( discardCountGlowFade );
            
            maxigin_drawSprite( readyCountScreenSprite,
                                deckButtonPosX,
                                deckButtonPosY - 59 );
            maxigin_drawResetColor();

            maxigin_drawToggleAdditive( 0 );
            }
        }

    /* now that we've drawn any text on the two panels, draw
       the over-glow */
    maxigin_drawSetAlpha( 64 );
    maxigin_drawSpriteGlowOnly( readyCountScreenLightedSprite,
                                deckButtonPosX,
                                deckButtonPosY - readyWindowOffsetY );

    maxigin_drawSpriteGlowOnly( readyCountScreenLightedSprite,
                                deckButtonPosX,
                                deckButtonPosY - spentWindowOffsetY );


    

    if( sideBoardShowing
        ||
        shopShowing ) {

        buttonDraw( deckButton );
        }
    else {
        buttonDrawDisabled( deckButton );
        }

    speedLeverDraw();
    

    maxigin_drawResetColor();
    
    maxigin_drawSprite( drawsLeftWindowSprite,
                        drawButtonPosX + drawsLeftWindowOffsetX,
                        drawButtonPosY + drawsLeftWindowOffsetY );
    
    if( sideBoardShowing ) {

        int  digitPosX  =  drawButtonPosX + 29;
        int  digitPosY  =  drawButtonPosY - 4;

        vfdSetStyle( VFD_BLUE );

        if( unlocksGetLastChanceBonusRedraw()
            &&
            drawsLeft == 0
            &&
            bonusDraw ) {

            vfdDigitDrawLetter( 'L',
                                digitPosX,
                                digitPosY );
            }
        else {
            vfdDigitDraw( drawsLeft,
                          digitPosX,
                          digitPosY );
            }
        
                      
        sideBoardDraw( 0 );

        buttonDraw( drawButton );

        }
    else {
        vfdDigitDrawLetter( ' ',
                            drawButtonPosX + 29,
                            drawButtonPosY - 4  );
        
        maxigin_drawSprite( drawsLeftGlintSprite,
                            drawButtonPosX + 36,
                            drawButtonPosY - 12 );

        /* force it to draw blank */
        sideBoardDraw( 1 );
        
        buttonDrawDisabled( drawButton );
        }


    



    

    /* any time there can be stuff sliding off top edge of screen,
       force clip the top.

       Otherwise, clip nothing on the screen, so explosions, rockets, etc
       can fly off the edges of the screen */
    screenStartDraw( shopShowing
                     ||
                     deckViewShowing
                     ||
                     pickToKeepShowing
                     ||
                     boardSlideUp
                     ||
                     redrawAddRunning
                     ||
                     redrawRemoveRunning );


    /* draw these here, so glows/shadows can hang over edges of screen border */

    /* but don't clip these */
    screenToggleClip( 0 );
    
    maxigin_drawResetColor();


    maxigin_drawSprite( moneyWindowSprite,
                        moneyWindowX,
                        moneyWindowY );
    
    maxigin_drawSprite( pieceInfoScreenSprite,
                        MAXIGIN_GAME_NATIVE_W - 39,
                        infoPanelY );

    

    moneyDraw( MAXIGIN_GAME_NATIVE_W - 66,
               12 );

    unlocksDraw( unlocksX,
                 unlocksY );
    
    heartsDraw( infoLightsX,
                MAXIGIN_GAME_NATIVE_H - 38 );

    rarityWindowDraw();

    moveDiagramWindowDraw();

    if( ( draftingCanGo()
          ||
          spinning )
        &&
        ! redrawAddRunning
        &&
        ! deckViewShowing
        &&
        ! shopShowing
        &&
        ! pickToKeepShowing
        &&
        ! chessGameOver ) {
        
        

        if( ! spinning
            ||
            spinningPaused ) {
            
            spinUnpressedDrawn = 1;
            
            }
        else {
            
            maxigin_drawSprite( spinFrameSprite,
                                spinButtonX,
                                spinButtonY );
            
            maxigin_drawSprite( spinPressedSprite,
                                spinButtonX,
                                spinButtonY );
            }
        }
    else if( reportShowing
             &&
             reportDone
             &&
             ! shopShowing ) {
        /* spin button used to close report */
        spinUnpressedDrawn = 1;
        }
    else if( shopShowing
             &&
             ! shopDone
             &&
             ! deckViewShowing
             &&
             boardSlideUp >= boardSlideUpMax ) {

        /* spin button used to close shop */
        
        spinUnpressedDrawn = 1;
        }
    else if( isNewGameWaiting() ) {

        /* spin button used to launch new game */
        
        spinUnpressedDrawn = 1;
        }
    else {
        /* draw disabled spin button */

        unsigned char  dark  =  128;

        maxigin_drawSetColor( dark,
                              dark,
                              dark,
                              255 );

        maxigin_drawSprite( spinFrameSprite,
                            spinButtonX,
                            spinButtonY );
        
        maxigin_drawBaseSprite( spinPressedSprite,
                                spinButtonX,
                                spinButtonY );
        }

    if( spinUnpressedDrawn ) {

        maxigin_drawSprite( spinFrameSprite,
                            spinButtonX,
                            spinButtonY );

        maxigin_drawSprite( spinUnpressedSprite,
                            spinButtonX,
                            spinButtonY );



        maxigin_drawAddButtonHint( SPIN,
                                   spinButtonX - 25,
                                   spinButtonY + 5 );      
        if( spinButtonHover ) {
            /* draw brighter */
            maxigin_drawToggleAdditive( 1 );

            maxigin_drawSetAlpha( 92 );
            maxigin_drawSprite( spinUnpressedSprite,
                                spinButtonX,
                                spinButtonY );


            maxigin_drawResetColor();

            maxigin_drawToggleAdditive( 0 );
            }
        }
    
        

    /* re-enable central screen clipping, if it's on */
    screenToggleClip( 1 );
    
    
    /* info panel overlaps with unused draw counter */
    if( ! moneyGetSubMessageShowing()
        &&
        ! tipDisplayIsShowing()
        &&
        ! unlocksIsViewerActive() ) {

        char  showDeployCost  =  0;

        if( deckViewShowing
            ||
            shopShowing
            ||
            pickToKeepShowing
            ||
            infoPanelPieceFromSideboard ) {
            showDeployCost = 1;
            }
        
        if( infoPanelPiece != noPiece ) {
            drawPieceInfoPanel( infoPanelPiece,
                                infoPanelX,
                                infoPanelY,
                                infoPanelFade,
                                showDeployCost );

            blockTipDisplay = 1;
        
            }
        else if( infoPanelLastPiece != noPiece
                 &&
                 infoPanelFade > 0 ) {
            drawPieceInfoPanel( infoPanelLastPiece,
                                infoPanelX,
                                infoPanelY,
                                infoPanelFade,
                                showDeployCost );
            blockTipDisplay = 1;
            }
        }

    if( ! blockTipDisplay
        &&
        ! moneyGetSubMessageShowing() ) {
        blockTipDisplay = unlocksDrawText();
        }
    

    if( ! blockTipDisplay
        &&
        unlocksIsViewerActive() ) {
        blockTipDisplay = 1;
        }

    if( ! blockTipDisplay ) {
        tipDisplayDraw( infoPanelX,
                        infoPanelY );
        }

    
    maxigin_drawSetColor( 0,
                          0,
                          0,
                          30 );
    maxigin_drawSprite( pieceInfoScreenGridSprite,
                        MAXIGIN_GAME_NATIVE_W - 39,
                        infoPanelY );

    if( deckViewShowing
        &&
        ! shopShowing ) {
        deckViewDraw();
        }
    
    if( shopShowing ) {
        /* draw shop under any board, so board can slide away to reveal it */

        int  shopSlideUpY    =  0;
        int  scaleFactor  =  ( boardSlideUpMax * boardSlideUpMax )
                             / MAXIGIN_GAME_NATIVE_H;

        shopSlideUpY = ( shopSlideUp * shopSlideUp ) / scaleFactor;


        if( shopSlideUp < boardSlideUpMax ) {

            shopDraw( shopSlideUpY );

            if( shopSlideUp > 0 ) {

                maxigin_drawPushClipRectangle( 0,
                                               MAXIGIN_GAME_NATIVE_W,
                                               0,
                                               MAXIGIN_GAME_NATIVE_H - 10 );
                maxigin_drawResetColor();

                maxigin_drawSprite( shopWipeLineSprite,
                                    boardCenterX + 0,
                                    MAXIGIN_GAME_NATIVE_H - 3 - shopSlideUpY );
                
                maxigin_drawPopClipRectangle();
                }
            }

        /* always draw deck view under rising shop,
           since it's the only thing shop slides up to reveal */
        if( shopSlideUpY > 0 ) {

            maxigin_drawPushClipRectangle(
                0,
                MAXIGIN_GAME_NATIVE_W,
                MAXIGIN_GAME_NATIVE_H - 3 - shopSlideUpY + 1,
                MAXIGIN_GAME_NATIVE_H );
            deckViewDraw();
            
            maxigin_drawPopClipRectangle();
            }
        }

    

    if( pickToKeepShowing ) {
        pickToKeepDraw();
        }
    
    if( moveMade ) {
        drawMoveAnimation( boardCenterX,
                           boardCenterY,
                           &boardState,
                           &boardMove,
                           &postMoveCaptured,
                           &postMoveState,
                           &moveProgress );
        }
    else if( showingMoveLog ) {
        
        BoardState  testedState;
        int         testedBestScore;
        char        logGood;
        
        /* draw one of the logged moves */
        boardDraw( boardCenterX,
                   boardCenterY);

        logGood = getLoggedState( moveLogProgress,
                                  &testedState,
                                  &testedBestScore );

        if( logGood ) {

            drawSetPieceColor( testedState.nextToMove );
            maxigin_drawFillRect( 0,
                                  0,
                                  20,
                                  20 );

            maxigin_drawResetColor();
            numberDraw( moveLogProgress,
                        40,
                        10,
                        1 );
            
            numberDraw( testedState.moveCount,
                        40,
                        20,
                        1 );

            numberDraw( testedBestScore,
                        40,
                        40,
                        1 );
            
            numberDraw( getScore( &testedState ),
                        40,
                        50,
                        1 );
            
            drawBoardState( &testedState,
                            &boardMove,
                            0,
                            0,
                            boardCenterX,
                            boardCenterY,
                            0,
                            0 );
            }
        }
    else if( boardSlideUp < boardSlideUpMax ) {
        /* draw regular board (no move log) */

        
        int  boardLiveCenterY =  boardCenterY;

        if( boardSlideUp > 0 ) {

            int  boardSlideUpY    =  0;
            int  scaleFactor  =  ( boardSlideUpMax * boardSlideUpMax )
                / MAXIGIN_GAME_NATIVE_H;

            boardSlideUpY = ( boardSlideUp * boardSlideUp ) / scaleFactor;

            boardLiveCenterY -= boardSlideUpY;
            }
        

        boardDraw( boardCenterX,
                   boardLiveCenterY );

        drawDraftLimitLine();

        if( ! isNewGameWaiting()
            &&
            unlocksGetFourthRowToggleAvailable() ) {

            buttonDraw( fourthRowButton );
            }

        if( logoFade > 0 ) {

            int  logoY       =  boardLiveCenterY;
            int  partSprite  =  getParticleSprite();


            if( unlocksAreFurtherQuestsAvailable() ) {
                logoY += 24;
                }
            
            maxigin_drawResetColor();


            maxigin_drawSetAlpha( logoFade );

            maxigin_drawSprite( logoBaseSprite,
                                boardCenterX,
                                logoY );

            if( logoFade == 255
                ||
                partSprite == -1 ) {

                maxigin_drawSprite( logoPulseSprite,
                                    boardCenterX,
                                    logoY + 15 );

                maxigin_drawToggleAdditive( 1 );
                for( i = 0;
                     i < 2;
                     i ++ )
                    maxigin_drawBaseSprite( logoPulseSprite,
                                            boardCenterX,
                                            logoY + 15 );
                for( i = 0;
                     i < 3;
                     i ++ )
                    maxigin_drawSpriteGlowOnly( logoPulseSprite,
                                                boardCenterX,
                                                logoY + 15 );

                /* now draw glint */
                maxigin_drawPushClipRectangle( logoGlintXPos,
                                               logoGlintXPos + 2,
                                               0,
                                               MAXIGIN_GAME_NATIVE_H );
                maxigin_drawToggleAdditive( 0 );

                maxigin_drawBaseSprite( logoPulseGlintSprite,
                                        boardCenterX,
                                        logoY + 15 );


                maxigin_drawPopClipRectangle();
                }
            else {
                /* show exploding pulse as logo fades out */
                maxigin_drawToggleAdditive( 1 );

                maxigin_drawResetColor();

                maxigin_drawExplodingSprite( logoPulseSprite,
                                             partSprite,
                                             boardCenterX,
                                             logoY + 15,
                                             boardCenterX,
                                             logoY + 15,
                                             BOARD_SQUARE_SIZE / 4,
                                             255 - logoFade,
                                             255,
                                             logoFade );
                maxigin_drawToggleAdditive( 0 );
                }
            }
            

        if( draftingPieces
            &&
            ! boardMarkersHidden
            &&
            boardMarkersDownCount == 0 ) {
            formationDraw( boardCenterX,
                           boardLiveCenterY,
                           numPiecesPlaced,
                           255 );
            }

        if( ! spinning
            &&
            ! chessGameOver
            &&
            ! boardMarkersHidden ) {

            unsigned char  markerColor;

            boardDrawMarkers( boardCenterX,
                              boardLiveCenterY,
                              boardMarkers );

            /* hide move preview markers if something selected for swap */
            if( boardMarkersDownCount == 0 ) {
                
                if( infoPanelPiece != noPiece ) {
                    markerColor = infoPanelPiece & CHESS_COLOR_MASK;
                    }
                else if( infoPanelLastPiece != noPiece ) {
                    markerColor = infoPanelLastPiece & CHESS_COLOR_MASK;
                    }
                else {
                    markerColor = CHESS_WHITE;
                    }
                
                boardDrawMoveMarkers( boardCenterX,
                                      boardLiveCenterY,
                                      infoPanelPieceMoveMarkers,
                                      markerColor,
                                      infoPanelFade );
                }
            }

        
        if( ! spinning
            &&
            ! chessGameOver
            &&
            ! boardMarkersHidden
            &&
            draftingPieces
            &&
            boardSlideUp == 0
            &&
            successfulSwapCount < 6 ) {

            char        mulitpleTypes  =  0;
            ChessPiece  firstType;
            int         spotX;
            int         spotY;
            int         farLeftX       =  BW;
            int         farRightX      =  0;
            int         farY[ BW ];

            for( i = 0;
                 i < BW;
                 i   ++ ) {
                
                farY[ i ] = 0;
                }
            
            formationSpotGet( 1,
                              &spotX,
                              &spotY );

            firstType = boardState.grid[ spotY ][ spotX ];
            
            if( spotX < farLeftX ) {
                farLeftX = spotX;
                }
            if( spotX > farRightX ) {
                farRightX = spotX;
                }

            if( spotY > farY[ spotX ] ) {
                farY[ spotX ] = spotY;
                }

            for( i = 2;
                 i < numPiecesPlaced;
                 i ++ ) {

                ChessPiece  nextType;

                formationSpotGet( i,
                                  &spotX,
                                  &spotY );
                nextType = boardState.grid[ spotY ][ spotX ];

                if( nextType != firstType ) {
                    mulitpleTypes = 1;
                    }

                if( spotX < farLeftX ) {
                    farLeftX = spotX;
                    }
                if( spotX > farRightX ) {
                    farRightX = spotX;
                    }
                if( spotY > farY[ spotX ] ) {
                    farY[ spotX ] = spotY;
                    }
                }

            if( mulitpleTypes ) {

                int  above;
                int  below;
                int  sep     =   10;
                int  startY  =  -10;
                int  lineY;

                maxigin_drawResetColor();

                maxigin_setLanguageFontIndex( 1 );

                maxigin_measureLangTextVertical( lang_swapInstructA,
                                                 &above,
                                                 &below );
                if( above + below > 7 ) {
                    sep = 14;
                    startY = -12;
                    }
                lineY = boardCenterY - BOARD_SQUARE_SIZE / 2 + startY,
                
                maxigin_drawLangText( lang_swapInstructA,
                                      boardCenterX,
                                      lineY,
                                      MAXIGIN_CENTER );
                
                maxigin_drawLangText( lang_swapInstructB,
                                      boardCenterX,
                                      lineY + sep,
                                      MAXIGIN_CENTER );

                maxigin_setLanguageFontIndex( 0 );

                maxigin_drawSprite( swapLineStemSprite,
                                    boardCenterX,
                                    boardCenterY + 1 );

                if( farRightX >= BW / 2 ) {

                    int  swapI   =  farRightX -  BW / 2;
                    int  lineLen =  13 + 25 * swapI;

                    maxigin_drawSprite( swapLineSprites[ swapI ],
                                        boardCenterX + lineLen / 2,
                                        boardCenterY + 5 );
                    }
                
                if( farLeftX < BW / 2 ) {

                    int  swapI   =  ( BW / 2 - 1 ) - farLeftX;
                    int  lineLen =  13 + 25 * swapI;
                    int  extra   =  0;

                    if( lineLen % 2 != 0 ) {
                        extra = -1;
                        }

                    maxigin_drawSprite( swapLineSprites[ swapI ],
                                        boardCenterX - lineLen / 2 + extra,
                                        boardCenterY + 5 );
                    }

                for( i = 0;
                     i < BW;
                     i   ++ ) {
                    if( farY[ i ] >= 5 ) {
                        
                        int  swapI  =  farY[ i ] - 5;
                        int  lineLen =  45 + 25 * swapI;
                        
                        maxigin_drawSprite( swapLineVertSprites[ swapI ],
                                            boardCenterX +
                                            BOARD_SQUARE_SIZE * ( i - 4 ) +
                                            BOARD_SQUARE_SIZE / 2,
                                            boardCenterY + lineLen / 2 );
                        
                        } 
                    }
                }
            
            if( ! mulitpleTypes
                &&
                ( 1
                  ||
                  sideBoardDestSpotFade > 0 )
                &&
                boardMarkersDownCount == 0
                &&
                ! unlocksGetFourthRowToggleAvailable() ) {

                /* draw instruct for next piece placement */

                int  xStemTweak  =  0;
                
                formationSpotGet( numPiecesPlaced,
                                  &spotX,
                                  &spotY );
                
                maxigin_drawResetColor();

                maxigin_setLanguageFontIndex( 1 );

                maxigin_drawLangText( lang_nextPieceInstruct,
                                      boardCenterX,
                                      boardCenterY - BOARD_SQUARE_SIZE / 2,
                                      MAXIGIN_CENTER );

                maxigin_setLanguageFontIndex( 0 );

                if( spotX >= BW / 2 ) {
                    xStemTweak = -1;
                    }

                maxigin_drawSprite( swapLineStemSprite,
                                    boardCenterX + xStemTweak,
                                    boardCenterY + 1  );

                if( spotX >= BW / 2 ) {

                    int  swapI   =  spotX -  BW / 2;
                    int  lineLen =  13 + 25 * swapI;

                    maxigin_drawSprite( swapLineSprites[ swapI ],
                                        boardCenterX + lineLen / 2,
                                        boardCenterY + 5 );
                    }
                
                if( spotX < BW / 2 ) {

                    int  swapI   =  ( BW / 2 - 1 ) - spotX;
                    int  lineLen =  13 + 25 * swapI;
                    int  extra   =  0;

                    if( lineLen % 2 != 0 ) {
                        extra = -1;
                        }

                    maxigin_drawSprite( swapLineSprites[ swapI ],
                                        boardCenterX - lineLen / 2 + extra,
                                        boardCenterY + 5 );
                    }

                if( spotY >= 5 ) {

                    int  swapI  =  spotY - 5;
                    int  lineLen =  45 + 25 * swapI;

                    maxigin_drawSprite( nextLineVertSprites[ swapI ],
                                        boardCenterX +
                                        BOARD_SQUARE_SIZE * ( spotX - 4 ) +
                                        BOARD_SQUARE_SIZE / 2,
                                        boardCenterY + lineLen / 2 + 1 );

                    }
                }
            
            } 

        
        drawBoardState( &boardState,
                        &boardMove,
                        0,
                        0,
                        boardCenterX,
                        boardLiveCenterY,
                        0,
                        &redrawSmoothLift );
            
        }


    if( reportShowing
        &&
        reportShowGo ) {

        int  reportSlideUpY    =  0;
        int  scaleFactor  =  ( boardSlideUpMax * boardSlideUpMax ) / 70;

        reportSlideUpY = ( reportSlideUp * reportSlideUp ) / scaleFactor;

        maxigin_drawPushClipRectangle( 0,
                                       MAXIGIN_GAME_NATIVE_W,
                                       0,
                                       MAXIGIN_GAME_NATIVE_H - 10 );

        

        postMatchReportDraw( boardCenterX,
                             boardCenterY + 67 + reportSlideUpY );
        maxigin_drawPopClipRectangle();
        }

    
    if( explodingEndMessageProgress != -1 ) {

        unsigned char  a;

        if( endMessageColor == OVERRUN_COLOR_FLAG ) {
            colorsApply( COLOR_OVERRUN );
            }
        else {
            drawSetPieceColor( endMessageColor );
            }


        a = (unsigned char)( ( (long)( explodingEndMessageMax -
                                       explodingEndMessageProgress ) * 255 )
                             / explodingEndMessageMax );
        
        maxigin_drawSprite( endMessageSprites[ endMessageIndex ],
                            boardCenterX,
                            boardCenterY );

        
        
        if( endMessageIndex == 2 ) {
            /* extra faded versions for WINNER message */

            drawWinnerSpread( 255 );
            }
        

        maxigin_drawToggleAdditive( 1 );
        

        

        if( endMessageColor == CHESS_WHITE ) {
            /* desaturate gold color to make it clip white */
            maxigin_drawSetColorSaturation( 8500 );
            }

        maxigin_drawExplodingSprite( endMessageSprites[ endMessageIndex ],
                                     getParticleSprite(),
                                     boardCenterX,
                                     boardCenterY,
                                     boardCenterX,
                                     boardCenterY,
                                     BOARD_SQUARE_SIZE / 4,
                                     explodingEndMessageProgress,
                                     explodingEndMessageMax,
                                     a );
    
        maxigin_drawToggleAdditive( 0 );
        

        }
    else if( chessGameOver
             &&
             endMessageFade > 0 ) {

        if( endMessageColor == OVERRUN_COLOR_FLAG ) {
            colorsApply( COLOR_OVERRUN );
            }
        else {
            drawSetPieceColor( endMessageColor );
            }

        maxigin_drawSetAlpha( endMessageFade );

        maxigin_drawSprite( endMessageSprites[ endMessageIndex ],
                            boardCenterX,
                            boardCenterY );
        
        
        if( endMessageIndex == 2 ) {
            /* extra faded versions for WINNER message */

            drawWinnerSpread( endMessageFade );
            }

        }


    if( isNewGameWaiting()
        &&
        unlocksAreFurtherQuestsAvailable() ) {

        int  bannerX   =  boardCenterX - 20;
        int  bannerY   =  boardCenterY - 16;

        int  bannerW;
        int  bannerH;

        int  diff      =  unlocksGetDifficulty();

        maxigin_getSpriteDimensions( difficultyTagSprite,
                                     &bannerW,
                                     &bannerH );
        
        maxigin_drawResetColor();

        maxigin_drawSprite( difficultyTagSprite,
                            bannerX,
                            bannerY );

        maxigin_setLanguageFontIndex( 1 );

        colorsApplyDifficultyColor( diff );
        
        maxigin_drawLangText( lang_questDes[ diff ],
                              bannerX + bannerW / 2 - 8,
                              bannerY,
                              MAXIGIN_RIGHT );
        
        maxigin_setLanguageFontIndex( 0 );
        }

    
    screenEndDraw();
    


    checkDisplayDraw( boardCenterX,
                      boardCenterY );


    unlocksDrawParticles( unlocksX,
                          unlocksY );

    

    if( 0 ) {

        /* debugging numbers */

        int  xPos = MAXIGIN_GAME_NATIVE_W - 30;
        
        maxigin_drawResetColor();
        
        numberDraw( (int)stepSec,
                    xPos,
                    40,
                    1 );

        numberDraw( (int)stepMSec,
                    xPos,
                    50,
                    1 );

        numberDraw( statesTested,
                    xPos,
                    60,
                    1 );

        numberDraw( movePickTime,
                    xPos,
                    70,
                    1 );

        if( showingMoveLog ) {
            numberDraw( moveLogProgress,
                        xPos,
                        80,
                        1 );
            }
        numberDraw( boardState.moveCount,
                    xPos,
                    90,
                    1 );
        }
    
    
    
    if( 0 ) {

        int  cX = MAXIGIN_GAME_NATIVE_W / 2;
        int  cY = MAXIGIN_GAME_NATIVE_H / 2;
        
        maxigin_drawResetColor();

        maxigin_drawSetColor( 0,
                              0,
                              0,
                              255 );
        maxigin_drawFillRect( 0,
                              0,
                              MAXIGIN_GAME_NATIVE_W,
                              MAXIGIN_GAME_NATIVE_H );

        maxigin_drawResetColor();

        if( 0 ) {
            /*const  char  *phrase  =  "CHECKMATE IN ONE... ROCKET?";*/
            const  char  *phrase  =  "TRADING ROCKETS";
            
            
            maxigin_drawText( smallCapsFont,
                              phrase,
                              cX,
                              cY,
                              MAXIGIN_CENTER );
            }
        else if( 1 ) {
            
            maxigin_drawSprite( logoSprite,
                                cX,
                                cY );

            /*
            maxigin_drawSetColor( 255,
                                  0,
                                  0,
                                  255 );
            maxigin_drawSprite( logoSubSprite,
                                cX,
                                cY + 11 );
            */

            if( 0 ) {
                maxigin_drawResetColor();
                
                maxigin_drawSprite( jasonBylineSprite,
                                cX,
                                cY - 20 );
                maxigin_drawSprite( tomBylineSprite,
                                cX,
                                cY + 48 );
                }
            }
        else {

            
            
            maxigin_drawSprite( microdoseSprite,
                                cX,
                                cY );

            if( 0 ) {
                int  border  =  10;
                
                maxigin_drawResetColor();

                maxigin_drawRect( cX - 90 - border,
                                  cY - 13 - border,
                                  cX + 90 + border,
                                  cY + 13 + border );
                }
            
            }
        
        }
    


    

    for( i = 0;
         i < INFO_HIGHLIGHT_BUFFER_SIZE;
         i ++ ) {

        if( infoFade[ i ] >   0
            &&
            infoRow [ i ] != -1
            &&
            infoCol [ i ] != -1 ) {
            
            drawBoardPieceHighlight( &boardState,
                                     boardCenterX,
                                     boardCenterY,
                                     infoRow[ i ],
                                     infoCol[ i  ],
                                     infoFade[ i ] );

            if( curInfoIndex == i
                &&
                curInfoPickedWithController
                &&
                sideBoardShowing
                &&
                ( infoPanelPiece & CHESS_TYPE_MASK ) != king
                &&
                ( infoPanelPiece & CHESS_COLOR_MASK ) == CHESS_WHITE ) {

                int  cX;
                int  cY;

                boardGetSquareCenter( boardCenterX,
                                      boardCenterY,
                                      infoRow[ i ],
                                      infoCol[ i ],
                                      &cX,
                                      &cY );
                
                maxigin_drawAddButtonHint(
                    ACTION,
                    cX + 10,
                    cY );

                }
            }
        }

    if( 0 ) {
        /* for debugging, show contents of draw and discard pile */
        
        deckDrawDebugInfo( playerDeckGetDrawDeck(),
                           smallCapsFont,
                           boardCenterX + 120,
                           boardCenterY - 80 );

        deckDrawDebugInfo( playerDeckGetDiscardDeck(),
                           smallCapsFont,
                           boardCenterX + 160,
                           boardCenterY - 80 );
        }

    maxigin_drawAllAddedButtonHints();

    
    pinchApply( inRGBBuffer );
    }



/* inSide  is CHESS_WHITE or CHESS_BLACK
              or  -1 for both*/
static void dropNewLevelPiecesIn( int  inSide ) {

    int  y;
    int  x;

    int  scaleFactor  =  ( redrawProgressMax * redrawProgressMax )
        / MAXIGIN_GAME_NATIVE_H;
    
    /* mark the new spots where pieces go as lifted,
       rest as not */
    for( y = 0;
         y < BH;
         y ++ ) {
        for( x = 0;
             x < BW;
             x ++ ) {

            ChessPiece  p  =  boardState.grid[y][x];
            ChessPiece  c  =  p & CHESS_COLOR_MASK;

            if( p != noPiece
                &&
                ( c == inSide
                  ||
                  inSide == -1 ) ) {
                                
                int  val;
                                
                boardMarkers[y][x] = 1;

                redrawLift.grid[y][x] = redrawProgressMax;

                val = redrawLift.grid[y][x];
                        
                redrawSmoothLift.grid[y][x] =
                    ( val * val ) / scaleFactor;
                }
            else {
                boardMarkers[y][x] = 0;

                redrawLift.grid[y][x] = 0;
                redrawSmoothLift.grid[y][x] = 0;
                }
            }
        }
    }



static void swapMarkedPieces( void ) {

    int  rows[2];
    int  cols[2];
    int  i         =  0;

    if( boardMarkersDownCount == 2
        ||
        boardMarkersDownCount == 1 ) {
        /* find them */
        int  y;
        int  x;
        
        for( y = 0;
             y < BH;
             y ++ ) {
        
            for( x = 0;
                 x < BW;
                 x ++ ) {

                if( boardMarkers[y][x] ) {

                    rows[i] = y;
                    cols[i] = x;
                    i ++;
                    }
                }
            }
        }
    
    if( i == 2 ) {
        /* found both, swap them */
        ChessPiece  temp  =  boardState.grid[ rows[0] ][ cols[0] ];

        if( temp != boardState.grid[ rows[1] ][ cols[1] ] ) {
            /* different pieces swapped */
            successfulSwapCount ++;

            /* we are counting this value forever, and keeping it
               in their saved game...  prevent overflow */
            if( successfulSwapCount > 1000 ) {
                successfulSwapCount = 1000;
                }
            }
        
        boardState.grid[ rows[0] ][ cols[0] ] =
            boardState.grid[ rows[1] ][ cols[1] ];

        boardState.grid[ rows[1] ][ cols[1] ] = temp;


        clearDrawMarkers();     
        }
    }



static void resetDrawsLeft( void ) {
    drawsLeft = baseNumDraws;
    bonusDraw = 1;
    }



static char  randColorsDown = 0;

static char  printColorsDown = 0;

static char  firstDraftingStarted  =  0;

static void startDraftingPieces( void ) {

    int  sX;
    int  sY;

    sideBoardDestSpotFade = 0;

    sideBoardResetCost();

    resetDrawsLeft();
    
    draftingPieces   = 1;

    getEmptyLevel( &boardState );

    if( currentLevel == 0 ) {
        runStatsNewRun();
        }

    runStatsLogLevel( currentLevel );

    getEnemyLevel( currentLevel,
                   &boardState );

    formationPlayerReroll();

    numPiecesPlaced = 0;

    /* spot 0 in formation is king, insert it now */
    if( formationSpotGet( 0,
                          &sX,
                          &sY ) ) {

        boardState.grid      [ sY ][ sX ] = king | CHESS_WHITE;
        boardState.kingExists[ CHESS_WHITE >> 7 ]       = 1;
        
        numPiecesPlaced = 1;
        }
    

    /* no wages for now */
    if( 0 ) {
        /* give them an allowance for drafting army in each level */
        moneyAddWages( currentLevel );
        moneyReleaseWages();
        }
    

            
    sideBoardRedraw();
    sideBoardShowing = 1;
            
    /* black already added during formation step */
            
    dropNewLevelPiecesIn( -1 );
            
    boardMarkersHidden  = 1;
    redrawRemoveRunning = 0;
    redrawAddRunning    = 1;

    sideBoardForceFullLift();

    firstDraftingStarted = 1;
    }


static void forceInfoPanelPiece( ChessPiece  inPiece ) {

    if( inPiece != infoPanelPiece ) {
        infoPanelPieceFromSideboard = 0;
        
        infoPanelLastPiece = infoPanelPiece;
        infoPanelPiece = inPiece;
        clearInfoPanelPieceMoveMarkers();

        if( infoPanelPiece != noPiece ) {
            maxigin_playSoundEffect( examinePieceSound,
                                     256 );
            }
        }
    if( infoPanelPiece != noPiece ) {
        infoPanelFade = 255;
        }
    }




static void showShop( void ) {
    playerDeckReshuffle();

    shopShowing = 1;
    shopDone    = 0;

    shopReroll();

    maxigin_playSoundEffect( boardSlideSound,
                             256 );
    }



void maxiginGame_step( char  inFinalStep  ) {
    
    int   r;
    int   i;


    int   deltaFade;

    char  spinPressed       =  0;
    char  chessGameWasOver  =  chessGameOver;

    if( spinning
        ||
        endMessageFade > 0 ) {
        int  factor  =  speedLeverGetSlowDownFactor();
        
        speedSetSlowFactor( factor );
        }
    else {
        speedSetSlowFactor( 1 );
        }

    if( inFinalStep ) {
        /* finalize run stats log, but do nothing else */
        runStatsQuit();
        
        return;
        }

    if( saveCorrupted ) {
        if( autoQuitFrameCount > 0 ) { 
            autoQuitFrameCount --;

            if( autoQuitFrameCount == 0 ) {
                maxigin_quit();
                }
            }
        }
    
    
    mingin_getRunningTime( &stepSec,
                           &stepMSec );
    


    r = speedGetStepsPerSecond();


    if( maxigin_isButtonDown( UNLOCK_CLEAR_A )
        &&
        maxigin_isButtonDown( UNLOCK_CLEAR_B )
        &&
        unlocksAreAnyUnlocked() ) {

        unlocksHardReset();
        }
    

    if( draftingCanGo()
        &&
        ! shopShowing
        &&
        ! deckViewShowing
        &&
        ! pickToKeepShowing
        &&
        ! chessGameOver
        &&
        ! gameOver
        &&
        ! redrawAddRunning ) {


        if( isSpinPressedDown() ) {
            if( spinSeenUnpressed ) {
                spinPressed = 1;
                }
            spinSeenUnpressed = 0;
            }
        else {
            spinSeenUnpressed = 1;
            }
        

        if( ! spinning ) {

            char  oldHover  =  spinButtonHover;

            if( maxigin_isPointerInsideSprite( spinUnpressedSprite,
                                               spinButtonX,
                                               spinButtonY ) ) {
                spinButtonHover = 1;

                if( ! oldHover ) {
                    maxigin_playSoundEffect( examinePieceSound,
                                             256 );
                    }
                }
            else {
                spinButtonHover = 0;
                }
            }
        else {
            spinButtonHover = 0;
            }
        }
    else if( ! gameOver
             &&
             ! shopShowing
             &&
             ! reportShowing ) {
        spinButtonHover = 0;
        }
        

        

    if( ! spinning
        &&
        ! shopShowing
        &&
        draftingPieces
        &&
        ! chessGameOver
        &&
        spinPressed ) {
        

        /* side board pieces get put back in deck and marked as unplayed */
        sideBoardReturnPieces();
        
        unlocksCancelViewer();
        
        clearDrawMarkers();

        buttonReset( drawButton );

        sideBoardShowing = 0;
        draftingPieces = 0;

        boardMarkersHidden  = 1;
        redrawRemoveRunning = 0;

        spinning = 1;
        spinningPaused = 0;

        /* reset the move speed for each new spin */
        moveAnimClearRisingSpeed();

        maxigin_playSoundEffect( thunkSound,
                                 512 );
        }

    if( 0 ) {
        /* disable spinning pause for now */
        
        if( spinning
            &&
            ! spinPressed ) {

            spinningPaused = 1;
            }
    
        if( spinning
            &&
            spinningPaused
            &&
            spinPressed ) {
            spinningPaused = 0;
            }
        }
    

    if( ! spinning
        ||
        spinningPaused ) {
        
        if( ! moveLogButtonDown ) {

            if( maxigin_isButtonDown( TOGGLE_MOVE_LOG ) ) {
                moveLogButtonDown = 1;
                
                showingMoveLog  =  ! showingMoveLog;
                moveLogProgress =  0;
                }
            }
        }

    if( maxigin_isButtonDown( RAND_COLORS ) ) {

        if( ! randColorsDown ) {
            randColorsDown = 1;
            colorsSetRandom();
            }
        }
    else {
        randColorsDown = 0;
        }

    if( maxigin_isButtonDown( ROT_COLORS_0 ) ) {
        colorsRotate( 0 );
        }
    if( maxigin_isButtonDown( ROT_COLORS_1 ) ) {
        colorsRotate( 1 );
        }
    if( maxigin_isButtonDown( ROT_COLORS_2 ) ) {
        colorsRotate( 2 );
        }
    if( maxigin_isButtonDown( ROT_COLORS_ALL ) ) {
        colorsRotate( -1 );
        }

    if( maxigin_isButtonDown( PRINT_COLORS ) ) {

        if( ! printColorsDown ) {
            colorsPrint();
            printColorsDown = 1;
            }
        }
    else {
        printColorsDown = 0;
        }

    moveLogButtonDown = maxigin_isButtonDown( TOGGLE_MOVE_LOG );

    if( showingMoveLog ) {

        if( maxigin_isButtonDown( TAB ) ) {

            /* tab means keep jumping until we see the same
               move depth that we're at */

            BoardState  testedState;
            int         testedBestScore;
            char        logGood;
            int         curDepth;

            logGood = getLoggedState( moveLogProgress,
                                      &testedState,
                                      &testedBestScore );
            if( logGood ) {

                int   dir    =  0;
                char  found  =  0;
                
                
                curDepth = testedState.moveCount;

                if( ! moveLogAdvDown
                    &&
                    maxigin_isButtonDown( ADVANCE_MOVE_LOG ) ) {
                    moveLogAdvDown = 1;
                    dir = 1;
                    }
                if( ! moveLogBackDown
                    &&
                    maxigin_isButtonDown( BACK_MOVE_LOG ) ) {
                    moveLogBackDown = 1;
                    dir = -1;
                    }

                if( dir != 0 ) {
                    while( ! found ) {

                        moveLogProgress += dir;

                        if( moveLogProgress < 0 ) {
                            moveLogProgress = 0;
                            break;
                            }

                        logGood = getLoggedState( moveLogProgress,
                                                  &testedState,
                                                  &testedBestScore );

                        if( ! logGood ) {
                            moveLogProgress -= dir;
                            break;
                            }

                        if( testedState.moveCount == curDepth ) {
                            found = 1;
                            }
                        }
                    }
                }
            }
        else {
            
            int  amount = 1;

            if( maxigin_isButtonDown( CTRL ) ) {
                amount = 10;
                }
        
            if( ! moveLogAdvDown
                &&
                maxigin_isButtonDown( ADVANCE_MOVE_LOG ) ) {
                moveLogAdvDown = 1;
                moveLogProgress += amount;
                }
            if( ! moveLogBackDown
                &&
                maxigin_isButtonDown( BACK_MOVE_LOG ) ) {
                moveLogBackDown = 1;
                moveLogProgress -= amount;
                if( moveLogProgress < 0 ) {
                    moveLogProgress = 0;
                    }
                }
            }
        }
    moveLogAdvDown = maxigin_isButtonDown( ADVANCE_MOVE_LOG );
    moveLogBackDown = maxigin_isButtonDown( BACK_MOVE_LOG );

    if( maxigin_isButtonDown( SHIFT ) ) {
        int  amount = 1;

        if( maxigin_isButtonDown( CTRL ) ) {
            amount = 10;
            }
        
        
        if( moveLogAdvDown ) {
            moveLogProgress += amount;
            }
        else if( moveLogBackDown ) {
            moveLogProgress -= amount;
            if( moveLogProgress < 0 ) {
                moveLogProgress = 0;
                }
            }
        }
    
    
    if( spinning
        &&
        ! spinningPaused ) {

        if( ! moveMade
            &&
            ! chessGameOver ) {

            MaxiginTimer  timer  =  maxigin_startTimer();
            
            /* make a chess move */
            if( getChessMove( &boardState,
                              &boardMove,
                              &postMoveCaptured,
                              &postMoveState ) ) {

                int  c;
                
                /* any pieces of player's that were captured
                   get returned to player deck as played (into discard pile) */
                for( c = 0;
                     c < postMoveCaptured.num;
                     c   ++ ) {

                    ChessPiece  p  =  postMoveCaptured.pieces[ c ].p;

                    if( postMoveCaptured.replaced[ c ] ) {
                        /* replaced pieces don't go back in deck */
                        continue;
                        }
                    
                    if( ( p & CHESS_COLOR_MASK ) == CHESS_WHITE
                        &&
                        ( p & CHESS_TYPE_MASK  ) != king ) {
                        
                        playerDeckReturnPiecePlayed(
                            postMoveCaptured.pieces[ c ].p );
                        }
                    }

                /* also any special returns to discard pile, like rockets,
                   etc... things that destroy themselves (instead of being
                   captured) or do something else weird */
                playerDeckHandleSpecialPlayedReturn( &boardState,
                                                     &boardMove,
                                                     &postMoveCaptured,
                                                     &postMoveState );

                initMoveAnimation( &boardState,
                                   &boardMove,
                                   &postMoveCaptured,
                                   &postMoveState,
                                   &moveProgress );

                
                moveMade     = 1;
                }


            statesTested = getStateCountLastMove();
            movePickTime = maxigin_getElapsedMilliseconds( timer );
            }
        }
    else if( showingMoveLog ) {
        }
    

    if( moveMade ) {

        char moveDone = stepMoveAnimation( &boardState,
                                           &boardMove,
                                           &postMoveCaptured,
                                           &postMoveState,
                                           &moveProgress );

        if( moveDone ) {

            int   gameLoserColor;
            char  wouldBeWin       =  0;
            
            
            /* after each move done, increment the move speed */
            moveAnimIncrementSpeed();

            if( isCheckmate( &postMoveState,
                             &gameLoserColor ) ) {

                /* move led to checkmate */
                if( gameLoserColor == CHESS_BLACK ) {
                    maxigin_playSoundEffect( checkmateGood,
                                             512 );
                    endMessageColor = CHESS_WHITE;
                    levelForUnlock = currentLevel;

                    wouldBeWin = unlocksWouldBeNewWin( levelForUnlock );

                    runStatsLogString( "\nwon" );

                    /* no more heart gain on positive checkmate */
                    }
                else {
                    maxigin_playSoundEffect( checkmateBad,
                                             512 );
                    endMessageColor = CHESS_BLACK;
                    heartsLose();

                    postMatchReportAddBailout(
                        moneyGetBailout( currentLevel ) );

                    runStatsLogString( "\nlost" );
                    }

                postMatchReportAddUnusedRedraws( drawsLeft );

                chessGameOver = 1;

                /* start checkmate explosion */
                
                endMessageIndex = 0;

                if( wouldBeWin ) {
                    /* switch to win message */
                    endMessageIndex = 2;
                    winnerMessageSpread = 0;
                    }
                
                explodingEndMessageProgress = 0;
                endMessageFade = 255;
                endMessagePreFadeSteps = 0;
                }
            else if( postMoveCaptured.num == 0 ) {

                int  noScoreLimit  =  50;

                if( ! isForcedCheckmatePossible( &postMoveState ) ) {
                    noScoreLimit = 20;
                    }
                
                noScoreMoveCount ++;

                if( noScoreMoveCount > noScoreLimit ) {
                    /* overrun condition */
                    
                    chessGameOver = 1;

                    /* all overruns are displayed as "good" outcomes
                       player doesn't lose heart when enemy has more
                       material, but they also don't gain a heart when
                       they overrun the enemy.
                       No extra money earned on overrun, but
                       they miss out on the $6 from taking the enemy king.
                    */
                    
                    maxigin_playSoundEffect( overrunSound,
                                             512 );
                    endMessageColor = OVERRUN_COLOR_FLAG;


                    /* start OVERRUN explosion */
                    endMessageIndex = 1;
                    explodingEndMessageProgress = 0;
                    endMessageFade = 255;
                    endMessagePreFadeSteps = 0;

                    runStatsLogString( "\ntied" );

                    postMatchReportAddUnusedRedraws( drawsLeft );

                    chessGameOver = 1;
                    }
                }
            else {
                noScoreMoveCount = 0;
                }
            
            
            applyMove( &boardState,
                       &boardMove,
                       &postMoveState );
            
            moveMade = 0;

            if( chessGameOver ) {
                spinning = 0;
                }
            }
        }


    if( ! chessGameWasOver
        &&
        chessGameOver ) {

        /* chess game newly over */

        /* return whatever they have left on board as played */

        int  y;
        int  x;

        for( y = 0;
             y < BH;
             y ++ ) {
        
            for( x = 0;
                 x < BW;
                 x ++ ) {

                ChessPiece  p  =  boardState.grid[y][x];
                ChessPiece  t  =  p & CHESS_TYPE_MASK;
                ChessPiece  c  =  p & CHESS_COLOR_MASK;

                if( t != noPiece
                    &&
                    t != king
                    &&
                    c == CHESS_WHITE ) {

                    playerDeckReturnPiecePlayed( p );
                    }
                }
            }
        }
    


    if( ! redrawRemoveRunning
        &&
        ! redrawAddRunning
        &&
        ! spinning
        &&
        ! shopShowing
        &&
        ! deckViewShowing
        &&
        ! pickToKeepShowing
        &&
        ( ( sideBoardShowing
            &&
            ! sideBoardIsMouseOver() )
          ||
          gameOver
          ||
          reportShowing ) ) {

        int         mouseX;
        int         mouseY;
        ChessPiece  oldPiece  =  infoPanelPiece;
        int         panRow    =  infoRow[ curInfoIndex ];
        int         panCol    =  infoCol[ curInfoIndex ];
        
        if( ! maxigin_getActivePointerLocation( &mouseX,
                                                &mouseY ) ) {

            if( unlocksIsViewerActive() ) {
                infoPanelPiece = noPiece;

                curInfoIndex ++;

                if( curInfoIndex >= INFO_HIGHLIGHT_BUFFER_SIZE ) {
                    curInfoIndex = 0;
                    }
                infoRow[ curInfoIndex ] = -1;
                infoCol[ curInfoIndex ] = -1;
                panRow = -1;
                panCol = -1;
                }
            

            if( ! sideBoardStillHoldingController() ) {
                
                /* pointer not present on this platform */
                int  x;
                int  y;
                int  curRow  =  -1;
                int  curCol  =  -1;
                int  oldRow  =  -1;
                int  oldCol  =  -1;
                int  sbSize  =  sideBoardGetNumSlots();
                
                /* extra col on side to represent sideboard */
                static  char  presentMap[ BH * ( BW + 1 ) ];

                for( y = 0;
                     y < BH;
                     y ++ ) {
                    if( sideBoardShowing
                        &&
                        infoCol[ curInfoIndex ] != -1
                        &&
                        y >= BH - sbSize ) {
                        /* trough of squares at bottom
                           to slide off into on side */
                        presentMap[ y * ( BW + 1 ) ] = 1;
                        }
                    else {
                        presentMap[ y * ( BW + 1 ) ] = 0;
                        }
                    for( x = 0;
                         x < BW;
                         x ++ ) {

                        if( boardState.grid[ y ][ x ] == noPiece ) {
                            presentMap[ y * ( BW + 1 ) + x + 1 ] = 0;
                            }
                        else {
                            presentMap[ y * ( BW + 1 ) + x + 1 ] = 1;
                            }
                        }
                    }
                
                if( infoCol[ curInfoIndex ] != -1 ) {
                    /* take current position */
                    curRow = infoRow[ curInfoIndex ];
                    curCol = infoCol[ curInfoIndex ] + 1;

                    oldRow = curRow;
                    oldCol = curCol;
                    }
                else if( sideBoardHadController ) {
                        
                    char  foundFirst  =  0;
                        
                    /* coming back from sideboard
                       find first piece on left of main board
                       and make that active */

                    /* only consider bottom 3 rows */
                    /* and don't bother landing on our own king */
                        
                    sideBoardHadController = 0;
                    infoPanelPieceFromSideboard = 0;

                    if( preSideBoardY != -1
                        &&
                        preSideBoardX != -1 ) {

                        y = preSideBoardY;
                        x = preSideBoardX;
                        
                        infoPanelPiece = boardState.grid[ y ][ x ];

                        panRow = y;
                        panCol = x;

                        maxigin_playSoundEffect( examinePieceSound,
                                                 256 );

                        curInfoPickedWithController = 1;

                        curRow = y;
                        curCol = x;
                        oldRow = y;
                        oldCol = x;
                        }
                    else {
                        
                        for( x = 0;
                             x < BW;
                             x   ++ ) {
                            for( y =  BH - 1;
                                 y >= BH - 3;
                                 y    -- ) {
                                if( boardState.grid[ y ][ x ] != noPiece
                                    &&
                                    ( boardState.grid[ y ][ x ] &
                                      CHESS_TYPE_MASK )
                                    != king ) {

                                    infoPanelPiece =
                                        boardState.grid[ y ][ x ];

                                    panRow = y;
                                    panCol = x;

                                    maxigin_playSoundEffect( examinePieceSound,
                                                             256 );

                                    curInfoPickedWithController = 1;

                                    curRow = y;
                                    curCol = x;
                                    oldRow = y;
                                    oldCol = x;
                                    foundFirst = 1;
                                    break;
                                    }
                                }
                            if( foundFirst ) {
                                break;
                                }
                            }
                        }
                    }
            
                sparseGridNav( presentMap,
                               BW + 1,
                               BH,
                               &curCol,
                               &curRow );

                if( curRow != -1
                    &&
                    curCol != -1
                    &&
                    ( curRow != oldRow
                      ||
                      curCol != oldCol ) ) {

                    unlocksCancelViewer();
                    
                    if( curCol == 0 ) {
                        /* slid off onto sideboard */

                        /* oldCol is position in sparse grid nav with
                           extra col on left for sideboard */
                        preSideBoardX = oldCol - 1;
                        preSideBoardY = oldRow;
                        
                        panRow = -1;
                        panCol = -1;
                        infoPanelPiece = noPiece;
                        clearInfoPanelPieceMoveMarkers();

                        curInfoIndex ++;

                        if( curInfoIndex >= INFO_HIGHLIGHT_BUFFER_SIZE ) {
                            curInfoIndex = 0;
                            }
                        infoRow[ curInfoIndex ] = -1;
                        infoCol[ curInfoIndex ] = -1;
                        
                        sideBoardHadController = 1;
                        sideBoardGrabController();
                        }
                    else {
                        infoPanelPiece =
                            boardState.grid[ curRow ][ curCol - 1 ];

                        panRow = curRow;
                        panCol = curCol - 1;

                        maxigin_playSoundEffect( examinePieceSound,
                                                 256 );

                        curInfoPickedWithController = 1;
                        }
                    }
                }
            }
        else {
            /* mouse available */
            curInfoPickedWithController = 0;

            infoPanelPiece = noPiece;
            
            if( infoPanelPiece == noPiece ) {
                /* try again and see if we're over a square
                   with a piece on it */

                int  squareR        =  BOARD_SQUARE_SIZE / 2;
                char done           =  0;
                int  y;
                int  x;
                
                for( y = 0;
                     y < BH;
                     y ++ ) {
                    
                    for( x = 0;
                         x < BW;
                         x ++ ) {

                        int  cX;
                        int  cY;
                
                        boardGetSquareCenter( boardCenterX,
                                              boardCenterY,
                                              y,
                                              x,
                                              &cX,
                                              &cY );

                        if( mouseX > cX - squareR
                            &&
                            mouseX < cX + squareR
                            &&
                            mouseY > cY - squareR
                            &&
                            mouseY < cY + squareR ) {

                            infoPanelPiece = boardState.grid[ y ][ x ];
                            infoPanelPieceFromSideboard = 0;
                            
                            panRow = y;
                            panCol = x;
                            
                            done = 1;
                            break;
                            }

                        if( done ) {
                            break;
                            }
                        }
                    }
                }

            /* mouse over squares FIRST, and only consider pointer
               over piece if no squares containing pieces get hit */
            if( infoPanelPiece == noPiece ) {
                infoPanelPiece  =  getPointerOverPiece( &boardState,
                                                        boardCenterX,
                                                        boardCenterY,
                                                        &panRow,
                                                        &panCol );
                }

            if( oldPiece != infoPanelPiece ) {
                if( infoPanelPiece != noPiece ) {
                    maxigin_playSoundEffect( examinePieceSound,
                                             256 );
                    }
                }

            
                
            }
        

        if( ! chessGameOver
            &&
            infoPanelPiece != noPiece
            &&
            ( maxigin_isButtonDown( ACTION )
              ||
              maxigin_isButtonDown( MOUSE_CLICK ) )
            &&
            ! actionHeldDown
            &&
            panRow != -1
            &&
            panCol != -1 ) {

            if( ( infoPanelPiece & CHESS_COLOR_MASK ) == CHESS_WHITE
                &&
                ( infoPanelPiece & CHESS_TYPE_MASK  ) != king ) {

                if( ! boardMarkers[ panRow ][ panCol ] ) {
                    playBeepDownSound();
                    boardMarkersDownCount ++;
                    }
                else {
                    playBeepUpSound();
                    boardMarkersDownCount --;
                    }
                
                boardMarkers[ panRow ][ panCol ] =
                    ! boardMarkers[ panRow ][ panCol ];
                
                swapMarkedPieces();

                infoPanelPiece = boardState.grid[ panRow ][ panCol ];
                }
            else {
                /* tried to click on an unpickable piece */
                maxigin_playSoundEffect( pickFailedSound,
                                         256 );
                }
            actionHeldDown = 1;
            }
            

        if( infoPanelPiece != noPiece ) {
            infoPanelFade = 255;

            if( panRow != infoRow[ curInfoIndex ]
                ||
                panCol != infoCol[ curInfoIndex ] ) {

                curInfoIndex ++;

                if( curInfoIndex >= INFO_HIGHLIGHT_BUFFER_SIZE ) {
                    curInfoIndex = 0;
                    }
                infoRow [ curInfoIndex ] = panRow;
                infoCol [ curInfoIndex ] = panCol;
                
                setInfoPanelPieceMoveMarkers();
                }
            else if( infoPanelPiece != oldPiece ) {
                setInfoPanelPieceMoveMarkers();
                }
                
            
            infoFade[ curInfoIndex ] = 255;
            }

        if( oldPiece != noPiece
            &&
            oldPiece != infoPanelPiece ) {
            
            infoPanelLastPiece = oldPiece;
            }                       
        }
    else if( ! shopShowing
             &&
             ! deckViewShowing
             &&
             ! pickToKeepShowing
             &&
             ! ( sideBoardShowing
                 &&
                 ( sideBoardIsMouseOver()
                   ||
                   sideBoardStillHoldingController() ) ) ) {
        infoPanelPiece = noPiece;
        clearInfoPanelPieceMoveMarkers();
        }

    if( ! maxigin_isButtonDown( ACTION )
        &&
        ! maxigin_isButtonDown( MOUSE_CLICK ) ) {
        actionHeldDown = 0;
        }

    deltaFade = ( 20 * 60 ) / r;

    if( infoPanelPiece == noPiece ) {
        
            
        if( infoPanelFade > 0 ) {
        
            if( infoPanelFade > deltaFade ) {
            
                infoPanelFade = (unsigned char)( infoPanelFade - deltaFade );
                }
            else {
                infoPanelFade = 0;
                clearInfoPanelPieceMoveMarkers();
                }
            }
        if( infoFade[ curInfoIndex ] > 0 ) {
            
            if( infoFade[ curInfoIndex ] > deltaFade ) {
            
                infoFade[ curInfoIndex ] =
                    (unsigned char)( infoFade[ curInfoIndex ] - deltaFade );
                }
            else {
                infoFade[ curInfoIndex ] = 0;
                }
            }
        }
    

    for( i = 0;
         i < INFO_HIGHLIGHT_BUFFER_SIZE;
         i ++ ) {

        if( i != curInfoIndex
            &&
            infoFade[ i ] > 0 ) {

            if( infoFade[ i ] > deltaFade ) {
            
                infoFade[ i ] = (unsigned char)( infoFade[ i ] - deltaFade );
                }
            else {
                infoFade[ i ] = 0;
                }
            }
        }
    

    

    if( redrawRemoveRunning
        ||
        redrawAddRunning ) {

        
        int  scaleFactor  =  ( redrawProgressMax * redrawProgressMax )
            / MAXIGIN_GAME_NATIVE_H;
        
        int   minLiftForNextStart  =  30;
        int   stepSize             =  ( 4 * 60 ) / r;

        
        if( redrawRemoveRunning
            &&
            moneyIsSettled() ) {

            int   y;
            int   x;

            char  foundStarting        =  0;
            char  allAtEnd             =  1;
            
            boardMarkersHidden  = 1;
            
            for( y = 0;
                 y < BH;
                 y ++ ) {
                
                for( x = 0;
                     x < BW;
                     x ++ ) {

                    if( ! boardMarkers[y][x] ) {
                        continue;
                        }

                    if( redrawLift.grid[y][x] < redrawProgressMax ) {
                        
                        int  val;

                        allAtEnd = 0;

                        if( redrawLift.grid[y][x] == 0 ) {
                            maxigin_playSoundEffect( examinePieceSound,
                                                     256 );
                            }
                        
                        redrawLift.grid[y][x] += stepSize;
                        
                        if( redrawLift.grid[y][x] > redrawProgressMax ) {
                            redrawLift.grid[y][x] = redrawProgressMax;
                            }

                        val = redrawLift.grid[y][x];
                        
                        redrawSmoothLift.grid[y][x] =
                            ( val * val ) / scaleFactor;
                        
                        if( redrawLift.grid[y][x] < minLiftForNextStart ) {
                            foundStarting = 1;
                            break;
                            }
                        }
                    }
                if( foundStarting ) {
                    break;
                    }
                }
            
            if( allAtEnd ) {

                /* swap pieces while off screen */

                if( gameOver ) {
                    /* special case, we're going back to level 0 with a
                       fresh start */

                    if( ! pickToKeepShowing ) {
                        
                        gameOver = 0;
                        chessGameOver = 0;
                        redrawRemoveRunning = 0;
                        redrawAddRunning    = 0;

                        startDraftingPieces();
                        }
                    }
                else {
                    /* this is a vestigial case, back
                       from when we used to redraw the whole board,
                       that we should never reach */
                    
                    mingin_log( "Unexpected Case A reached\n" );
                    }
                }
            }
            
        if( redrawAddRunning ) {
            
            int   y;
            int   x;

            char  foundStarting        =  0;
            char  allAtEnd             =  1;
            
            for( y = 0;
                 y < BH;
                 y ++ ) {
                
                for( x = 0;
                     x < BW;
                     x ++ ) {

                    if( ! boardMarkers[y][x] ) {
                        continue;
                        }

                    if( redrawLift.grid[y][x] > 0 ) {

                        int  val;

                        allAtEnd = 0;
                        
                        redrawLift.grid[y][x] -= stepSize;
                        
                        if( redrawLift.grid[y][x] < 0 ) {
                            redrawLift.grid[y][x] = 0;
                            }

                        val = redrawLift.grid[y][x];
                        
                        redrawSmoothLift.grid[y][x] =
                            ( val * val ) / scaleFactor;

                        if( val == 0 ) {
                            maxigin_playSoundEffect( examinePieceSound,
                                                     256 );
                            }
                        
                        if( redrawLift.grid[y][x] >
                            redrawProgressMax - minLiftForNextStart ) {
                            
                            foundStarting = 1;
                            break;
                            }
                        }
                    }
                if( foundStarting ) {
                    break;
                    }
                }

            if( ! foundStarting ) {
                /* interleave side board drop-in at end */
                sideBoardUnlift();
                }

            if( allAtEnd ) {
                redrawAddRunning = 0;

                buttonReset( drawButton );

                if( gameOver ) {
                    gameOver = 0;
                    chessGameOver = 0;
                    }
                

                clearDrawMarkers();
                boardMarkersHidden = 0;
                clearDrawLift( &redrawLift );
                clearDrawLift( &redrawSmoothLift );
                }
            }
        }    
    

    
    
    

    if( winnerMessageSpread != 1 ) {

        winnerMessageSpread += ( 20 * 60 ) / r;
        }
    
    if( explodingEndMessageProgress != -1 ) {
        explodingEndMessageProgress += ( 10 * 60 ) / r;

        if( explodingEndMessageProgress >= explodingEndMessageMax ) {
            explodingEndMessageProgress = -1;

            /* when end-game message done exploding, release any pent-up
               money */
            moneyReleaseDelayed();

            /* show hearts gained now */
            if( heartsGainWaiting ) {
                heartsGain();
                heartsGainWaiting = 0;
                }

            if( ! heartsIsDead() ) {
                reportShowing = 1;
                reportShowGo = 0;
                reportSlideUp = boardSlideUpMax;
                
                reportDone = 0;
                }
            }
        }
    else if( chessGameOver
             &&
             endMessageFade > 0 ) {

        if( levelForUnlock != -1 ) {
            unlocksBeatLevel( levelForUnlock );
            levelForUnlock = -1;
            }

        if( ! moneyIsSettled()
            ||
            endMessagePreFadeSteps < ( 10 * 60 ) / r ) {
            
            endMessagePreFadeSteps ++;
            }
        else {

            int  newFade = endMessageFade - ( 5 * 60 ) / r;

            if( newFade <= 0 ) {

                endMessageFade = 0;
                winnerMessageSpread = -1;

                if( heartsIsDead() ) {

                    /* clear out lost heart bonus from final heart */
                    postMatchReportReset();

                    gameOver = 1;

                    runStatsLogString( "\ngameOver" );

                    if( deckViewShowing ) {
                        deckViewDone = 1;
                        }
                    }
                }
            else {
                endMessageFade = (unsigned char)newFade;
                }
            }
        }


    if( shopShowing
        &&
        deckViewShowing
        &&
        shopSlideUp < boardSlideUpMax ) {

        shopSlideUp += ( 4 * 60 ) / r;

        if( shopSlideUp > boardSlideUpMax ) {
            shopSlideUp = boardSlideUpMax;
            }
        }
    else if( shopShowing
             &&
             ! deckViewShowing
             &&
             shopSlideUp > 0 ) {

        shopSlideUp -= ( 4 * 60 ) / r;

        if( shopSlideUp < 0 ) {
            shopSlideUp = 0;
            }
        }
    else if( ! shopShowing ) {
        shopSlideUp = 0;
        }
            
        

    if( ( ( shopShowing
            &&
            ! shopDone )
          ||
          ( deckViewShowing
            &&
            ! deckViewDone )
          ||
          ( pickToKeepShowing
            &&
            ! pickToKeepDone ) )
        &&
        boardSlideUp < boardSlideUpMax ) {
        
        boardSlideUp += ( 4 * 60 ) / r;

        if( boardSlideUp >= boardSlideUpMax
            &&
            shopShowing ) {
            /* release shop allowance money now that it's showing */
            moneyReleaseDelayed();
            moneyReleaseBailout();
            }
            
        }
    else if( ( ( shopShowing
                 &&
                 shopDone )
               ||
               ( deckViewShowing
                 &&
                 deckViewDone )
               || ( pickToKeepShowing
                    &&
                    pickToKeepDone ) )
             &&
             boardSlideUp > 0 ) {

        boardSlideUp -= ( 4 * 60 ) / r;

        if( boardSlideUp <= 0 ) {
            boardSlideUp = 0;

            if( shopShowing ) {
                /* release next level allowance money */
                moneyReleaseDelayed();
                }

            shopShowing = 0;
            shopDone    = 0;

            deckViewShowing = 0;
            deckViewDone    = 0;

            if( pickToKeepShowing
                &&
                pickToKeepDone ) {

                pickToKeepShowing = 0;
                
                gameOver = 0;
                chessGameOver = 0;
                redrawRemoveRunning = 0;
                redrawAddRunning    = 0;

                startDraftingPieces();
                }
            }
        }

    if( isNewGameWaiting()
        &&
        ! pickToKeepShowing ) {

        char  newStarted  =  0;

        if( isSpinPressedDown() ) {
            if( spinSeenUnpressed ) {
                newStarted = 1;
                }
            spinSeenUnpressed = 0;
            }
        else {
            spinSeenUnpressed = 1;
            }
        
        
        if( newStarted ) {
            
            int  x;
            int  y;

            /* reset everything for new game */

            unlockClearWin();

            maxigin_playSoundEffect( moveAnimGetShooshGoodSound(),
                                     512 );
            
            resetDrawsLeft();
            
            currentLevel = 0;

            noScoreMoveCount = 0;

            moneyForce( startingMoney );

            

            if( unlocksGetNewGameKeepPieces() ) {
                
                pickToKeepSetup();

                /* setup may fail if our deck from last run is empty */
                if( pickToKeepCanPick() ) {

                    pickToKeepShowing = 1;
                    pickToKeepDone = 0;
                    }
                else {
                    pickToKeepShowing = 0;
                    }
                }

            if( ! pickToKeepShowing ) {
                heartsReset();
                }
                                 

            playerDeckSetupFresh();

            shopReset();

            /* mark all remaining pieces as ready to be lifted */
            for( y = 0;
                 y < BH;
                 y ++ ) {
                for( x = 0;
                     x < BW;
                     x ++ ) {

                    if( boardState.grid[y][x] != noPiece ) {

                        boardMarkers[y][x] = 1;
                        }
                    }
                }
            redrawRemoveRunning = 1;
            redrawAddRunning = 0;
            }
        else {

            char  oldHover  =  spinButtonHover;

            spinSeenUnpressed = 1;

            if( maxigin_isPointerInsideSprite( spinUnpressedSprite,
                                               spinButtonX,
                                               spinButtonY ) ) {
                spinButtonHover = 1;

                if( ! oldHover ) {
                    maxigin_playSoundEffect( examinePieceSound,
                                             256 );
                    }
                
                logoGlintSpeed = 2;
                }
            else {
                logoGlintSpeed = 1;

                spinButtonHover = 0;
                }
            }
        }
        
    

    if( ( shopShowing
          &&
          ! shopDone
          &&
          ! deckViewShowing )
        ||
        ( reportShowing
          &&
          reportDone ) ) {

        char  oldHover  =  spinButtonHover;

        if( maxigin_isPointerInsideSprite( spinUnpressedSprite,
                                           spinButtonX,
                                           spinButtonY ) ) {
            spinButtonHover = 1;

            if( ! oldHover ) {
                maxigin_playSoundEffect( examinePieceSound,
                                         256 );
                }
            }
        else {
            spinButtonHover = 0;
            }
        }

    


    

    unlocksStep( unlocksX,
                 unlocksY );
    
    moneyStep();
    checkDisplayStep();

    navStep();

    heartsStep();

    rarityWindowSet( infoPanelPiece );
    moveDiagramWindowSet( infoPanelPiece );

    rarityWindowStep();
    moveDiagramWindowStep();

    speedLeverStep( examinePieceSound );


    if( maxigin_isPointerInsideSprite( moneyWindowSprite,
                                       moneyWindowX,
                                       moneyWindowY ) ) {
        int  total  =  moneyGetTotal();

        if( total == 1 ) {
            tipDisplaySet( lang_moneyTipA,
                           total,
                           lang_moneyTipB,
                           1,
                           0,
                           0 );
            }
        else {
            tipDisplaySet( lang_moneyTipA,
                           total,
                           lang_moneyTipBs,
                           1,
                           0,
                           0 );
            }
        }
    else if( sideBoardShowing
             &&
             maxigin_isPointerInsideSprite( drawsLeftWindowSprite,
                                            drawButtonPosX +
                                                drawsLeftWindowOffsetX,
                                            drawButtonPosY +
                                                drawsLeftWindowOffsetY ) ) {
        if( unlocksGetLastChanceBonusRedraw()
            &&
            drawsLeft == 0
            &&
            bonusDraw ) {

            tipDisplaySet( lang_drawsTipA,
                           1,
                           lang_drawsBonusTipB,
                           1,
                           0,
                           0 );

            }
        else {

            if( drawsLeft == 1 ) {
                tipDisplaySet( lang_drawsTipA,
                               drawsLeft,
                               lang_drawsTipB,
                               1,
                               0,
                               0 );
                }
            else {
                tipDisplaySet( lang_drawsTipA,
                               drawsLeft,
                               lang_drawsTipBs,
                               1,
                               0,
                               0 );
                }
            
            
            }
        }
    else if( ! gameOver
             &&
             maxigin_isPointerInsideSprite( readyCountScreenSprite,
                                            deckButtonPosX,
                                            deckButtonPosY -
                                            readyWindowOffsetY ) ) {

        int  readyCount  =  playerDeckGetReadyCount();
        
        if( readyCount == 1 ) {
            tipDisplaySet( lang_readyTipA,
                           readyCount,
                           lang_readyTipB,
                           1,
                           0,
                           0 );
            }
        else {
            tipDisplaySet( lang_readyTipA,
                           readyCount,
                           lang_readyTipBs,
                           1,
                           0,
                           0 );
            }
        }
    else if( ! gameOver
             &&
             maxigin_isPointerInsideSprite( readyCountScreenSprite,
                                            deckButtonPosX,
                                            deckButtonPosY -
                                            spentWindowOffsetY ) ) {
        
        int  spentCount  =  playerDeckGetDiscardCount();
        
        if( spentCount == 1 ) {
            tipDisplaySet( lang_spentTipA,
                           spentCount,
                           lang_spentTipB,
                           1,
                           0,
                           0 );
            }
        else {
            tipDisplaySet( lang_spentTipA,
                           spentCount,
                           lang_spentTipBs,
                           1,
                           0,
                           0 );
            }
        }
    
    
    if( ! spinning
        &&
        draftingPieces
        &&
        ! chessGameOver
        &&
        ! deckViewShowing ) {

        tipDisplaySet( lang_drawInstruct,
                       -1,
                       -1,
                       0,
                       2,
                       0 );
        }
    else if( spinning ) {
        tipDisplaySet( lang_battleInstruct,
                       -1,
                       -1,
                       0,
                       1,
                       0 );
        }
    
    if( isNewGameWaiting() ) {

        int   key   =  lang_gameOverInstruct;
        char  vert  =  0;
        
        if( ! firstDraftingStarted ) {
            key   = lang_welcomeInstruct;
            vert = 1;
            }

        unlocksToggleDifficultyPicking( 1 );

        tipDisplaySet( key,
                       -1,
                       -1,
                       0,
                       vert,
                       1 );
        }
    else {
        unlocksToggleDifficultyPicking( 0 );
        }

    tipDisplayStep();

    if( sideBoardShowing ) {

        ChessPiece  pickedPiece;
        int         sX;
        int         sY;
        char        blockPurchase  =  ( boardMarkersDownCount > 0 );
        ChessPiece  newInfoPiece;

        if( unlocksGetFourthRowToggleAvailable() ) {

            if( buttonIsNewPressed( fourthRowButton ) ) {

                fourthRowOn = ! fourthRowOn;

                /* don't let it reroll any placed piece spots
                   OR next-to-place spot, which the player can already see */
                formationToggleFourthRow( fourthRowOn,
                                          numPiecesPlaced + 1 );

                maxigin_playSoundEffect( thunkSound,
                                         256 );
                }
            }
        
        blockPurchase = blockPurchase
                        ||
                        ! formationSpotGet( numPiecesPlaced,
                                            &sX,
                                            &sY );

        newInfoPiece   =  sideBoardStep( examinePieceSound,
                                         pickFailedSound,
                                         blockPurchase,
                                         &pickedPiece,
                                         &sideBoardDestSpotFade );

        if( newInfoPiece != noPiece ) {
            infoPanelPieceFromSideboard = 1;
            }
        
        if( pickedPiece != noPiece ) {

            if( blockPurchase ) {

                /* no swapping with sideboard
                   or purchase blocked b/c we're out of formation spots
                   fail */
                maxigin_playSoundEffect( pickFailedSound,
                                         256 );
                clearDrawMarkers();
                }
            else if( formationSpotGet( numPiecesPlaced,
                                  &sX,
                                  &sY ) ) {

                runStatsLogDeploy( pickedPiece );

                boardState.grid[ sY ][ sX ] = pickedPiece | CHESS_WHITE;

                if( drawsLeft > 0
                    ||
                    ( bonusDraw
                      &&
                      unlocksGetLastChanceBonusRedraw() ) ) {
                    buttonReset( drawButton );
                    }

                numPiecesPlaced ++;
                }
            }
        

        if( sideBoardIsMouseOver()
            ||
            sideBoardStillHoldingController() ) {
            
            if( newInfoPiece != infoPanelPiece ) {

                clearInfoPanelPieceMoveMarkers();
                
                infoPanelLastPiece = infoPanelPiece;
                infoPanelPiece = newInfoPiece;

                if( infoPanelPiece != noPiece ) {
                    maxigin_playSoundEffect( examinePieceSound,
                                             256 );
                    }
                }
            if( infoPanelPiece != noPiece ) {
                infoPanelFade = 255;
                }

            if( unlocksIsViewerActive() ) {
                infoPanelPiece = noPiece;
                }
            }

        if( buttonIsHover( drawButton )
            &&
            ! buttonIsStuck( drawButton ) ) {
            sideBoardShowRedraw( 1 );
            }
        else {
            sideBoardShowRedraw( 0 );
            }

        if( buttonIsNewPressed( drawButton ) ) {

            unlocksCancelViewer();
            
            /* press attempt */

            /* disable "helpful" detection for redraws,
               becuase it's too confusing for the button to stop
               working when there are still redraws left.
               
               Redraws used to cost more and more money, so we really wanted
               to prevent them from shooting themselves in the foot before,
               but now it's fine if they waste their last redraws
               cycling through the same stuff */
            
            if( 1
                ||
                sideBoardIsRedrawHelpful() ) {
                
                if( drawsLeft <= 0
                    &&
                    ! ( unlocksGetLastChanceBonusRedraw()
                        &&
                        bonusDraw ) ) {
                    /* fail */
                    maxigin_playSoundEffect( pickFailedSound,
                                             256 );
                    sideBoardRedrawBlocked = 1;
                    }
                else {
                    maxigin_playSoundEffect( redrawSound,
                                             256 );

                    if( drawsLeft > 0 ) {
                        drawsLeft --;
                        }
                    else {
                        bonusDraw = 0;
                        }

                    sideBoardLift();
                    sideBoardRedrawBlocked = 0;
                    }
                }
            else {
                maxigin_playSoundEffect( deckAllSameSound,
                                         384 );
                sideBoardRedrawBlocked = 1;
                readyCountGlowFade = countGlowFadeMax;
                }
            }
        else if( ! sideBoardRedrawBlocked
                 &&
                 buttonIsStuck( drawButton ) ) {

            if( ! sideBoardRedrawDone ) {
                
                if( sideBoardLift() ) {
                    /* lifting done */
                    sideBoardRedraw();
                    sideBoardRedrawDone = 1;
                    sideBoardUnlift();

                    if( deckViewShowing ) {
                        deckViewSet( playerDeckGetDrawDeck(),
                                     playerDeckGetDiscardDeck() );
                        }
                    }
                }
            else if( sideBoardUnlift() ) {
                /* pieces on side board have come back down */
                sideBoardRedrawDone = 0;
                
                buttonReset( drawButton );
                }
            }

        swapMarkedPieces();
        }
    

    if( ! gameOver
        &&
        ( sideBoardShowing
          ||
          shopShowing )
        &&
        buttonIsNewPressed( deckButton ) ) {

        unlocksCancelViewer();
        

        if( ! deckViewShowing ) {
            deckViewSet( playerDeckGetDrawDeck(),
                         playerDeckGetDiscardDeck() );
            deckViewShowing = 1;
            deckViewDone    = 0;

            if( sideBoardShowing ) {
                sideBoardClearPick();
                sideBoardDropController();
                }
            }
        else {
            deckViewDone = 1;

            if( shopShowing ) {
                deckViewShowing = 0;
                }
            }
        maxigin_playSoundEffect( boardSlideSound,
                                 256 );
        }

    
    if( reportShowing
        &&
        reportShowGo ) {

        if( ! reportDone
            &&
            reportSlideUp > 0 ) {

            reportSlideUp -= ( 4 * 60 ) / r;

            if( reportSlideUp <= 0 ) {
                reportSlideUp = 0;
                }

            }
        else if( reportDone
                 &&
                 shopShowing
                 &&
                 reportSlideUp < boardSlideUpMax ) {
            
            reportSlideUp += ( 4 * 60 ) / r;

            if( reportSlideUp >= boardSlideUpMax ) {
                reportSlideUp = boardSlideUpMax;

                postMatchReportReset();
                
                reportDone = 0;
                reportShowing = 0;
                reportShowGo = 0;
                }
            }
        }
    

    if( reportShowing
        &&
        reportShowGo
        &&
        ! reportDone
        &&
        reportSlideUp == 0 ) {
        reportDone = postMatchReportStep( plunkSound,
                                          examinePieceSound );
        }

    if( reportShowing
        &&
        ! reportShowGo ) {

        if( heartsIsSettled()
            &&
            levelForUnlock == -1
            &&
            ! unlocksExplosionHappening() ) {
            
            reportShowGo = 1;
            maxigin_playSoundEffect( boardSlideSound,
                                     256 );
            }
        }
    

    if( reportShowing
        &&
        reportDone
        &&
        ! shopShowing ) {

        tipDisplaySet( lang_cashOutInstruct,
                       -1,
                       -1,
                       0,
                       1,
                       1 );

        if( isSpinPressedDown() ) {

            if( spinSeenUnpressed ) {

                int  total  =  postMatchReportGetTotal();

                if( total > 0 ) {
                    moneyAdd( total );
                    }

                showShop();
                }
            spinSeenUnpressed = 0;
            }
        else {
            spinSeenUnpressed = 1;
            }
        }


    if( shopShowing
        &&
        ! deckViewShowing ) {

        infoPanelPieceFromSideboard = 0;

        if( ! shopDone ) {
            
            ChessPiece  newInfoPiece  =  shopStep( pickFailedSound,
                                                   examinePieceSound ); 

            if( newInfoPiece != infoPanelPiece ) {
                infoPanelLastPiece = infoPanelPiece;
                infoPanelPiece = newInfoPiece;
                clearInfoPanelPieceMoveMarkers();

                if( infoPanelPiece != noPiece ) {
                    maxigin_playSoundEffect( examinePieceSound,
                                             256 );
                    }
                }
            if( infoPanelPiece != noPiece ) {
                infoPanelFade = 255;
                }


            if( isSpinPressedDown() ) {

                if( spinSeenUnpressed ) {
                    shopDone = 1;
                    }
                spinSeenUnpressed = 0;
                }
            else {
                spinSeenUnpressed = 1;
                }

            
            if( shopDone ) {
                
                maxigin_playSoundEffect( boardSlideSound,
                                         256 );
                shopDone = 1;

                /* next level allowance */
                moneyAdd( moneyGetNextLevelAllowance() );

                /* go on to next level */

                chessGameOver    = 0;
                noScoreMoveCount = 0;
                sideBoardShowing = 0;


                resetDrawsLeft();
                

                shopLevelIncrement();

                playerDeckReshuffle();
                                
                currentLevel ++;

                startDraftingPieces();
                }
            }
        }

    if( deckViewShowing
        &&
        ! deckViewDone
        &&
        ! sideBoardIsMouseOver() ) {

        ChessPiece  newInfoPiece  =  deckViewStep( boardSlideSound ); 

        forceInfoPanelPiece( newInfoPiece );
        }

    if( pickToKeepShowing
        &&
        ! pickToKeepDone ) {

        ChessPiece  newInfoPiece  =  pickToKeepStep(); 
        ChessPiece  pick          =  pickToKeepGetPicked();
        
        forceInfoPanelPiece( newInfoPiece );

        if( pick != noPiece ) {

            playerDeckAddPiece( pick );
            playerDeckReshuffle();
            
            pickToKeepDone = 1;
            heartsReset();
            }
        }
    

    if( playerDeckJustRefreshed() ) {
        readyCountGlowFade = countGlowFadeMax;
        }

    if( readyCountGlowFade > 0 ) {

        int  newVal  =  readyCountGlowFade - ( 2 * 60 ) / r;

        if( newVal > 0 ) {
            readyCountGlowFade = (unsigned char)newVal;
            }
        else {
            readyCountGlowFade = 0;
            }
        }

    if( discardCountGlowFade > 0 ) {

        int  newVal  =  discardCountGlowFade - ( 2 * 60 ) / r;

        if( newVal > 0 ) {
            discardCountGlowFade = (unsigned char)newVal;
            }
        else {
            discardCountGlowFade = 0;
            }
        }


    if( !gameOver
        &&
        logoFade > 0 ) {

        int  newVal  =  logoFade - 10 * 60 / r;

        if( newVal < 0 ) {
            newVal = 0;
            }
        
        logoFade = (unsigned char) newVal;

        
        }

    if( logoFade == 255 ) {
        int  newVal   =  logoGlintXPos + logoGlintSpeed * 60 / r;
        int  limHigh  =  boardCenterX + 40;
        int  limLow   =  boardCenterX - 40;

        if( logoGlintSpeed == 2 ) {
            limHigh = boardCenterX + 30;
            limLow  = boardCenterX - 30;
            }

        if( newVal >= limHigh ) {
            newVal = limLow;
            }
        logoGlintXPos = newVal;
        }

    }



static MinginButton unlockClearA[] =  { MGN_KEY_1,     MGN_MAP_END };
static MinginButton unlockClearB[] =  { MGN_KEY_6,     MGN_MAP_END };



static MinginButton spinMapping[]    =  { MGN_BUTTON_R2,
                                          MGN_MAP_END };

static MinginButton speedMapping[]    =  { MGN_BUTTON_R1,
                                           MGN_MAP_END };

static MinginButton moveLogMapping[] =  { MGN_KEY_Y,     MGN_MAP_END };
static MinginButton moveLogAdvMapping[] =  { MGN_KEY_I,     MGN_MAP_END };
static MinginButton moveLogBackMapping[] =  { MGN_KEY_U,     MGN_MAP_END };
static MinginButton shiftMapping[] =  { MGN_KEY_SHIFT_L,     MGN_MAP_END };
static MinginButton ctrlMapping[] =  { MGN_KEY_CONTROL_L,     MGN_MAP_END };
static MinginButton tabMapping[] =  { MGN_KEY_TAB,     MGN_MAP_END };

static MinginButton randColorsMapping[] = { MGN_KEY_R,  MGN_MAP_END };
static MinginButton rotColors0Mapping[] = { MGN_KEY_1,  MGN_MAP_END };
static MinginButton rotColors1Mapping[] = { MGN_KEY_2,  MGN_MAP_END };
static MinginButton rotColors2Mapping[] = { MGN_KEY_3,  MGN_MAP_END };
static MinginButton rotColorsAllMapping[] = { MGN_KEY_4,  MGN_MAP_END };
static MinginButton printColorsMapping[] = { MGN_KEY_5,  MGN_MAP_END };


static MinginButton mouseClickMapping[]  =  { MGN_BUTTON_MOUSE_LEFT,
                                              MGN_MAP_END };

static MinginButton actionMapping[]  =  { MGN_BUTTON_PS_X,
                                          MGN_BUTTON_XBOX_A,
                                          MGN_MAP_END };

static MinginButton drawMapping[]  =  { MGN_BUTTON_PS_TRIANGLE,
                                        MGN_BUTTON_XBOX_Y,
                                        MGN_MAP_END };

static MinginButton deckMapping[]  =  { MGN_BUTTON_L1,
                                        MGN_MAP_END };

static  MinginButton   deckNextMapping[]  =  { MGN_BUTTON_XBOX_A,
                                               MGN_BUTTON_PS_X,
                                               MGN_MAP_END };

static  MinginButton   deckPrevMapping[]  =  { MGN_BUTTON_XBOX_B,
                                               MGN_BUTTON_PS_CIRCLE,
                                               MGN_MAP_END };

static  MinginButton   unlockViewMapping[]  =  { MGN_BUTTON_XBOX_BACK,
                                                 MGN_BUTTON_PS_SHARE,
                                                 MGN_BUTTON_STEAM_VIEW,
                                                 MGN_MAP_END };

static MinginButton shopLockMapping[]  =  { MGN_BUTTON_PS_SQUARE,
                                            MGN_BUTTON_XBOX_X,
                                            MGN_MAP_END };


static MinginButton hintMapping[]   =  { MGN_BUTTON_MOUSE_LEFT,
                                         MGN_BUTTON_MOUSE_RIGHT,
                                         MGN_BUTTON_PS_X,
                                         MGN_BUTTON_PS_TRIANGLE,
                                         MGN_BUTTON_PS_CIRCLE,
                                         MGN_BUTTON_PS_SQUARE,
                                         MGN_BUTTON_XBOX_A,
                                         MGN_BUTTON_XBOX_B,
                                         MGN_BUTTON_XBOX_X,
                                         MGN_BUTTON_XBOX_Y,
                                         MGN_BUTTON_XBOX_GUIDE,
                                         MGN_BUTTON_XBOX_START,
                                         MGN_BUTTON_XBOX_BACK,
                                         MGN_BUTTON_PS_PS,
                                         MGN_BUTTON_PS_OPTIONS,
                                         MGN_BUTTON_PS_SHARE,
                                         MGN_BUTTON_STEAM_VIEW,
                                         MGN_BUTTON_STEAM_MENU,
                                         MGN_BUTTON_R1,
                                         MGN_BUTTON_L1,
                                         MGN_BUTTON_R2,
                                         MGN_BUTTON_L2,
                                         MGN_BUTTON_DPAD_UP,
                                         MGN_BUTTON_DPAD_DOWN,
                                         MGN_BUTTON_DPAD_LEFT,
                                         MGN_BUTTON_DPAD_RIGHT,
                                         MGN_BUTTON_STICK_LEFT_PRESS,
                                         MGN_BUTTON_STICK_RIGHT_PRESS,
                                         MGN_KEY_ESCAPE,
                                         MGN_KEY_TAB,
                                         MGN_KEY_RETURN,
                                         MGN_KEY_BACKSPACE,
                                         MGN_KEY_SPACE,
                                         MGN_KEY_CONTROL_L,
                                         MGN_KEY_ALT_L,
                                         MGN_KEY_CONTROL_R,
                                         MGN_KEY_ALT_R,
                                         MGN_KEY_SHIFT_L,
                                         MGN_KEY_SHIFT_R,
                                         MGN_KEY_DELETE,
                                         MGN_KEY_SUPER_L,
                                         MGN_KEY_SUPER_R,
                                         MGN_KEY_CAPS_LOCK,
                                         MGN_KEY_PAGE_UP,
                                         MGN_KEY_PAGE_DOWN,
                                         MGN_KEY_HOME,
                                         MGN_KEY_END,
                                         MGN_KEY_NUM_LOCK,
                                         MGN_KEY_META_L,
                                         MGN_KEY_META_R,
                                         MGN_KEY_LEFT,
                                         MGN_KEY_RIGHT,
                                         MGN_KEY_UP,
                                         MGN_KEY_DOWN,
                                         MGN_KEY_F1,
                                         MGN_KEY_F2,
                                         MGN_KEY_F3,
                                         MGN_KEY_F4,
                                         MGN_KEY_F5,
                                         MGN_KEY_F6,
                                         MGN_KEY_F7,
                                         MGN_KEY_F8,
                                         MGN_KEY_F9,
                                         MGN_KEY_F10,
                                         MGN_KEY_F11,
                                         MGN_KEY_F12,
                                         MGN_ANY_KEY,
                                         MGN_MAP_END };


static const char  *sliderBarSprites[]  =  { "sliderFullBar100.tga",
                                             "sliderFullBar200.tga", };

static const char  *panelFullSprites[]  =  { "panelFull200_100.tga",
                                             "panelFull300_220.tga" };


static char versionNumberBuffer[12];

static int  versionNumber;



#include "memoryRegister.h"


static void initEndMessageSprite( int  inIndex,
                                  const char  *inDataName ) {

    int  i  =  inIndex;
    
    endMessageSprites[i] = maxigin_initSprite( inDataName );

    maxigin_initMakeGlowSprite( endMessageSprites[i],
                                4,
                                2 );

    /* hazy drop shadow top to bottom */
    maxigin_initMakeDropShadowSprite( endMessageSprites[i],
                                      5,
                                      2,
                                      255,
                                      255,
                                      100,
                                      0,
                                      100,
                                      0 );
    }


void maxiginGame_init( void ) {

    int   i;
    int   fontStrip;
    char  success;
    int   spriteA;
    int   spriteB;
    
    for( i = 0;
         i < INFO_HIGHLIGHT_BUFFER_SIZE;
         i ++ ) {
        infoRow [i] = -1;
        infoCol [i] = -1;
        infoFade[i] = 0;
        }

    runStatsInit();
    
    clearInfoPanelPieceMoveMarkers();
        
    
    boardCenterX = MAXIGIN_GAME_NATIVE_W / 2 - 7;
    boardCenterY = MAXIGIN_GAME_NATIVE_H / 2 + 10;

    
    maxigin_initEnableCRTOverlay();

    woodGrainSprite = maxigin_initSprite( "woodGrain.tga" );

    difficultyTagSprite = maxigin_initSprite( "difficultyTag.tga" );

    maxigin_initMakeGlowSprite( difficultyTagSprite,
                                4,
                                2 );
    
    maxigin_initMakeDropShadowSprite( difficultyTagSprite,
                                      4,
                                      2,
                                      255,
                                      255,
                                      100,
                                      0,
                                      0,
                                      0 );

    shopWipeLineSprite = maxigin_initSprite( "shopWipeLine.tga" );

    maxigin_initMakeGlowSprite( shopWipeLineSprite,
                                4,
                                2 );

    draftLimitLineSprite = maxigin_initSprite( "draftLimitLine.tga" );

    maxigin_initMakeGlowSprite( draftLimitLineSprite,
                                4,
                                2 );

    buttonHintStrip = maxigin_initSpriteStrip( "buttonHintStrip.tga",
                                               16 );

    maxigin_initMakeGlowSpriteStrip( buttonHintStrip,
                                     2,
                                     2 );

    maxigin_initMakeDropShadowSpriteStrip( buttonHintStrip,
                                           5,
                                           2,
                                           255,
                                           255,
                                           0,
                                           100,
                                           100,
                                           0 );
    
    
    maxigin_initKeyAndButtonHintSprites( buttonHintStrip,
                                         hintMapping );



    initEndMessageSprite( 0,
                          "checkmate.tga" );
    initEndMessageSprite( 1,
                          "overrun.tga" );
    initEndMessageSprite( 2,
                          "winner.tga" );


    spinFrameSprite = maxigin_initSprite( "spinButtonFrame.tga" );
    spinUnpressedSprite = maxigin_initSprite( "spinButtonUnpressed.tga" );
    spinPressedSprite = maxigin_initSprite( "spinButtonPressed.tga" );
    

    maxigin_initMakeGlowSprite( spinPressedSprite,
                                8,
                                2 );

    readyCountScreenSprite = maxigin_initSprite( "readyCountScreen.tga" );

    readyCountScreenLightedSprite =
        maxigin_initSprite( "readyCountScreenLighted.tga" );

    maxigin_initMakeGlowSprite( readyCountScreenLightedSprite,
                                4,
                                2 );

    pieceInfoScreenSprite = maxigin_initSprite( "pieceInfoScreen.tga" );
    
    pieceInfoScreenGridSprite = maxigin_initSprite( "pieceInfoScreenGrid.tga" );

    levelScreenSprite = maxigin_initSprite( "levelScreen.tga" );

    levelScreenLightedSprite = maxigin_initSprite( "levelScreenLighted.tga" );

    maxigin_initMakeGlowSprite( levelScreenLightedSprite,
                                4,
                                2 );
    
    moneyWindowSprite = maxigin_initSprite( "moneyWindow.tga" );

    drawsLeftWindowSprite = maxigin_initSprite( "drawsLeftWindow.tga" );
    drawsLeftGlintSprite = maxigin_initSprite( "drawsLeftWindowGlint.tga" );
    

    examinePieceSound = maxigin_initSoundEffect( "examinePiece_misc_10.wav" );

    deckAllSameSound  = maxigin_initSoundEffect( "deckAllSame_sd_31.wav" );

    redrawSound       = maxigin_initSoundEffect( "redraw_sd_10.wav" );
    
    buttonGlobalInit( examinePieceSound );


    drawButton = buttonInit( maxigin_initSprite( "drawButton.tga" ),
                             -1,
                             maxigin_initSprite( "drawButtonPressed.tga" ),
                             drawButtonPosX,
                             drawButtonPosY,
                             1,
                             MOUSE_CLICK,
                             DRAW,
                             1,
                             maxigin_initTranslationKey( "drawTip" ),
                             1 );

    deckButton = buttonInit( maxigin_initSprite( "deckButton.tga" ),
                             -1,
                             maxigin_initSprite( "deckButtonPressed.tga" ),
                             deckButtonPosX,
                             deckButtonPosY,
                             0,
                             MOUSE_CLICK,
                             DECK,
                             0,
                             maxigin_initTranslationKey( "deckTip" ),
                             1 );

    spriteA = maxigin_initSprite( "fourthRowButton.tga" );
    spriteB = maxigin_initSprite( "fourthRowButtonPressed.tga" );

    maxigin_initMakeGlowSprite( spriteA,
                                4,
                                2 );
    maxigin_initMakeDropShadowSprite( spriteA,
                                      4,
                                      2,
                                      255,
                                      255,
                                      100,
                                      0,
                                      0,
                                      0 );
    
    maxigin_initMakeGlowSprite( spriteB,
                                4,
                                2 );

    fourthRowButton = buttonInit( spriteA,
                                  -1,
                                  spriteB,
                                  boardCenterX - 90,
                                  boardCenterY - 13,
                                  0,
                                  MOUSE_CLICK,
                                  SHOP_LOCK,
                                  2,
                                  maxigin_initTranslationKey( "fourthRowTip" ),
                                  1 );
    

    logoSprite = maxigin_initSprite( "logo.tga" );
    logoSubSprite = maxigin_initSprite( "logoSub.tga" );

    maxigin_initMakeGlowSprite( logoSprite,
                                4,
                                2 );

    maxigin_initMakeDropShadowSprite( logoSprite,
                                      4,
                                      2,
                                      255,
                                      255,
                                      100,
                                      0,
                                      200,
                                      0 );
    
    maxigin_initMakeGlowSprite( logoSubSprite,
                                2,
                                1 );

    maxigin_initMakeDropShadowSprite( logoSubSprite,
                                      4,
                                      2,
                                      255,
                                      255,
                                      100,
                                      0,
                                      300,
                                      0 );

    microdoseSprite  = maxigin_initSprite( "microdoseLogo.tga" );
    microdoseSpriteA = maxigin_initSprite( "microdoseLogoSolo.tga" );
    microdoseSpriteB = maxigin_initSprite( "microdoseLogoTiny.tga" ); 
    microdoseSpriteC = maxigin_initSprite( "microdoseLogoTinyCheap.tga" );

    maxigin_initMakeGlowSprite( microdoseSprite,
                                4,
                                2 );
    maxigin_initMakeGlowSprite( microdoseSpriteA,
                                4,
                                2 );
    maxigin_initMakeGlowSprite( microdoseSpriteB,
                                4,
                                2 );
    maxigin_initMakeGlowSprite( microdoseSpriteC,
                                4,
                                2 );
    

    jasonBylineSprite = maxigin_initSprite( "jasonByline.tga" );

    maxigin_initMakeGlowSprite( jasonBylineSprite,
                                4,
                                2 );

    
    tomBylineSprite = maxigin_initSprite( "tomByline.tga" );

    maxigin_initMakeGlowSprite( tomBylineSprite,
                                4,
                                2 );

    swapLineSprites[ 0 ] = maxigin_initSprite( "swapLine1.tga" );
    swapLineSprites[ 1 ] = maxigin_initSprite( "swapLine2.tga" );
    swapLineSprites[ 2 ] = maxigin_initSprite( "swapLine3.tga" );
    swapLineSprites[ 3 ] = maxigin_initSprite( "swapLine4.tga" );

    swapLineVertSprites[ 0 ] = maxigin_initSprite( "swapLineVert1.tga" );
    swapLineVertSprites[ 1 ] = maxigin_initSprite( "swapLineVert2.tga" );
    swapLineVertSprites[ 2 ] = maxigin_initSprite( "swapLineVert3.tga" );
    
    nextLineVertSprites[ 0 ] = maxigin_initSprite( "nextLineVert1.tga" );
    nextLineVertSprites[ 1 ] = maxigin_initSprite( "nextLineVert2.tga" );
    nextLineVertSprites[ 2 ] = maxigin_initSprite( "nextLineVert3.tga" );

    for( i = 0;
         i < 4;
         i   ++ ) {
        
        maxigin_initMakeGlowSprite( swapLineSprites[ i ],
                                    4,
                                    2 );
        }
    for( i = 0;
         i < 3;
         i   ++ ) {
        
        maxigin_initMakeGlowSprite( swapLineVertSprites[ i ],
                                    4,
                                    2 );
        maxigin_initMakeGlowSprite( nextLineVertSprites[ i ],
                                    4,
                                    2 );
        }

    swapLineStemSprite = maxigin_initSprite( "swapLineStem.tga" );

    maxigin_initMakeGlowSprite( swapLineStemSprite,
                                4,
                                2 );

    logoBaseSprite = maxigin_initSprite( "logoBase.tga" );
    logoPulseSprite = maxigin_initSprite( "logoPulse.tga" );
    logoPulseGlintSprite = maxigin_initSprite( "logoPulseGlint.tga" );

    maxigin_initMakeGlowSprite( logoBaseSprite,
                                4,
                                2 );
    maxigin_initMakeGlowSprite( logoPulseSprite,
                                4,
                                2 );
    maxigin_initMakeGlowSprite( logoPulseGlintSprite,
                                4,
                                2 );

    maxigin_initMakeDropShadowSprite( logoBaseSprite,
                                      4,
                                      2,
                                      255,
                                      255,
                                      100,
                                      0,
                                      100,
                                      0 );

    maxigin_initMakeDropShadowSprite( logoPulseSprite,
                                      4,
                                      2,
                                      255,
                                      255,
                                      100,
                                      0,
                                      100,
                                      0 );
    
    
    fontStrip = maxigin_initSpriteStrip( "5x9CapsLatinFont.tga",
                                         9 );

    if( fontStrip != -1 ) {

        maxigin_initMakeGlowSpriteStrip( fontStrip,
                                         4,
                                         2 );

        smallCapsFont = maxigin_initFont( fontStrip,
                                          "latinFont.txt",
                                          2,
                                          6,
                                          0,
                                          6 );
        }
    
    lang_quit             = maxigin_initTranslationKey( "quit" );
    lang_musicVolume      = maxigin_initTranslationKey( "musicVolume" );
    lang_effectsVolume    = maxigin_initTranslationKey( "effectsVolume" );
    lang_fullscreen       = maxigin_initTranslationKey( "fullscreen" );

    lang_action           = maxigin_initTranslationKey( "actionDesc" );
    lang_draw             = maxigin_initTranslationKey( "drawDesc" );
    lang_deck             = maxigin_initTranslationKey( "deckDesc" );
    lang_commit           = maxigin_initTranslationKey( "commitDesc" );
    lang_spin             = maxigin_initTranslationKey( "spinDesc" );
    lang_drawInstruct     = maxigin_initTranslationKey( "drawInstruct" );
    lang_level            = maxigin_initTranslationKey( "level" );
    lang_gameOverInstruct = maxigin_initTranslationKey( "gameOverInstruct" );
    lang_welcomeInstruct  = maxigin_initTranslationKey( "welcomeInstruct" );
    lang_cashOutInstruct  = maxigin_initTranslationKey( "cashOutInstruct" );
    lang_battleInstruct   = maxigin_initTranslationKey( "battleInstruct" );
    
    lang_swapInstructA    = maxigin_initTranslationKey( "swapInstructA" );
    lang_swapInstructB    = maxigin_initTranslationKey( "swapInstructB" );
    lang_nextPieceInstruct
        = maxigin_initTranslationKey( "nextPieceInstruct" );

    lang_moneyTipA  = maxigin_initTranslationKey( "moneyTipA" );
    lang_moneyTipB  = maxigin_initTranslationKey( "moneyTipB" );
    lang_moneyTipBs = maxigin_initTranslationKey( "moneyTipBs" );
    lang_drawsTipA  = maxigin_initTranslationKey( "drawsTipA" );
    lang_drawsTipB  = maxigin_initTranslationKey( "drawsTipB" );
    lang_drawsTipBs = maxigin_initTranslationKey( "drawsTipBs" );
    lang_drawsBonusTipB = maxigin_initTranslationKey( "drawsBonusTipB" );
    lang_readyTipA  = maxigin_initTranslationKey( "readyTipA" );
    lang_readyTipB  = maxigin_initTranslationKey( "readyTipB" );
    lang_readyTipBs = maxigin_initTranslationKey( "readyTipBs" );
    lang_spentTipA  = maxigin_initTranslationKey( "spentTipA" );
    lang_spentTipB  = maxigin_initTranslationKey( "spentTipB" );
    lang_spentTipBs = maxigin_initTranslationKey( "spentTipBs" );
    
    
    lang_unlockView       = maxigin_initTranslationKey( "unlockView" );
    lang_shopLock         = maxigin_initTranslationKey( "shopLock" );
    lang_speed            = maxigin_initTranslationKey( "speedDesc" );
    
    lang_readyCount       = maxigin_initTranslationKey( "readyCount" );
    lang_discardCount     = maxigin_initTranslationKey( "discardCount" );
    
    lang_corrupted[0]     = maxigin_initTranslationKey( "corruptedA" );
    lang_corrupted[1]     = maxigin_initTranslationKey( "corruptedB" );
    lang_corrupted[2]     = maxigin_initTranslationKey( "corruptedC" );

    for( i =  0;
         i <= NUM_NEXT_QUEST_LEVELS;
         i    ++ ) {
        
        const char  *key  =  maxigin_stringConcat( "quest",
                                                   maxigin_intToString( i ) );
        lang_questDes[ i ] = maxigin_initTranslationKey( key );
        }
    

    maxigin_registerButtonMapping( TOGGLE_MOVE_LOG,
                                   moveLogMapping );
    maxigin_registerButtonMapping( ADVANCE_MOVE_LOG,
                                   moveLogAdvMapping );
    maxigin_registerButtonMapping( BACK_MOVE_LOG,
                                   moveLogBackMapping );
    maxigin_registerButtonMapping( SHIFT,
                                   shiftMapping );
    maxigin_registerButtonMapping( CTRL,
                                   ctrlMapping );
    maxigin_registerButtonMapping( TAB,
                                   tabMapping );

    maxigin_registerButtonMapping( RAND_COLORS,
                                   randColorsMapping );
    maxigin_registerButtonMapping( ROT_COLORS_0,
                                   rotColors0Mapping );
    maxigin_registerButtonMapping( ROT_COLORS_1,
                                   rotColors1Mapping );
    maxigin_registerButtonMapping( ROT_COLORS_2,
                                   rotColors2Mapping );
    maxigin_registerButtonMapping( ROT_COLORS_ALL,
                                   rotColorsAllMapping );
    maxigin_registerButtonMapping( PRINT_COLORS,
                                   printColorsMapping );

    maxigin_registerButtonMapping( DECK_NEXT,
                                   deckNextMapping );
    
    maxigin_registerButtonMapping( DECK_PREV,
                                   deckPrevMapping );
                                   
    maxigin_registerButtonMapping( UNLOCK_CLEAR_A,
                                   unlockClearA );
    maxigin_registerButtonMapping( UNLOCK_CLEAR_B,
                                   unlockClearB );
    
    maxigin_registerButtonMapping( MOUSE_CLICK,
                                   mouseClickMapping );
    
    maxigin_registerDynamicButtonMapping(
        ACTION,
        actionMapping,
        lang_action  );

    maxigin_registerDynamicButtonMapping(
        DRAW,
        drawMapping,
        lang_draw  );

    maxigin_registerDynamicButtonMapping(
        DECK,
        deckMapping,
        lang_deck  );

    maxigin_registerDynamicButtonMapping(
        SPIN,
        spinMapping,
        lang_spin  );

    maxigin_registerDynamicButtonMapping(
        SPEED,
        speedMapping,
        lang_speed  );

    maxigin_registerDynamicButtonMapping(
        UNLOCK_VIEW,
        unlockViewMapping,
        lang_unlockView  );

    maxigin_registerDynamicButtonMapping(
        SHOP_LOCK,
        shopLockMapping,
        lang_shopLock  );

    
    maxigin_logInt( "Primary button for ACTION is: ",
                    maxigin_getPlatformPrimaryButton( ACTION ) );



    if( 0 ) {
        
        maxigin_initSliderSprites( "sliderLeftEndEmpty.tga",
                                   "sliderLeftEndFull.tga",
                                   "sliderRightEndEmpty.tga",
                                   "sliderRightEndFull.tga",
                                   "sliderBarEmpty.tga",
                                   "sliderBarFull.tga",
                                   "sliderSliverEmpty.tga",
                                   "sliderSliverFull.tga",
                                   "sliderThumbPassive.tga",
                                   "sliderThumbHot.tga",
                                   "sliderThumbActive.tga",
                                   "loopStart.tga",
                                   "loopEnd.tga" );
        }
    else {
        maxigin_initSliderSpritesStatic( 2,
                                         sliderBarSprites,
                                         "sliderThumbPassive.tga",
                                         "sliderThumbHot.tga",
                                         "sliderThumbActive.tga",
                                         "loopStart.tga",
                                         "loopEnd.tga" );
        }
    

    if( 0 ) {
        maxigin_initPanelSprites( "panelTopLeft.tga",
                                  "panelTopRight.tga",
                                  "panelBottomLeft.tga",
                                  "panelBottomRight.tga",
                                  "panelLeftEdge.tga",
                                  "panelRightEdge.tga",
                                  "panelTopEdge.tga",
                                  "panelBottomEdge.tga",
                                  "panelFill.tga" );
        }
    else {
        maxigin_initPanelSpritesStatic( 2,
                                        panelFullSprites );
        }

    maxigin_initCheckboxSprites( "checkboxCoolUnchecked.tga",
                                 "checkboxCoolChecked.tga",
                                 "checkboxHotUnchecked.tga",
                                 "checkboxHotChecked.tga" );

    maxigin_initButtonSprites( "buttonCool.tga",
                               "buttonHot.tga",
                               "buttonPressed.tga" );
    
    maxigin_initMakeGuiGlow( 2,
                             2 );

    
    maxigin_initMusicLoop( "musicLoop_stereo_16_44100.wav" );

    
    plunkSound = maxigin_initSoundEffect( "plunk1.wav" );
    thunkSound = maxigin_initSoundEffect( "thunk1.wav" );

    pickFailedSound = maxigin_initSoundEffect( "pickFailed_sd_3.wav" );

    checkmateGood = maxigin_initSoundEffect( "checkmateGood.wav" );
    checkmateBad  = maxigin_initSoundEffect( "checkmateBad.wav"  );
    overrunSound  = maxigin_initSoundEffect( "overrun_sd_27.wav" );

    boardSlideSound = maxigin_initSoundEffect( "boardSlide_sd_11.wav" );

    maxigin_initSetMenuSounds( plunkSound,
                               256,
                               thunkSound,
                               512,
                               plunkSound );

    

    maxigin_initSetLanguageFontGlow( 4,
                                     2 );

    vfdDigitInit();

    tipDisplayInit();

    
    unlocksInit( UNLOCK_VIEW,
                 MOUSE_CLICK,
                 DRAW,
                 examinePieceSound,
                 thunkSound );
    
    chessInit();
    boardInit();
    pieceSpritesInit();
    particleSpriteInit();
    moveAnimInit();
    moneyInit( startingMoney,
               plunkSound,
               moveAnimGetShooshGoodSound() );
    numbersInit();
    checkDisplayInit();
    colorsInit();

    pinchInit();
    particleSystemInit();
    pieceDescriptionsInit();

    navInit();

    rollInit();
    

    formationInit();

    
    levelsInit();

    deckInit();

    playerDeckInit();

    rarityInit();

    shopInit( MOUSE_CLICK,
              ACTION,
              DRAW,
              SHOP_LOCK,
              boardCenterX,
              boardCenterY );

    heartsInit();

    sideBoardInit( MOUSE_CLICK,
                   ACTION,
                   drawButtonPosX - 1,
                   MAXIGIN_GAME_NATIVE_H - 30 );

    deckViewInit( boardCenterX,
                  boardCenterY,
                  MOUSE_CLICK,
                  DECK_NEXT,
                  DECK_PREV );
                         
    screenInit( boardCenterX,
                boardCenterY - 13 );

    rarityWindowInit( MAXIGIN_GAME_NATIVE_W - 39,
                      boardCenterY - 98 );
    
    moveDiagramWindowInit( MAXIGIN_GAME_NATIVE_W - 39,
                           boardCenterY + 66 );

    pickToKeepInit( MOUSE_CLICK,
                    ACTION,
                    boardCenterX,
                    boardCenterY );
    

    speedLeverInit( spinButtonX + 36,
                    spinButtonY + 2,
                    MOUSE_CLICK,
                    SPEED );

    postMatchReportInit();
    
                    
    clearDrawMarkers();

    clearDrawLift( &redrawLift );
    clearDrawLift( &redrawSmoothLift );

    if(0) runChessTest();
    
    if(0) getStartBoard( &boardState );
    if(0) getTestBoard( &boardState );

    playerDeckSetupFresh();
    
    if( 0 ) {

        /* block drafting start below for test board */

        firstDraftingStarted = 1;
        
        sideBoardRedraw();
        sideBoardShowing = 1;
        dropNewLevelPiecesIn( CHESS_WHITE );
        dropNewLevelPiecesIn( CHESS_BLACK );
        boardMarkersHidden  = 1;
        redrawRemoveRunning = 0;
        redrawAddRunning    = 1;
        draftingPieces      = 1;
        shopShowing         = 0;
        deckViewShowing     = 0;
        chessGameOver       = 0;
        pickToKeepShowing   = 0;
        successfulSwapCount = 1000;
        
        sideBoardForceFullLift();
        }

    /* default to showing welcome instruction from very first
       frame if there's no saved game */
    tipDisplaySet( lang_welcomeInstruct,
                   -1,
                   -1,
                   0,
                   1,
                   1 );

    REGISTER_VAL_MEM( boardState );
    REGISTER_VAL_MEM( postMoveCaptured );
    REGISTER_VAL_MEM( postMoveState );
    REGISTER_VAL_MEM( boardMove );
    
    REGISTER_VAL_MEM( moveMade );
    REGISTER_VAL_MEM( moveProgress );

    REGISTER_VAL_MEM( chessGameOver );
    REGISTER_VAL_MEM( endMessageColor );
    REGISTER_VAL_MEM( endMessageIndex );
    REGISTER_VAL_MEM( explodingEndMessageProgress );
    REGISTER_VAL_MEM( endMessageFade );
    REGISTER_VAL_MEM( endMessagePreFadeSteps );

    REGISTER_VAL_MEM( winnerMessageSpread );

    REGISTER_VAL_MEM( spinning );
    REGISTER_VAL_MEM( spinButtonHover );
    REGISTER_VAL_MEM( spinSeenUnpressed );

    REGISTER_VAL_MEM( statesTested );


    REGISTER_VAL_MEM( stepSec );
    REGISTER_VAL_MEM( stepMSec );

    REGISTER_VAL_MEM( infoPanelPiece );
    REGISTER_VAL_MEM( infoPanelLastPiece );
    REGISTER_VAL_MEM( infoPanelFade );
    REGISTER_VAL_MEM( infoPanelPieceFromSideboard );

    REGISTER_VAL_MEM( sideBoardHadController );

    REGISTER_ARRAY_MEM( infoRow );
    REGISTER_ARRAY_MEM( infoCol );
    REGISTER_ARRAY_MEM( infoFade );
    
    REGISTER_VAL_MEM( curInfoIndex );
    REGISTER_VAL_MEM( curInfoPickedWithController );

    REGISTER_VAL_MEM( boardMarkersDownCount );
    REGISTER_ARRAY_MEM( boardMarkers );

    /* need to register both, in case we stop playback during a lift */
    REGISTER_VAL_MEM( redrawLift );
    REGISTER_VAL_MEM( redrawSmoothLift );

    REGISTER_VAL_MEM( redrawRemoveRunning );
    REGISTER_VAL_MEM( redrawAddRunning );
    REGISTER_VAL_MEM( boardMarkersHidden );

    REGISTER_VAL_MEM( boardSlideUp );

    REGISTER_VAL_MEM( shopShowing );
    REGISTER_VAL_MEM( shopDone );

    REGISTER_VAL_MEM( sideBoardShowing );
    REGISTER_VAL_MEM( sideBoardRedrawDone );
    REGISTER_VAL_MEM( sideBoardRedrawBlocked );

    REGISTER_VAL_MEM( deckViewShowing );
    REGISTER_VAL_MEM( deckViewDone );

    REGISTER_VAL_MEM( pickToKeepShowing );
    REGISTER_VAL_MEM( pickToKeepDone );

    REGISTER_VAL_MEM( currentLevel );

    REGISTER_VAL_MEM( gameOver );

    REGISTER_VAL_MEM( noScoreMoveCount );

    REGISTER_VAL_MEM( draftingPieces );
    REGISTER_VAL_MEM( numPiecesPlaced );

    REGISTER_ARRAY_MEM( infoPanelPieceMoveMarkers );

    REGISTER_VAL_MEM( heartsGainWaiting );

    REGISTER_VAL_MEM( readyCountGlowFade   );
    REGISTER_VAL_MEM( discardCountGlowFade );

    REGISTER_VAL_MEM( preSideBoardX );
    REGISTER_VAL_MEM( preSideBoardY );

    REGISTER_VAL_MEM( sideBoardDestSpotFade );

    REGISTER_VAL_MEM( drawsLeft );

    REGISTER_VAL_MEM( successfulSwapCount );

    REGISTER_VAL_MEM( logoFade );
    REGISTER_VAL_MEM( logoGlintXPos );
    REGISTER_VAL_MEM( logoGlintSpeed );

    REGISTER_VAL_MEM( firstDraftingStarted );

    REGISTER_VAL_MEM( levelForUnlock );

    REGISTER_VAL_MEM( fourthRowOn );

    REGISTER_VAL_MEM( shopSlideUp );

    REGISTER_VAL_MEM( reportShowing );
    REGISTER_VAL_MEM( reportShowGo );
    REGISTER_VAL_MEM( reportDone );
    REGISTER_VAL_MEM( reportSlideUp );
    

    /* trick:
       invalidate memory layout every time version number changes
       this ensures that the player doesn't have a saved game that is
       inconsistent with latest settings (like if balancing changes,
       or piece ID numbers change, etc.)
    */

    /* the build scripts put the version number in this file */

    success = maxigin_readBulkDataStringToken( "versionNumber.txt",
                                               sizeof( versionNumberBuffer ),
                                               versionNumberBuffer );

    if( ! success ) {
        mingin_log( "Warning:  data/versionNumber.txt  not found\n" );

        /* use default */
        versionNumber = 7777;
        
        maxigin_stringCopy( maxigin_intToString( versionNumber ),
                            versionNumberBuffer );
        }
    else {
        versionNumber = maxigin_stringToInt( versionNumberBuffer );
        }

    /* by having the "description" field of the registered memory BE
       the version number itself, the memory map gets invalidated if
       the version number changes (because all descriptions must match) */
    
    maxigin_initRegisterStaticMemory(
        &( versionNumber ),
        sizeof( versionNumber ),
        versionNumberBuffer );
    

    if( ! maxigin_initRestoreStaticMemoryFromLastRun() ) {
        /*
           show the user an auto-quit message instead of letting
           them play with a corrupted state
        */
        saveCorrupted = 1;

        autoQuitStepsPerSecond = speedGetStepsPerSecond();
        
        autoQuitFrameCount = autoQuitStepsPerSecond * 10;
        
        maxigin_enableHotReloadSaving( 0 );
        }


    /* after loading saved game, if no current game in progress,
       then show game over state and new game button.

       This gives the audio a chance to fade-in, and the new player
       a chance to get their bearings, before wages accumulate and
       pieces drop in.

       It's like they walked up to the machine after someone else
       just finished their game.

       It also shows them the logo before their very first game.

       otherwise, firstDraftingStarted will be 1 forever more,
       as we load continued states */

    if( ! firstDraftingStarted ) {

        logoFade = 255;
        logoGlintXPos = boardCenterX - 40;
        logoGlintSpeed = 1;
        
        gameOver = 1;
        heartsForceEmpty();
        }
    
    }
