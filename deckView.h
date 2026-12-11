/*
  Include in your C code wherever like so:

      #include "deckView.h"

  Include exactly once, in one .c file, like so, to compile in the
  implementation:

      #define DECK_VIEW_IMPLEMENTATION
      #include "deckView.h"

*/

#ifndef DECK_VIEW_H_INCLUDED
#define DECK_VIEW_H_INCLUDED

#include "deck.h"


void deckViewInit(  int  inCenterX,
                    int  inCenterY,
                    int  inPointerActionHandle,
                    int  inNextButtonActionHandle,
                    int  inPrevButtonActionHandle );


void deckViewSet( Deck  *inDrawDeckToShow,
                  Deck  *inDiscardDeckToShow );


void deckViewDraw( void );


/* returns current moused-over piece for sidebar info panel */
ChessPiece deckViewStep( int  inPageSound );



#endif



#ifdef  DECK_VIEW_IMPLEMENTATION

#ifndef DECK_VIEW_IMPLEMENTATION_INCLUDED
#define DECK_VIEW_IMPLEMENTATION_INCLUDED




#include "memoryRegister.h"
#include "unlocks.h"
#include "speed.h"


static  int  deckViewCenterX;
static  int  deckViewCenterY;


typedef struct DeckViewSlot {
        
        ChessPiece  piece;

        char        spent;
        
    } DeckViewSlot;



static  DeckViewSlot   deckViewSlots[ MAX_DECK_SIZE ];

static  int            deckViewNumFullSlots              =  0;

#define  DECK_VIEW_ROWS       4
#define  DECK_VIEW_COLS       5
#define  DECK_VIEW_VIS_SLOTS  ( DECK_VIEW_ROWS * DECK_VIEW_COLS )


static  int            deckViewSlotPosX     [ DECK_VIEW_VIS_SLOTS ];
static  int            deckViewSlotPosY     [ DECK_VIEW_VIS_SLOTS ];
static  unsigned char  deckViewHighlightFade[ DECK_VIEW_VIS_SLOTS ];

static  int            deckViewCellSizeX      =  BOARD_SQUARE_SIZE;
static  int            deckViewCellSizeY      =  2 * BOARD_SQUARE_SIZE;
static  int            deckViewPageNumber     =   0;

static  int            nextButton             =  -1;
static  int            prevButton             =  -1;

static  int            deckViewOverSlot       =  -1;

static  int            lang_deckInstruct;
static  int            lang_discardInstruct;



static void deckViewClear( void ) {
    deckViewNumFullSlots = 0;
    deckViewPageNumber   = 0;
    }



void deckViewInit(  int  inCenterX,
                    int  inCenterY,
                    int  inPointerActionHandle,
                    int  inNextButtonActionHandle,
                    int  inPrevButtonActionHandle ) {

    int  x;
    int  y;
    int  i         =  0;
    int  yPos;
    int  spriteA;
    
    
    deckViewCenterX = inCenterX;
    deckViewCenterY = inCenterY;

    deckViewClear();

    yPos  =
        deckViewCenterY
        - ( ( DECK_VIEW_ROWS -  1 ) * deckViewCellSizeY ) / 2;

    yPos += 2;
    

    for( y = 0;
         y < DECK_VIEW_ROWS;
         y ++ ) {

        /* restart xPos for each row */
        int  xPos  =
            deckViewCenterX
            - ( ( DECK_VIEW_COLS -  1 ) * deckViewCellSizeX ) / 2;

        for( x = 0;
             x < DECK_VIEW_COLS;
             x ++ ) {

            deckViewSlotPosX[i] = xPos;
            deckViewSlotPosY[i] = yPos;
            
            i ++;
            xPos += deckViewCellSizeX;
            }
        
        yPos += deckViewCellSizeY;
        }

    for( i = 0;
         i < DECK_VIEW_VIS_SLOTS;
         i ++ ) {
        deckViewHighlightFade[i] = 0;
        }

    spriteA = maxigin_initSprite( "nextButton.tga" );

    maxigin_initMakeGlowSprite( spriteA,
                                4,
                                2 );
    
    nextButton = buttonInit( spriteA,
                             -1,
                             -1,
                             inCenterX
                             + ( DECK_VIEW_COLS - 1 ) * deckViewCellSizeX / 2
                             + 31,
                             inCenterY - 10,
                             0,
                             inPointerActionHandle,
                             inNextButtonActionHandle,
                             -2,
                             maxigin_initTranslationKey( "nextTip" ),
                             0 );

    spriteA = maxigin_initSprite( "prevButton.tga" );

    maxigin_initMakeGlowSprite( spriteA,
                                4,
                                2 );
    
    prevButton = buttonInit( spriteA,
                             -1,
                             -1,
                             inCenterX
                             - ( DECK_VIEW_COLS - 1 ) * deckViewCellSizeX / 2
                             - 31,
                             inCenterY - 10,
                             0,
                             inPointerActionHandle,
                             inPrevButtonActionHandle,
                             2,
                             maxigin_initTranslationKey( "prevTip" ),
                             0 );

    lang_deckInstruct = maxigin_initTranslationKey( "deckInstruct" );
    lang_discardInstruct = maxigin_initTranslationKey( "discardInstruct" );
    
    REGISTER_ARRAY_MEM( deckViewSlots         );
    REGISTER_ARRAY_MEM( deckViewHighlightFade );

    REGISTER_VAL_MEM( deckViewNumFullSlots    );
    REGISTER_VAL_MEM( deckViewPageNumber      );

    REGISTER_VAL_MEM( deckViewOverSlot        );
    }



static int deckViewCalcPadding( Deck  *inDrawDeckToShow ) {

    int    padding;

    if( inDrawDeckToShow->numPieces < DECK_VIEW_VIS_SLOTS ) {
        padding = DECK_VIEW_VIS_SLOTS - inDrawDeckToShow->numPieces;
        }
    else {
        int  pages  =  inDrawDeckToShow->numPieces / DECK_VIEW_VIS_SLOTS;

        int  fullPages = pages * DECK_VIEW_VIS_SLOTS;

        if( fullPages < inDrawDeckToShow->numPieces ) {
            fullPages += DECK_VIEW_VIS_SLOTS;
            }

        padding = fullPages - inDrawDeckToShow->numPieces;
        }

    return padding;
    }
    

/* show deck in order for debugging */
static void deckViewSetDebug( Deck  *inDrawDeckToShow,
                              Deck  *inDiscardDeckToShow ) {

    int    p;
    int    s        =  0;
    int    padding  =  deckViewCalcPadding( inDrawDeckToShow );
    
    for( p = 0;
         p < inDrawDeckToShow->numPieces;
         p   ++ ) {

        deckViewSlots[s].piece = inDrawDeckToShow->pieces [p];
        deckViewSlots[s].spent = 0;

        s ++;
        }

    

    for( p = 0;
         p < padding;
         p   ++ ) {

        deckViewSlots[s].piece = noPiece;
        deckViewSlots[s].spent = 0;

        s ++;
        }

    for( p = 0;
         p < inDiscardDeckToShow->numPieces;
         p   ++ ) {

        deckViewSlots[s].piece = inDiscardDeckToShow->pieces [p];
        deckViewSlots[s].spent = 1;

        s ++;
        }
    

    deckViewNumFullSlots = s;
    }
    


void deckViewSet( Deck  *inDrawDeckToShow,
                  Deck  *inDiscardDeckToShow ) {

    int          i;
    int          p;
    int          n         =  0;
    Deck        *deckA     =  inDrawDeckToShow;
    Deck        *deckB     =  inDiscardDeckToShow;
    int          padding   =  deckViewCalcPadding( inDrawDeckToShow );
    if( 0 ) {
        deckViewSetDebug( deckA,
                          deckB );
        return;
        }

    deckViewOverSlot     = -1;
    deckViewPageNumber   =  0;
    deckViewNumFullSlots =  deckA->numPieces + padding + deckB->numPieces;
    

    /* show in order
       so we don't give away shuffled order */
    for( i = NUM_CHESS_PIECES - 1;
         i >= FIRST_CHESS_PIECE;
         i -- ) {
  
        for( p = 0;
             p < deckA->numPieces;
             p ++ ) {

            ChessPiece  thisPiece  =  deckA->pieces[p];

            if( thisPiece == i ) {
                deckViewSlots[n].piece = thisPiece;
                deckViewSlots[n].spent = 0;
                n++;
                }
            }
        }

    for( p = 0;
         p < padding;
         p ++ ) {
        deckViewSlots[n].piece = noPiece;
        deckViewSlots[n].spent = 0;
        n++;
        }
    

    for( i = NUM_CHESS_PIECES - 1;
         i >= FIRST_CHESS_PIECE;
         i -- ) {
  
        for( p = 0;
             p < deckB->numPieces;
             p ++ ) {

            ChessPiece  thisPiece  =  deckB->pieces[p];

            if( thisPiece == i ) {
                deckViewSlots[n].piece = thisPiece;
                deckViewSlots[n].spent = 1;
                n++;
                }
            }
        }
    }



void deckViewDraw( void ) {

    int  skip          =  deckViewPageNumber * DECK_VIEW_VIS_SLOTS;

    int  i             =  skip;

    int  y;
    int  x;

    int  instructKey;
    

    if( deckViewPageNumber > 0 ) {
        buttonDraw( prevButton );
        }
    if( skip + DECK_VIEW_VIS_SLOTS < deckViewNumFullSlots ) {
        buttonDraw( nextButton );
        }

    if( deckViewSlots[ i ].piece != noPiece
        &&
        deckViewSlots[ i ].spent ) {
        
        instructKey = lang_discardInstruct;
        }
    else {
        instructKey = lang_deckInstruct;
        }
    
    maxigin_drawResetColor();
    maxigin_setLanguageFontIndex( 1 );

    maxigin_drawLangText( instructKey,
                          deckViewCenterX,
                          deckViewCenterY - 112,
                          MAXIGIN_CENTER );
    
    maxigin_setLanguageFontIndex( 0 );
    

    for( y = 0;
         y < DECK_VIEW_ROWS
         &&
         i < deckViewNumFullSlots;
         y ++ ) {

        for( x = 0;
             x < DECK_VIEW_COLS
             &&
             i < deckViewNumFullSlots;
             x ++ ) {

            int  xPos  =  deckViewSlotPosX[ i - skip ];
            int  yPos  =  deckViewSlotPosY[ i - skip ];


            if( deckViewSlots[i].piece != noPiece ) {
                
                drawPiece( deckViewSlots[i].piece,
                           xPos,
                           yPos );

                if( deckViewSlots[i].spent ) {
                    
                    drawPieceShadowOnly( deckViewSlots[i].piece,
                                         xPos,
                                         yPos );

                    /* this is place-holder anyway...
                       another one lower down */
                    drawPieceShadowOnly( deckViewSlots[i].piece,
                                         xPos,
                                         yPos + BOARD_SQUARE_SIZE / 2 );
                    }

                if( deckViewHighlightFade[ i - skip ] > 0 ) {
                    drawPieceHighlight( deckViewSlots[i].piece,
                                        xPos,
                                        yPos,
                                        deckViewHighlightFade[ i -  skip ] );
                    }
                }
            
            i ++;
            }
        
        }
    
    }



ChessPiece deckViewStep( int  inPageSound ) {

    
    int   pointerX;
    int   pointerY;
    int   i;
    int   skip       =  deckViewPageNumber * DECK_VIEW_VIS_SLOTS;
    int   r          =  speedGetStepsPerSecond();
    int   deltaFade  =  ( 20 * 60 ) / r;

    char  slotChanged  =  0;

    
    if( deckViewPageNumber > 0 ) {
        if( buttonIsNewPressed( prevButton ) ) {
            maxigin_playSoundEffect( inPageSound,
                                     256 );
            deckViewPageNumber --;
            deckViewOverSlot = -1;
            unlocksCancelViewer();
            }
        }
    if( skip + DECK_VIEW_VIS_SLOTS < deckViewNumFullSlots ) {
        if( buttonIsNewPressed( nextButton ) ) {
            maxigin_playSoundEffect( inPageSound,
                                     256 );
            deckViewPageNumber ++;
            deckViewOverSlot = -1;
            unlocksCancelViewer();
            }
        }

    if( unlocksIsViewerActive()
        ||
        tipDisplayIsShowing() ) {
        deckViewOverSlot = -1;
        }

    skip = deckViewPageNumber * DECK_VIEW_VIS_SLOTS;

    
    if( maxigin_getActivePointerLocation( &pointerX,
                                          &pointerY ) ) {

        int  oldOverSlot  =  deckViewOverSlot;
        
        deckViewOverSlot = -1;
        
        for( i = 0;
             i < DECK_VIEW_VIS_SLOTS;
             i ++ ) {

            ChessPiece  p;

            if( i + skip >= deckViewNumFullSlots ) {
                break;
                }
        
            p =  deckViewSlots[ i + skip ].piece;

            if( p != noPiece ) {

                if( getPixelOverPieceHitbox( p | CHESS_WHITE,
                                             deckViewSlotPosX[i],
                                             deckViewSlotPosY[i],
                                             pointerX,
                                             pointerY ) ) {

                    deckViewOverSlot = i;
                    deckViewHighlightFade[ i ] = 255;

                    if( oldOverSlot != -1
                        &&
                        deckViewOverSlot != oldOverSlot ) {
                        
                        slotChanged = 1;
                        }
                    break;
                    }
                }
            }
        }
    else {
        /* examine slots with controller */

        static  char  presentMap[  DECK_VIEW_ROWS * DECK_VIEW_COLS ];

        int  pickX  =  -1;
        int  pickY  =  -1;
        
        for( i = 0;
             i < DECK_VIEW_ROWS * DECK_VIEW_COLS;
             i ++ ) {
            
            if( deckViewSlots[ i + skip ].piece != noPiece ) {

                presentMap[ i ] = 1;
                }
            else {
                presentMap[ i ] = 0;
                }
            }

        if( deckViewOverSlot != -1 ) {
            pickY = deckViewOverSlot / DECK_VIEW_COLS;
            pickX = deckViewOverSlot % DECK_VIEW_COLS;
            }

        sparseGridNav( presentMap,
                       DECK_VIEW_COLS,
                       DECK_VIEW_ROWS,
                       &pickX,
                       &pickY );

        if( pickX != -1
            &&
            pickY != -1 ) {

            int  old  =  deckViewOverSlot;
            
            deckViewOverSlot = pickY * DECK_VIEW_COLS + pickX;

            deckViewHighlightFade[ deckViewOverSlot ] = 255;

            if( old != deckViewOverSlot ) {
                if( old != -1 ) {
                    slotChanged = 1;
                    }
                unlocksCancelViewer();
                }
            }
        }
    

    for( i = 0;
         i < DECK_VIEW_VIS_SLOTS;
         i ++ ) {

        if( i + skip >= deckViewNumFullSlots ) {
            break;
            }

        if( i != deckViewOverSlot
            &&
            deckViewHighlightFade[i] > 0 ) {

            int  newHighlight = deckViewHighlightFade[i] - deltaFade;

            if( newHighlight > 0 ) {
                deckViewHighlightFade[i] = (unsigned char)newHighlight;
                }
            else {
                deckViewHighlightFade[i] = 0;
                }
            }
        }
    

    if( slotChanged ) {
        /* return noPiece for one step, to allow piece info panel
           to fade slightly, and so that game will play sound */
        
        return noPiece;
        }
    
    if( deckViewOverSlot != -1 ) {
        return deckViewSlots[ deckViewOverSlot + skip ].piece;
        }
    else {
        
        return noPiece;
        }
    }




#endif
#endif
