/*
  Include in your C code wherever like so:

      #include "moveDiagramWindow.h"

  Include exactly once, in one .c file, like so, to compile in the
  implementation:

      #define MOVE_DIAGRAM_WINDOW_IMPLEMENTATION
      #include "moveDiagramWindow.h"

*/

#ifndef MOVE_DIAGRAM_WINDOW_H_INCLUDED
#define MOVE_DIAGRAM_WINDOW_H_INCLUDED




void moveDiagramWindowInit( int  inCenterX,
                            int  inCenterY );


void moveDiagramWindowSet( ChessPiece  inPiece );


void moveDiagramWindowStep( void );


void moveDiagramWindowDraw( void );


#endif


#ifdef  MOVE_DIAGRAM_WINDOW_IMPLEMENTATION

#ifndef MOVE_DIAGRAM_WINDOW_IMPLEMENTATION_INCLUDED
#define MOVE_DIAGRAM_WINDOW_IMPLEMENTATION_INCLUDED


#include "speed.h"

#include "pieceSpecs.h"

static char doubleDiagrams[] = {
    MAKE_CHESS_ARRAY( DOUBLE_DIAGRAM_LIST )
    };

CHECK_CHESS_ARRAY( doubleDiagrams,
                   DOUBLE_DIAGRAM_LIST );



#define                MOVE_DIAGRAM_WINDOW_PROGRESS_MAX     100
#define                MOVE_DIAGRAM_DIM_MIN                 32
#define                MD_NUM_PADDLES                       4

static  int         mdCenterX;
static  int         mdCenterY;
static  int         mdWindowSprite        =  -1;
static  int         mdShadowSprite        =  -1;
static  int         mdGlintSprite         =  -1;
static  int         mdPaddleSprite        =  -1;
static  int         mdPaddleDoubleSprite  =  -1;

static  int         diagramBoardStrip     =  -1;
static  int         diagramPieceStrip     =  -1;

static  int         mdLivePaddleIndex     =  -1;
static  int         mdNextPaddleIndex     =   0;

static  ChessPiece  mdPaddlePieces   [ MD_NUM_PADDLES ];
static  int         mdPaddleProgress [ MD_NUM_PADDLES ];
static  int         mdPaddleDropDelay[ MD_NUM_PADDLES ];
static  int         mdPaddleXStagger [ MD_NUM_PADDLES ];


void moveDiagramWindowInit( int  inCenterX,
                       int  inCenterY ) {

    int  i;

    
    mdCenterX = inCenterX;
    mdCenterY = inCenterY;

    mdWindowSprite     = maxigin_initSprite( "moveDiagramWindow.tga" );
    mdShadowSprite     = maxigin_initSprite( "moveDiagramWindowShadow.tga" );
    mdGlintSprite      = maxigin_initSprite( "moveDiagramWindowGlint.tga" );
    mdPaddleSprite     = maxigin_initSprite( "moveDiagramWindowPaddle.tga" );
    mdPaddleDoubleSprite
        = maxigin_initSprite( "moveDiagramWindowDoublePaddle.tga" );

    diagramBoardStrip = maxigin_initSpriteStrip( "moveDiagrams_boards.tga",
                                                 27 );

    
    diagramPieceStrip = maxigin_initSpriteStrip( "moveDiagrams_pieces.tga",
                                                 27 );


    /* hazy, faded black shadow  top-to-bottom */
    maxigin_initMakeDropShadowSprite(
        mdPaddleSprite,
        3,
        2,
        255,
        255,
        100,
        0,
        100,
        0 );

    for( i = 0;
         i < MD_NUM_PADDLES;
         i   ++ ) {

        mdPaddleProgress[ i ] = 0;
        mdPaddlePieces  [ i ] = noPiece;
        }

    mdPaddleXStagger[ 0 ] = 0;
    mdPaddleXStagger[ 1 ] = 8;
    mdPaddleXStagger[ 2 ] = 0;
    mdPaddleXStagger[ 3 ] = -8;
    
    REGISTER_ARRAY_MEM( mdPaddleProgress );
    REGISTER_ARRAY_MEM( mdPaddlePieces );
    REGISTER_ARRAY_MEM( mdPaddleDropDelay );

    REGISTER_VAL_MEM( mdLivePaddleIndex );
    REGISTER_VAL_MEM( mdNextPaddleIndex );
    }



void moveDiagramWindowSet( ChessPiece  inNewPiece ) {

    ChessPiece  t  =  inNewPiece & CHESS_TYPE_MASK;
    int         i;

    
    if( t == noPiece ) {

        mdLivePaddleIndex = -1;
        
        return;
        }


    if( t == mdPaddlePieces[ mdLivePaddleIndex ] ) {
        return;
        }


    for( i = 0;
         i < MD_NUM_PADDLES;
         i   ++ ) {

        if( t == mdPaddlePieces[ i ]
            &&
            mdPaddleProgress[ i ] > 0 ) {

            /* an existing paddle that's not all the way down yet, but it
               matches, bring it back up */

            mdLivePaddleIndex = i;
            mdNextPaddleIndex = mdLivePaddleIndex + 1;

            /* set to full delay now
               essentialy, we commit to this paddle moving all the way up */
            mdPaddleDropDelay[ i ] = MOVE_DIAGRAM_WINDOW_PROGRESS_MAX;
            

            if( mdNextPaddleIndex >= MD_NUM_PADDLES ) {
                mdNextPaddleIndex = 0;
                }
            return;
            }
        }

    mdLivePaddleIndex = mdNextPaddleIndex;
    mdPaddlePieces[ mdNextPaddleIndex ] = t;

    /* set to full delay now
       essentialy, we commit to this paddle moving all the way up */
    mdPaddleDropDelay[ mdLivePaddleIndex ] = MOVE_DIAGRAM_WINDOW_PROGRESS_MAX;
    
    mdNextPaddleIndex ++;

    if( mdNextPaddleIndex >= MD_NUM_PADDLES ) {
        mdNextPaddleIndex = 0;
        }
    }



static char stepPaddleUp( int  inIndex,
                          int  inProgRate ) {

    int  i         =  inIndex;
    int  progRate  =  inProgRate;
    
    if( mdPaddleProgress[ i ] < MOVE_DIAGRAM_WINDOW_PROGRESS_MAX ) {

        mdPaddleProgress[ i ] += progRate;

        if( mdPaddleProgress[ i ] >= MOVE_DIAGRAM_WINDOW_PROGRESS_MAX ) {
            mdPaddleProgress[ i ] = MOVE_DIAGRAM_WINDOW_PROGRESS_MAX;
            }

        return 1;
        }

    /* already up */
    return 0;
    }
    


void moveDiagramWindowStep( void ) {

    int  r         =  speedGetStepsPerSecond();
    int  i;
    int  progRate  =  r * 25 / 60;

    for( i = 0;
         i < MD_NUM_PADDLES;
         i   ++ ) {

        if( i == mdLivePaddleIndex ) {

            stepPaddleUp( i,
                          progRate );
            
            }
        else if( mdPaddleDropDelay[ i ] > 0 ) {
            if( mdLivePaddleIndex == -1 ) {
                /* no paddle live, leave last one up there for a bit
                   to avoid bouncing */

                /* keep moving it all the way up, to avoid stutter,
                   and only after it's up, start counting the drop
                   delay */
                if( ! stepPaddleUp( i,
                                    progRate ) ) {

                    /* done moving up */

                    mdPaddleDropDelay[ i ] -= progRate;

                    if( mdPaddleDropDelay[ i ] <= 0 ) {
                        mdPaddleDropDelay[ i ] = 0;
                        }
                    }
                }
            else {
                /* some other paddle live
                   bring this one down NOW (because it could be in front
                   of the paddle that we want to see) */
                
                mdPaddleDropDelay[ i ] = 0;
                }
            }
        else if( mdPaddleProgress[ i ] > 0 ) {
            
            mdPaddleProgress[ i ] -= progRate;

            if( mdPaddleProgress[ i ] <= 0 ) {
                mdPaddleProgress[ i ] = 0;
                }
            }
        
        }
    
    }



void moveDiagramWindowDraw( void ) {

    
    int  i;
    
    maxigin_drawResetColor();
    
    maxigin_drawSprite( mdWindowSprite,
                        mdCenterX,
                        mdCenterY );

    maxigin_drawPushClipRectangle( mdCenterX - 33,
                                   mdCenterX + 35,
                                   mdCenterY - 16,
                                   mdCenterY + 11 );

    for( i = 0;
         i < MD_NUM_PADDLES;
         i   ++ ) {

        if( mdPaddleProgress[ i ] > 0 ) {
            
            int  yRollOffset  =
                mdPaddleProgress[ i ] * 35 / MOVE_DIAGRAM_WINDOW_PROGRESS_MAX;

            int  paddleYPos  =  mdCenterY - yRollOffset + 32;
            int  xStagger    =  0;
            
            maxigin_drawResetColor();

            if( doubleDiagrams[ mdPaddlePieces[ i ] ] ) {

                /* double paddle, centered */
                maxigin_drawSprite( mdPaddleDoubleSprite,
                                    mdCenterX + 1,
                                    paddleYPos );

                xStagger = 0;
                }
            else {

                /* single paddle, stagger left and right a bit */

                xStagger = mdPaddleXStagger[ i ];
                
                maxigin_drawSprite( mdPaddleSprite,
                                    mdCenterX + 1 + xStagger,
                                    paddleYPos );
                }


            if( maxigin_getNumSpritesInStrip( diagramBoardStrip ) >
                mdPaddlePieces[ i ] ) {

                maxigin_drawResetColor();
                
                maxigin_drawSprite( maxigin_getSpriteFromStrip(
                                        diagramBoardStrip,
                                        mdPaddlePieces[ i ] ),
                                    mdCenterX + xStagger,
                                    paddleYPos );
                }

            if( maxigin_getNumSpritesInStrip( diagramPieceStrip ) >
                mdPaddlePieces[ i ] ) {

                maxigin_drawSetColor( 255,
                                      255, 
                                      255,
                                      255 );

                maxigin_drawSprite( maxigin_getSpriteFromStrip(
                                        diagramPieceStrip,
                                        mdPaddlePieces[ i ] ),
                                    mdCenterX + xStagger,
                                    paddleYPos );
                }
            }
        }

    
    
    maxigin_drawSprite( mdShadowSprite,
                        mdCenterX + 1,
                        mdCenterY - 2 );

    maxigin_drawSprite( mdGlintSprite,
                        mdCenterX + 34,
                        mdCenterY - 14 );

    maxigin_drawPopClipRectangle();
    }



#endif

#endif
