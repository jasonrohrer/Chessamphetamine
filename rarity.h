/*
  Include in your C code wherever like so:

      #include "rarity.h"

  Include exactly once, in one .c file, like so, to compile in the
  implementation:

      #define RARITY_IMPLEMENTATION
      #include "rarity.h"

*/

#ifndef RARITY_H_INCLUDED
#define RARITY_H_INCLUDED


/* enum defining all possible rarities
   must be in order from least rare to most rare
   (contraband never occurs)
*/
enum{
    contraband = 0,
    common,
    uncommon,
    rare,
    legendary,
    unorthodox,
    anomalous,
    outlandish,
    ludicrous,
    preposterous,
    unthinkable,
    impossible,
    NUM_RARITIES };

#define  FIRST_RARITY           contraband
#define  FIRST_ROLLABLE_RARITY  common

/* max rarity level before first win */
#define  BASE_MAX_RARITY        legendary

/* max rarity level available after all quests are beaten */
#define  MOST_RARE_RARITY       impossible


void rarityInit( void );


void raritySetSkipList( int         inListSize,
                        ChessPiece  inList[] );


ChessPiece rarityRollPiece( void );


int rarityGet( ChessPiece  inPiece );


void raritySetDrawColor( ChessPiece  inPiece );


void raritySetDrawColorFromRarity( int  inRarity );


int rarityGetLangKey( ChessPiece  inPiece );


/* gets how often a given rarity should occur
   once in X rolls

   -1 means never
*/
int rarityGetOneInCount( int  inRarity );




#endif



#ifdef  RARITY_IMPLEMENTATION

#ifndef RARITY_IMPLEMENTATION_INCLUDED
#define RARITY_IMPLEMENTATION_INCLUDED




#include "memoryRegister.h"
#include "roll.h"
#include "unlocks.h"


static  int  rarityColorMapSprite  =  -1;


/* for definition of PIECE_RARITY_LIST */
#include "pieceSpecs.h"


static  int  pieceRarity[] = {
    MAKE_CHESS_ARRAY( PIECE_RARITY_LIST )
    };

CHECK_CHESS_ARRAY( pieceRarity,
                   PIECE_RARITY_LIST );


static  int          rarityLangKeys          [ NUM_RARITIES ];

static  int          rarityOneInCount        [ NUM_RARITIES ];

static  RollInfo     rarityRolls             [ NUM_RARITIES ];

static  int          rarityPools             [ NUM_RARITIES ];



static  const char  *rarityNames[ NUM_RARITIES ] = { "contraband",
                                                     "common",
                                                     "uncommon",
                                                     "rare",
                                                     "legendary",
                                                     "unorthodox",
                                                     "anomalous",
                                                     "outlandish",
                                                     "ludicrous",
                                                     "preposterous",
                                                     "unthinkable",
                                                     "impossible" };

static  char         rarityDescriptionBuffers[ NUM_RARITIES ][ 32 ];



static void rarityTest( void ) {
    int  i;
    int  counts[ NUM_RARITIES ];
    int  t                        =  100000;

    
    for( i = 0;
         i < NUM_RARITIES;
         i   ++ ) {
        counts[ i ] = 0;
        }
    
    for( i = 0;
         i < t;
         i   ++ ) {

        ChessPiece  p   =  rarityRollPiece();

        counts[ rarityGet( p ) ] ++;
        }

    for( i = 0;
         i < NUM_RARITIES;
         i   ++ ) {

        int  oneIn  =  -1;

        if( counts[ i ] > 0 ) {
            oneIn = t / counts[ i ] + 1;
            }
        
        maxigin_logInt2( maxigin_stringConcat( rarityNames[ i ],
                                               " = " ),
                         counts[ i ],
                         " or 1 in ",
                         oneIn,
                         "\n" );             
        }
    }



void rarityInit( void ) {

    int  i;

    int  tempPoolItems[ NUM_CHESS_PIECES ];

    rarityColorMapSprite = maxigin_initSprite( "rarityColorMap.tga" );

    for( i = FIRST_RARITY;
         i < NUM_RARITIES;
         i ++ ) {
        rarityLangKeys[ i ]  =  maxigin_initTranslationKey( rarityNames[ i ] );
        }

    
    rarityOneInCount[ contraband   ] =   -1;
    rarityOneInCount[ common       ] =    1;
    rarityOneInCount[ uncommon     ] =    4;
    rarityOneInCount[ rare         ] =   15;
    rarityOneInCount[ legendary    ] =   75;
    rarityOneInCount[ unorthodox   ] =   75 ;
    rarityOneInCount[ anomalous    ] =   75 * 2;
    rarityOneInCount[ outlandish   ] =   75 * 3;
    rarityOneInCount[ ludicrous    ] =   75 * 4;
    rarityOneInCount[ preposterous ] =   75 * 5;
    rarityOneInCount[ unthinkable  ] =   75 * 6;
    rarityOneInCount[ impossible   ] =   75 * 7;
    

    for( i = FIRST_ROLLABLE_RARITY;
         i < NUM_RARITIES;
         i ++ ) {

        rollSetup( &( rarityRolls[ i ] ),
                   rarityOneInCount[ i ],
                   1,
                   1 );

        /* special name for these, so saved game breaks if the weights change
           we roll the weight right into the discription, which is checked
           to match at load time */

        /* store this in the static rarityDescriptionBuffers area,
           so it doesn't get overwritten by future stringConcat calls */
        maxigin_stringCopy(
            maxigin_stringConcat3(
                rarityNames[ i ],
                "_roll=",
                maxigin_intToString( rarityOneInCount[ i ] ) ),
            rarityDescriptionBuffers[ i ] );
        
        maxigin_initRegisterStaticMemory(
            &( rarityRolls[ i ] ),
            sizeof( RollInfo ),
            rarityDescriptionBuffers[ i ] );
        }

    for( i = FIRST_ROLLABLE_RARITY;
         i < NUM_RARITIES;
         i ++ ) {

        int  numItems = 0;
        int  p;

        for( p = FIRST_CHESS_PIECE;
             p < NUM_CHESS_PIECES;
             p ++ ) {

            if( pieceRarity[ p ] == i ) {

                tempPoolItems[ numItems ] = p;
                numItems ++;
                }
            }
        
        rarityPools[ i ] = rollPoolSetup( numItems,
                                          tempPoolItems,
                                          1,
                                          1,
                                          rarityNames[ i ] );
        }


    /* suppress unused warning */
    (void) rarityTest;
    }



int rarityGet( ChessPiece  inPiece ) {

    return pieceRarity[ inPiece & CHESS_TYPE_MASK ];
    }



void raritySetDrawColorFromRarity( int  inRarity ) {

    MaxiginColor  c;

    maxigin_getSpritePixel( rarityColorMapSprite,
                            inRarity,
                            0,
                            &c );

    maxigin_drawSetColor( c.comp.red,
                          c.comp.green,
                          c.comp.blue,
                          c.comp.alpha );
    }


void raritySetDrawColor( ChessPiece  inPiece ) {

    raritySetDrawColorFromRarity( rarityGet( inPiece ) );
    }



int rarityGetLangKey( ChessPiece  inPiece ) {

    int  r  =  rarityGet( inPiece );

    return rarityLangKeys[ r ];
    }


int rarityGetOneInCount( int  inRarity ) {
    return rarityOneInCount[ inRarity ];
    }


ChessPiece rarityRollPiece( void ) {

    int  i;

    int  pickedRarity  =  FIRST_ROLLABLE_RARITY;

    /* as they've won additional difficulty tiers, starting with base
       game, unlock more and more rarity tiers */
    
    int  maxRarity     =  BASE_MAX_RARITY + unlocksGetNumTierWins();

    /* start with most rare, see if that hits
       if not, fall through to next, less-rare tier
       
       if we hit nothing, we leave pickedRarity set at FIRST_ROLLABLE_RARITY
       which is the default
    */
    for( i = maxRarity;
         i > FIRST_ROLLABLE_RARITY;
         i -- ) {

        /* skip empty pools */
        if( rollPoolGetSize( rarityPools[ i ] ) > 0
            &&
            roll( &( rarityRolls[i] ) ) ) {
            
            pickedRarity = i;
            break;
            }
        }

    /* now that we have a rarity, roll a piece from that pool */

    return (ChessPiece)( rollItem( rarityPools[ pickedRarity ] ) );
    }



void raritySetSkipList( int         inListSize,
                        ChessPiece  inList[] ) {

    int  r;
    int  i;

    static  int  workingList[ NUM_CHESS_PIECES ];

    for( i = 0;
         i < inListSize;
         i   ++ ) {
        workingList[ i ] = inList[ i ];
        }

    for( r = FIRST_ROLLABLE_RARITY;
         r < NUM_RARITIES;
         r   ++ ) {

        rollPoolSetSkipList( rarityPools[ r ],
                             inListSize,
                             workingList );
        }

    }



#endif

#endif
