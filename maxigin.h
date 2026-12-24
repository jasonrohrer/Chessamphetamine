#include "mingin.h"

/*
  Maxigin: a maximally portable, 100% pure C89, platform-independent,
           single-player video game engine with only one dependency (mingin.h)

           by Jason Rohrer

  This work is not copyrighted.  I place it into the public domain.


  ===================================================
  Table of Contents                    [jumpContents]
  ===================================================

  Jump to a section by searching for the corresponding [keyString]

  -- How to compile                    [jumpCompile]

  -- Static settings                   [jumpSettings]

  -- Why Maxigin?                      [jumpWhy]

  -- How to make a Maxigin game        [jumpGame]

  -- What Maxigin provides             [jumpMaxigin]

  -- Maxigin internal code             [jumpInternal]

*/



/*
  ==================================================
  How to compile                       [jumpCompile]
  ==================================================

  Include in your C code wherever like so:

  #include "maxigin.h"

  Include exactly once, in one .c file, like so, to compile in the
  implementation:

      #define   MINGIN_IMPLEMENTATION

      #define   MAXIGIN_IMPLEMENTATION

      #include  "maxigin.h"

  Maxigin implements the four functions needed by a Mingin game
  (see mingin.h), so your game shouldn't implement these directly.

  You can still include mingin.h in your code and use the provided functions
  directly (see [jumpMingin] in mingin.h for a list of functions).

*/



#ifndef  MAXIGIN_H_INCLUDED
#define  MAXIGIN_H_INCLUDED



/*
  ===================================================
  Static settings                      [jumpSettings]
  ===================================================

  The following compile-time settings can be changed for each game that
  is built against Maxigin.

  If these are defined in your C file before #include "maxigin.h"
  your settings will be used instead.

  Each setting is tagged below with   [jumpSettings]
*/



/*
  The game image's native width and height.  This is the ideal size for
  the game's pixel content.

  To set the native pixel size to 1280x720, do this:

      #define  MAXIGIN_GAME_NATIVE_W  1280
      #define  MAXIGIN_GAME_NATIVE_H  720

  [jumpSettings]
*/
#ifndef  MAXIGIN_GAME_NATIVE_W
#define  MAXIGIN_GAME_NATIVE_W  640
#endif

#ifndef  MAXIGIN_GAME_NATIVE_H
#define  MAXIGIN_GAME_NATIVE_H  480
#endif



/*
  Enable the game recording and playback infrastructure, which requires a
  bigger static memory footprint.

  To disable recording, do this:

      #define  MAXIGIN_ENABLE_RECORDING  0

  [jumpSettings]
*/
#ifndef  MAXIGIN_ENABLE_RECORDING
#define  MAXIGIN_ENABLE_RECORDING  1
#endif



/*
  If recording is enabled, what is the maximum total size of the
  static memory that the game will register with:

      maxigin_initRegisterStaticMemory

  Maxigin will actually use 2x this amount of static memory internally as
  part of its incremental diff recording process.

  This static memory is ONLY compiled into the program if
  MAXIGIN_ENABLE_RECORDING is set to 1 (which is the default).

  If the game registers MORE than this amount, recording will be disabled.

  To set the max static size to 256, do this:

      #define  MAXIGIN_RECORDING_STATIC_MEMORY_MAX_BYTES   256

  [jumpSettings]
*/
#ifndef  MAXIGIN_RECORDING_STATIC_MEMORY_MAX_BYTES
#define  MAXIGIN_RECORDING_STATIC_MEMORY_MAX_BYTES  4096
#endif



/*
  How many unique sprites are supported?

  To make room for 256 sprites, do this:

      #define  MAXIGIN_MAX_NUM_SPRITES  256

  [jumpSettings]
*/
#ifndef  MAXIGIN_MAX_NUM_SPRITES
#define  MAXIGIN_MAX_NUM_SPRITES  2048
#endif



/*
  How many unique sprite strips are supported?

  Note that for each loaded sprite strip, the strip is split
  up internally, and each sprite from the strip consumes one of the sprite
  slots counting toward MAXIGIN_MAX_NUM_SPRITES

  To make room for 256 sprite strips, do this:

      #define  MAXIGIN_MAX_NUM_SPRITE_STRIPS  256

  [jumpSettings]
*/
#ifndef  MAXIGIN_MAX_NUM_SPRITE_STRIPS
#define  MAXIGIN_MAX_NUM_SPRITE_STRIPS  64
#endif



/*
  How many drop shadow sprites can be added per sprite?

  To make room for 8 drop shadows per sprite, do this:

      #define  MAXIGIN_MAX_NUM_DROP_SHADOWS  8

  [jumpSettings]
*/
#ifndef  MAXIGIN_MAX_NUM_DROP_SHADOWS
#define  MAXIGIN_MAX_NUM_DROP_SHADOWS  4
#endif



/*
  Sprites are loaded into a statically allocated memory buffer.

  To allocate room for 100 16x16 RGBA sprites, do this:

      #define  MAXIGIN_MAX_TOTAL_SPRITE_BYTES  102400

  [jumpSettings]
*/
#ifndef  MAXIGIN_MAX_TOTAL_SPRITE_BYTES
#define  MAXIGIN_MAX_TOTAL_SPRITE_BYTES  12000000
#endif



/*
  How many unique sound effects are supported?

  To make room for 64 sprites, do this:

      #define  MAXIGIN_MAX_NUM_SOUND_EFFECTS  64

  [jumpSettings]
*/
#ifndef  MAXIGIN_MAX_NUM_SOUND_EFFECTS
#define  MAXIGIN_MAX_NUM_SOUND_EFFECTS  30
#endif



/*
  Sound effects are loaded into a statically allocated memory buffer.

  The default size has room for ten 5-second sound effects at 44100 Hz
  with 16 bit stereo samples.

  To allocate room for twenty 5-second sound effects at 44100 Hz
  with 16 bit stereo samples, do this:

      #define  MAXIGIN_MAX_TOTAL_SOUND_BYTES  17640000

  [jumpSettings]
*/
#ifndef  MAXIGIN_MAX_TOTAL_SOUND_BYTES
#define  MAXIGIN_MAX_TOTAL_SOUND_BYTES  9820000
#endif



/*
  Immediate mode GUI elements add themselves as draw components (lines, sprites,
  rects, etc.) into a MaxiginGUI structure that has a static amount space in
  it for draw components.

  Note different MaxiginGUI structures can be used to split up the GUI,
  so this setting defines the maximum number of draw components in a single
  MaxiginGUI instance.

  The default size has room for 64 draw components per MaxiginGUI instance.

  To make room for 1024 draw components per MaxiginGUI instance, do this:

      #define  MAXIGIN_MAX_TOTAL_GUI_DRAW_COMPONENTS  1024

  [jumpSettings]
*/
#ifndef  MAXIGIN_MAX_TOTAL_GUI_DRAW_COMPONENTS
#define  MAXIGIN_MAX_TOTAL_GUI_DRAW_COMPONENTS  64
#endif



/*
  How many unique fonts are supported?

  To make room for 10 fonts, do this:

      #define  MAXIGIN_MAX_NUM_FONTS  10

  [jumpSettings]
*/
#ifndef  MAXIGIN_MAX_NUM_FONTS
#define  MAXIGIN_MAX_NUM_FONTS  6
#endif



/*
  How many total characters in all fonts, combined, are supported?

  To make room for 10000 characters across all fonts, do this:

      #define MAXIGIN_MAX_TOTAL_FONT_CHARACTERS  10000
      
  [jumpSettings]
*/    
#ifndef  MAXIGIN_MAX_TOTAL_FONT_CHARACTERS
#define  MAXIGIN_MAX_TOTAL_FONT_CHARACTERS  5000
#endif



/*
  Maximum sprite tile height (including transparent areas) in pixels
  for any font.

  This value is used to allocate the kerning tables for fonts.

  To set maximum font height to 64, do this:

      #define MAXIGIN_MAX_FONT_SPRITE_HEIGHT  64
      
  [jumpSettings]
*/    
#ifndef  MAXIGIN_MAX_FONT_SPRITE_HEIGHT
#define  MAXIGIN_MAX_FONT_SPRITE_HEIGHT  32
#endif



/*
  How many language translation key strings are supported?

  To make room for 20 translation keys, do this:

      #define  MAXIGIN_MAX_NUM_TRANSLATION_KEYS  20

  [jumpSettings]
*/
#ifndef  MAXIGIN_MAX_NUM_TRANSLATION_KEYS
#define  MAXIGIN_MAX_NUM_TRANSLATION_KEYS  256
#endif



/*
  How many total translation string bytes are supported?

  To make room for 2048 translation string bytes, do this:

      #define  MAXIGIN_MAX_TOTAL_TRANSLATION_STRING_BYTES  2048

  [jumpSettings]
*/
#ifndef  MAXIGIN_MAX_TOTAL_TRANSLATION_STRING_BYTES
#define  MAXIGIN_MAX_TOTAL_TRANSLATION_STRING_BYTES  12000
#endif



/*
  How many languages are supported?

  To make room for 20 languages, do this:

      #define  MAXIGIN_MAX_NUM_LANGUAGES  20

  [jumpSettings]
*/
#ifndef  MAXIGIN_MAX_NUM_LANGUAGES
#define  MAXIGIN_MAX_NUM_LANGUAGES  16
#endif



/*
  How many language fonts are supported?

  Note that these are still included in MAXIGIN_MAX_NUM_FONTS above.

  To make room for 20 language fonts, do this:

      #define  MAXIGIN_MAX_NUM_LANGUAGE_FONTS  20 

  [jumpSettings]
*/
#ifndef  MAXIGIN_MAX_NUM_LANGUAGE_FONTS
#define  MAXIGIN_MAX_NUM_LANGUAGE_FONTS  3
#endif



/*
  How big is the stack of drawing clipping rectangles?

  To make room for 20 clipping rectangles, do this:

      #define  MAXIGIN_MAX_NUM_CLIPPING_RECTANGLES  20 

  [jumpSettings]
*/
#ifndef  MAXIGIN_MAX_NUM_CLIPPING_RECTANGLES
#define  MAXIGIN_MAX_NUM_CLIPPING_RECTANGLES  5
#endif



/*
  How many button hints can be added before a final call to
  maxigin_drawAllAddedButtonHints() to draw them?

  To make room for 20 added hints, do this:

      #define  MAXIGIN_MAX_NUM_ADDED_HINTS  20 

  [jumpSettings]
*/
#ifndef  MAXIGIN_MAX_NUM_ADDED_HINTS
#define  MAXIGIN_MAX_NUM_ADDED_HINTS  30
#endif



/*
  ==============================================
  Why Maxigin?                         [jumpWhy]
  ==============================================
  
  Maxigin is a single C89 include file that provides platform-independent
  infrastructure and common utility functions for games built on top
  of the Mingin platform.

  I'm making multiple games on top of mingin, and this header file collects
  all of that common code.

  Why not just make all this part of mingin.h?  Because I don't want
  to force you to use it.  If you want to use mingin.h for cross-platform
  portability only, and do things your own way otherwise, you're free to do that.

  My goal is to make this code ridiculously portable:  100% C89, with absolutely
  no includes or dependences, beyond mingin.h

  For maxium portability, along with being strict C89, this code plays by
  the following rules:

  --No includes at all, beyond mingin.h, which itself makes no includes,
    except for platform-specific system includes.

  --Since there are no includes, Maxigin obeys the following constraints:

    --None of the C Standard Library functions or macros are used, not even the
      "freestanding" subset.  Maxigin never calls malloc, free, fopen, printf,
      assert, etc., and it doesn't expect uint64_t to exist.
      If you want to use these in your game, you're free to do so,
      but Maxigin doesn't force your game to depend on these.

    --No dynamic memory allocation.

    --No explicit filesystem access (mingin functions are used for bulk data
      access, logging, persistent data storage, and so on).

  --No floating point types or math operations.

  --No assumptions about the size of int or long or short, beyond
    the minimum sizes required by C89.

  --No platform-dependent code surrounded by #ifdefs.  The same code compiles
    and runs on every platform.

  --No program entry point (beyond whatever entry point is provided by
    the platform-specific code in mingin.h)

  --Some functionality MAY depend on char and unsigned char being exactly
    8 bits long (like conversion of a byte array to ASCII Hex, which will
    generate two hex characters per byte), but other functionality makes
    no explicit assumptions about the size of char, beyond the C89 requirement
    that it's at least 8 bits.  Operation should stil be safe on platforms
    with larger chars.
    
*/




/*
  ===============================================
  How to make a Maxigin game           [jumpGame]
  ===============================================
  
  The game itself must implement these three functions:

      void maxiginGame_init();
      
      void maxiginGame_step();

      void maxiginGame_getNativePixels( unsigned char *inRGBBuffer );
  
  Each function is tagged below with   [jumpGameRequired]
  
  These are called by the engine, and the engine is in charge
  of doing any necessary image scaling to meet the needs of the mingin platform.

  Only maxiginGame_init and maxiginGame_step are guaranteed to be called.

  maxiginGame_getNativePixels might not be called on every platform
  (for example, in a headless test mode).

  maxiginGame_init is guaranteed to be called exactly once, befor any other
  maxiginGame_ function is called.
  
  maxiginGame_step is guaranteed to be called at least once, before
  any calls to maxiginGame_getNativePixels.

  maxiginGame_step will also generally be called one final time, with
  the inFinalStep flag set, right before the game quits.
  
  Beyond that, the order and frequency of these function calls are not
  guaranteed.  For example, during recorded game playback mode, many calls
  to maxiginGame_getNativePixels might be called with no calls to
  maxiginGame_step in between.
  
  The only guarantee is that these functions will never be called concurrently.
*/



/*
  Initialize the game.

  This is called exactly once before any other maxiginGame_ calls are made.

  ****
  This is the ONLY maxiginGame_ function where "maxigin_init" functions can
  be called.
  ****

  ****
  Do not call maxigin-provided "maxigin_draw" functions from this function.
  ****
  
  ****
  All general-purpose maxigin_ functions CAN be called from this function.
  ****
  
  ****
  All mingin_ functions provided by mingin.h CAN be called from this function.
  ****

  [jumpGameRequired]
*/
void maxiginGame_init( void );
  


/*
  Steps to the next time frame of the game.
  
  Note that beyond maxiginGame_init, this is the ONLY function of a game
  that Maxigin must actually call, so all game logic must be executed by
  this function.
  
  The game must not depend on being asked for pixels to advance things.

  The rate at which maxiginGame_step is called can be found by calling

      mingin_getStepsPerSecond()

  ****
  Do not call maxigin-provided "maxigin_init" functions from this function.
  ****
  
  ****
  Do not call maxigin-provided "maxigin_draw" functions from this function.
  ****
  
  ****
  All general-purpose maxigin_ functions CAN be called from this function.
  ****
  
  ****
  All mingin_ functions provided by mingin.h CAN be called from this function.
  ****

  Will be called at least once, after maxiginGame_init and before any
  calls to maxiginGame_getNativePixels.

  Parameters:

      inFinalStep    0  for a normal step
                     1  for the final step before the game quits
  
  [jumpGameRequired]
*/
void maxiginGame_step( char  inFinalStep );



/*
  Get the next game-native-size image full pixels
  Each R, G, and B color component is 8 bytes, interleaved in
  RGBRGBRGB... in row-major order, starting from the top left corner
  of the screen and going left-to-right and top-to-bottom, with
  
      MAXIGIN_GAME_NATIVE_H * MAXIGIN_GAME_NATIVE_W
      
  total pixels.

  ****
  This is the ONLY maxiginGame_ function where "maxigin_draw" functions can
  be called.
  ****
  
  ****
  Do not call maxigin-provided "maxigin_" functions from this function.
  ****
  
  ****
  Do not call mingin-provided "mingin_" functions from this function.
  ****
  
  Will not necessarily be called.

  If called, it will be called after one call to maxiginGame_init() and
  at least one call to maxiginGame_step()

  Parameters:

      inRGBBuffer   buffer of pixel byte values in RGBRGB... row-major
                    order starting at top left corner
                    
  [jumpGameRequired]
*/
void maxiginGame_getNativePixels( unsigned char  *inRGBBuffer );





/*
  ==================================================
  What Maxigin provides                [jumpMaxigin]
  ==================================================
  
  Maxigin provides three sets of functions.

  
  The first set of init functions can ONLY be called from inside maxiginGame_init

  Each init function is tagged with   [jumpMaxiginInit]

  
  The second set of draw functions can ONLY be called from inside
  maxiginGame_getNativePixels

  Each init function is tagged with   [jumpMaxiginDraw]

  
  The third set of general functions can be called from either
  maxiginGame_init or maxiginGame_step.

  Each general function is tagged with  [jumpMaxiginGeneral]

  
  ****
  Calling these functions from the wrong function might result in unexpected
  (though safe) behavior, and will result in an error message being written
  to the log.
  ****
*/



/*
  Enables CRT-style visual effects overlay for pixels in the game.

  Off by default.
  
  [jumpMaxiginInit]
*/
void maxigin_initEnableCRTOverlay( void );



/*
  Registers an area of static memory to be managed by Maxigin's hot-reloading
  system.

  Parameters:

      inPointer       the start of the static memory area.
  
      inNumBytes      the length of the memory area.

      inDescription   a unique descriptor string
  
  [jumpMaxiginInit]
*/
void maxigin_initRegisterStaticMemory( void        *inPointer,
                                       int          inNumBytes,
                                       const char  *inDescription );



/*
  During init, after registering all static memory of interest with
  maxigin_initRegisterStaticMemory, call this to potentially restore
  the contents of those memory locations from the last run.

  If the registered descriptions and sizes have changed since last run
  (due to a code change), this call has no effect.

  Returns:

      1    on successeful load, or mismatch/stale load that left static
           memory untouched

      0    on a partial load from a corrupted save file where static
           memory is left in an inconsisten state.

  [jumpMaxiginInit]
*/
char maxigin_initRestoreStaticMemoryFromLastRun( void );







/*
  Loads a TGA-formatted sprite from the platform's bulk data store.

  Sprites must be in RGBA 32-bit uncompressed TGA format.

  Parameters:

      inBulkResourceName   the name of the bulk data resource to load the sprite
                           from

  Returns:

      sprite handle   on load success

      -1              on failure;

  [jumpMaxiginInit]      
*/
int maxigin_initSprite( const char  *inBulkResourceName );



/*
  Generates a blurred additive glow sprite for a given sprite.

  Each sprite can have one glow sprite, so subsequent calls to this
  function for a given sprite will replace its glow.

  Calls to maxigin_drawSprite for the sprite handle will draw the main
  sprite and additively blend in the glow sprite on top.
  
  Parameters:

      inSpriteHandle     the sprite to add a glow to
      
      inBlurRadius       the blur radius for the glow, in pixels

      inBlurIterations   the number of iterations of the blur to apply

  [jumpMaxiginInit]  
*/
void maxigin_initMakeGlowSprite( int  inSpriteHandle,
                                 int  inBlurRadius,
                                 int  inBlurIterations );



/*
  Generates a blurred drop-shadow sprite for a given sprite.

  Each sprite can have multiple drop shadows, up to
  
      MAXIGIN_MAX_NUM_DROP_SHADOWS
      
  per sprite.  Additional calls to this function for a given sprite will
  add more shadows, up to this limit.

  Calls to maxigin_drawSprite for the sprite handle will draw the drop shadow
  sprite and draw the main sprite on top.

  Alpha values for the drop shadow will be ramped smoothly from bottom
  to top values across the non-transparent pixels of the blurred shadow.
  
  Parameters:

      inSpriteHandle     the sprite to add a shadow to
      
      inBlurRadius       the blur radius for the shadow, in pixels

      inBlurIterations   the number of iterations of the blur to apply

      inBottomAlpha      the alpha value of the bottom of the drop shadow

      inTopAlpha         the alpha value of the top of the drop shadow

      inBottomPercent    the percentage of the full height of the sprite
                         where the bottom of the bottom-to-top alpha
                         ramp starts.  Below this point, the alpha value
                         is clamped to inBottomAlpha.
                            100  means at the very bottom of the sprite
                             50  means in the middle of the sprite
                              0  means at the very top of the sprite

      inTopPercent       the percentage of the full height of the sprite
                         where the top of the bottom-to-top alpha
                         ramp starts.  Above this point, the alpha value
                         is clamped to inTopAlpha.
                              0  means at the very top of the sprite
                             50  means in the middle of the sprite
                            100  means at the very bottom of the sprite

      inDarkness         a darkness value applied to the
                         shadow's alpha value after blurring, where
                            0   leaves the darkess untouched
                            100 doubles the darnkess
                            200 triples the darnkess
                           -100 cuts the darkness in half
                           -200 cuts the darkness down to 1/3

      inGrayValue        the gray value of the shadow.
                           0    for black
                           255  for white

  [jumpMaxiginInit]  
*/
void maxigin_initMakeDropShadowSprite( int            inSpriteHandle,
                                       int            inBlurRadius,
                                       int            inBlurIterations,
                                       unsigned char  inBottomAlpha,
                                       unsigned char  inTopAlpha,
                                       unsigned char  inBottomPercent,
                                       unsigned char  inTopPercent,
                                       int            inDarkness,
                                       unsigned char  inGrayValue );



/*
  Loads a TGA-formatted sprite strip from the platform's bulk data store.

  Sprites must be in RGBA 32-bit uncompressed TGA format, in a
  vertically oriented strip.

  Parameters:

      inBulkResourceName   the name of the bulk data resource to load the sprite
                           strip from

      inHeightPerSprite    the height in pixels of each sprite in the strip.
                           The strip total height must be an integer multiple
                           of this number.
  Returns:

      sprite strip handle   on load success

      -1                    on failure;

  [jumpMaxiginInit]      
*/
int maxigin_initSpriteStrip( const char  *inBulkResourceName,
                             int          inHeightPerSprite );



/*
  Same as maxigin_initMakeGlowSprite, but for all sprites in a sprite strip.
  
  Parameters:

      inSpriteStripHandle   the sprite strip to add a glow to
      
      inBlurRadius          the blur radius for the glow, in pixels

      inBlurIterations      the number of iterations of the blur to apply

  [jumpMaxiginInit]  
*/
void maxigin_initMakeGlowSpriteStrip( int  inSpriteStripHandle,
                                      int  inBlurRadius,
                                      int  inBlurIterations );



/*
  Same as maxigin_initMakeDropShadowSprite, but for all sprites in a sprite
  strip.
  
  Parameters:

      inSpriteStripHandle   the sprite strip to add a drop shadows to

      inBlurRadius       the blur radius for the shadow, in pixels

      inBlurIterations   the number of iterations of the blur to apply

      inBottomAlpha      the alpha value of the bottom of the drop shadow

      inTopAlpha         the alpha value of the top of the drop shadow

      inBottomPercent    the percentage of the full height of the sprite
                         where the bottom of the bottom-to-top alpha
                         ramp starts.  Below this point, the alpha value
                         is clamped to inBottomAlpha.
                            100  means at the very bottom of the sprite
                             50  means in the middle of the sprite
                              0  means at the very top of the sprite

      inTopPercent       the percentage of the full height of the sprite
                         where the top of the bottom-to-top alpha
                         ramp starts.  Above this point, the alpha value
                         is clamped to inTopAlpha.
                              0  means at the very top of the sprite
                             50  means in the middle of the sprite
                            100  means at the very bottom of the sprite
      
      inDarkness         a darkness value applied to the
                         shadow's alpha value after blurring, where
                            0   leaves the darkess untouched
                            100 doubles the darnkess
                            200 triples the darnkess
                           -100 cuts the darkness in half
                           -200 cuts the darkness down to 1/3
                           
      inGrayValue        the gray value of the shadow.
                           0    for black
                           255  for white
                           
  [jumpMaxiginInit]  
*/
void maxigin_initMakeDropShadowSpriteStrip( int            inSpriteStripHandle,
                                            int            inBlurRadius,
                                            int            inBlurIterations,
                                            unsigned char  inBottomAlpha,
                                            unsigned char  inTopAlpha,
                                            unsigned char  inBottomPercent,
                                            unsigned char  inTopPercent,
                                            int            inDarkness,
                                            unsigned char  inGrayValue );




/*
  Sets glow parameters for internally-loaded language fonts.

  Defaults to (0, 0), which disables glow.
  
  Parameters:

      inBlurRadius          the blur radius for the glow, in pixels

      inBlurIterations      the number of iterations of the blur to apply

  [jumpMaxiginInit]  
*/
void maxigin_initSetLanguageFontGlow( int  inBlurRadius,
                                      int  inBlurIterations );



/*
  Initializes a UTF-8 font.

  The idea here is that translators will supply their font in a sprite strip
  along with a text file containing a list of single-code-point UTF-8 characters
  corresponding to each sprite in the strip.

  Parameters:
  
      inSpriteStripHandle       the sprite strip containing all the font sprites

      inMapBulkResourceName   the bulk resource name of text data containing
                              an ordered sequence of UTF-8 single code points
                              corresponding to each sprite in the sprite
                              strip.
                              These UTF-8 code points are separated by ASCII
                              whitespace characters ( 0x20, 0x0A, 0x0D, 0x09)
                              (space, newline, carriage return, tab) in the text
                              data.

      inCharSpacing           the space to insert between characters in the font
                              when drawing, in pixels.
                              If 0, characters will be drawn butted against
                              each other.

      inSpaceWidth            the width of any space characters (0x20) that occur
                              in strings rendered with this font.  Also applies
                              to any sprites in the strip that have no
                              non-transparent pixels.

      inFixedWidth            0       for variable-width characters
                              n > 0   to force all characters to be n pixels
                                      wide (with inSpacing added in between)
                                      
      inLineSpacing           the distance between the vertical center points
                              of two consecutive lines
                              
  Returns:

      font handle   on success

      -1            on failure

  [jumpMaxiginInit]      
*/
int maxigin_initFont( int          inSpriteStripHandle,
                      const char  *inMapBulkResourceName,
                      int          inCharSpacing,
                      int          inSpaceWidth,
                      int          inFixedWidth,
                      int          inLineSpacing );


/*
  Registers a translation key string from in language translation files.
  After registration, the phrase key can be used in calls to
  maxigin_drawLangText().

  Parameters:

    inPhraseKeyString   a \0-terminated phrase key string that occurs in the
                        language bulk data resources.  At most 32
                        bytes long including \0 termination.

  Returns:

    phraseKey   on success

    -1          on failure

  [jumpMaxiginInit]      
*/
int maxigin_initTranslationKey( const char  *inPhraseKeyString );



/*
  Registers hint sprites to be used by Maxigin when drawing user
  input control hints.

  The following MinginButtons should have sprites assigned:

  --All  MGN_BUTTON      buttons, for various controller and mouse button sprites

  --The  MGN_ANY_KEY     button symbol, for a blank key cap sprite which
                         Maxigin will auto-fill in with various key
                         symbols using a font.

  For non-single-symbol keys, like Space and Enter and Escape, Maxigin
  will spell these out as words with a font if no sprite is provided.
  
  Additional sprites can be provided for other specific keys as-needed,
  to override this spelling-out-with-words fallback behavior.

  
  Parameters:

      inSpriteStripHandle   a handle to a strip of button/key sprites

      inMapping             an array of MinginButton values, ending with
                            MGN_MAP_END, corresponding to each sprite
                            in the provided strip.

  [jumpMaxiginInit]
*/
void maxigin_initKeyAndButtonHintSprites( int           inSpriteStripHandle,
                                          MinginButton  inMapping[] );



/*
  Sets TGA-formatted sprites to customize maxigin_guiSlider appearance,
  for dyamically-sized sliders.

  All parameters are names of TGA resource name in platform's bulk data
  store.

  Parameters:
  
      inLeftEndEmptySpriteResource        left end of slider bar when empty.
                                          center of sprite will be drawn
                                          at left extent of slider.
      
      inLeftEndFullSpriteResource         left end of slider bar when full.
                                          center of sprite will be drawn
                                          at left extent of slider
      
      inRightEndEmptySpriteResource       right end of slider bar when empty.
                                          center of sprite will be drawn
                                          at right extent of slider
      
      inRightEndFullSpriteResource        right end of slider bar when full.
                                          center of sprite will be drawn
                                          at right extent of slider
      
      inMiddleBarEmptySpriteResource      section of slider
                                          bar middle when empty
                                          
      inMiddleBarFullSpriteResource       section of slider
                                          bar middle when full
                                          
      inMiddleSliverEmptySpriteResource   single pixel wide sliver of slider
                                          bar middle when empty.
                                          used to pad out slider bar when
                                          slider width is not an even multiple
                                          of inMiddleBar sprites.
                                          
      inMiddleSliverFullSpriteResource    single pixel wide sliver of slider
                                          bar middle when full.
                                          used to pad out slider bar when
                                          slider width is not an even multiple
                                          of inMiddleBar sprites.
                                          
      inThumbSpriteResource               slider thumb (part that moves)
      
      inThumbHotSpriteResource            slider thumb when mouse hovering

      inThumbActiveSpriteResource         slider thumb when clicked/active

      inLoopStartSpriteResource           slider loop start marker

      inLoopEndSpriteResource             slider loop end marker

  [jumpMaxiginInit]      
*/ 
void maxigin_initSliderSprites( const char  *inLeftEndEmptySpriteResource,
                                const char  *inLeftEndFullSpriteResource,
                                const char  *inRightEndEmptySpriteResource,
                                const char  *inRightEndFullSpriteResource,
                                const char  *inMiddleBarEmptyrSpriteResource,
                                const char  *inMiddleBarFullSpriteResource,
                                const char  *inMiddleSliverEmptyrSpriteResource,
                                const char  *inMiddleSliverFullSpriteResource,
                                const char  *inThumbSpriteResource,
                                const char  *inThumbHotSpriteResource,
                                const char  *inThumbActiveSpriteResource,
                                const char  *inLoopStartSpriteResource,
                                const char  *inLoopEndSpriteResource );



/*
  Sets TGA-formatted sprites to customize maxigin_guiSlider appearance,
  for statically-sized sliders.

  When creating a slider, the smallest bar length that's equal to or larger
  than the requested bar length will be used.

  All parameters are names of TGA resource name in platform's bulk data
  store.

  Parameters:
  
      inNumBarSprites               the number of static-length bar sprites
                                    must be <= 10

      inBarSprites                  array of resource names for bar sprites
                                          
      inThumbSpriteResource         slider thumb (part that moves)
      
      inThumbHotSpriteResource      slider thumb when mouse hovering

      inThumbActiveSpriteResource   slider thumb when clicked/active

      inLoopStartSpriteResource     slider loop start marker

      inLoopEndSpriteResource       slider loop end marker
      
  [jumpMaxiginInit]      
*/ 
void maxigin_initSliderSpritesStatic(
    int           inNumBarSprites,
    const char  **inBarSprites,
    const char   *inThumbSpriteResource,
    const char   *inThumbHotSpriteResource,
    const char   *inThumbActiveSpriteResource,
    const char   *inLoopStartSpriteResource,
    const char   *inLoopEndSpriteResource );



/*
  Creates glow sprites for previously setup slider sprites.

  Only works for thumb and statically-sized slider bars.

  (Can't work for dynamically-sized slider bars, because blurs don't tile.)

  Parameters:

      inBlurRadius       the blur radius for the glow, in pixels

      inBlurIterations   the number of iterations of the blur to apply

  [jumpMaxiginInit]  
*/
void maxigin_initMakeSliderGlow( int  inBlurRadius,
                                 int  inBlurIterations );



/*
  Creates glow sprites for previously setup panel sprites.

  
  Only works for thumb and statically-sized panels.

  (Can't work for dynamically-sized panels, because blurs don't tile.)
  
  Parameters:

      inBlurRadius       the blur radius for the glow, in pixels

      inBlurIterations   the number of iterations of the blur to apply

  [jumpMaxiginInit]  
*/
void maxigin_initMakePanelGlow( int  inBlurRadius,
                                int  inBlurIterations );



/*
  Creates glow sprites for previously setup checkbox sprites.

  Parameters:

      inBlurRadius       the blur radius for the glow, in pixels

      inBlurIterations   the number of iterations of the blur to apply

  [jumpMaxiginInit]  
*/
void maxigin_initMakeCheckboxGlow( int  inBlurRadius,
                                   int  inBlurIterations );



/*
  Creates glow sprites for previously setup button sprites.

  Parameters:

      inBlurRadius       the blur radius for the glow, in pixels

      inBlurIterations   the number of iterations of the blur to apply

  [jumpMaxiginInit]  
*/
void maxigin_initMakeButtonGlow( int  inBlurRadius,
                                 int  inBlurIterations );



/*
  Creates glow sprites for previously setup gui sprites
  (slider, panel, checkbox, etc.)

  Parameters:

      inBlurRadius       the blur radius for the glow, in pixels

      inBlurIterations   the number of iterations of the blur to apply

  [jumpMaxiginInit]  
*/
void maxigin_initMakeGuiGlow( int  inBlurRadius,
                              int  inBlurIterations );



/*
  Sets TGA-formatted sprites to customize maxigin_guiStartPanel appearance,
  for dynamically-sized panels

  All parameters are names of TGA resource name in platform's bulk data
  store.

  All files must be tiles of the same dimensions that will be tiled edge-to-edge
  to make the panel.

  Corners and edge tiles can have transparency.

  Parameters:
  
      inTopLeftSpriteResource       top left corner

      inTopRightSpriteResource      top right corner

      inBottomLeftSpriteResource    bottom left corner

      inBottomRightSpriteResource   bottom right corner

      inLeftEdgeSpriteResource      left edge

      inRightEdgeSpriteResource     right edge

      inTopEdgeSpriteResource       top edge

      inBottomEdgeSpriteResource    bottom edge

      inFillSpriteResource          center fill, edge-to-edge in sprite
                                    with no transparency around.

  [jumpMaxiginInit]      
*/ 
void maxigin_initPanelSprites( const char  *inTopLeftSpriteResource,
                               const char  *inTopRightSpriteResource,
                               const char  *inBottomLeftSpriteResource,
                               const char  *inBottomRightSpriteResource,
                               const char  *inLeftEdgeSpriteResource,
                               const char  *inRightEdgeSpriteResource,
                               const char  *inTopEdgeSpriteResource,
                               const char  *inBottomEdgeSpriteResource,
                               const char  *inFillSpriteResource );



/*
  Sets TGA-formatted sprites to customize maxigin_guiStartPanel appearance,
  for statically-sized panels.

  When a panel is created, the smallest panel that's equal to or larger that
  the requested panel size will be used.

  All parameters are names of TGA resource name in platform's bulk data
  store.

  Note that static-sized panels, if defined, override dynamic sized panels,
  regardless of which initPanelSprites funciton is called first.

  Parameters:
  
      inNumFullPanelSprites   number of full panel sprites
                              must be <= 10

      inFullPanelSprites      array of resource names for full panel sprites.

  [jumpMaxiginInit]      
*/ 
void maxigin_initPanelSpritesStatic( int           inNumFullPanelSprites,
                                     const char  **inFullPanelSprites );



/*
  Sets TGA-formatted sprites to customize maxigin_guiCheckbox appearance.

  All parameters are names of TGA resource name in platform's bulk data
  store.

  Parameters:
  
      inCoolUncheckedResource   unchecked sprite when mouse not over

      inCoolCheckedResource     checked sprite when mouse not over

      inHotUncheckedResource    unchecked sprite when mouse over

      inHotCheckedResource      checked sprite when mouse over

  [jumpMaxiginInit]      
*/ 
void maxigin_initCheckboxSprites( const char  *inCoolUncheckedResource,
                                  const char  *inCoolCheckedResource,
                                  const char  *inHotUncheckedResource,
                                  const char  *inHotCheckedResource );



/*
  Sets TGA-formatted sprites to customize maxigin_guiButton appearance.

  All parameters are names of TGA resource name in platform's bulk data
  store.

  Parameters:
  
      inCoolResource      sprite when mouse not over

      inHotResource       sprite when mouse not over

      inPressedResource   sprite when mouse pressed on button

  [jumpMaxiginInit]      
*/ 
void maxigin_initButtonSprites( const char  *inCoolResource,
                                const char  *inHotResource,
                                const char  *inPressedResource );



/*
  Initializes the music loop that will play as background music in the game.

  Parameters:

      inBulkResourceName   the name of the bulk data resource containing
                           the WAV data of the music loop to play.
                           Must be a 2-channel file in S16LE PCM format.
                              
  [jumpMaxiginInit]      
*/
void maxigin_initMusicLoop( const char  *inBulkResourceName );



/*
  Loads a WAV-formatted sound effect from the platform's bulk data store.

  Parameters:

      inBulkResourceName   the name of the bulk data resource containing
                           the WAV data of the music loop to play.
                           Must be a 2-channel file in S16LE PCM format.

  Returns:

      sound effect handle   on load success

      -1                    on failure;

  [jumpMaxiginInit]      
*/
int maxigin_initSoundEffect( const char  *inBulkResourceName );





/*
  This structure stores results of immediate mode GUI calls that
  happen during the game's step function so they can be drawn later during the
  game's draw function.

  The user can allocate this structure as-needed for each gui instance,
  like this:

      MaxiginGUI myGUI;

  Then in init function:

      maxigin_initGUI( &myGUI );

  Then in step function:

      maxigin_startGUI( &myGUI );

      maxigin_guiSlider( &myGUI, ....  );

      ...  multiple maxigin_gui calls ...

      maxigin_endGUI( &myGUI );

  Then in draw function:

      maxigin_drawGUI( &myGUI );

  [jumpMaxiginInit]
*/
typedef struct MaxiginGUI MaxiginGUI;



/*
  Initializes a MaxiginGUI structure.
  
  Parameters:
  
      inGUI   pointer to the structure representing the GUI instance

  [jumpMaxiginInit]      
*/
void maxigin_initGUI( MaxiginGUI *inGUI );



/*
  Sets sound effects for menu interactions.

  All sounds are handles of sounds from maxigin_initSoundEffect

  Loudnesses are in range [0..512]
  
  Parameters:

      inHoverSound      sound when a component is hovered
      
      inHoverLoudness   loudness for hover sound

      inDoSound         sound when a component is activated
      
      inDoLoudness      loudness for hover sound

      inExampleSound    example sound effect to use, at full loudness
                        when adjusting the sound effects loudness slider
      
  [jumpMaxiginInit]      
*/
void maxigin_initSetMenuSounds( int  inHoverSound,
                                int  inHoverLoudness,
                                int  inDoSound,
                                int  inDoLoudness,
                                int  inExampleSound );



/*
  Toggles additive blending for future maxigin_draw calls.

  Parameters:

      inAdditiveOn   1 to turn additive blending on
                     0 to turn additive blending off
                     
  [jumpMaxiginDraw]
*/
void maxigin_drawToggleAdditive( char  inAdditiveOn );



/*
  Gets current additive blend toggle.

  Returns:

      1   if in additive blend mode
      0   if not
      
  [jumpMaxiginDraw]
*/
char maxigin_drawGetAdditive( void );



/* Sets a horizontal skew to use when drawing sprites.

   Defaults to 0.

   If set, each subsequent row of the sprite will move horizontally
   by the specified skew amount.

   Parameters:

       inSkewH   the horizontal skew amount for each subsequent row of
                 the sprite, top down.  Set to 0 (default) to disable skew.
*/
void maxigin_drawSetSpriteSkew( int  inSkewH );



/* Toggles vertical flip when drawing sprites.

   Defaults to 0, off.

   Parameters:

       inFlipV   1 to flip sprites vertically
                 0 to not
*/
void maxigin_drawSetSpriteFlipVertical( char  inFlipV );



/*
  Sets the clipping rectangle for future sprite draw calls.

  Andy sprite pixels that would be drawn outside this rectangle are skipped.

  This intersects with any previously pushed clipping rectangles, allowing
  for nested areas, where the outside area trims the inner area.

  NOTE:  this doesn't currently clip lines and rectangles.  That will be
         implemented in the future if needed.

  Parameters:
  
      inStartX    the first x pixel position in the native pixel buffer
                  where drawn pixels should appear, or -1 for no lower x
                  limit
                             
      inEndX      the last x pixel position in the native pixel buffer
                  where drawn pixels should appear, or -1 for no upper x
                  limit

      inStartY    the first y pixel position in the native pixel buffer
                  where drawn pixels should appear, or -1 for no lower y
                  limit
                             
      inEndY      the last y pixel position in the native pixel buffer
                  where drawn pixels should appear, or -1 for no upper y
                  limit
                  
  [jumpMaxiginDraw]
*/            
void maxigin_drawPushClipRectangle( int  inStartX,
                                    int  inEndX,
                                    int  inStartY,
                                    int  inEndY );



/*
  Removes the current clip rectangle, returning to any previously pushed
  clip rectangle.
                  
  [jumpMaxiginDraw]
*/
void maxigin_drawPopClipRectangle( void );



/*
  Clears the entire stack of clip rectangles, returning to drawing in the
  entire native pixel buffer.
                  
  [jumpMaxiginDraw]
*/
void maxigin_drawClearClipRectangles( void );



/*
  Draws a sprite into the game's native pixel buffer.

  If the sprite has shadow components, those will be drawn below the sprite.

  If the sprite has a glow component, that will be drawn additively above
  the sprite.
  
  Parameters:

      inSpriteHandle   the sprite to draw

      inCenterX        the x position in the game's native pixel buffer of the
                       sprite's center
 
      inCenterY        the y position in the game's native pixel buffer of the
                       sprite's center
  [jumpMaxiginDraw]
*/
void maxigin_drawSprite( int  inSpriteHandle,
                         int  inCenterX,
                         int  inCenterY );



/*
  Draws a sprite's glow component into the game's native pixel buffer.

  Parameters:

      inSpriteHandle   the sprite to draw the glow component of

      inCenterX        the x position in the game's native pixel buffer of the
                       sprite's center
 
      inCenterY        the y position in the game's native pixel buffer of the
                       sprite's center
  [jumpMaxiginDraw]
*/
void maxigin_drawSpriteGlowOnly( int  inSpriteHandle,
                                 int  inCenterX,
                                 int  inCenterY );



/*
  Draws a sprite's shadow components into the game's native pixel buffer.

  Parameters:

      inSpriteHandle   the sprite to draw the shadow components of

      inCenterX        the x position in the game's native pixel buffer of the
                       sprite's center
 
      inCenterY        the y position in the game's native pixel buffer of the
                       sprite's center
  [jumpMaxiginDraw]
*/
void maxigin_drawSpriteShadowOnly( int  inSpriteHandle,
                                   int  inCenterX,
                                   int  inCenterY );



/*
  Draws a sprite's base sprite into the game's native pixel buffer,
  skipping any attached glow or shadow components.

  Parameters:

      inSpriteHandle   the sprite to draw

      inCenterX        the x position in the game's native pixel buffer of the
                       sprite's center
 
      inCenterY        the y position in the game's native pixel buffer of the
                       sprite's center
  [jumpMaxiginDraw]
*/
void maxigin_drawBaseSprite( int  inSpriteHandle,
                             int  inCenterX,
                             int  inCenterY );



/*
  Draws a sprite into the game's native pixel buffer in a pixel-exploded
  style.

  Parameters:

      inSpriteHandle         the sprite to draw

      inParticleHandle       the sprite to draw as a particle for each
                             pixel of the exploding sprite.

      inCenterX              the x position in the game's native pixel buffer
                             of the sprite's center
 
      inCenterY              the y position in the game's native pixel buffer
                             of the sprite's center

      inExplosionCenterX     the x position of the center of the explosion
                             Particles move away from this center point.
                             
      inExplosionCenterY     the y position of the center of the explosion
                             Particles move away from this center point.
                             
      inMaxDistance          the maximum distance pixels will move by
                             the end of the explosion

      inExplodeProgress      progress of the explosion animation in range
                             [0..inExplodeProgressMax]

      inExplodeProgressMax   the max value of inExplodeProgress

      inAlphaFade            the fade-out alpha factor
      
  [jumpMaxiginDraw]
*/
void maxigin_drawExplodingSprite( int            inSpriteHandle,
                                  int            inParticleHandle,
                                  int            inCenterX,
                                  int            inCenterY,
                                  int            inExplosionCenterX,
                                  int            inExplosionCenterY,
                                  int            inMaxDistance,
                                  int            inExplodeProgress,
                                  int            inExplodeProgressMax,
                                  unsigned char  inAlphaFade );



typedef struct MaxiginRand MaxiginRand;



/*
  Draws sparkles from a sprite into the game's native pixel buffer.

  Parameters:

      inSpriteHandle         the sprite to draw

      inParticleHandle       the sprite to draw as a particle for each
                             pixel of the exploding sprite.

      inCenterX              the x position in the game's native pixel buffer
                             of the sprite's center
 
      inCenterY              the y position in the game's native pixel buffer
                             of the sprite's center

      inRand                 pointer to the random state to use

      inNumSparkles          the number of sparkles to draw
      
      inAlphaFade            the fade-out alpha factor

      inStartX               the first x pixel position in the sprite where
                             the sparkles should appear, or -1 for no lower x
                             limit
                             
      inEndX                 the last x pixel position in the sprite where
                             the sparkles should appear, or -1 for no upper x
                             limit

      inStartY               the first y pixel position in the sprite where
                             the sparkles should appear, or -1 for no lower y
                             limit
                             
      inEndY                 the last y pixel position in the sprite where
                             the sparkles should appear, or -1 for no upper y
                             limit                             
      
  [jumpMaxiginDraw]
*/
void maxigin_drawSpriteSparkles( int            inSpriteHandle,
                                 int            inParticleHandle,
                                 int            inCenterX,
                                 int            inCenterY,
                                 MaxiginRand   *inRand,
                                 int            inNumSparkles,
                                 unsigned char  inAlphaFade,
                                 int            inStartX,
                                 int            inEndX,
                                 int            inStartY,
                                 int            inEndY );



typedef enum{ MAXIGIN_LEFT    =  -1,
              MAXIGIN_CENTER  =   0,
              MAXIGIN_RIGHT   =   1 
    } MaxiginAlign;




/*
  Sets the highlight color for ^escaped strings^ that are present in
  drawn text.  Their alpha component will be multiplied with the alpha of the
  rest of the text.

  Defaults to white.

  Parameters:

      inRed          the red   component
      
      inGreen        the green component
      
      inBlue         the blue  component

      inAlpha        the alpha component

      inGlowRepeat   the number of times to repeat the additive glow of
                     the highlighted text (if glow is defined).

  [jumpMaxiginDraw]
*/
void maxigin_drawSetTextHighlighColor( unsigned char  inRed,
                                       unsigned char  inGreen,
                                       unsigned char  inBlue,
                                       unsigned char  inAlpha,
                                       int            inGlowRepeat );



/*
  Draws text using a font to the game's native pixel buffer.

  Parameters:

      inFontHandle   the font to use

      inText         \0-terminated string of UTF-8 single-code-point characters
                     Any sub-strings escaped ^like this^ will be drawn
                     with the highlight color set via
                        maxigin_drawSetTextHighlighColor
                     (^ is treated like a non-printable character)

      inLocationX    the x position in the game's native pixel buffer of the
                     drawn text
 
      inLocationY    the y position in the game's native pixel buffer of the
                     drawn text
                     
      inAlign        the horizontal alignment of the text around the point
                     (inLocationX, inLocationY).
                     The text is always vertically centered on this point.

  Returns:

      the horizontal extent of the text, in pixels, or -1 on failure

  [jumpMaxiginDraw]
*/
int maxigin_drawText( int           inFontHandle,
                      const char   *inText,
                      int           inLocationX,
                      int           inLocationY,
                      MaxiginAlign  inAlign );



/*
  Draws language text using the active language and corresponding font
  to the game's native pixel buffer.

  Parameters:

      inPhraseKey    a phrase key previously registered with
                     maxigin_initTranslationKey()

      inLocationX    the x position in the game's native pixel buffer of the
                     drawn text
 
      inLocationY    the y position in the game's native pixel buffer of the
                     drawn text
                     
      inAlign        the horizontal alignment of the text around the point
                     (inLocationX, inLocationY).
                     The text is always vertically centered on this point.

  Returns:

      the horizontal extent of the text, in pixels, or -1 on failure

  [jumpMaxiginDraw]
*/
int maxigin_drawLangText( int           inPhraseKey,
                          int           inLocationX,
                          int           inLocationY,
                          MaxiginAlign  inAlign );



/*
  Draws language text directly from a string, using the active language's
  corresponding font, to the game's native pixel buffer.

  Parameters:

      inString       a string that can be printed in the active language's font

      inLocationX    the x position in the game's native pixel buffer of the
                     drawn text
 
      inLocationY    the y position in the game's native pixel buffer of the
                     drawn text
                     
      inAlign        the horizontal alignment of the text around the point
                     (inLocationX, inLocationY).
                     The text is always vertically centered on this point.

  Returns:

      the horizontal extent of the text, in pixels, or -1 on failure

  [jumpMaxiginDraw]
*/
int maxigin_drawLangTextString( const char   *inString,
                                int           inLocationX,
                                int           inLocationY,
                                MaxiginAlign  inAlign );



/*
  Sets the active draw color for future calls to drawing functions.
  
  Defaults to opaque white (255, 255, 255, 255).

  The color components affect geometric shapes and changes the colors of
  sprites multiplicatively.

  The alpha value changes the transparency of both geometric shapes and sprites.

  Parameters:

      inRed     red   value in [0..255]
      
      inGreen   green value in [0..255]
      
      inBlue    blue  value in [0..255]
      
      inAlpha   alpha value in [0..255]
      
  [jumpMaxiginDraw]
*/
void maxigin_drawSetColor( unsigned char  inRed,
                           unsigned char  inGreen,
                           unsigned char  inBlue,
                           unsigned char  inAlpha );



/*
  Gets the active draw color for future calls to drawing functions.

  Parameters:

      outRed     pointer to where red value will be returned
      
      outGreen   pointer to where green value will be returned
      
      outBlue    pointer to where blue value will be returned
      
      outAlpha   pointer to where alpha value will be returned
      
  [jumpMaxiginDraw]
*/
void maxigin_drawGetColor( unsigned char  *outRed,
                           unsigned char  *outGreen,
                           unsigned char  *outBlue,
                           unsigned char  *outAlpha );



/*
  Sets the active alpha value for future calls to drawing functions,
  without adjusting the R,G,B draw color.
  
  Defaults to opaque (255).

  The alpha value affects both geometric shapes and sprites.

  Parameters:
      
      inAlpha   alpha value in [0..255]
      
  [jumpMaxiginDraw]
*/
void maxigin_drawSetAlpha( unsigned char  inAlpha );



/*
  Resets the draw color back to the default, pure white, fully opaque alpha.
      
  [jumpMaxiginDraw]
*/
void maxigin_drawResetColor( void );



/*
  Sets the saturation of the current draw color, where 0 is fully desaturated
  (gray), and 10000 is fully saturated.

  Parameters:
      
      inSaturation   new saturation value in [0..10000]

*/
void maxigin_drawSetColorSaturation( int  inSaturation );



/*
  Gets the saturation of the current draw color, where 0 is fully desaturated
  (gray), and 10000 is fully saturated.

  Returns:

      saturation value in [0..10000]

*/
int maxigin_drawGetColorSaturation( void );



/*
  Draws a line into the game's native pixel buffer.

  Parameters:
  
      inStartX        the x position in the game's native pixel buffer of the
                      start of the line
                      
      inStartY        the Y position in the game's native pixel buffer of the
                      start of the line
 
      inEndX          the x position in the game's native pixel buffer of the
                      end of the line
                      
      inEndY          the Y position in the game's native pixel buffer of the
                      end of the line
       
  [jumpMaxiginDraw]
*/                      
void maxigin_drawLine( int  inStartX,
                       int  inStartY,
                       int  inEndX,
                       int  inEndY );



/*
  Draws an empty rectangle of lines into the game's native pixel buffer.

  Parameters:
  
      inStartX        the x position in the game's native pixel buffer of the
                      start corner of the rectangle
                      
      inStartY        the Y position in the game's native pixel buffer of the
                      start corner of the rectangle
 
      inEndX          the x position in the game's native pixel buffer of the
                      end corner of the rectangle
                      
      inEndY          the Y position in the game's native pixel buffer of the
                      end corner of the rectangle
       
  [jumpMaxiginDraw]
*/                      
void maxigin_drawRect( int  inStartX,
                       int  inStartY,
                       int  inEndX,
                       int  inEndY );



/*
  Draws a filled rectangle into the game's native pixel buffer.

  Parameters:
  
      inStartX        the x position in the game's native pixel buffer of the
                      start corner of the rectangle
                      
      inStartY        the Y position in the game's native pixel buffer of the
                      start corner of the rectangle
 
      inEndX          the x position in the game's native pixel buffer of the
                      end corner of the rectangle
                      
      inEndY          the Y position in the game's native pixel buffer of the
                      end corner of the rectangle
       
  [jumpMaxiginDraw]
*/                      
void maxigin_drawFillRect( int  inStartX,
                           int  inStartY,
                           int  inEndX,
                           int  inEndY );



/*
  Draws a GUI instance into the game's native pixel buffer.

  Parameters:
  
      inGUI   pointer to the structure representing the GUI instance to draw
       
  [jumpMaxiginDraw]
*/ 
void maxigin_drawGUI( MaxiginGUI  *inGUI );



/*
  Draws any of maxigin's internal GUI (menu panel, etc., whatever maxigin
  thinks should be visble).

  This gives the game control over WHEN the internal GUI should be drawn
  (for example, to achieve some kind of visual effect with certain elements
  drawn overlapping parts of the internal GUI).

  If this function is NOT called inside maxiginGame_getNativePixels,
  then maxigin's internal GUI will be drawn on top of everything else.

  [jumpMaxiginDraw]
*/
void maxigin_drawInternalGUI( void );



/*
  Draws the hint sprite associated with a given registered button mapping.

  Some of these hints are compound sprite + text renderings for single-
  character keyboard keys, and others are text labels (for keys like "Space").
  For the text-based rendering to work, at least one language needs to be
  defined in the bulk data resource "language.txt".  If multiple languages
  are used, then the first one is used.

  Parameters:

      inButtonHandle   the game-defined button action to draw a sprite for
      
      inCenterX        the x position in the game's native pixel buffer of the
                       sprite's center
 
      inCenterY        the y position in the game's native pixel buffer of the
                       sprite's center
  [jumpMaxiginDraw]
*/
void maxigin_drawButtonHintSprite( int  inButtonHandle,
                                   int  inCenterX,
                                   int  inCenterY );



/*
  Adds a button hint to a list of hints to be drawn later with
  maxigin_drawAllAddedButtonHints()
  
  This call draws nothing by itself.

  This is a convenience function that allows all hints to be drawn last,
  on top of everything else.

  Parameters:

      inButtonHandle   the game-defined button action to draw a sprite for
      
      inCenterX        the x position in the game's native pixel buffer of the
                       sprite's center
 
      inCenterY        the y position in the game's native pixel buffer of the
                       sprite's center
  [jumpMaxiginDraw]
*/
void maxigin_drawAddButtonHint( int  inButtonHandle,
                                int  inCenterX,
                                int  inCenterY );



/*
  Draws all hint that were previously added with maxigin_drawAddButtonHint,
  and clears the list of hints.
*/
void maxigin_drawAllAddedButtonHints( void );



/*
  Initiates the quitting the game.

  A few more steps may execute, as maxigin waits for sound to fade out
  nicely, etc.

  [jumpMaxiginGeneral]
*/
void maxigin_quit( void );


    
/*
  By default, if static memory is registered, it's final state is saved
  to disk automatically right before quitting.

  This behaviore is ENABLED by default.

  Parameters:

      inEnable       1  to enable (default)
                     0  to disable

  [jumpMaxiginGeneral]
*/
void maxigin_enableHotReloadSaving( char  inEnable );



/*
  Loads a TGA-formatted sprite from the platform's bulk data store
  into temporary storage that only remains valid until the next call
  initialize a sprite (or until the next time a sprite auto-reloads due
  to being changed in storage).

  Sprites must be in RGBA 32-bit uncompressed TGA format.

  Parameters:

      inBulkResourceName   the name of the bulk data resource to load the sprite
                           from

      outRGBABytePointer   pointer to where the poitner to the RGBA bytes
                           should be returned.  This will point to maxigin's
                           internal sprite byte storage area, which will
                           have at least outWidth x outHeight * 4 bytes.

      outWidth             pointer to where the sprite width will be returned

      outHeight            pointer to where the sprite heigh will be returned

  Returns:

      1   on load success

      0   on failure;

  [jumpMaxiginGeneral]      
*/
char maxigin_loadTempSprite( const char      *inBulkResourceName,
                             unsigned char  **outRGBABytePointer,
                             int             *outWidth,
                             int             *outHeight );



/*
  Gets whether a sprite has changed (and been hot-reloaded from disk)
  since the last call to this function.
     
  Parameters:

      inSpriteHandle     the sprite to check.

  Returns:

      1  if the sprite has changed
      0  if not

  [jumpMaxiginGeneral]
*/
char maxigin_getSpriteChanged( int  inSpriteHandle );



/*
  Applies a color map to a sprite.

  A color map sprite has source colors on row 0 and destination colors
  on subsequent rows.
  
  Parameters:

      inSpriteHandle     the sprite to apply the color map to

      inColorMapHandle   the sprite that contains the color map

      inColorMapRow      the row in the color map to apply
                         (row 0 is the source row, so passing 0 here will
                          result in no change)
  [jumpMaxiginGeneral]  
*/
void maxigin_applyColorMap( int  inSpriteHandle,
                            int  inColorMapHandle,
                            int  inColorMapRow );



/*
  Sets index of font to use for current language (for languages that
  have multiple font sizes).

  Parameters:

      inFontIndex   index into language's font list
                                                    
  [jumpMaxiginGeneral]                                      
*/
void maxigin_setLanguageFontIndex( int  inFontIndex );



/*
  Gets line spacing for current language's font.

  Returns:
  
      the distance between the vertical center points of two consecutive lines
                                                                    
  [jumpMaxiginGeneral]                                      
*/
int maxigin_getLangLineSpacing( void );



/*
  Measures language text using the active language and corresponding font.

  Parameters:

      inPhraseKey    a phrase key previously registered with
                     maxigin_initTranslationKey()

  Returns:

      the horizontal extent of the text, in pixels, or -1 on failure

  [jumpMaxiginGeneral]
*/
int maxigin_measureLangText( int  inPhraseKey );



/*
  Measures the vertical extend above and below center using the active language
  and corresponding font.

  Parameters:

      inPhraseKey    a phrase key previously registered with
                     maxigin_initTranslationKey()

      outAboveH      pointer to where above-center height is returned

      outBelowH      pointer to where below-center height is returned

  [jumpMaxiginGeneral]
*/
void maxigin_measureLangTextVertical( int   inPhraseKey,
                                      int   *outAboveH,
                                      int   *outBelowH );



/*
  Measures language text string using the active language's corresponding font.

  Parameters:

      inString   a string that can be printed in the active language's font

  Returns:

      the horizontal extent of the text, in pixels, or -1 on failure

  [jumpMaxiginGeneral]
*/
int maxigin_measureLangTextString( const char  *inString );



/*
  Measures the vertical extend above and below center using the active language
  and corresponding font.

  Parameters:

      inString       a string that can be printed in the active language's font

      outAboveH      pointer to where above-center height is returned

      outBelowH      pointer to where below-center height is returned

  [jumpMaxiginGeneral]
*/
void maxigin_measureLangTextStringVertical( const char  *inString,
                                            int         *outAboveH,
                                            int         *outBelowH );



/*
  Gets the maximum vertical extent of any translation key from the
  the active language and corresponding font.  May change
  depending on currently-set font index.

  Parameters:

      outAboveH      pointer to where max above-center height is returned

      outBelowH      pointer to where max below-center height is returned

  [jumpMaxiginGeneral]
*/
void maxigin_getMaxLangTextVertical( int  *outAboveH,
                                     int  *outBelowH );



/*
  Gets a ASCII (or UTF8) character string for a phrase in the current language.

  Parameters:

      inPhraseKey    a phrase key previously registered with
                     maxigin_initTranslationKey()

  Returns:

      the translation of inPhraseKey   on success
      
      ""                               on failure

  [jumpMaxiginGeneral]
*/
const char *maxigin_getLangText( int  inPhraseKey );



/*
  Gets whether current language has words separated by spaces.  Some languages,
  like Chinese, do not.

  Returns:

      1   if the current language has words
      
      0   if not

  [jumpMaxiginGeneral]
*/      
char maxigin_doesLanguageHaveWords( void );



/*
  Adjusts spacing for an already-initialized font.

  Parameters

      inFont                  handle for font
      
      inCharSpacing           the space to insert between characters in the font
                              when drawing, in pixels.
                              If 0, characters will be drawn butted against
                              each other.

      inSpaceWidth            the width of any space characters (0x20) that occur
                              in strings rendered with this font.  Also applies
                              to any sprites in the strip that have no
                              non-transparent pixels.

      inFixedWidth            0       for variable-width characters
                              n > 0   to force all characters to be n pixels
                                      wide (with inSpacing added in between)
                                      
      inLineSpacing           the distance between the vertical center points
                              of two consecutive lines
                                                                    
  [jumpMaxiginGeneral]                                      
*/
void maxigin_adjustFontSpacing( int  inFont,
                                int  inCharSpacing,
                                int  inSpaceWidth,
                                int  inFixedWidth,
                                int  inLineSpacing );



/*
  Gets the line spacing for an already-initialized font.

  Parameters:

      inFont                  handle for font

  Returns:
  
      the distance between the vertical center points of two consecutive lines
                                                                    
  [jumpMaxiginGeneral]                                      
*/
int maxigin_getFontLineSpacing( int  inFont );



/*
  Gets the number of bytes in the next UTF8 code point in a text buffer.

  Parameters:

      inBuffer    pointer to next character in text buffer to check.

  Returns:

      the number of bytes in the next UTF8 point

           or
          
      -1   on end of string or error

  [jumpMaxiginGeneral]                                      
*/  
int maxigin_getNextUTF8CodePointLength( char  *inBuffer );



/*
  Gets the number of sprites in a sprite strip.

  Parameters:
    
      inSpriteStripHandle   handle to a loaded sprite strip
      
  Returns:

      number of sprites in the strip
     
  [jumpMaxiginGeneral]
*/
int maxigin_getNumSpritesInStrip( int  inSpriteStripHandle );



/*
  Gets a sprite from a sprite strip.

  Parameters:
    
      inSpriteStripHandle   handle to a loaded sprite strip

      inSpriteIndex         index in the strip of the sprite to get
      
  Returns:

      sprite handle   on success

      -1              on error
     
  [jumpMaxiginGeneral]
*/
int maxigin_getSpriteFromStrip( int  inSpriteStripHandle,
                                int  inSpriteIndex );



/*
  Gets the dimensions of a sprite

  Parameters:
    
      inSpriteHandle   handle to a loaded sprite

      outWide          pointer to where the width in pixels should be returned

      outHigh          pointer to where the heigh in pixels should be returned
     
  [jumpMaxiginGeneral]
*/
void maxigin_getSpriteDimensions( int   inSpriteHandle,
                                  int  *outWide,
                                  int  *outHigh );



/*
  Plays a sound effect now.

  Parameters:
    
      inSoundEffectHandle   handle to a loaded sound effect

      inLoudness            loudness in range [0..512]

  [jumpMaxiginGeneral]
*/
void maxigin_playSoundEffect( int  inSoundEffectHandle,
                              int  inLoudness );



/* Sets current sound playback slowdown (for effects and music).

   Useful for slowdown/warping effects.

   Parameters:

       inSoundSlowDownFactor   slow down factor
                               (1 for normal, 2, for half speed,
                                3 for 1/3 speed, etc.)
   [jumpMaxiginGeneral]
*/
void maxigin_setSoundSlowdownFactor( int  inSoundSlowDownFactor );

                               

/*
  Initializes a GUI instance to prepare for immediate mode GUI calls.
  Generally called in a game's step function before laying out the GUI.

  Parameters:
    
      inGUI   pointer to the structure representing the GUI instance
              to initialize

  [jumpMaxiginGeneral]
*/
void maxigin_startGUI( MaxiginGUI *inGUI );



/*
  Finalizes a GUI instance after last immediate mode GUI call.
  Generally called in a game's step function after laying out the GUI.

  Parameters:
    
      inGUI   pointer to the structure representing the GUI instance
              to finalize

  [jumpMaxiginGeneral]
*/
void maxigin_endGUI( MaxiginGUI *inGUI );



/*
  Adds a slider to a GUI instance in immediate mode.

  X,Y parameters are relative to the containing GUI (or super-panel) center.

  Some of these visual dimensions have no effect if maxigin_initSliderSprites
  has been called (sprite-based sliders are drawn instead).

  Parameters:
    
      inGUI            pointer to the structure representing the GUI instance

      inCurrentValue   pointer to current value of the slider, which
                       may be changed as the end user manipulates the slider

      inMinValue       value returned by slider when thumb is far left

      inMaxValue       value returned by slider when thumb is far right

      inStartX         pixel x position of left edge of slider
      
      inEndX           pixel x position of right edge of slider

      inY              pixel y position of vertical center of slider

      inBarHeight      height of slider bar in pixels.
                       has no effect if bar sprite is defined.
                    
      inThumbHeight    height of slider thumb (the moving part) in pixels.
                       has no effect if thumb sprite is defined.

      inThumbWidth     width of slider thumb (the moving part) in pixels.
                       has no effect if thumb sprite is defined.

      inLoopStart      value of the loop start position, or a value
                       below inMinValue to hide the loop start

      inLoopEnd        value of the loop end position, or a value
                       below inMinValue to hide the loop end
                   
  Returns:

      1   if slider is currently being dragged by user

      0   if not
                     
  [jumpMaxiginGeneral]
*/
char maxigin_guiSlider( MaxiginGUI  *inGUI,
                        int         *inCurrentValue,
                        int          inMinValue,
                        int          inMaxValue,
                        int          inStartX,
                        int          inEndX,
                        int          inY,
                        int          inBarHeight,
                        int          inThumbHeight,
                        int          inThumbWidth,
                        int          inLoopStart,
                        int          inLoopEnd );


/*
  Adds a translated language label to a GUI instance in immediate mode.

  Parameters:

      inGUI          pointer to the structure representing the GUI instance
        
      inPhraseKey    a phrase key previously registered with
                     maxigin_initTranslationKey()

      inLocationX    the x position in pixels of the label anchor
 
      inLocationY    the y position in pixels of the label anchor
                     
      inAlign        the horizontal alignment of the label around the point
                     (inLocationX, inLocationY).
                     The label is always vertically centered on this point

  [jumpMaxiginGeneral]
*/
void maxigin_guiLabel( MaxiginGUI  *inGUI,
                       int           inPhraseKey,
                       int           inLocationX,
                       int           inLocationY,
                       MaxiginAlign  inAlign );



/*
  Adds a checkbox to a GUI instance in immediate mode.

  Parameters:

      inGUI          pointer to the structure representing the GUI instance
        
      inChecked      pointer to the checked status

      inLocationX    the x position in pixels of the checkbox center
 
      inLocationY    the y position in pixels of the checkbox center

      inRadius       the radius of the checkbox
                     ignored if checkbox has sprites defined
                     

  [jumpMaxiginGeneral]
*/
void maxigin_guiCheckbox( MaxiginGUI  *inGUI,
                          char        *inChecked,
                          int           inLocationX,
                          int           inLocationY,
                          int           inRadius );


/*
  Adds a translated language button to a GUI instance in immediate mode.

  Parameters:

      inGUI                pointer to the structure representing the GUI instance

      inHandle             pointer used as a handle for this button
      
      inFontHandle         the font to use when drawing the display text
      
      inString             the text to display on the button

      inHintButtonHandle   the button handle for the control hint to display
                           on this button, or -1 for no hint

      inLocationX          the x position in pixels of the button center
 
      inLocationY          the y position in pixels of the button center
 
      inRadiusX            the horizontal radius of the button
                           ignored if button has sprites defined
                     
      inRadiusY            the vertical radius of the button
                           ignored if button has sprites defined
     

  Returns:

      1   if button just pressed
      
      0   if not
      
  [jumpMaxiginGeneral]
*/
char maxigin_guiButton( MaxiginGUI  *inGUI,
                        int         *inHandle,
                        int          inFontHandle,
                        char        *inString,
                        int          inHintButtonHandle,
                        int          inLocationX,
                        int          inLocationY,
                        int          inRadiusX,
                        int          inRadiusY );



/*
  Same as guiButton, but takes a translation phrase key instead of a string.

  Different Parameters:

      inPhraseKey    a phrase key previously registered with
                     maxigin_initTranslationKey()
        
  [jumpMaxiginGeneral]
*/
char maxigin_guiLangButton( MaxiginGUI  *inGUI,
                            int         *inHandle,
                            int          inPhraseKey,
                            int          inHintButtonHandle,
                            int          inLocationX,
                            int          inLocationY,
                            int          inRadiusX,
                            int          inRadiusY );



/*
  Starts a sub-panel in an immediate-mode GUI.

  All GUI items created by calls up to maxigin_guiEndPanel will relative
  to the center of this panel, and fade with the panel when it fades.

  X,Y parameters for this panel are relative to the GUI (or super-panel) center.

  Note that inWidth and inHeight are the *minimum* width and height, since
  if sprites are set with maxigin_initPanelSprites, then the panel will
  be whole multiples of the fill sprite dimensions.

  Similarly, if sprites are set with maxigin_initPanelSpritesStatic,
  then the smallest static panel that fits the requested size is used.
  
  Parameters:
    
      inGUI       pointer to the structure representing the GUI instance
      
      inCenterX   center x location of panel
      
      inCenterY   center y location of panel

      inWidth     panel width

      inHeight    panel height

      inFade      the alpha fade of the panel

  Returns:

      panel handle   that must be passed to maxigin_guiEndPanel

      -1             on failure

  [jumpMaxiginGeneral]
*/
int maxigin_guiStartPanel( MaxiginGUI    *inGUI,
                           int            inCenterX,
                           int            inCenterY,
                           int            inWidth,
                           int            inHeight,
                           unsigned char  inFade );



/*
  Ends a sub-panel in an immediate-mode GUI.

  GUI items drawn after this call will again be relative to the containing
  super panel (or window)

  Parameters:
    
      inGUI           pointer to the structure representing the GUI instance

      inPanelHandle   the panel handle returned by maxigin_guiStartPanel

  [jumpMaxiginGeneral]
*/
void maxigin_guiEndPanel( MaxiginGUI  *inGUI,
                          int          inPanelHandle );








/*
  Maxigin listens to certain buttons for its own functionality that's not
  game-specific (like accessing a settings screen, toggling fullscreen, etc.)

  If a game registers button handles directly with mingin_registerButtonMapping,
  those registrations may clobber Maxigin's registrations.

  Games that want to take full advantage of Maxigin's functionality should
  call this instead of mingin_registerButtonMapping.

  See mingin_registerButtonMapping in mingin.h for full documentation.

  Parameters:

      inButtonHandle   the game-defined button action to map

      inMapping        an array of MinginButton values, ending with MGN_MAP_END,
                       that should trigger this game-defined action
                       
  Returns:

      1   on success
      
      0   on failure (if inButtonHandle is out of the supported range)  

  [jumpMaxiginGeneral]
*/
char maxigin_registerButtonMapping( int                 inButtonHandle,
                                    const MinginButton  inMapping[] );



/*
  Registers button mapping that can be remapped in Maxigin's controls menu
  (with remapping saved across runs).
  
  Parameters:

      inButtonHandle   the game-defined button action to map

      inMapping        an array of MinginButton values, ending with MGN_MAP_END,
                       that should trigger this game-defined action

      inPhraseKey      translation key for description of this action
                       (will appear in Maxigin remapping menu)
                       
  Returns:

      1   on success
      
      0   on failure (if inButtonHandle is out of the supported range)  

  [jumpMaxiginGeneral]
*/
char maxigin_registerDynamicButtonMapping( int                 inButtonHandle,
                                           const MinginButton  inMapping[],
                                           int                 inPhraseKey );



/*
  Check whether a previously-mapped button handle is currently held down.

  Note that Maxigin might block reporting of certain buttons being down
  depending on its own internal functionality.

  See mingin_isButtonDown in mingin.h for full documentation.

  Games that want to take full advantage of Maxigin's functionality should
  call this instead of mingin_isButtonDown.
  
  Parameters:

      inButtonHandle   the game-defined button action to check

  Returns:

      1   if pressed

      0   if not pressed
  
  [jumpMaxiginGeneral]
*/
char maxigin_isButtonDown( int  inButtonHandle );



/*
  Same as mingin_getPlatformPrimaryButton, but accounts for Maxigin's
  own internal button mapping.

  Games that want to take full advantage of Maxigin's functionality should
  call this instead of mingin_getPlatformPrimaryButton.
  
  Parameters:

      inButtonHandle   the game-defined button action to check

  Returns:

      the primary assigned button   if one is available

      MGN_BUTTON_NONE               if none of the assigned buttons are
                                    available on this platform.
                        
  [jumpMaxiginGeneral]
*/
MinginButton maxigin_getPlatformPrimaryButton( int  inButtonHandle );



/*
  Gets the current on-screen pointer location, if any.

  Parameters:

      outX   pointer to where the x location should be returned
             returned value is in range 0 .. MAXIGIN_GAME_NATIVE_W

      outY   pointer to where the y location should be returned
             returned value is in range 0 .. MAXIGIN_GAME_NATIVE_H

  Returns:

      1   if pointer location is on-screen and available

      0   if pointer location is off-screen or not available
                         
  [jumpMaxiginGeneral] 
 */
char maxigin_getPointerLocation( int  *outX,
                                 int  *outY );



/*
  Similar to getPointerLocation, but returns 0 in cases where pointer
  is present but not detective as being active in a dominant way.

  I.e., user seems to be manipulating a controller and not the pointer.

  This version of the function is useful for games that toggle back and
  forth between mouse and controller.

  Parameters:

      outX   pointer to where the x location should be returned
             returned value is in range 0 .. MAXIGIN_GAME_NATIVE_W

      outY   pointer to where the y location should be returned
             returned value is in range 0 .. MAXIGIN_GAME_NATIVE_H

  Returns:

      1   if pointer location is on-screen and available AND active

      0   if pointer location is off-screen or not available OR not active
                         
  [jumpMaxiginGeneral] 
 */
char maxigin_getActivePointerLocation( int  *outX,
                                       int  *outY );




/*
  Maxigin listens to certain joystick axes for its own functionality that's not
  game-specific (like moving through the settings screen, adjusting sliders,
  etc.)

  If a game registers sticks directly with mingin_registerStickAxis,
  those registrations may clobber Maxigin's registrations.

  Games that want to take full advantage of Maxigin's functionality should
  call this instead of mingin_registerStickAxis.

  See mingin_registerStickAxis in mingin.h for full documentation. 
  
  Parameters:

      inStickAxisHandle   the game-defined stick axis to map

      inMapping           an array of MinginStick values, ending with
                          MGN_MAP_END, that should map to the game-defined
                          stick axis.
                          
  Returns:

      1   on success
      
      0   on failure (if inStickAxisHandle is out of the supported range)
                       
  [jumpMaxiginGeneral]
*/
char maxigin_registerStickAxis( int                inStickAxisHandle,
                                const MinginStick  inMapping[] );



/*
  Checks the position of a previously-mapped joystick axis handle.

  See mingin_getStickPosition in mingin.h for full documentation.

  Games that want to take full advantage of Maxigin's functionality should
  call this instead of mingin_getStickPosition.
  
  Parameters:

      inStickAxisHandle   the game-defined stick axis to check

      outPosition         pointer to where the stick position should be returned

      outLowerLimit       pointer to where the lower limit for that stick
                          should be returned

      outUpperLimit       pointer to where the upper limit for that stick
                          should be returned                    
  Returns:

      1   if stick is available

      0   if not
                          
  [jumpMaxiginGeneral]
*/
char maxigin_getStickPosition( int   inStickAxisHandle,
                               int  *outPosition,
                               int  *outLowerLimit,
                               int  *outUpperLimit );



typedef union MaxiginColor {

        struct {
                
                unsigned char  red;
                
                unsigned char  green;
                
                unsigned char  blue;
                
                unsigned char  alpha;
                
            } comp;

        unsigned char val[ 4 ];
        
    } MaxiginColor;



/* Gets the RGBA color of a particular sprite pixel.
   Returns black transparent if out of bounds.

   Parameters:

      inSpriteHandle   the sprite to sample

      inPixelX         the x position of the pixel

      inPixelY         the y position of the pixel

      outColor         where the color data should be returned
       
   [jumpMaxiginGeneral]     
*/
void maxigin_getSpritePixel( int            inSpriteHandle,
                             int            inPixelX,
                             int            inPixelY,
                             MaxiginColor  *outColor );


/* Gets whether a given offset is inside a sprite's non-transparent areas.

   Parameters:

      inSpriteHandle    the sprite to test

      inCenterOffsetX   the pixel x offset from the center of the sprite
      
      inCenterOffsetY   the piyel y offset from the center of the sprite
                 
  Returns:

      1   if offset hits sprite's non-transparent areas

      0   if not
   [jumpMaxiginGeneral]  
 */
char maxigin_isInSprite( int  inSpriteHandle,
                         int  inCenterOffsetX,
                         int  inCenterOffsetY );




/*
  Gets whether the pointer is inside the visible area of a sprite
  if the sprite were positioned on the screen at a specific spot.

  Parameters:

      inSpriteHandle  the sprite to test

      inCenterX       the hypothetical center X position of the sprite
      
      inCenterY       the hypothetical center Y position of the sprite

  Returns:

      1   if pointer would be inside the sprite centered at the given position

      0   if pointer is outside the sprite or not available
                         
  [jumpMaxiginGeneral] 
 */
char maxigin_isPointerInsideSprite( int  inSpriteHandle,
                                    int  inCenterX,
                                    int  inCenterY );



/*
  Reads an integer value from a persistent setting.

  Parameters:

      inSettingName    the name of the setting to read

      inDefaultValue   the default value for the setting

  Returns:

      setting value    if found

      inDefaultValue   if not found
                          or reading fails
      
   [jumpMaxiginGeneral]
*/     
int maxigin_readIntSetting( const char  *inSettingName,
                            int          inDefaultValue );



/*
  Reads an flag (1 or 0) from a persistent setting.

  Defaults to 0 if flag setting not found.

  Parameters:

      inSettingName    the name of the setting to read

      inDefaultValue   the default value to return of setting not found

  Returns:

      1                if found and setting is 1

      0                if found and 0

      inDefaultValue   if not found
      
   [jumpMaxiginGeneral]
*/     
char maxigin_readFlagSetting( const char  *inSettingName,
                              char         inDefaultValue );



/*
  Reads a whitespace-delimited string from a bulk data resource into a buffer.

  Skips any whitespace before the token, and ends the string at
  the first whitespace character after the token.

  Valid whitespace includes ' ', '\n', '\r', and '\t'

  Parameters:

      inBulkDataName    the name of the bulk data resource to read

      inBufferSize      the size of the output buffer in bytes

      outBuffer         the buffer to write the string to

  Returns:

      1    if found and read completely into buffer along with \0 termination

      0    if not found or reading into buffer failed (too small, etc.)
      
   [jumpMaxiginGeneral]
*/     
char maxigin_readBulkDataStringToken( const char  *inBulkDataName,
                                      int          inBufferSize,
                                      char        *outBuffer );



/*
  Writes an integer value to a persistent setting.

  Parameters:

      inSettingName    the name of the setting to write

      inValue          the value to write
      
   [jumpMaxiginGeneral]
*/   
void maxigin_writeIntSetting( const char  *inSettingName,
                              int          inValue );



/*
  Converts an int into a \0-terminated string.

  Returns a static buffer from a rotating pool of 10 static buffers,
  which allows for nested conversions.

  Positive int values up to 9999999999 (under 10 billion) and negative
  int values down to -9999999999 (above -10 billon) are supported.

  Note that the int data type on some platforms might not support this
  entire range.

  Paramters:

      inInt   the int value to convert

  Returns:

      \0-terminated string   if conversion succeeded

      "[int_format_error]"   if conversion failed

  [jumpMaxiginGeneral]
*/
const char *maxigin_intToString( int  inInt );



/*
  Converts a \0-terminated string to an int.

  Extra characters beyond the last digit character are ignored.

  Empty string, or string starting with no digit or no - character, results
  in a 0 return value.

  Note that this function makes no assumptions about the maxiumum or minimum
  value of an int.  C89 guarantees that an int can support at least the range
  [-32767, 32767], so truly platform independent code should not exceed this
  range.

  Parameters:

      inString   the \0-terminated string to convert.

  Returns:

      int value   if conversion succeeds

      0           if conversion fails

  [jumpMaxiginGeneral]
*/
int maxigin_stringToInt( const char  *inString );



/*
  Concatonates two strings.

  Returns a static buffer from a rotating pool of 10 static buffers,
  which allows for nested concatonations.

  Max resulting string is 128 characters long, including the \0 termination.

  If the resulting concatonation exceeds this length, it will be truncated.
  
  Parameters:

      inStringA   the first \0-terminated string to concatonate

      inStringB   the second \0-terminated string to concatonate

  Returns:

      Concatonated \0-terminated string
  
  [jumpMaxiginGeneral]    
*/
const char *maxigin_stringConcat( const char  *inStringA,
                                  const char  *inStringB );


/*
  These versions of stringConcat take varying numbers of strings.

  They still use the same pool of 10 static buffers described above.
  
  [jumpMaxiginGeneral] 
*/
const char *maxigin_stringConcat3( const char  *inStringA,
                                   const char  *inStringB,
                                   const char  *inStringC );

const char *maxigin_stringConcat4( const char  *inStringA,
                                   const char  *inStringB,
                                   const char  *inStringC,
                                   const char  *inStringD );

const char *maxigin_stringConcat5( const char  *inStringA,
                                   const char  *inStringB,
                                   const char  *inStringC,
                                   const char  *inStringD,
                                   const char  *inStringE );

const char *maxigin_stringConcat6( const char  *inStringA,
                                   const char  *inStringB,
                                   const char  *inStringC,
                                   const char  *inStringD,
                                   const char  *inStringE,
                                   const char  *inStringF );

/*
  Copies a string, including the terminating \0, into a destination
  byte buffer.

  The destination buffer must have room.
  
  Parameters:

      inString   the \0-terminated string to copy

      inDest     the destination byte buffer
  
  [jumpMaxiginGeneral]    
*/
void maxigin_stringCopy( const char  *inString,
                         char        *inDest );




/*
  Logs a labeled int value to the game engine log with a newline.

  Parameters:

      inLabel   the \0-terminated string label for the value in the log

      inVal     the int value to log

  [jumpMaxiginGeneral]
*/
void maxigin_logInt( const char  *inLabel,
                     int          inVal );



/*
  Logs two string-embedded ints to the game engine log with a newline.

  Parameters:

      inStringA   the \0-terminated first string

      inValB      the first int value

      inStringC   the \0-terminated middle string

      inValD      the second int value

      inStringE   the \0-terminated end string

  [jumpMaxiginGeneral]
*/
void maxigin_logInt2( const char  *inStringA,
                      int          inValB,
                      const char  *inStringC,
                      int          inValD,
                      const char  *inStringE );



/*
  Logs a labeled \0-terminated string value to the game engine log with a
  newline.

  Parameters:

      inLabel   the \0-terminated string label for the value in the log

      inVal     the \0-terminated string value to log  

  [jumpMaxiginGeneral]
*/
void maxigin_logString( const char  *inLabel,
                        const char  *inVal );



/*
  Gets the length of a \0-terminated string.
  
  Parameters:

      inString   the \0-terminated string to measure.

  Returns:

      length of string
      
  [jumpMaxiginGeneral]
*/
int maxigin_stringLength( const char  *inString );



/*
  Tests whether strings are equal.
    
  Parameters:

      inStringA   the first \0-terminated string to compare

      inStringB   the second \0-terminated string to compare

  Returns:

      1   if two strings are equal

      0   if not

  [jumpMaxiginGeneral]
*/
char maxigin_stringsEqual( const char  *inStringA,
                           const char  *inStringB );



/*
  Generates a ASCII hex-encoding of byte buffer, in uppercase hex.

  Parameters:

      inNumBytes    the number of bytes to encode
      
      inBytes       the buffer of bytes to encode

      inHexBuffer   the buffer to fill with the resulting hex encoding as
                    a \0-terminated string.  Must have room for at least
                    2 * inNumBytes + 1  characters.

  [jumpMaxiginGeneral]
*/
void maxigin_hexEncode( int                   inNumBytes,
                        const unsigned char  *inBytes,
                        char                 *inHexBuffer );



/*
  Computes the finalized flexHash of a buffer of bytes.

  This is the single-call mode of flexHash.  See the incremental mode
  below.

  A flexHash produces a variable-length hash matching the length requested
  by the caller, and fills the caller's provided hash buffer with that hash.

  Longer hash results have a slightly larger fixed cost, but that extra
  cost does not scale with the length of the input.

  Implementation makes use of only unsigned character buffers for internal
  state, so it doesn't depend on int or long endian representations,
  and makes no assumptions about unsigned char beyond those
  established by C89 (that unsigned chars are at least 8 bits
  and unsigned chars can contain values of at least 255).

  The flexHash algorithm is a multibyte extension of a Pearson Hash.

  flexHash has several nice properties:

  1. Around 20% faster at producing a 20-byte hash than SHA1 on my test hardware.
  
  2. For larger hashes (like 10 bytes and above), a hash of a series of single
     0 byte inputs produces a series of hash values that, when strung together,
     can pass 61/62 tests in the Dieharder RNG test suite.

  3. Excellent avalanche behavior:  Testing random 1000-byte inputs hashed into
     20-byte hashes, over 10 trials, doing a single bit flip of one of the 8000
     input bytes and the rehashing, the average percentage of bits flipped
     was between 44 and 56%, and the worst-case range for a single trial was
     between 30 and 70%.  Each of the 8000 bit positions was tested separately
     over 10 trials, demonstrating no sensitive bits positions.  Similar
     sets of 10 trials with flips of every individual bit position were run
     with 1-byte, 2-byte, ..., 9-byte, and 10-byte randomized inputs, with the
     same bounds observed.

     For randomized 8-byte imputs with every bit position flip tested over
     100,000 trials (6.4 million bit flips), the most extreme percentage of bits
     in the 20-byte hash that flipped in response to one bit flip were 70.6% and
     28.8%.

     Testing a 1-byte input hashed into a 2000-byte output hash over 10,000
     trials, the same bounds were observed.

     
  Parameters:

      inNumBytes     number of bytes to hash

      inBytes        buffer of bytes to hash

      inHashLength   length of hash to produce

      inHashBuffer   the buffer to fill with the resulting hash

  [jumpMaxiginGeneral]
*/
void maxigin_flexHash( int                   inNumBytes,
                       const unsigned char  *inBytes,
                       int                   inHashLength,
                       unsigned char        *inHashBuffer );



/*
  This structure is for the incremental mode of flexHash, where
  data can be added one block at a time.

  [jumpMaxiginGeneral]
*/
typedef struct MaxiginFlexHashState {
        int             j;
        unsigned char   n;
        int             hashLength;
        unsigned char  *hashBuffer;
        unsigned char   lastInputByte;
    } MaxiginFlexHashState;



/*
  Initialize an incremental mode run of flexHash.

  The caller-provided hash buffer is incorporated into the MaxiginFlexHashState.

  Parameters:

      inState        the hash structure to initialize
  
      inHashLength   the byte length of the resulting hash

      inHashBuffer   buffer where the resulting hash should be accumulated
      
  [jumpMaxiginGeneral]
*/
void maxigin_flexHashInit( MaxiginFlexHashState  *inState,
                           int                    inHashLength,
                           unsigned char         *inHashBuffer );



/*
  Adds another block of data to an incremental mode run of flexHash.

  Parameters:

      inState      the hash structure to update 
  
      inNumBytes   the number of bytes to hash

      inBytes      the bytes to hash
  
  [jumpMaxiginGeneral]
*/
void maxigin_flexHashAdd( MaxiginFlexHashState  *inState,
                          int                    inNumBytes,
                          const unsigned char   *inBytes );



/*
  Finishes an incremental mode run of flexHash.

  After calling flexHashFinish, adding additional data with flexHashAdd will
  result in an incorrect hash value.

  The resulting hash is in the caller-supplied buffer originally provided
  in the flexHashInit call.

  This hash result buffer can also be accessed in inState->hashBuffer

  Parameters:

      inState      the hash structure to finish

  [jumpMaxiginGeneral]
*/
void maxigin_flexHashFinish( MaxiginFlexHashState  *inState );



/*
  Computes an 8-byte flex hash on a string and returns a hex-encoded result
  as a string from a rotating pool of 10 static buffers.

  Parameters:

      inState      the string to hash

  Returns:

      the hex-encoded hash of the string
  
  [jumpMaxiginGeneral]
*/
const char *maxigin_stringHash8Byte( const char  *inString );




struct MaxiginRand {
        unsigned long  a;
        unsigned long  b;
        unsigned long  c;
        unsigned long  d;
        
    };



/*
  Seeds a random source.

  Parameters:

      inRand   the rand source to seed
  
      inSeed   the seed value, only the lowest 32-bits are used
  
  [jumpMaxiginGeneral]
*/
void maxigin_randSeed( MaxiginRand    *inRand,
                       unsigned long   inSeed );



/*
  Gets the next 32-bit value from a random source.

  Parameters:

      inRand   the rand source to get the value from and update
  
  Returns:

      a random value.  Only the lowest 32 bits can be non-zero.
  
  [jumpMaxiginGeneral]
*/
unsigned long maxigin_rand32( MaxiginRand  *inRand );



/*
  Gets the next value from a random source, uniformly distributed over
  a range.

  NOTE:  this function assumes the total range requires less than 32
         bits to represent.

  Parameters:

      inRand    the rand source to get the value from and update

      inStart   the start of the range (inclusive)
      
      inEnd     the end of the range (inclusive)
  
  Returns:

      a random value in the specified range

      0   if the total range 
  
  [jumpMaxiginGeneral]
*/
int maxigin_randRange( MaxiginRand  *inRand,
                       int           inStart,
                       int           inEnd );


/*
  Performs a Fisher-Yates shuffle on an array of integers.

  Parameters:

      inRand          the rand source to get the value from and update

      inNumElements   the size of the array
      
      inArray         the array to shuffle
  
  [jumpMaxiginGeneral]
*/
void maxigin_shuffle( MaxiginRand  *inRand,
                      int           inNumElements,
                      int           inArray[] );


/*
  Performs a Fisher-Yates shuffle on values in a range and returns
  the result in a statically-allocated array.

  Supports ranges with at most 256 values, inclusive.

  Parameters:

      inRand   the rand source to get the value from and update

      inMin    the minimum value in the resulting array

      inMax    the maximum value in the resulting array

  Returns:

      A statically-allocated array containing (inMax - inMin) + 1 elements,
      or 0 if the range contains more than 256 values.
  
  [jumpMaxiginGeneral]
*/
int *maxigin_genShuffle( MaxiginRand  *inRand,
                         int           inMin,
                         int           inMax );



typedef struct MaxiginTimer{
        long  sec;
        long  msec;
    } MaxiginTimer;



/*
  Starts a timer.

  Returns:

      A timer.
  
  [jumpMaxiginGeneral]
*/
MaxiginTimer maxigin_startTimer( void );




/*
  Gets elapsed milliseconds for a timer.

  Parameters:

      inTimer    the timer.

  Returns:

      Milliseconds that have passed since the timer was started.
  
  [jumpMaxiginGeneral]
*/
int maxigin_getElapsedMilliseconds( MaxiginTimer  inTimer );



/*
  Inserts a live value.

  Live values return their current value when this function is called,
  and Maxigin provides a user interface for live-adjusting the value,
  even when playback is paused.

  These can be inserted in your code and used to live-tweak a value (for
  example, the position of a sprite on the screen, the speed at which
  something happens, etc.)

  The UI provided by Maxigin allows paging through values with the TAB key
  and adjusting the currently selected value with the UP and DOWN ARROW keys.

  Parameters:

      inValueName    a const string that uniquely identifies the live value
                     if maxigin_liveValue is called in multiple places with
                     the same valueName, the same live value will be inserted
                     in multiple places (and they will all adjust together).

      inDefaultValue   the default, starting value for the live value.
      
  Returns:

      The current value of the live value.
  
  [jumpMaxiginGeneral]
*/
int maxigin_liveValue( const char  *inValueName,
                       int          inDefaultValue );




/*
  ===================================================
  Maxigin internal code                [jumpInternal]
  ===================================================

  The rest of this file contains Maxigin's internal implementation.

*/



/*
  This structure definition is down here, since the end user never
  needs to manipulate it.

  However, it's still outside the MAXIGIN_IMPLEMENTATION ifdef, so that
  the end user can allocate this structure for their gui instances.
*/
struct MaxiginGUI {


        /* the absolute position of GUI 0,0 in the game native screen
           starts in the center of the window for a new GUI,
           but changes as sub-panels are opened and closed */
        int            zeroOffsetX;
        int            zeroOffsetY;

        unsigned char  fade;
        
        
        /* Track ID of hot/active component across steps.
           Hot means mouse is over.
           Active means mouse was clicked on component in past and is
           still being actively dragged. */
        void          *hot;
        void          *active;

        /* Can also force hot, even if mouse not over, in case of
           controller navigation */
        void          *forceHot;
        

        /* true if any active gui component has detected
           that the mouse is held down (even if it's not over any gui
           component  */
        char           mouseDown;
        

        /* These offsets are for when mouse is first clicked on a "handle"
           on a given component, and the relative offset of the mouse
           to that handle should be maintained as the mouse moves.
           For example, a scroll bar thumb shouldn't jump to center on the
           mouse when it is clicked slightly off-center.*/
        int            activeMouseOffsetX;
        int            activeMouseOffsetY;
        
        int            numDrawComponents;  

        struct {
                char           additiveBlend;
                unsigned char  red;
                unsigned char  green;
                unsigned char  blue;
                unsigned char  alpha;

                enum {
                    MX_GUI_SUB_PANEL_START,
                    MX_GUI_SUB_PANEL_END,
                    MX_GUI_DRAW_LINE,
                    MX_GUI_DRAW_RECT,
                    MX_GUI_FILL_RECT,
                    MX_GUI_DRAW_SPRITE,
                    MX_GUI_DRAW_SPRITE_SEQUENCE,
                    MX_GUI_DRAW_TEXT,
                    MX_GUI_DRAW_LANG_TEXT
                    } drawType;

                union {
                        struct {
                                int            plusX;
                                int            plusY;
                                unsigned char  oldFade;
                                unsigned char  newFade;
                            } panelStart;
                        
                        struct {
                                int            plusX;
                                int            plusY;
                                unsigned char  oldFade;
                            } panelEnd;
                        
                        struct {
                                int  startX;
                                int  startY;
                                int  endX;
                                int  endY;
                            } line;
                        
                        struct {
                                int  startX;
                                int  startY;
                                int  endX;
                                int  endY;
                            } rect;
                        
                        struct {
                                int  spriteHandle;
                                int  centerX;
                                int  centerY;
                            } sprite;

                        /* a repeated sequence of the same sprite,
                           with the center given for the first sprite,
                           and count sprites drawn total with an offset
                           between each sprite drawn */
                        struct {
                                int  spriteHandle;
                                int  startCenterX;
                                int  startCenterY;
                                int  offsetX;
                                int  offsetY;
                                int  count;
                            } spriteSequence;

                        struct {
                                int           fontHandle;
                                char         *textString;
                                int           anchorX;
                                int           anchorY;
                                MaxiginAlign  align;
                            } text;
                        
                        struct {
                                int           phraseKey;
                                int           anchorX;
                                int           anchorY;
                                MaxiginAlign  align;
                            } langText;
                        
                    } drawParams;
                
            } drawComponents[ MAXIGIN_MAX_TOTAL_GUI_DRAW_COMPONENTS ];
    };




#endif



#ifdef  MAXIGIN_IMPLEMENTATION

#ifndef MAXIGIN_IMPLEMENTATION_INCLUDED
#define MAXIGIN_IMPLEMENTATION_INCLUDED





/* temporarily dumps pixels to outRGBA.raw */
static void mx_dumpRGBAPixels( unsigned char  *inStartByte,
                               int             inW,
                               int             inH ) {

    int  numBytes     =  inW * inH * 4;
    int  outHandle;
    char success;
    

    outHandle = mingin_startWritePersistData( "outRGBA.raw" );

    if( outHandle == -1 ) {
        mingin_log( "Failed to open 'outRGBA.raw' persistent data for writing "
                    "when trying to dump pixels.\n" );
        return;
        }

    success = mingin_writePersistData( outHandle,
                                       numBytes,
                                       inStartByte );

    if( ! success ) {
        mingin_log( "Failed to dump raw pixels to persistent data\n" );
        }

    mingin_endWritePersistData( outHandle );

    maxigin_logInt2( "Dumped RGBA pixels to out.raw with w = ",
                     inW,
                     ", h = ",
                     inH,
                     "" );
    
    maxigin_logInt2( "  Can display with:  display -size ",
                     inW,
                     "x",
                     inH,
                     " -depth 8 rgba:settings/outRGBA.raw" );
    }



/* temporarily dumps pixels to out.raw */
static void mx_dumpRGBPixels( unsigned char  *inStartByte,
                              int             inW,
                              int             inH ) {

    int  numBytes     =  inW * inH * 3;
    int  outHandle;
    char success;
    

    outHandle = mingin_startWritePersistData( "outRGB.raw" );

    if( outHandle == -1 ) {
        mingin_log( "Failed to open 'outRGB.raw' persistent data for writing "
                    "when trying to dump pixels.\n" );
        return;
        }

    success = mingin_writePersistData( outHandle,
                                       numBytes,
                                       inStartByte );

    if( ! success ) {
        mingin_log( "Failed to dump raw pixels to persistent data\n" );
        }

    mingin_endWritePersistData( outHandle );

    maxigin_logInt2( "Dumped RGB pixels to outRGB.raw with w = ",
                     inW,
                     ", h = ",
                     inH,
                     "" );
    
    maxigin_logInt2( "  Can display with:  display -size ",
                     inW,
                     "x",
                     inH,
                     " -depth 8 rgb:settings/outRGB.raw" );
    }

    



/* all of the button actions that Maxigin registers internally */
typedef enum MaxiginUserAction {
    QUIT,
    MENU,
    MENU_BACK,
    MENU_UP,
    MENU_DOWN,
    MENU_PICK,
    FULLSCREEN_TOGGLE,
    CRT_TOGGLE,
    LANG_SWITCH,
    SOUND_TOGGLE,
    SOUND_LOCK,
    PLAYBACK_START_STOP,
    PLAYBACK_FASTER,
    PLAYBACK_SLOWER,
    PLAYBACK_PAUSE,
    PLAYBACK_NORMAL,
    PLAYBACK_REVERSE,
    PLAYBACK_JUMP_HALF_BACK,
    PLAYBACK_JUMP_HALF_AHEAD,
    MAXIGIN_MOUSE_BUTTON,
    MAXIGIN_SLIDER_INCREASE,
    MAXIGIN_SLIDER_DECREASE,
    MAXIGIN_HIDE_GUI,
    MAXIGIN_ADD_LOOP_POINT,
    MAXIGIN_CLEAR_LOOP_POINTS,
    MAXIGIN_LIVE_VALUE_UP,
    MAXIGIN_LIVE_VALUE_DOWN,
    MAXIGIN_LIVE_VALUE_SWITCH,
    MAXIGIN_SHIFT,
    MAXIGIN_CONTROL,
    LAST_MAXIGIN_USER_ACTION
    } MaxiginUserAction;


/* all of the sticks that Maxigin registers internally */
typedef enum MaxiginSticks {
    MAXIGIN_STICK_SLIDER,
    MENU_STICK_NAV,
    LAST_MAXIGIN_STICK
    } MaxiginSticks;


#define  MAXIGIN_MAX_NUM_PLAYING_SOUND_EFFECTS           40

static  char        mx_areWeInMaxiginGameInitFunction  =  0;

static  char        mx_areWeInMaxiginGameStepFunction  =  0;

static  char        mx_areWeInMaxiginGameDrawFunction  =  0;


static  char        mx_initDone                        =  0;

static  char        mx_recordingRunning                =  0;
static  char        mx_playbackRunning                 =  0;
static  char        mx_playbackPaused                  =  0;
static  int         mx_playbackSpeed                   =  1;
                                                          /* -1 for backward */
static  char        mx_playbackDirection               =  1;
static  char        mx_playbackJumping                 =  0;

static  char        mx_buttonsDown[ LAST_MAXIGIN_USER_ACTION ];

static  MaxiginGUI  mx_internalGUI;

static  int         mx_menuHoverSound                   =  -1;
static  int         mx_menuHoverLoudness;
static  int         mx_menuDoSound                      =  -1;
static  int         mx_menuDoLoudness;
static  int         mx_menuExampleSound                 =  -1;

static  const char  *mx_playbackDataStoreName           =
                                                        "maxigin_playback.bin";
static  int          mx_playbackDataStoreHandle         =  -1;

static  int          mx_playbackDataLength;

static  int          mx_playbackFullSnapshotLastPlayed  =  0;
static  int          mx_playbackIndexStartPos           =  0;
static  int          mx_playbackNumFullSnapshots        =  0;
static  int          mx_diffsBetweenSnapshots           =  300;
static  int          mx_playbackTotalSteps              =  0;
static  int          mx_playbackCurrentStep             =  0;

static  int          mx_loopPointHandles[2]             =  { -1,
                                                             -1 };
static  int          mx_loopPointSteps[2]               =  { -1,
                                                             -1 };


static  const char  *mx_recordingDataStoreName          =
                                                   "maxigin_recording.bin";
static  const char  *mx_recordingIndexDataStoreName     =
                                                   "maxigin_recordingIndex.bin";

/* is inAction freshly pressed since last call to isActionFreshPressed */
static char mx_isActionFreshPressed( MaxiginUserAction  inAction );



void minginGame_getMinimumViableScreenSize( int  *outWide,
                                            int  *outHigh ) {
    *outWide = MAXIGIN_GAME_NATIVE_W;
    *outHigh = MAXIGIN_GAME_NATIVE_H;
    }



static void mx_computeScaling( int   inTargetWide,
                               int   inTargetHigh,
                               int  *outScaleFactor,
                               int  *outOffsetX,
                               int  *outOffsetY ) {
    
    int  scaleFactor;
    int  scaleW;
    int  scaleH;
    int  scaledGameW;
    int  scaledGameH;
            
    int  offsetX;
    int  offsetY;
    
    scaleW = inTargetWide / MAXIGIN_GAME_NATIVE_W;

    scaleH = inTargetHigh / MAXIGIN_GAME_NATIVE_H;

    scaleFactor = scaleW;

    if( scaleH < scaleFactor ) {
        scaleFactor = scaleH;
        }

    if( scaleFactor < 1 ) {
        /* screen isn't big enough for our native size?
           return 0 here */
        *outScaleFactor = 0;
        *outOffsetX     = 0;
        *outOffsetY     = 0;
        return;
        }
    
    scaledGameW = scaleFactor * MAXIGIN_GAME_NATIVE_W;
    scaledGameH = scaleFactor * MAXIGIN_GAME_NATIVE_H;


    /* pick offsets to center in screen, if possible */
    offsetX = 0;
    offsetY = 0;

    if( scaledGameW < inTargetWide ) {
        offsetX = ( inTargetWide - scaledGameW ) / 2;
        }
    if( scaledGameH < inTargetHigh ) {
        offsetY = ( inTargetHigh - scaledGameH ) / 2;
        }

    *outScaleFactor = scaleFactor;
    *outOffsetX     = offsetX;
    *outOffsetY     = offsetY;
    }



/* RGB pixels of game's native image size */
static  unsigned char  mx_gameImageBuffer[ MAXIGIN_GAME_NATIVE_W *
                                           MAXIGIN_GAME_NATIVE_H * 3 ];


/* Grayscale pixels for CRT overlay, big enough to cover
   all possible screen sizes */
static  unsigned char  mx_crtOverlayPixelBuffer[ MINGIN_MAX_SCREEN_W *
                                                 MINGIN_MAX_SCREEN_H ];


static  int            mx_crtOverlayW         =  0;
static  int            mx_crtOverlayH         =  0;
static  char           mx_crtOverlayLive      =  0;
static  char           mx_crtOverlayOn        =  0;
static  char            mx_hideGUI            =  0;


/* generates or loads cached overlay from disk */
static void mx_generateCRTOverlay( int  inW,
                                   int  inH );


static  char  mx_internalGUIDrawn  =  0;

void maxigin_drawInternalGUI( void ) {
    if( ! mx_hideGUI ) {
        maxigin_drawGUI( &mx_internalGUI );
        }
    mx_internalGUIDrawn = 1;
    }



static void mx_liveValueStep( int  inUpActionHandle,
                              int  inDownActionHandle,
                              int  inNextActionHandle  );

static void mx_liveValueDraw( int  inPosX,
                              int  inPosY );



void minginGame_getScreenPixels( int             inWide,
                                 int             inHigh,
                                 unsigned char  *inRGBBuffer ) {
    
    int  numPixels      =  inWide * inHigh;
    int  numPixelBytes  =  numPixels * 3;
    int  p;

    int  x;
    int  y;
            
    int  scaleFactor;
            
    int  scaledGameW;
    int  scaledGameH;
            
    int  offsetX;
    int  offsetY;


    mx_areWeInMaxiginGameDrawFunction = 1;

    mx_internalGUIDrawn = 0;
    
    maxiginGame_getNativePixels( mx_gameImageBuffer );

    if( ! mx_internalGUIDrawn ) {
        /* game didn't draw it, so we draw it on top */
        maxigin_drawInternalGUI();
        }

    mx_liveValueDraw( MAXIGIN_GAME_NATIVE_W / 2,
                      20 );
    
    
    mx_areWeInMaxiginGameDrawFunction = 0;

    
    mx_computeScaling( inWide,
                       inHigh,
                       & scaleFactor,
                       & offsetX,
                       & offsetY );

    if( scaleFactor == 0 ) {
        /* screen not big enough for our game image
           draw it cut off */
        int  yEnd  =  inHigh;
        int  xEnd  =  inWide;

        if( MAXIGIN_GAME_NATIVE_H < yEnd ) {
            yEnd = MAXIGIN_GAME_NATIVE_H;
            }
        if( MAXIGIN_GAME_NATIVE_W < xEnd ) {
            xEnd = MAXIGIN_GAME_NATIVE_W;
            }
        
        for( y = 0;
             y < yEnd;
             y ++ ) {

            int  destI = y * inWide * 3;
            int  gameI = y * MAXIGIN_GAME_NATIVE_W * 3;
            
            for( x = 0;
                 x < xEnd;
                 x ++ ) {
                
                inRGBBuffer[ destI ++ ] = mx_gameImageBuffer[ gameI ++ ];
                inRGBBuffer[ destI ++ ] = mx_gameImageBuffer[ gameI ++ ];
                inRGBBuffer[ destI ++ ] = mx_gameImageBuffer[ gameI ++ ];
                }
            }

        return;
        }

    
    scaledGameW = scaleFactor * MAXIGIN_GAME_NATIVE_W;
    scaledGameH = scaleFactor * MAXIGIN_GAME_NATIVE_H;

    if( offsetX > 0
        ||
        offsetY > 0 ) {
        
        /* black background beyond edges of our centered image */
        for( p = 0;
             p < numPixelBytes;
             p ++ ) {
            
            inRGBBuffer[p] = 0;
            }
        }

    
    /* nearest neighbor scaling
       reducing the math operations in the inner loop resulted in a
       35% - 40% speed up, depending on the scaling factor */
    
    for( y = offsetY;
         y < offsetY + scaledGameH;
         y ++ ) {
        
        int rowStartDest = y * inWide * 3;
        int ySrcScaled = y - offsetY;
        int ySrcOrig = ySrcScaled /  scaleFactor;
        
        int rowStartSrcOrig = ySrcOrig * MAXIGIN_GAME_NATIVE_W * 3;

        int pixDest = rowStartDest + offsetX * 3;

        int pixSrcOrig = rowStartSrcOrig;

        unsigned char r = mx_gameImageBuffer[ pixSrcOrig++ ];
        unsigned char g = mx_gameImageBuffer[ pixSrcOrig++ ];
        unsigned char b = mx_gameImageBuffer[ pixSrcOrig++ ];
        
        int xDestFillCount = 0;
        
        int xLimit = offsetX + scaledGameW;
        
        for( x = offsetX;
             x != xLimit;
             x ++ ) {

            /* we need to check this before incrementing
               xDestFillCount, so that we don't walk off the end
               of our source pixel row on our last dest pixel row */
            if( xDestFillCount == scaleFactor ) {
                /* we've used our source pixel scaleFactor times
                   go on to next source pixel */
                xDestFillCount = 0;
                
                r = mx_gameImageBuffer[ pixSrcOrig++ ];
                g = mx_gameImageBuffer[ pixSrcOrig++ ];
                b = mx_gameImageBuffer[ pixSrcOrig++ ];
                }
            
            inRGBBuffer[ pixDest++ ]  =  r;
            inRGBBuffer[ pixDest++ ]  =  g;
            inRGBBuffer[ pixDest++ ]  =  b;

            xDestFillCount ++;
            }
        }

    if( mx_crtOverlayLive
        &&
        ( mx_crtOverlayW != scaledGameW
          ||
          mx_crtOverlayH != scaledGameH ) ) {

        /* always generate during first screen drawn, if needed,
           even if CRT overlay is currently off, so we don't have a
           framerate hitch if we toggle it on later */

        /* This will also re-generate it on the first screen drawn after
           a resolution change */

        /* don't generate for whole screen... only image area
           scaledGameW, scaledGameH */
        mx_generateCRTOverlay( scaledGameW,
                               scaledGameH );
        }
    
    if( mx_crtOverlayOn
        &&
        mx_crtOverlayW == scaledGameW
        &&
        mx_crtOverlayH == scaledGameH ) {
        
        /* only apply to game image area, and offset it */
        
        int  crtI   =  0;
        int  destI  =  ( offsetY * inWide + offsetX ) * 3;

        

        for( y = 0;
             y < scaledGameH;
             y ++ ) {

            int  startDestI = destI;

            for( x = 0;
                 x < scaledGameW;
                 x ++ ) {
            
                unsigned int  v  =  mx_crtOverlayPixelBuffer[ crtI++ ];
                unsigned int  c;

                /* r, g, and b */
            
                c  =  inRGBBuffer[ destI ];
                inRGBBuffer[ destI++ ] = (unsigned char)( (c * v) >> 8 );

                c  =  inRGBBuffer[ destI ];
                inRGBBuffer[ destI++ ] = (unsigned char)( (c * v) >> 8 );

                c  =  inRGBBuffer[ destI ];
                inRGBBuffer[ destI++ ] = (unsigned char)( (c * v) >> 8 );
                }

            /* jump to next row on screen image, which might be wider
               than CRT overlay */
            destI = startDestI + inWide * 3;
            }
        }
    }



void maxigin_initEnableCRTOverlay( void ) {
    mx_crtOverlayLive = 1;
    mx_crtOverlayOn       =  maxigin_readFlagSetting( "maxigin_crtOverlayOn.ini",
                                                      1 );
    }



static void mx_generateCRTOverlay( int  inW,
                                   int  inH ) {

    int            y;
    int            x;
    int            halfW           =  inW / 2;
    int            halfH           =  inH / 2;
    int            numBytes        =  inW * inH;
    int            storageHandle;
    int            storeLen;
    const char    *resName;
    const char    *nativeResName;
    
    long           r2Max           =  (long)( 255 * 255 ) + (long)( 255 * 255 );

    long           cube255         =  (long)255 * (long)255 * (long)255;
    long           square255       =  (long)255 * (long)255;
    
    MaxiginRand    rand;
    
    int            scanlineH       =  inH / MAXIGIN_GAME_NATIVE_H;
    int            scanlineI       =  0;
    unsigned char  scanlineV;
    /* scale these params by how many pixels per scanline
       so even at way higher target resolutions, our scanlines
       traverse roughly the same darkness range */
    int            startV          =  0;
    int            endV            =  12 / scanlineH;
    int            startIncV       =  45 / scanlineH;
    int            endIncV         =  60 / scanlineH;
    
    static  unsigned char  vertScanV[ MINGIN_MAX_SCREEN_W ];
    
    if( inW == mx_crtOverlayW
        &&
        inH == mx_crtOverlayH ) {
        /* existing overlay already matches */
        return;
        }

    /* check for cached version */

    nativeResName =
        maxigin_stringConcat4(
        "__",
        maxigin_intToString( MAXIGIN_GAME_NATIVE_W ),
        "x",
        maxigin_intToString( MAXIGIN_GAME_NATIVE_H ) );

    resName = maxigin_stringConcat6( "maxigin_crtOverlay_",
                                     maxigin_intToString( inW ),
                                     "x",
                                     maxigin_intToString( inH ),
                                     nativeResName,
                                     ".bin" );
    
    storageHandle = mingin_startReadPersistData( resName,
                                                 &storeLen );

    if( storageHandle != -1 ) {

        if( storeLen == numBytes ) {
            int  numRead  =  mingin_readPersistData( storageHandle,
                                                     numBytes,
                                                     mx_crtOverlayPixelBuffer );

            if( numRead == numBytes ) {
                
                mingin_endReadPersistData( storageHandle );
                
                mx_crtOverlayW = inW;
                mx_crtOverlayH = inH;

                return;
                }
            }

        maxigin_logString( "Failed to read expected number of bytes from "
                           "crtOverlay cache:  ",
                           resName );
        
        mingin_endReadPersistData( storageHandle );
        }

    
    
    maxigin_randSeed( &rand,
                      2139349 );

    

    scanlineV = (unsigned char)( maxigin_randRange( &rand,
                                                    startV,
                                                    endV ) );

    for( x = 0;
         x < inW;
         x ++ ) {

        /* make it more faint for the vertical scanlines */
        vertScanV[x] = scanlineV / 4;

        scanlineI ++;

        if( scanlineI == scanlineH ) {
            /* start next line */
            scanlineV = (unsigned char)( maxigin_randRange( &rand,
                                                            startV,
                                                            endV ) );
            scanlineI = 0;
            }
        else {
            /* continue this scan line */
            scanlineV = (unsigned char)( scanlineV +
                                         maxigin_randRange( &rand,
                                                            startIncV,
                                                            endIncV ) );
            }
        }

    /* reset for horizontal scan lines */
    scanlineI = 0;
    scanlineV = (unsigned char)( maxigin_randRange( &rand,
                                                    startV,
                                                    endV ) );

    for( y = 0;
         y < inH;
         y ++ ) {

        int  rowStart   =  y * inW;
        long  dY        =  y - halfH;
        long  dY2;
        
        /* normalize to 255 range before squaring
           this makes an oval vignette that matches our screen aspect ratio */
        dY = ( dY * 255 ) / halfH;
        
        dY2 = dY * dY;
        
        for( x = 0;
             x < inW;
             x ++ ) {

            int            i        =  rowStart + x;
            long           dX       =  x - halfW;
            long           r2;
            unsigned char  vTweak;

            /* again, normalize to 255 range before squaring, for
               the oval vignette */
            dX = ( dX * 255 ) / halfW;

            r2 = dY2 + dX * dX;

            /* normalize r2 to 255 max, so we can cube it below to
               make a smoother vignette without an abrupt start */
            r2 = ( r2 * 255 ) / r2Max;

            /* push it back from center, so there's a center region
               with no vignetting at all */
            r2 -= 40;

            if( r2 <= 0 ) {
                mx_crtOverlayPixelBuffer[i] = 255;
                }
            else {

                /* we want this, but it can overflow a 32-bit int:
                   
                   mx_crtOverlayPixelBuffer[i] =
                       (unsigned char)(
                           ( ( cube255 - r2 * r2 * r2 ) * 255 ) / cube255 );

                   Instead, we can divide by (cube255 / 255), so we avoid
                   that extra 255 multiplication in the numerator

                   Note that (cube255 / 255) = square255.
                */

                mx_crtOverlayPixelBuffer[i] =
                    (unsigned char)(
                        ( cube255 - r2 * r2 * r2 ) / square255 );
                }


            if( mx_crtOverlayPixelBuffer[i] > scanlineV ) {
                mx_crtOverlayPixelBuffer[i] =
                    (unsigned char)( mx_crtOverlayPixelBuffer[i] - scanlineV );
                }
            else {
                mx_crtOverlayPixelBuffer[i] = 0;
                }

            vTweak = (unsigned char)( maxigin_randRange( &rand,
                                                         0,
                                                         20 ) );

            if( mx_crtOverlayPixelBuffer[i] > vTweak ) {
                mx_crtOverlayPixelBuffer[i] =
                    (unsigned char)( mx_crtOverlayPixelBuffer[i] - vTweak );
                }
            else {
                mx_crtOverlayPixelBuffer[i] = 0;
                }

            if( mx_crtOverlayPixelBuffer[i] > vertScanV[x] ) {
                mx_crtOverlayPixelBuffer[i] =
                    (unsigned char)( mx_crtOverlayPixelBuffer[i] -
                                     vertScanV[x] );
                }
            else {
                mx_crtOverlayPixelBuffer[i] = 0;
                }
            }

        scanlineI ++;

        if( scanlineI == scanlineH ) {
            /* start next line */
            scanlineV = (unsigned char)( maxigin_randRange( &rand,
                                                            startV,
                                                            endV ) );
            scanlineI = 0;
            }
        else {
            /* continue this scan line */
            scanlineV = (unsigned char)( scanlineV +
                                         maxigin_randRange( &rand,
                                                            startIncV,
                                                            endIncV ) );
            }
        }

    mx_crtOverlayW = inW;
    mx_crtOverlayH = inH;

    /* now cache result */

    storageHandle = mingin_startWritePersistData( resName );

    if( storageHandle != -1 ) {

        char  success  =  mingin_writePersistData( storageHandle,
                                                   numBytes,
                                                   mx_crtOverlayPixelBuffer );

        if( ! success ) {
            maxigin_logString( "Failed to write out crtOverlay: ",
                               resName );
            }
        mingin_endWritePersistData( storageHandle );
        }
    else {
        maxigin_logString( "Failed to open crtOverlay for writing: ",
                           resName );
        }
    }



static  char  mx_resourceCacheLoaded          =  0;
static  char  mx_resourceCacheBad             =  0;
static  int   mx_nextCachedSpriteHandle       =  0;
static  int   mx_nextCachedSpriteStripHandle  =  0;
static  int   mx_nextCachedSoundHandle        =  0;

static void mx_initResourceCache( void );

static void mx_finalizeResourceCache( void );



#define  MAXIGIN_RES_MAX_BULK_NAME_LENGTH     64

#define  MAXIGIN_SPRITE_HASH_LENGTH            4


typedef struct MaxiginSprite {
        
        int            w;
        int            h;

        /* how far visible pixels (alpha > 0) extend beyond left and
           right of sprite center */
        int            leftVisibleRadius;
        int            rightVisibleRadius;

        /* how far visible pixels (alpha > 0) extend above and
           below sprite center */
        int            upperVisibleRadius;
        int            lowerVisibleRadius;
        
        /*
          Index for this sprite into font kerning table.

          Only used for sprites that are font glyphs.
          
          -1 if it hasn't been computed.
        */
        int            kerningTableIndex;

        
        /* index into mx_spriteBytes */
        int            startByte;

        char           bulkResourceName[ MAXIGIN_RES_MAX_BULK_NAME_LENGTH ];

        char           pendingChange;

        int            retryCount;

        int            stepsUntilNextRetry;

        /* -1 if this sprite has no glow sprite */
        int            glowSpriteHandle;
        int            glowRadius;
        int            glowIterations;

        /* -1 if this sprite has not had a color map applied */
        int            colorMapHandle;
        int            colorMapRow;
        /* 1 if this sprite is itself a color map */
        char           isColorMap;

        
        int            numShadows;
        int            shadowSpriteHandle [ MAXIGIN_MAX_NUM_DROP_SHADOWS ];
        int            shadowRadius       [ MAXIGIN_MAX_NUM_DROP_SHADOWS ];
        int            shadowIterations   [ MAXIGIN_MAX_NUM_DROP_SHADOWS ];
        unsigned char  shadowBottomAlpha  [ MAXIGIN_MAX_NUM_DROP_SHADOWS ];
        unsigned char  shadowTopAlpha     [ MAXIGIN_MAX_NUM_DROP_SHADOWS ];
        unsigned char  shadowBottomPercent[ MAXIGIN_MAX_NUM_DROP_SHADOWS ];
        unsigned char  shadowTopPercent   [ MAXIGIN_MAX_NUM_DROP_SHADOWS ];
        int            shadowDarkness     [ MAXIGIN_MAX_NUM_DROP_SHADOWS ];
        unsigned char  shadowGrayValue    [ MAXIGIN_MAX_NUM_DROP_SHADOWS ];
        

        /* handle of full sprite strip that this is a sub-sprite of, or -1
           if not part of a strip */
        int            stripParentHandle;
        int            stripIndex;

        /* if this sprite is the parent of a strip of sprites, this
           is the handle to the sprite strip, or -1 if not */
        int            stripChildHandle;

        char           changedOnDisk;
        
        unsigned char  hash[ MAXIGIN_SPRITE_HASH_LENGTH ];
        
    } MaxiginSprite;



static  unsigned char  mx_spriteBytes  [ MAXIGIN_MAX_TOTAL_SPRITE_BYTES ];
static  MaxiginSprite  mx_sprites      [ MAXIGIN_MAX_NUM_SPRITES        ];

static  int            mx_numSpriteBytesUsed  =  0;
static  int            mx_numSprites          =  0;



typedef struct MaxiginSoundEffect {

        int  numSampleFrames;

        /* first sample first byte position in mx_soundBytes */
        int   startByte;

        char  bulkResourceName[ MAXIGIN_RES_MAX_BULK_NAME_LENGTH ];
        
    } MaxiginSoundEffect;


static  unsigned char       mx_soundBytes  [ MAXIGIN_MAX_TOTAL_SOUND_BYTES ];
static  MaxiginSoundEffect  mx_soundEffects[ MAXIGIN_MAX_NUM_SOUND_EFFECTS ];

static  int                 mx_numSoundBytes    =  0;
static  int                 mx_numSoundEffects  =  0;




static void mx_dumpSpriteRGBA( int  inSpriteHandle ) {

    if( inSpriteHandle >= 0 ) {
        
        MaxiginSprite  *s  =  &( mx_sprites[ inSpriteHandle ] );

        mx_dumpRGBAPixels( &( mx_spriteBytes[ s->startByte ] ),
                           s->w,
                           s->h );
        }
    }



typedef struct MaxiginClipRectangle {

        int  startX;
        int  endX;
        int  startY;
        int  endY;

    } MaxiginClipRectangle;



static  MaxiginClipRectangle  mx_clipStack
                                  [ MAXIGIN_MAX_NUM_CLIPPING_RECTANGLES ];

static  int                   mx_clipStackDepth  =  0;



void maxigin_drawPushClipRectangle( int  inStartX,
                                    int  inEndX,
                                    int  inStartY,
                                    int  inEndY ) {
    
    MaxiginClipRectangle  curClip;

    int                   nextStackPos;

    if( mx_clipStackDepth > 0 ) {
        curClip = mx_clipStack[ mx_clipStackDepth - 1 ];
        }
    else {
        /* empty stack, cur is whole screen */
        curClip.startX = 0;
        curClip.endX   = MAXIGIN_GAME_NATIVE_W - 1;
        curClip.startY = 0;
        curClip.endY   = MAXIGIN_GAME_NATIVE_H - 1;
        }

    
    /* handle -1 params for defaults, all the way to edge of screen */
    if( inStartX == -1 ) {
        inStartX = 0;
        }
    if( inEndX == -1 ) {
        inEndX = MAXIGIN_GAME_NATIVE_W - 1;
        }
    if( inStartY == -1 ) {
        inStartY = 0;
        }
    if( inEndY == -1 ) {
        inEndY = MAXIGIN_GAME_NATIVE_H - 1;
        }

    /* trim new clip by current
       
       since the first clip pushed is trimmed by screen, all
       clips will also be trimmed by screen, since they are nested */

    if( inStartX < curClip.startX ) {
        inStartX = curClip.startX;
        }
    if( inEndX > curClip.endX ) {
        inEndX = curClip.endX;
        }
    if( inStartY < curClip.startY ) {
        inStartY = curClip.startY;
        }
    if( inEndY > curClip.endY ) {
        inEndY = curClip.endY;
        }

    nextStackPos = mx_clipStackDepth;

    if( nextStackPos >= MAXIGIN_MAX_NUM_CLIPPING_RECTANGLES ) {
        maxigin_logInt2( "Trying to push clipping rectangle number ",
                         nextStackPos + 1,
                         ", but there's only room for ",
                         MAXIGIN_MAX_NUM_CLIPPING_RECTANGLES,
                         ", merging this rectangle with previous one." );
        nextStackPos = MAXIGIN_MAX_NUM_CLIPPING_RECTANGLES - 1;
        }
    else {
        mx_clipStackDepth ++;
        }
    
    mx_clipStack[ nextStackPos ].startX = inStartX;
    mx_clipStack[ nextStackPos ].endX = inEndX;
    mx_clipStack[ nextStackPos ].startY = inStartY;
    mx_clipStack[ nextStackPos ].endY = inEndY;  
    }



void maxigin_drawPopClipRectangle( void ) {
    mx_clipStackDepth --;

    if( mx_clipStackDepth < 0 ) {
        mx_clipStackDepth = 0;
        }
    }



void maxigin_drawClearClipRectangles( void ) {
    mx_clipStackDepth = 0;
    }



#define  MAXIGIN_TGA_BUFFER_SIZE  256

static  unsigned char  mx_tgaReadBuffer[ MAXIGIN_TGA_BUFFER_SIZE ];



#define  MAXIGIN_PADDED_INT_LENGTH  12


/*
  Reads int and jumps ahead MAXIGIN_PADDED_INT_LENGTH total bytes, to skip
  all padding.

  Returns 1 on success, 0 on failure.
*/
static char mx_readPaddedIntFromPeristentData( int   inStoreReadHandle,
                                               int  *outInt );



/*
  Writes a \0-terminated string representation of an int to data store,
  and pads it with \0 characters afterwards to fill paddedIntLength total.

  Returns 1 on success, 0 on failure.
*/
static char mx_writePaddedIntToPerisistentData( int  inStoreWriteHandle,
                                                int  inInt );



/*
  encapsulates both bulkReadHandle and persistentDataReadHandle
  this allows us to cache generated sprites in our persistent data
  and load them using the same code as fixed sprites loaded from bulk data
*/
typedef struct MinginOpenData {

        int   readHandle;
        /* 0 if persistent data, 1 if bulk data */
        char  isBulk;
        
    } MinginOpenData;



static int mx_readData( MinginOpenData  *inDataHandle,
                        int              inNumBytesToRead,
                        unsigned char   *inByteBuffer ) {

    if( inDataHandle->isBulk ) {
        return mingin_readBulkData( inDataHandle->readHandle,
                                    inNumBytesToRead,
                                    inByteBuffer );
        }
    else {
        return mingin_readPersistData( inDataHandle->readHandle,
                                       inNumBytesToRead,
                                       inByteBuffer );
        }
    }



static int mx_getDataPosition( MinginOpenData  *inDataHandle ) {
    if( inDataHandle->isBulk ) {
        return mingin_getBulkDataPosition( inDataHandle->readHandle );
        }
    else {
        return mingin_getPersistDataPosition( inDataHandle->readHandle );
        }
    }

        

/* removes sprite data from sprite data store and collapses
   subsequent sprite data back to fill the gap
*/
static void mx_removeSpriteData( int  inSpriteHandle ) {

    int  b;
    int  s;
    int  oldSpriteBytes;

    if( inSpriteHandle < 0 ) {
        return;
        }

    oldSpriteBytes = mx_sprites[ inSpriteHandle ].w *
                     mx_sprites[ inSpriteHandle ].h * 4;


    if( mx_sprites[ inSpriteHandle ].startByte == -1 ) {
        /* data already removed */
        return;
        }
        
    /* collapse memory location of existing sprite,
       moving all subsequent sprite data back */

    for( b = mx_sprites[ inSpriteHandle ].startByte;
         b < mx_numSpriteBytesUsed - oldSpriteBytes;
         b ++ ) {

        mx_spriteBytes[ b ] = mx_spriteBytes[ b + oldSpriteBytes ];
        }

    /* update all sprites that pointed into the now-moved sprite data */
    for( s = 0;
         s < mx_numSprites;
         s ++ ) {
            
        if( mx_sprites[ s ].startByte
            > 
            mx_sprites[ inSpriteHandle ].startByte ) {

            mx_sprites[ s ].startByte -= oldSpriteBytes;
            }
        }

    mx_numSpriteBytesUsed -= oldSpriteBytes;

    /* stick -1 in for byte index of this sprite record, since
       its data is gone */
    mx_sprites[ inSpriteHandle ].startByte = -1;
    }




static void mx_recomputeSpriteAttributes( int  inSpriteHandle ) {

    if( inSpriteHandle < 0 ) {
        return;
        }
    else {
        
        MaxiginSprite  *s            =  &( mx_sprites[ inSpriteHandle ] );
    
        int             leftRadius      =  0;
        int             rightRadius     =  0;
        int             upperRadius     =  0;
        int             lowerRadius     =  0;
        int             w               =  s->w;
        int             h               =  s->h;
        int             xCenter         =  w / 2;
        int             yCenter         =  h / 2;
        int             y;
        int             startByte       =  s->startByte;
        int             numSpriteBytes  =  w * h * 4;
    
        /* find left/right visible extents */
    
        for( y = 0;
             y < h;
             y ++ ) {

            int   curByte  =  startByte + y * w * 4;
            int   x;
            char  someVis  =  0;
        
        
            for( x = 0;
                 x < w;
                 x ++ ) {

                unsigned char  a  =  mx_spriteBytes[ curByte + 3 ];

                if( a > 0 ) {

                    if( x - xCenter > rightRadius ) {
                        rightRadius = x - xCenter;
                        }
                    else if( xCenter - x > leftRadius ) {
                        leftRadius = xCenter - x;
                        }
                    someVis = 1;
                    }
            
                /* on to next pixel */
                curByte += 4;
                }

            if( someVis ) {
                /* some pixels in this row are visible */  
                if( y - yCenter > lowerRadius ) {
                    lowerRadius =  y - yCenter;
                    }
                else if( yCenter - y > upperRadius ) {
                    upperRadius = yCenter - y;
                    }
                }       
            }

        s->leftVisibleRadius  = leftRadius;

        /* center position is actually off by 1 in favor of left radius */
        s->rightVisibleRadius = rightRadius + 1;

        s->upperVisibleRadius = upperRadius;
        s->lowerVisibleRadius = lowerRadius + 1;
    

        /* hash bytes after origin flip and BGRA conversion */

        maxigin_flexHash( numSpriteBytes,
                          &( mx_spriteBytes[ startByte ] ),
                          MAXIGIN_SPRITE_HASH_LENGTH,
                          s->hash );
        }
    }



static void mx_initEmptyShadows( int  inSpriteHandle ) {

    int  i;

    if( inSpriteHandle < 0 ) {
        return;
        }

    mx_sprites[ inSpriteHandle ].numShadows = 0;

    for( i = 0;
         i < MAXIGIN_MAX_NUM_DROP_SHADOWS;
         i ++ ) {

        mx_sprites[ inSpriteHandle ].shadowSpriteHandle[ i ] = -1;
        }
    
    }



static int mx_reloadSpriteFromOpenData( const char      *inBulkResourceName,
                                        int              inReloadHandle,
                                        MinginOpenData  *inReadHandle,
                                        int              inNumBytesLeft ) {
    int   numBytes;
    int   numRead;

    int   idFieldSize;
    char  originAtTop;
    int   w;
    int   h;
    
    int   neededSpriteBytes;
    int   newSpriteHandle;
    int   neededFileSpriteBytes;
    
    int   b;
    int   startByte;
    int   headerStartPos;
    int   headerTotalBytes;

    char  makingNewSprite     =  0;

    
    newSpriteHandle = inReloadHandle;

    if( newSpriteHandle == -1 ) {
        makingNewSprite = 1;
        newSpriteHandle = mx_numSprites;
        }
    
    
    if( makingNewSprite
        &&
        mx_numSprites >= MAXIGIN_MAX_NUM_SPRITES ) {

        if( inReloadHandle == -1 ) {
            /* suppress error messages when reloading */
            
            maxigin_logInt( "Alreaded loaded maximum number of sprites: ",
                            mx_numSprites );
            maxigin_logString( "Failed to load sprite: ",
                               inBulkResourceName );
            }
        return -1;
        }

    
    numBytes = inNumBytesLeft;

    if( numBytes < 18 ) {
        if( inReloadHandle == -1 ) {
            maxigin_logString( "Sprite file too small to contain TGA header: ",
                               inBulkResourceName );
            }
        
        return -1;
        }


    /* we might not be reading from a raw tga file, but instead
       tga data embedded in other data
       so header might not start at 0 position in data */
    headerStartPos = mx_getDataPosition( inReadHandle );

    
    numRead = mx_readData( inReadHandle,
                           18,
                           mx_tgaReadBuffer );

    if( numRead != 18 ) {
        if( inReloadHandle == -1 ) {
            maxigin_logString( "Failed to read TGA header: ",
                               inBulkResourceName );
            }
        
        return -1;
        }

    if( mx_tgaReadBuffer[2]  != 2       /* image type code */
        ||
        mx_tgaReadBuffer[1]  != 0       /* color map type */
        ||
        ( mx_tgaReadBuffer[16] != 24
          &&
          mx_tgaReadBuffer[16] != 32 ) ) {  /* bits per pixel */

        if( inReloadHandle == -1 ) {
            maxigin_logString(
                "Only uncompressed unmapped 32-bit RGBA and 24-bit RGB "
                "TGA files can be loaded: ",
                inBulkResourceName );
            }
        
        return -1;
        }

    idFieldSize = mx_tgaReadBuffer[ 0 ];
    
    w = mx_tgaReadBuffer[ 13 ] << 8
        |
        mx_tgaReadBuffer[ 12 ];

    h = mx_tgaReadBuffer[ 15 ] << 8
        |
        mx_tgaReadBuffer[ 14 ];

    
    neededSpriteBytes = w * h * 4;

    if( mx_tgaReadBuffer[16] == 32 ) {
        neededFileSpriteBytes = w * h * 4;
        }
    else {
        neededFileSpriteBytes = w * h * 3;
        }
    

    /* image descriptor byte, with bit 5 indicating image vertical flip */
    originAtTop = mx_tgaReadBuffer[ 17 ]
                  &
                  ( 1 << 5 );

    
    /* now read the id field and ignore it */
    if( idFieldSize > 0 ) {
        numRead = mx_readData( inReadHandle,
                               idFieldSize,
                               mx_tgaReadBuffer );

        if( numRead != idFieldSize ) {
            if( inReloadHandle == -1 ) {
                maxigin_logString( "Failed to read id field from TGA data: ",
                                   inBulkResourceName );
                }
        
            return -1;
            }
        }

    /* now we're done reading the header
       image data next */
    
    /* TGA pixels are in BGRA order */

    headerTotalBytes  =  mx_getDataPosition( inReadHandle ) - headerStartPos;
    
        
    if( numBytes - headerTotalBytes
        < neededFileSpriteBytes ) {

        if( inReloadHandle == -1 ) {
            maxigin_logString( "Full TGA pixel data truncated: ",
                               inBulkResourceName );
            }
        
        return -1;
        }

    
    if( ! makingNewSprite
        &&
        mx_sprites[ newSpriteHandle ].startByte == -1 ) {

        /* existing sprite data has been deleted before reload was called */

        makingNewSprite = 1;
        }

    
    if( ! makingNewSprite
        &&
        ( mx_sprites[ newSpriteHandle ].w != w
          ||
          mx_sprites[ newSpriteHandle ].h != h ) ) {

        /* mismatch with existing record, sprite changing size*/

        int  oldNeededSpriteBytes  =  mx_sprites[ newSpriteHandle ].w *
                                      mx_sprites[ newSpriteHandle ].h * 4;

        if( neededSpriteBytes > oldNeededSpriteBytes ) {
            /* reloaded sprite getting bigger */
            if( neededSpriteBytes + mx_numSpriteBytesUsed - oldNeededSpriteBytes
                >
                MAXIGIN_MAX_TOTAL_SPRITE_BYTES ) {

                maxigin_logString(
                    "Not enough space in static memory to reload sprite that "
                    "is increasing in size: ",
                    inBulkResourceName );
        
                return -1;
                }
            }


        mx_removeSpriteData( newSpriteHandle );
        
        makingNewSprite = 1;
        }

    

    if( makingNewSprite
        &&
        neededSpriteBytes + mx_numSpriteBytesUsed
        >
        MAXIGIN_MAX_TOTAL_SPRITE_BYTES ) {

        maxigin_logString( "Not enough space in static memory to load sprite: ",
                           inBulkResourceName );

        maxigin_logInt2( "",
                         MAXIGIN_MAX_TOTAL_SPRITE_BYTES,
                         " bytes total, ",
                         mx_numSpriteBytesUsed,
                         " bytes used" );
        
        return -1;
        }

    if( makingNewSprite ) {
        
        /* read into end of sprite bytes */
        
        numRead = mx_readData(
                      inReadHandle,
                      neededFileSpriteBytes,
                      &( mx_spriteBytes[ mx_numSpriteBytesUsed ] ) );
        }
    else {
        
        /* read into region pointed to by existing sprite record */
        
        startByte = mx_sprites[ newSpriteHandle ].startByte;
        
        numRead = mx_readData(
                      inReadHandle,
                      neededFileSpriteBytes,
                      &( mx_spriteBytes[ startByte ] ) );
        }

    
    if( numRead != neededFileSpriteBytes ) {
        maxigin_logString( "Failed to read full TGA pixel data: ",
                           inBulkResourceName );
        return -1;
        }
    
    
    mx_sprites[ newSpriteHandle ].w          =  w;
    mx_sprites[ newSpriteHandle ].h          =  h;

    if( makingNewSprite ) {
        mx_sprites[ newSpriteHandle ].startByte  =  mx_numSpriteBytesUsed;
        mx_numSpriteBytesUsed += neededSpriteBytes;
        }

    /* copy bulk resource name into struct */
    b = 0;
    while( inBulkResourceName[ b ] != '\0'
           &&
           b < MAXIGIN_RES_MAX_BULK_NAME_LENGTH - 1 ) {
        
        mx_sprites[ newSpriteHandle ].bulkResourceName[ b ] =
                                    inBulkResourceName[ b ];
        b++;
        }
    mx_sprites[ newSpriteHandle ].bulkResourceName[ b ] = '\0';

    /* successfully loaded this sprite
       change to data no longer pending */
    mx_sprites[ newSpriteHandle ].pendingChange       = 0;
    mx_sprites[ newSpriteHandle ].retryCount          = 0;
    mx_sprites[ newSpriteHandle ].stepsUntilNextRetry = 0;

    mx_sprites[ newSpriteHandle ].stripParentHandle = -1;
    mx_sprites[ newSpriteHandle ].stripIndex = -1;
    
    if( newSpriteHandle == mx_numSprites ) {

        /* leave stripChildHandle alone if we're reloading an existing sprite */
        
        mx_sprites[ newSpriteHandle ].stripChildHandle  = -1;

        /* leave old glow handle in place if this isn't a new sprite record */
        
        mx_sprites[ newSpriteHandle ].glowSpriteHandle   = -1;

        mx_initEmptyShadows( newSpriteHandle );

        mx_sprites[ newSpriteHandle ].kerningTableIndex  = -1;

        mx_sprites[ newSpriteHandle ].colorMapHandle     = -1;
        mx_sprites[ newSpriteHandle ].colorMapRow        = -1;
        mx_sprites[ newSpriteHandle ].isColorMap         =  0;
        
        mx_numSprites ++;
        }

    
    startByte = mx_sprites[ newSpriteHandle ].startByte;
    

    if( neededSpriteBytes == w * h * 4
        &&
        neededFileSpriteBytes == w * h * 3 ) {
        
        /* we want BRGA sprite data, but we read BRG data from the file */
        
        /* do BRG -> BRGA conversion, with all A values set to 255 */

        /* walk backward through file data, which is filled into our
           first 3/4 of the sprite buffer, while we
           also walk backward through our full sprite buffer,
           copying pixels last-first
        */
        int fb  =  startByte + neededFileSpriteBytes - 1;
        int sb  =  startByte + neededSpriteBytes     - 1;

        while( fb > startByte
               &&
               sb > startByte ) {

            /* each iteration, we move fb back by only 3 bytes
               we move sb back by 4 bytes */

            /* fixed, fully-opaque alpha */
            mx_spriteBytes[ sb -- ] =  255;

            /* copy g b r */
            mx_spriteBytes[ sb -- ] = mx_spriteBytes[ fb -- ];
            mx_spriteBytes[ sb -- ] = mx_spriteBytes[ fb -- ];
            mx_spriteBytes[ sb -- ] = mx_spriteBytes[ fb -- ];
            }
        }
    


    /* now do BGRA to RGBA conversion */

    
    b = startByte;

    while( b < startByte + neededSpriteBytes ) {
        
        unsigned char  blue  =  mx_spriteBytes[ b ];
        
        /* swap red and blue bytes */
        mx_spriteBytes[ b ] = mx_spriteBytes[ b + 2 ];

        mx_spriteBytes[ b + 2 ] = blue;

        b += 4;
        }
    
    if( ! originAtTop ) {

        int  stopRow  =  h / 2;
        int  r;

        for( r = 0;
             r < stopRow;
             r ++ ) {

            int  otherRow        =  ( h - 1 ) - r;
            int  rStartByte      =  r        * w * 4 + startByte;
            int  otherStartByte  =  otherRow * w * 4 + startByte;
            int  rowBytes        =  w * 4;

            for( b = 0;
                 b < rowBytes;
                 b ++ ) {

                unsigned char  temp  =  mx_spriteBytes[ rStartByte + b ];

                mx_spriteBytes    [ rStartByte     + b ] =
                    mx_spriteBytes[ otherStartByte + b ];
                
                mx_spriteBytes[ otherStartByte + b ] = temp;
                }
            }
        }

    
    mx_recomputeSpriteAttributes( newSpriteHandle );
     
    
    return newSpriteHandle;
    }



/* inReloadHandle is -1 if loading a new sprite */
static int mx_reloadSprite( const char  *inBulkResourceName,
                            int          inReloadHandle ) {
    
    int             numBytes;
    int             spriteHandle;
    MinginOpenData  openData;
    
    openData.readHandle = mingin_startReadBulkData( inBulkResourceName,
                                                    & numBytes );

    if( openData.readHandle == -1 ) {
        if( inReloadHandle == -1 ) {
            maxigin_logString( "Failed to open sprite: ",
                               inBulkResourceName );
            }
        return -1;
        }

    openData.isBulk = 1;

    spriteHandle = mx_reloadSpriteFromOpenData( inBulkResourceName,
                                                inReloadHandle,
                                                & openData,
                                                numBytes );

    mingin_endReadBulkData( openData.readHandle );
    
    return spriteHandle;
    }


static  char  mx_spriteTempOnly  =  0;


int maxigin_initSprite( const char  *inBulkResourceName ) {

    int  handle;
    
    if( ! mx_areWeInMaxiginGameInitFunction ) {
        mingin_log( "Game tried to call maxigin_initSprite "
                    "from outside of maxiginGame_init\n" );
        return -1;
        }

    /* don't look for temp sprites in the resource cache, always
       load them from scratch */
    if( mx_resourceCacheLoaded
        &&
        ! mx_spriteTempOnly ) {

        if( mx_nextCachedSpriteHandle < mx_numSprites ) {

            if( maxigin_stringsEqual(
                    mx_sprites[ mx_nextCachedSpriteHandle ].bulkResourceName,
                    inBulkResourceName ) ) {
                int  thisHandle = mx_nextCachedSpriteHandle;
                mx_nextCachedSpriteHandle ++;
                return thisHandle;
                }
            }
        maxigin_logString( "Mismatch in resource cache for:  ",
                           inBulkResourceName );

        mx_resourceCacheBad = 1;
        }
    

    handle = mx_reloadSprite( inBulkResourceName,
                              -1 );

    if( handle != -1 ) {
        /* don't count as changed until next reload */
        mx_sprites[ handle ].changedOnDisk = 0;
        }

    return handle;
    }



char maxigin_getSpriteChanged( int  inSpriteHandle ) {

    char  changed;
    
    if( inSpriteHandle == -1 ) {
        return 0;
        }
    changed = mx_sprites[ inSpriteHandle ].changedOnDisk;

    mx_sprites[ inSpriteHandle ].changedOnDisk = 0;

    return changed;
    }



char maxigin_loadTempSprite( const char      *inBulkResourceName,
                             unsigned char  **outRGBABytePointer,
                             int             *outWidth,
                             int             *outHeight ) {

    char  oldInitFlag  =  mx_areWeInMaxiginGameInitFunction;
    
    int   s;

    /* force this to allow temp sprite loading outside of init function */
    mx_areWeInMaxiginGameInitFunction = 1;
    mx_spriteTempOnly = 1;

    s = maxigin_initSprite( inBulkResourceName );

    mx_spriteTempOnly = 0;
    mx_areWeInMaxiginGameInitFunction = oldInitFlag;
    

    if( s == -1 ) {
        return 0;
        }

    *outRGBABytePointer = &( mx_spriteBytes[ mx_sprites[ s ].startByte ] );

    *outWidth  = mx_sprites[ s ].w;
    *outHeight = mx_sprites[ s ].h;

    /* undo loading sprite
       the bytes will still be valid until next time a sprite is
       reloaded */
    mx_numSpriteBytesUsed -= mx_sprites[ s ].w * mx_sprites[ s ].h  *  4;
    mx_numSprites --;

    return 1;
    }



/* writes sprite pixel data to open handle as a TGA file */
static void mx_writeSpriteToOpenData( int  inSpriteHandle,
                                      int  inPersistentDataWriteHandle ) {

    int            w;
    int            h;
    int            p;
    int            b;
    int            numPixels;
    char           success;
    unsigned char  tgaHeader[ 18 ];
    int            bgraBufferPos  =  0;

    enum{ BGRA_BUFFER_SIZE = 4096 };
    
    static  unsigned char  bgraBuffer[ BGRA_BUFFER_SIZE ];

    if( inSpriteHandle < 0 ) {
        return;
        }

    w = mx_sprites[ inSpriteHandle ].w;
    h = mx_sprites[ inSpriteHandle ].h;

    numPixels = w * h;

    /* empty ID field */
    tgaHeader[ 0 ] = 0;
    /* no color map */
    tgaHeader[ 1 ] = 0;
    /* image type, unmapped RGBA */
    tgaHeader[ 2 ] = 2;
    /* empty color map spec */
    tgaHeader[ 3 ] = 0;
    tgaHeader[ 4 ] = 0;
    tgaHeader[ 5 ] = 0;
    tgaHeader[ 6 ] = 0;
    tgaHeader[ 7 ] = 0;
    /* x origin 2-byte int */
    tgaHeader[ 8 ] = 0;
    tgaHeader[ 9 ] = 0;
    /* y origin 2-byte int */
    tgaHeader[ 10 ] = 0;
    tgaHeader[ 11 ] = 0;
    /* width, lo-hi byte */
    tgaHeader[ 12 ] = (unsigned char)( w & 0xFF );
    tgaHeader[ 13 ] = (unsigned char)( w >> 8 );
    /* height, lo-hi byte */
    tgaHeader[ 14 ] = (unsigned char)( h & 0xFF );
    tgaHeader[ 15 ] = (unsigned char)( h >> 8 );
    /* bits per pixel, RGBA is 32 */
    tgaHeader[ 16 ] = 32;
    /* 8-bit attribute (for the A component)
       and a 1 in the 5th position, since origin at upper left corner */
    tgaHeader[ 17 ] = 8 | 1 << 5;


    success = mingin_writePersistData( inPersistentDataWriteHandle,
                                       18,
                                       tgaHeader );

    if( ! success ) {
        mingin_log( "Failed to write TGA header to persistent data store.\n" );
        return;
        }

    /* perform RGBA to BGRA conversion as we write pixels to file */
    
    b = mx_sprites[ inSpriteHandle ].startByte;
    
    for( p = 0;
         p < numPixels;
         p ++ ) {
        
        
        bgraBuffer[ bgraBufferPos + 2 ] = mx_spriteBytes[ b ++ ];
        bgraBuffer[ bgraBufferPos + 1 ] = mx_spriteBytes[ b ++ ];
        bgraBuffer[ bgraBufferPos + 0 ] = mx_spriteBytes[ b ++ ];
        bgraBuffer[ bgraBufferPos + 3 ] = mx_spriteBytes[ b ++ ];

        bgraBufferPos += 4;

        if( bgraBufferPos == BGRA_BUFFER_SIZE ) {
            /* full buffer, write out */
            success = mingin_writePersistData(
                inPersistentDataWriteHandle,
                BGRA_BUFFER_SIZE,
                bgraBuffer );
            if( ! success ) {
                mingin_log(
                    "Failed to write TGA pixel data to "
                    "persistent data store.\n" );
                return;
                }

            /* reset buffer pos */
            bgraBufferPos = 0;
            }
        }

    if( bgraBufferPos > 0 ) {
        /* some left in last buffer, write it out */
        
        success = mingin_writePersistData(
                inPersistentDataWriteHandle,
                bgraBufferPos,
            bgraBuffer );

        if( ! success ) {
            mingin_log(
                "Failed to write TGA pixel data to "
                "persistent data store.\n" );
            return;
            }
        }
        
    }



static void mx_blurSprite( int  inSpriteHandle,
                           int  inRadius,
                           int  inIterations ) {

    int  w;
    int  h;
    int  startByte;
    int  tempStartByte;
    int  sourceStartByte;
    int  destStartByte;
    int  i;
    int  b;
    int  y;
    int  x;
    int  neededExtraBytes;

    if( inSpriteHandle < 0 ) {
        return;
        }
    
    w                =  mx_sprites[ inSpriteHandle ].w;
    h                =  mx_sprites[ inSpriteHandle ].h;
    startByte        =  mx_sprites[ inSpriteHandle ].startByte;
    neededExtraBytes =  w * h * 4;
    
    if( mx_numSpriteBytesUsed + neededExtraBytes >
        MAXIGIN_MAX_TOTAL_SPRITE_BYTES ) {

        mingin_log( "Not enough extra sprites bytes in sprite data buffer "
                    "to perform mx_blurSprite.\n" );
        return;
        }
    
    tempStartByte = mx_numSpriteBytesUsed;

    /* zero out temp... black transparent pixels */
    for( b = 0;
         b < neededExtraBytes;
         b ++ ) {
        mx_spriteBytes[ tempStartByte + b ] = 0;
        }
    

    /* start with main sprite as source, blank buffer as dest */
    sourceStartByte = startByte;
    destStartByte   = tempStartByte;
    
    for( i = 0;
         i < inIterations;
         i ++ ) {

        int  tempTempStartByte;
        int  startY              =  inRadius;
        int  endY                =  h - inRadius;
        int  startX              =  inRadius;
        int  endX                =  w - inRadius;

        /* ignore edge cases
           start blur pushed into image far enough where
           our blur radius never goes outside of image */

        
        for( y = startY;
             y < endY;
             y ++ ) {

            long           boxAccume[3]  =  { 0, 0, 0 };
            long           alphaSum      =  0;
            int            py;
            int            px;
            int            pixelsInBox   =  0;
            int            rowStart;
            int            pix;
            int            c;
            unsigned char  alpha;
            
            /* first, fill box accume with entire box around first pixel
               in row */
            for( py = y - inRadius;
                 py <= y + inRadius;
                 py ++ ) {

                int  boxRowStart  =  py * w * 4 + sourceStartByte;
                
                for( px = 0;
                     px < inRadius + inRadius + 1;
                     px ++ ) {

                    pix   = boxRowStart + px * 4;
                    c     = 0;
                    alpha = mx_spriteBytes[ pix + 3 ];

                    /* pre-multiply by alpha to avoid
                       halos of residual color coming from
                       fully transparent areas */
                    
                    boxAccume[ c++ ] += alpha * mx_spriteBytes[ pix++ ];
                    boxAccume[ c++ ] += alpha * mx_spriteBytes[ pix++ ];
                    boxAccume[ c++ ] += alpha * mx_spriteBytes[ pix++ ];
                    alphaSum         += alpha;

                    pixelsInBox ++;
                    }
                }

            /* set blur value for first pixel in row */

            rowStart = y * w * 4 + destStartByte;
            pix      = rowStart + startX * 4;
            c        = 0;

            if( alphaSum == 0 ) {     
                mx_spriteBytes[ pix++ ] = 0;
                mx_spriteBytes[ pix++ ] = 0;
                mx_spriteBytes[ pix++ ] = 0;
                mx_spriteBytes[ pix++ ] = 0;
                }
            else { 
                mx_spriteBytes[ pix++ ] =    
                    (unsigned char)( boxAccume[ c++ ] / alphaSum );
                mx_spriteBytes[ pix++ ] =
                    (unsigned char)( boxAccume[ c++ ] / alphaSum );
                mx_spriteBytes[ pix++ ] =
                    (unsigned char)( boxAccume[ c++ ] / alphaSum );
                mx_spriteBytes[ pix++ ] =
                    (unsigned char)( alphaSum / pixelsInBox );
                }
            
            /* now process remaining pixels in row */
            for( x = startX + 1;
                 x < endX;
                 x ++ ) {

                /* subtract column to left that has fallen out of our
                   moving box, add in column to right that has
                   been added to our moving box */
                for( py = y - inRadius;
                     py <= y + inRadius;
                     py ++ ) {

                    int  boxRowStart  =  py * w * 4 + sourceStartByte;

                    pix   = boxRowStart + ( x - 1 - inRadius ) * 4;
                    c     = 0;
                    alpha = mx_spriteBytes[ pix + 3 ];

                    /* subtract pre-mulitiplied alpha left column */
                    boxAccume[ c++ ] -= alpha * mx_spriteBytes[ pix++ ];
                    boxAccume[ c++ ] -= alpha * mx_spriteBytes[ pix++ ];
                    boxAccume[ c++ ] -= alpha * mx_spriteBytes[ pix++ ];
                    alphaSum         -= alpha;

                    pix   = boxRowStart + ( x + inRadius ) * 4;
                    c     = 0;
                    alpha = mx_spriteBytes[ pix + 3 ];
                    
                    boxAccume[ c++ ] += alpha * mx_spriteBytes[ pix++ ];
                    boxAccume[ c++ ] += alpha * mx_spriteBytes[ pix++ ];
                    boxAccume[ c++ ] += alpha * mx_spriteBytes[ pix++ ];
                    alphaSum         += alpha;
                    }

                /* now our accume contains sum of all pixels
                   in box around our pixel */
                pix = rowStart + x * 4;
                c   = 0;

                if( alphaSum == 0 ) {
                    mx_spriteBytes[ pix++ ] = 0;
                    mx_spriteBytes[ pix++ ] = 0;
                    mx_spriteBytes[ pix++ ] = 0;
                    mx_spriteBytes[ pix++ ] = 0;
                    }
                else {
                    mx_spriteBytes[ pix++ ] =
                        (unsigned char)( boxAccume[ c++ ] / alphaSum );
                    mx_spriteBytes[ pix++ ] =
                        (unsigned char)( boxAccume[ c++ ] / alphaSum );
                    mx_spriteBytes[ pix++ ] =
                        (unsigned char)( boxAccume[ c++ ] / alphaSum );
                    mx_spriteBytes[ pix++ ] =
                        (unsigned char)( alphaSum / pixelsInBox );
                    }
                }
            
            }

        /* for next iteration, swap source and dest
           blur back the other way */
        tempTempStartByte = sourceStartByte;
        sourceStartByte = destStartByte;
        destStartByte = tempTempStartByte;
        }

    /* we're done with iterations
       where did our final image end up? */

    if( sourceStartByte == tempStartByte ) {

        /* ended up in our temp buffer
           copy result back in */
        for( b = 0;
             b < neededExtraBytes;
             b ++ ) {
            
            mx_spriteBytes    [ startByte     + b ] =
                mx_spriteBytes[ tempStartByte + b ];
            }
        }
    /* else ended up in-place in our original sprite byte buffer */
    /* don't need to do any copying */
    }



static void mx_regenerateGlowSprite( int  inMainSpriteHandle,
                                     int  inBlurRadius,
                                     int  inBlurIterations ) {

    MaxiginSprite  *mainSprite;
    const char     *glowSpriteDataName;
    char            skipPersistentData   =   0;
    int             persistReadHandle    =  -1;
    int             numBytes             =   0;
    int             numRead;
    int             b;
    int             glowW;
    int             glowH;
    int             glowBorder;
    
    char           readGlowFromFile;
    unsigned char  hashBuffer[ MAXIGIN_SPRITE_HASH_LENGTH ];


    mainSprite = &( mx_sprites[ inMainSpriteHandle ] );


    glowBorder = inBlurRadius * inBlurIterations * 2;
    
    glowW = mainSprite->w
            +
            2 * glowBorder;
        
    glowH = mainSprite->h
            +
            2 * glowBorder;

    if( mainSprite->bulkResourceName[0] == '\0' ) {
        /* empty source resource name, check if this is part of a strip */

        if( mainSprite->stripParentHandle == -1 ) {
            /* no bulk resource name, and not a strip sprite
               this might be an internally-generated sprite that has
               no bulk data representation */
            
            glowSpriteDataName = "";
            skipPersistentData = 1;
            }
        else {
            glowSpriteDataName =
                maxigin_stringConcat4(
                    mx_sprites[ mainSprite->stripParentHandle ].bulkResourceName,
                    "_strip_",
                    maxigin_intToString( mainSprite->stripIndex ),
                    ".glow" );
            }
        }
    else {
        glowSpriteDataName = maxigin_stringConcat( mainSprite->bulkResourceName,
                                                   ".glow" );
        }

    readGlowFromFile = 0;

    if( ! skipPersistentData ) {
        persistReadHandle = mingin_startReadPersistData( glowSpriteDataName,
                                                         & numBytes );
        }
    
    
    if( persistReadHandle != -1 ) {

        if( numBytes > MAXIGIN_SPRITE_HASH_LENGTH ) {

            numRead = mingin_readPersistData( persistReadHandle,
                                              MAXIGIN_SPRITE_HASH_LENGTH,
                                              hashBuffer );
            
            if( numRead == MAXIGIN_SPRITE_HASH_LENGTH ) {

                char  hashMatch        =  1;
                int   readRadius;
                int   readIterations;
                char  success          =  0;
                int   headerLength;
                
                for( b = 0;
                     b < MAXIGIN_SPRITE_HASH_LENGTH;
                     b ++ ) {
                    
                    if( hashBuffer[ b ] !=
                        mainSprite->hash[ b ] ) {
                        
                        hashMatch = 0;
                        break;
                        }
                    }

                if( hashMatch ) {
                    success =
                        mx_readPaddedIntFromPeristentData(
                            persistReadHandle,
                            & readRadius );
                    
                    success = success
                        &&
                        mx_readPaddedIntFromPeristentData(
                            persistReadHandle,
                            & readIterations );

                    if( success
                        &&
                        ( readRadius != inBlurRadius
                          ||
                          readIterations != inBlurIterations ) ) {
                        success = 0;
                        }
                    }

                headerLength = MAXIGIN_SPRITE_HASH_LENGTH
                               +
                               2 * MAXIGIN_PADDED_INT_LENGTH;
                
                if( success ) {
                    if( mainSprite->glowSpriteHandle ==
                        -1 ) {

                        MinginOpenData  openData;
                        
                        /* load from glow file */
                        openData.readHandle = persistReadHandle;
                        openData.isBulk = 0;

                        /* set a non-file-name (blank string )
                           as inBulkResourceName
                           since this glow sprite isn't actually in
                           our bulk data store */
                        mainSprite->glowSpriteHandle =
                            mx_reloadSpriteFromOpenData(
                                "",
                                -1,
                                & openData,
                                /* TGA data comes right after hash bytes
                                   and int parameters */
                                numBytes - headerLength );

                        if( mainSprite->glowSpriteHandle !=
                            -1 ) {
                            /* successfully loaded from file */
                            readGlowFromFile = 1;

                            mainSprite->glowRadius = inBlurRadius;
                            mainSprite->glowIterations = inBlurIterations;
                            
                            if(0)
                            maxigin_logString( "Successfully read cached glow "
                                               "sprite from perisistent data "
                                               "store for ",
                                               mainSprite->bulkResourceName );
                            }
                        }
                    else {
                        /* glow sprite with hash and parameter
                           match already loaded */

                        readGlowFromFile = 1;
                        }
                    }  
                }
            }
        
        mingin_endReadPersistData( persistReadHandle );
        }

    if( ! readGlowFromFile ) {

        /* generate glow from scratch
           cache it to file for future */

        int  glowSpriteHandle;
        int  neededGlowBytes;
        int  glowCacheDataWriteHandle;
        int  glowStartByte;
        int  mainStartByte;
        int  x;
        int  y;
        int  mainW;
        int  mainH;
        
        glowSpriteHandle = mainSprite->glowSpriteHandle;


        if( glowSpriteHandle != -1 ) {
            mx_removeSpriteData( glowSpriteHandle );
            mainSprite->glowSpriteHandle = -1;
            }
        else {
            /* stick new glow sprite at end of sprite list */
            glowSpriteHandle = mx_numSprites;

            if( mx_numSprites >= MAXIGIN_MAX_NUM_SPRITES ) {

                maxigin_logString(
                    "Already have too many sprites when trying "
                    "to create glow sprite for: ",
                    mainSprite->bulkResourceName );
                return;
                }
            }

        neededGlowBytes = glowW * glowH * 4;

        if( mx_numSpriteBytesUsed + neededGlowBytes
            >
            MAXIGIN_MAX_TOTAL_SPRITE_BYTES ) {

            maxigin_logString(
                "Already have too many sprite data bytes when trying "
                "to create glow sprite for: ",
                mainSprite->bulkResourceName );
            
            return;
            }

        
        mainSprite->glowSpriteHandle = glowSpriteHandle;
        mainSprite->glowRadius       = inBlurRadius;
        mainSprite->glowIterations   = inBlurIterations;

        glowStartByte  =  mx_numSpriteBytesUsed;
        
        mainW          =  mainSprite->w;
        mainH          =  mainSprite->h;
        mainStartByte  =  mainSprite->startByte;
        
        mx_sprites[ glowSpriteHandle ].w                  = glowW;
        mx_sprites[ glowSpriteHandle ].h                  = glowH;
        mx_sprites[ glowSpriteHandle ].startByte          = glowStartByte;
        mx_sprites[ glowSpriteHandle ].glowSpriteHandle   = -1;

        mx_initEmptyShadows( glowSpriteHandle );

        mx_sprites[ glowSpriteHandle ].bulkResourceName[0] = '\0';

        mx_sprites[ glowSpriteHandle ].stripParentHandle = -1;
        mx_sprites[ glowSpriteHandle ].stripIndex = -1;
        mx_sprites[ glowSpriteHandle ].stripChildHandle = -1;

        if( glowSpriteHandle == mx_numSprites ) {
            /* adding a new sprite to end of list */
            mx_numSprites ++;
            }
        
        mx_numSpriteBytesUsed += neededGlowBytes;


        /* generate glow sprite pixels */

        for( b = 0;
             b < neededGlowBytes;
             b ++ ) {
            /* zero out glow sprite */
            mx_spriteBytes[ b + glowStartByte ] = 0;
            }

        /* copy sprite into center of glow sprite, leaving border
           of black transparent pixels */

        for( y = 0;
             y < mainH;
             y ++ ) {

            int  mainRowStart  =  y * mainW * 4;
            int  glowY         =  y + glowBorder;
            int  glowRowStart  =  glowY * glowW * 4;
            
            for( x = 0;
                 x < mainW;
                 x ++ ) {
                
                int  pixStart      =  mainRowStart + x * 4 + mainStartByte;
                int  glowX         =  x + glowBorder;
                int  glowPixStart  =  glowRowStart + glowX * 4 + glowStartByte;

                mx_spriteBytes    [ glowPixStart     ++ ] =
                    mx_spriteBytes[ pixStart         ++ ];
                
                mx_spriteBytes    [ glowPixStart     ++ ] =
                    mx_spriteBytes[ pixStart         ++ ];
                
                mx_spriteBytes    [ glowPixStart     ++ ] =
                    mx_spriteBytes[ pixStart         ++ ];
                
                mx_spriteBytes    [ glowPixStart     ++ ] =
                    mx_spriteBytes[ pixStart         ++ ];
                }
            }

        
        mx_blurSprite( glowSpriteHandle,
                       inBlurRadius,
                       inBlurIterations );

        if( ! skipPersistentData ) {
            glowCacheDataWriteHandle =
                mingin_startWritePersistData( glowSpriteDataName );

            if( glowCacheDataWriteHandle == -1 ) {
                maxigin_logString( "Failed to open persistent "
                                   "data cache file for writing: ",
                                   glowSpriteDataName );
                return;
                }

        
            mingin_writePersistData( glowCacheDataWriteHandle,
                                     MAXIGIN_SPRITE_HASH_LENGTH,
                                     mainSprite->hash );

            /* next radius and iteration count as padded ints */
        
            mx_writePaddedIntToPerisistentData( glowCacheDataWriteHandle,
                                                inBlurRadius );
        
            mx_writePaddedIntToPerisistentData( glowCacheDataWriteHandle,
                                                inBlurIterations );

        
            mx_writeSpriteToOpenData( glowSpriteHandle,
                                      glowCacheDataWriteHandle );


            mingin_endWritePersistData( glowCacheDataWriteHandle );
            }
        }
    
    }



void maxigin_initMakeGlowSprite( int  inSpriteHandle,
                                 int  inBlurRadius,
                                 int  inBlurIterations ) {

    if( ! mx_areWeInMaxiginGameInitFunction ) {
        mingin_log( "Game tried to call maxigin_initMakeGlowSprite "
                    "from outside of maxiginGame_init\n" );
        return;
        }

    if( inSpriteHandle < 0 ) {
        return;
        }

    if( mx_resourceCacheLoaded ) {
        /* skip generating glow sprite */
        /* advance next sprite handle */
        mx_nextCachedSpriteHandle ++;
        return;
        }

    mx_regenerateGlowSprite( inSpriteHandle,
                             inBlurRadius,
                             inBlurIterations );
    }



static void mx_regenerateDropShadowSprite( int            inMainSpriteHandle,
                                           int            inShadowIndex,
                                           int            inBlurRadius,
                                           int            inBlurIterations,
                                           unsigned char  inBottomAlpha,
                                           unsigned char  inTopAlpha,
                                           unsigned char  inBottomPercent,
                                           unsigned char  inTopPercent,
                                           int            inDarkness,
                                           unsigned char  inGrayValue ) {

    MaxiginSprite  *mainSprite;
    const char     *shadowSpriteDataName;
    int             persistReadHandle;
    int             numBytes;
    int             numRead;
    int             p;
    int             b;
    int             shadowW;
    int             shadowH;
    int             shadowBorder;

    int             si                     =  inShadowIndex;
    
    char            readShadowFromFile;
    unsigned char   hashBuffer[ MAXIGIN_SPRITE_HASH_LENGTH ];


    mainSprite = &( mx_sprites[ inMainSpriteHandle ] );


    shadowBorder = inBlurRadius * inBlurIterations * 2;
    
    shadowW = mainSprite->w
              +
              2 * shadowBorder;
        
    shadowH = mainSprite->h
              +
              2 * shadowBorder;

    if( mainSprite->bulkResourceName[0] == '\0' ) {
        /* empty source resource name, check if this is part of a strip */

        if( mainSprite->stripParentHandle == -1 ) {
            mingin_log( "Failed to make shadow sprite for non-strip sprite "
                        "without bulk resource name.\n" );
            return;
            }

        shadowSpriteDataName =
            maxigin_stringConcat5(
                mx_sprites[ mainSprite->stripParentHandle ].bulkResourceName,
                "_strip_",
                maxigin_intToString( mainSprite->stripIndex ),
                ".shadow_",
                maxigin_intToString( si ) );
        }
    else {
        shadowSpriteDataName =
            maxigin_stringConcat3( mainSprite->bulkResourceName,
                                  ".shadow_",
                                   maxigin_intToString( si ) );
        }

    readShadowFromFile = 0;
    
    persistReadHandle = mingin_startReadPersistData( shadowSpriteDataName,
                                                     & numBytes );
    
    if( persistReadHandle != -1 ) {

        if( numBytes > MAXIGIN_SPRITE_HASH_LENGTH ) {

            numRead = mingin_readPersistData( persistReadHandle,
                                              MAXIGIN_SPRITE_HASH_LENGTH,
                                              hashBuffer );
            
            if( numRead == MAXIGIN_SPRITE_HASH_LENGTH ) {

                char  hashMatch        =  1;
                int   readRadius;
                int   readIterations;
                int   readBottomAlpha;
                int   readTopAlpha;
                int   readBottomPercent;
                int   readTopPercent;
                int   readDarkness;
                int   readGrayValue;
                char  success          =  0;
                int   headerLength;
                
                for( b = 0;
                     b < MAXIGIN_SPRITE_HASH_LENGTH;
                     b ++ ) {
                    
                    if( hashBuffer[ b ] !=
                        mainSprite->hash[ b ] ) {
                        
                        hashMatch = 0;
                        break;
                        }
                    }

                if( hashMatch ) {
                    success =
                        mx_readPaddedIntFromPeristentData(
                            persistReadHandle,
                            & readRadius );
                    
                    success = success
                        &&
                        mx_readPaddedIntFromPeristentData(
                            persistReadHandle,
                            & readIterations );

                    success = success
                        &&
                        mx_readPaddedIntFromPeristentData(
                            persistReadHandle,
                            & readBottomAlpha );

                    success = success
                        &&
                        mx_readPaddedIntFromPeristentData(
                            persistReadHandle,
                            & readTopAlpha );

                    success = success
                        &&
                        mx_readPaddedIntFromPeristentData(
                            persistReadHandle,
                            & readBottomPercent );

                    success = success
                        &&
                        mx_readPaddedIntFromPeristentData(
                            persistReadHandle,
                            & readTopPercent );

                    success = success
                        &&
                        mx_readPaddedIntFromPeristentData(
                            persistReadHandle,
                            & readDarkness );
                    
                    success = success
                        &&
                        mx_readPaddedIntFromPeristentData(
                            persistReadHandle,
                            & readGrayValue );
                    
                    if( success
                        &&
                        ( readRadius != inBlurRadius
                          ||
                          readIterations != inBlurIterations
                          ||
                          (unsigned char)readBottomAlpha != inBottomAlpha
                          ||
                          (unsigned char)readTopAlpha != inTopAlpha
                          ||
                          (unsigned char)readBottomPercent != inBottomPercent
                          ||
                          (unsigned char)readTopPercent != inTopPercent
                          ||
                          readDarkness != inDarkness
                          ||
                          (unsigned char)readGrayValue != inGrayValue ) ) {
                        
                        success = 0;
                        }
                    }

                headerLength = MAXIGIN_SPRITE_HASH_LENGTH
                               +
                               8 * MAXIGIN_PADDED_INT_LENGTH;
                
                if( success ) {
                    if( mainSprite->shadowSpriteHandle[ si ] ==
                        -1 ) {

                        MinginOpenData  openData;
                        
                        /* load from shadow file */
                        openData.readHandle = persistReadHandle;
                        openData.isBulk = 0;

                        /* set a non-file-name (blank string )
                           as inBulkResourceName
                           since this shadow sprite isn't actually in
                           our bulk data store */
                        mainSprite->shadowSpriteHandle[ si ] =
                            mx_reloadSpriteFromOpenData(
                                "",
                                -1,
                                & openData,
                                /* TGA data comes right after hash bytes
                                   and parameter ints */
                                numBytes - headerLength );

                        if( mainSprite->shadowSpriteHandle[ si ] !=
                            -1 ) {
                            /* successfully loaded from file */
                            readShadowFromFile = 1;

                            mainSprite->shadowRadius     [si] = inBlurRadius;
                            mainSprite->shadowIterations [si] = inBlurIterations;
                            mainSprite->shadowBottomAlpha[si] = inBottomAlpha;
                            mainSprite->shadowTopAlpha   [si] = inTopAlpha;
                            mainSprite->shadowBottomPercent
                                                         [si] = inBottomPercent;
                            mainSprite->shadowTopPercent [si] = inTopPercent;
                            mainSprite->shadowDarkness   [si] = inDarkness;
                            mainSprite->shadowGrayValue  [si] = inGrayValue;

                            if(0)
                            maxigin_logString( "Successfully read cached shadow "
                                               "sprite from perisistent data "
                                               "store for ",
                                               mainSprite->bulkResourceName );
                            }
                        }
                    else {
                        /* shadow sprite with hash and parameter
                           match already loaded */

                        readShadowFromFile = 1;
                        }
                    }  
                }
            }
        
        mingin_endReadPersistData( persistReadHandle );
        }

    if( ! readShadowFromFile ) {

        /* generate shadow from scratch
           cache it to file for future */

        int  shadowSpriteHandle;
        int  numShadowPixels;
        int  neededShadowBytes;
        int  shadowCacheDataWriteHandle;
        int  shadowStartByte;
        int  mainStartByte;
        int  x;
        int  y;
        int  mainW;
        int  mainH;

        int   opaqueFirstY;
        int   opaqueLastY;
        long  opaqueSpan;
        long  alphaSpan         =  inBottomAlpha - inTopAlpha;

        long  topOffsetPixels;
        long  bottomOffsetPixels;

        
        shadowSpriteHandle = mainSprite->shadowSpriteHandle[ si ];


        if( shadowSpriteHandle != -1 ) {
            mx_removeSpriteData( shadowSpriteHandle );
            mainSprite->shadowSpriteHandle[ si ] = -1;
            }
        else {
            /* stick new shadow sprite at end of sprite list */
            shadowSpriteHandle = mx_numSprites;

            if( mx_numSprites >= MAXIGIN_MAX_NUM_SPRITES ) {

                maxigin_logString(
                    "Already have too many sprites when trying "
                    "to create shadow sprite for: ",
                    mainSprite->bulkResourceName );
                return;
                }
            }

        numShadowPixels   = shadowW * shadowH;
        neededShadowBytes = numShadowPixels * 4;

        if( mx_numSpriteBytesUsed + neededShadowBytes
            >
            MAXIGIN_MAX_TOTAL_SPRITE_BYTES ) {

            maxigin_logString(
                "Already have too many sprite data bytes when trying "
                "to create shadow sprite for: ",
                mainSprite->bulkResourceName );
            
            return;
            }

        
        mainSprite->shadowSpriteHandle [si] = shadowSpriteHandle;
        mainSprite->shadowRadius       [si] = inBlurRadius;
        mainSprite->shadowIterations   [si] = inBlurIterations;
        mainSprite->shadowBottomAlpha  [si] = inBottomAlpha;
        mainSprite->shadowTopAlpha     [si] = inTopAlpha;
        mainSprite->shadowBottomPercent[si] = inBottomPercent;
        mainSprite->shadowTopPercent   [si] = inTopPercent;
        mainSprite->shadowDarkness     [si] = inDarkness;
        mainSprite->shadowGrayValue    [si] = inGrayValue;
        
        shadowStartByte  =  mx_numSpriteBytesUsed;
        
        mainW          =  mainSprite->w;
        mainH          =  mainSprite->h;
        mainStartByte  =  mainSprite->startByte;
        
        mx_sprites[ shadowSpriteHandle ].w                   =  shadowW;
        mx_sprites[ shadowSpriteHandle ].h                   =  shadowH;
        mx_sprites[ shadowSpriteHandle ].startByte           =  shadowStartByte;
        mx_sprites[ shadowSpriteHandle ].glowSpriteHandle    = -1;

        mx_initEmptyShadows( shadowSpriteHandle );

        mx_sprites[ shadowSpriteHandle ].bulkResourceName[0] = '\0';

        mx_sprites[ shadowSpriteHandle ].stripParentHandle   = -1;
        mx_sprites[ shadowSpriteHandle ].stripIndex          = -1;
        mx_sprites[ shadowSpriteHandle ].stripChildHandle    = -1;

        if( shadowSpriteHandle == mx_numSprites ) {
            /* adding a new sprite to end of list */
            mx_numSprites ++;
            }
        
        mx_numSpriteBytesUsed += neededShadowBytes;


        /* generate shadow sprite pixels */

        for( b = 0;
             b < neededShadowBytes;
             b ++ ) {
            /* zero out shadow sprite */
            mx_spriteBytes[ b + shadowStartByte ] = 0;
            }

        /* copy sprite into center of shadow sprite, leaving border
           of gray transparent pixels */

        for( y = 0;
             y < mainH;
             y ++ ) {

            int  mainRowStart    =  y * mainW * 4;
            int  shadowY         =  y + shadowBorder;
            int  shadowRowStart  =  shadowY * shadowW * 4;
            
            for( x = 0;
                 x < mainW;
                 x ++ ) {
                
                int  pixStart        =  mainRowStart + x * 4 + mainStartByte;
                int  shadowX         =  x + shadowBorder;
                int  shadowPixStart  =  shadowRowStart + shadowX * 4
                                        + shadowStartByte;

                mx_spriteBytes    [ shadowPixStart     ++ ] =
                    mx_spriteBytes[ pixStart           ++ ];
                
                mx_spriteBytes    [ shadowPixStart     ++ ] =
                    mx_spriteBytes[ pixStart           ++ ];
                
                mx_spriteBytes    [ shadowPixStart     ++ ] =
                    mx_spriteBytes[ pixStart           ++ ];
                
                mx_spriteBytes    [ shadowPixStart     ++ ] =
                    mx_spriteBytes[ pixStart           ++ ];
                }
            }


        /* now walk through pixels of copy, and make all pixels gray
           ( leave alpha alone )
           This makes a gray silhouette of the sprite */
        b = shadowStartByte;

        for( p = 0;
             p < numShadowPixels;
             p ++ ) {

            mx_spriteBytes[ b ++ ] = inGrayValue;
            mx_spriteBytes[ b ++ ] = inGrayValue;
            mx_spriteBytes[ b ++ ] = inGrayValue;

            /* leave alpha untouched */
            b++;
            }
        
        mx_blurSprite( shadowSpriteHandle,
                       inBlurRadius,
                       inBlurIterations );


        


        /* now apply darkness parameter to alpha only
           (this doesn't make the gray value darker ) */
        b = shadowStartByte;

        if( inDarkness > 0 ) {
            
            long  factor  =  inDarkness + 100;
            
            for( p = 0;
                 p < numShadowPixels;
                 p ++ ) {

                long  a;
            
                b += 3;
                
                a = mx_spriteBytes[ b ];
                
                if( a != 0 ) {

                    a = ( a * factor ) /  100;

                    if( a > 255 ) {
                        a = 255;
                        }
                    
                    mx_spriteBytes[ b ] = (unsigned char)a;
                    }

                b ++;
                }
            }
        else if( inDarkness < 0 ) {

            long  factor  =  - inDarkness + 100;
            
            for( p = 0;
                 p < numShadowPixels;
                 p ++ ) {

                long  a;
            
                b += 3;
            
                a = mx_spriteBytes[ b ];

                a = ( a * 100 ) / factor;

                mx_spriteBytes[ b ] = (unsigned char)a;

                b ++;
                }
            }


        
        /* now apply bottom-to-top alpha ramp */
        opaqueFirstY = shadowH;
        opaqueLastY  = 0;
        
        for( y = 0;
             y < shadowH;
             y ++ ) {

            int  rowStart  =  y * shadowW * 4 + shadowStartByte;
            
            for( x = 0;
                 x < shadowW;
                 x ++ ) {

                unsigned char  a  = mx_spriteBytes[ rowStart + x * 4 + 3 ];

                if( a != 0 ) {
                    if( y < opaqueFirstY ) {
                        opaqueFirstY = y;
                        }
                    if( y > opaqueLastY ) {
                        opaqueLastY = y;
                        }
                    }
                }
            }

        /* tweak these based on top/bottom percentages */

        opaqueSpan = opaqueLastY - opaqueFirstY;

        topOffsetPixels    = ( inTopPercent    * opaqueSpan ) / 100;
        bottomOffsetPixels = ( inBottomPercent * opaqueSpan ) / 100;

        if( bottomOffsetPixels < topOffsetPixels ) {
            bottomOffsetPixels = topOffsetPixels;
            }

        if( bottomOffsetPixels == topOffsetPixels ) {
            /* span of at least 1 to avoid divide by zero */
            bottomOffsetPixels += 1;
            }
        
        opaqueLastY  = (int)( opaqueFirstY + bottomOffsetPixels );
        opaqueFirstY = (int)( opaqueFirstY + topOffsetPixels );

        opaqueSpan = opaqueLastY - opaqueFirstY;
        
        
        for( y = 0;
             y < shadowH;
             y ++ ) {

            int  rowStart  =  y * shadowW * 4 + shadowStartByte;

            /* using longs here prevents overflow */
            long rowAlpha;


            if( y >= opaqueFirstY
                &&
                y <= opaqueLastY ) {

                rowAlpha =  ( alphaSpan * ( y - opaqueFirstY ) )
                              /
                              opaqueSpan
                              +
                              inTopAlpha;
                }
            else if( y < opaqueFirstY ) {
                rowAlpha = inTopAlpha;
                }
            else {
                rowAlpha = inBottomAlpha;
                }
             
            for( x = 0;
                 x < shadowW;
                 x ++ ) {

                int            rowI  =  rowStart + x * 4 + 3;

                unsigned char  a     =  mx_spriteBytes[ rowI ];

                if( a != 0 ) {
                    
                    mx_spriteBytes[ rowI ]  =
                        (unsigned char) ( ( a * rowAlpha ) / 255 );
                    }
                }
            }

        

        shadowCacheDataWriteHandle =
            mingin_startWritePersistData( shadowSpriteDataName );

        if( shadowCacheDataWriteHandle == -1 ) {
            maxigin_logString( "Failed to open persistent "
                               "data cache file for writing: ",
                               shadowSpriteDataName );
            return;
            }

        
        mingin_writePersistData( shadowCacheDataWriteHandle,
                                 MAXIGIN_SPRITE_HASH_LENGTH,
                                 mainSprite->hash );

        /* next radius and iteration count as padded ints
           also alpha parameters */
        
        mx_writePaddedIntToPerisistentData( shadowCacheDataWriteHandle,
                                            inBlurRadius );
        
        mx_writePaddedIntToPerisistentData( shadowCacheDataWriteHandle,
                                            inBlurIterations );
        
        mx_writePaddedIntToPerisistentData( shadowCacheDataWriteHandle,
                                            inBottomAlpha );

        mx_writePaddedIntToPerisistentData( shadowCacheDataWriteHandle,
                                            inTopAlpha );
        
        mx_writePaddedIntToPerisistentData( shadowCacheDataWriteHandle,
                                            inBottomPercent );

        mx_writePaddedIntToPerisistentData( shadowCacheDataWriteHandle,
                                            inTopPercent );

        mx_writePaddedIntToPerisistentData( shadowCacheDataWriteHandle,
                                            inDarkness );

        mx_writePaddedIntToPerisistentData( shadowCacheDataWriteHandle,
                                            inGrayValue );
        
        mx_writeSpriteToOpenData( shadowSpriteHandle,
                                  shadowCacheDataWriteHandle );


        mingin_endWritePersistData( shadowCacheDataWriteHandle );
        }
    
    }



void maxigin_initMakeDropShadowSprite( int            inSpriteHandle,
                                       int            inBlurRadius,
                                       int            inBlurIterations,
                                       unsigned char  inBottomAlpha,
                                       unsigned char  inTopAlpha,
                                       unsigned char  inBottomPercent,
                                       unsigned char  inTopPercent,
                                       int            inDarkness,
                                       unsigned char  inGrayValue ) {

    int  newShadowIndex;
    
    if( ! mx_areWeInMaxiginGameInitFunction ) {
        mingin_log( "Game tried to call maxigin_initMakeDropShadowSprite "
                    "from outside of maxiginGame_init\n" );
        return;
        }

    if( inSpriteHandle < 0 ) {
        return;
        }

    if( mx_resourceCacheLoaded ) {
        /* skip generating shadow sprite */
        /* advance next sprite handle */
        mx_nextCachedSpriteHandle ++;
        return;
        }

    newShadowIndex = mx_sprites[ inSpriteHandle ].numShadows;

    if( newShadowIndex >= MAXIGIN_MAX_NUM_DROP_SHADOWS ) {
        maxigin_logInt( "Game tried to call maxigin_initMakeDropShadowSprite "
                        "on a sprite that already has too many drop shadows: ",
                        newShadowIndex );
        return;
        }
    
    mx_regenerateDropShadowSprite( inSpriteHandle,
                                   newShadowIndex,
                                   inBlurRadius,
                                   inBlurIterations,
                                   inBottomAlpha,
                                   inTopAlpha,
                                   inBottomPercent,
                                   inTopPercent,
                                   inDarkness,
                                   inGrayValue );

    if( mx_sprites[ inSpriteHandle ].shadowSpriteHandle[ newShadowIndex ]
        != -1 ) {
        /* success */
        mx_sprites[ inSpriteHandle ].numShadows ++;
        }
    }



static void mx_mapPixel( unsigned char  *inPixelPointer,
                         unsigned char  *inColorMapStart,
                         int             inColorMapW,
                         int             inColorMapDestRow ) {

    int  destCol  =  -1;
    int  c;
    int  cb;
    
    for( c = 0;
         c < inColorMapW;
         c ++ ) {

        cb = c * 4;

        if( inPixelPointer[0] == inColorMapStart[ cb     ]
            &&
            inPixelPointer[1] == inColorMapStart[ cb + 1 ]
            &&
            inPixelPointer[2] == inColorMapStart[ cb + 2 ] ) {

            /* hit! */
            destCol = c;
            break;
            }
        }

    if( destCol == -1 ) {
        /* color not found in source row, leave it alone */
        return;
        }

    cb = inColorMapDestRow * inColorMapW * 4 + destCol * 4;

    inPixelPointer[0] = inColorMapStart[ cb     ];
    inPixelPointer[1] = inColorMapStart[ cb + 1 ];
    inPixelPointer[2] = inColorMapStart[ cb + 2 ];
    }



void maxigin_applyColorMap( int  inSpriteHandle,
                            int  inColorMapHandle,
                            int  inColorMapRow ) {

    if( inSpriteHandle < 0 ) {
        return;
        }
    else {

        MaxiginSprite  *s  =  &( mx_sprites[ inSpriteHandle   ] );
        MaxiginSprite  *c  =  &( mx_sprites[ inColorMapHandle ] );

        int             n  =  s->w * s->h;
        int             i;
        unsigned char  *spriteBytes    =  &( mx_spriteBytes[ s->startByte ] );
        unsigned char  *colorMapBytes  =  &( mx_spriteBytes[ c->startByte ] );
    
        for( i = 0;
             i < n;
             i ++ ) {

            mx_mapPixel( &( spriteBytes[ i * 4 ] ),
                         colorMapBytes,
                         c->w,
                         inColorMapRow );
            }

        s->colorMapHandle = inColorMapHandle;
        s->colorMapRow    = inColorMapRow;
    
        c->isColorMap     = 1;
        }
    }



#define  MAXIGIN_NUM_STATIC_SLIDER_BARS  10

typedef struct MaxiginSliderSprites {

        /* index 0 for empty, 1 for full */
        int  left  [2];
        int  right [2];
        int  bar   [2];
        int  sliver[2];

        int  numFullBars;
        int  fullBars[ MAXIGIN_NUM_STATIC_SLIDER_BARS ];
        
        /* index 0 for cold, 1 for hot, 2 for active */
        int  thumb [3];

        int  loop  [2];
        
    } MaxiginSliderSprites;


char                   mx_sliderSpritesSet  =  0;
MaxiginSliderSprites   mx_sliderSprites;


static void mx_clearSliderSprites( void ) {
    int  i;

    mx_sliderSprites.numFullBars = 0;
    
    for( i = 0;
         i < 2;
         i ++ ) {
        mx_sliderSprites.left  [i] = -1;
        mx_sliderSprites.right [i] = -1;
        mx_sliderSprites.bar   [i] = -1;
        mx_sliderSprites.sliver[i] = -1;
        mx_sliderSprites.loop  [i] = -1;
        }
    
    for( i = 0;
         i < 3;
         i ++ ) {
        mx_sliderSprites.thumb[i] = -1;
        }
    }



void maxigin_initSliderSprites( const char  *inLeftEndEmptySpriteResource,
                                const char  *inLeftEndFullSpriteResource,
                                const char  *inRightEndEmptySpriteResource,
                                const char  *inRightEndFullSpriteResource,
                                const char  *inMiddleBarEmptySpriteResource,
                                const char  *inMiddleBarFullSpriteResource,
                                const char  *inMiddleSliverEmptySpriteResource,
                                const char  *inMiddleSliverFullSpriteResource,
                                const char  *inThumbSpriteResource,
                                const char  *inThumbHotSpriteResource,
                                const char  *inThumbActiveSpriteResource,
                                const char  *inLoopStartSpriteResource,
                                const char  *inLoopEndSpriteResource ) {

    mx_clearSliderSprites();
    
    mx_sliderSprites.left[ 0 ] =
        maxigin_initSprite( inLeftEndEmptySpriteResource );
    
    mx_sliderSprites.left[ 1 ] =
        maxigin_initSprite( inLeftEndFullSpriteResource );


    mx_sliderSprites.right[ 0 ] =
        maxigin_initSprite( inRightEndEmptySpriteResource );

    mx_sliderSprites.right[ 1 ] =
        maxigin_initSprite( inRightEndFullSpriteResource );

    
    mx_sliderSprites.bar[ 0 ] =
        maxigin_initSprite( inMiddleBarEmptySpriteResource );

    mx_sliderSprites.bar[ 1 ] =
        maxigin_initSprite( inMiddleBarFullSpriteResource );


    mx_sliderSprites.sliver[ 0 ] =
        maxigin_initSprite( inMiddleSliverEmptySpriteResource );

    mx_sliderSprites.sliver[ 1 ] =
        maxigin_initSprite( inMiddleSliverFullSpriteResource );


    mx_sliderSprites.thumb[ 0 ] =
        maxigin_initSprite( inThumbSpriteResource );

    mx_sliderSprites.thumb[ 1 ] =
        maxigin_initSprite( inThumbHotSpriteResource );

    mx_sliderSprites.thumb[ 2 ] =
        maxigin_initSprite( inThumbActiveSpriteResource );

    mx_sliderSprites.loop[ 0 ] =
        maxigin_initSprite( inLoopStartSpriteResource );

    mx_sliderSprites.loop[ 1 ] =
        maxigin_initSprite( inLoopEndSpriteResource );
    

    mx_sliderSpritesSet =
        ( mx_sliderSprites.left[ 0 ]   >= 0 )
        &&
        ( mx_sliderSprites.left[ 1 ]   >= 0 )
        &&
        ( mx_sliderSprites.right[ 0 ]  >= 0 )
        &&
        ( mx_sliderSprites.right[ 1 ]  >= 0 )
        &&
        ( mx_sliderSprites.bar[ 0 ]    >= 0 )
        &&
        ( mx_sliderSprites.bar[ 1 ]    >= 0 )
        &&
        ( mx_sliderSprites.sliver[ 0 ] >= 0 )
        &&
        ( mx_sliderSprites.sliver[ 1 ] >= 0 )
        &&
        ( mx_sliderSprites.thumb[ 0 ]  >= 0 )
        &&
        ( mx_sliderSprites.thumb[ 1 ]  >= 0 )
        &&
        ( mx_sliderSprites.thumb[ 2 ]  >= 0 )
        &&
        ( mx_sliderSprites.loop[ 0 ]   >= 0 )
        &&
        ( mx_sliderSprites.loop[ 1 ]   >= 0 );
    }


void maxigin_initSliderSpritesStatic(
    int           inNumBarSprites,
    const char  **inBarSprites,
    const char   *inThumbSpriteResource,
    const char   *inThumbHotSpriteResource,
    const char   *inThumbActiveSpriteResource,
    const char   *inLoopStartSpriteResource,
    const char   *inLoopEndSpriteResource ) {

    int   i;
    char  success;

    mx_clearSliderSprites();
    
    if( inNumBarSprites > MAXIGIN_NUM_STATIC_SLIDER_BARS ) {
        maxigin_logInt( "Error:  maxigin_initSliderSpritesStatic called with "
                        "too many bar sprites; ",
                        inNumBarSprites );
        inNumBarSprites = MAXIGIN_NUM_STATIC_SLIDER_BARS;
        }

    mx_sliderSprites.numFullBars = inNumBarSprites;

    success = 1;
    
    for( i = 0;
         i < inNumBarSprites;
         i ++ ) {

        mx_sliderSprites.fullBars[i] =
            maxigin_initSprite( inBarSprites[i] );
        
        success =
            success
            &&
            ( mx_sliderSprites.fullBars[i] >= 0 );
        }
    

    mx_sliderSprites.thumb[ 0 ] =
        maxigin_initSprite( inThumbSpriteResource );

    mx_sliderSprites.thumb[ 1 ] =
        maxigin_initSprite( inThumbHotSpriteResource );

    mx_sliderSprites.thumb[ 2 ] =
        maxigin_initSprite( inThumbActiveSpriteResource );

    mx_sliderSprites.loop[ 0 ] =
        maxigin_initSprite( inLoopStartSpriteResource );

    mx_sliderSprites.loop[ 1 ] =
        maxigin_initSprite( inLoopEndSpriteResource );

    mx_sliderSpritesSet =
        success
        &&
        ( mx_sliderSprites.thumb[ 0 ]  >= 0 )
        &&
        ( mx_sliderSprites.thumb[ 1 ]  >= 0 )
        &&
        ( mx_sliderSprites.thumb[ 2 ]  >= 0 )
        &&
        ( mx_sliderSprites.loop[ 0 ]   >= 0 )
        &&
        ( mx_sliderSprites.loop[ 1 ]   >= 0 );
    }



void maxigin_initMakeSliderGlow( int  inBlurRadius,
                                 int  inBlurIterations ) {
    int  i;

    /* don't apply glow to bar parts and slivers, because glow
       doesn't tile nicely */

    for( i = 0;
         i < mx_sliderSprites.numFullBars;
         i ++ ) {

        maxigin_initMakeGlowSprite( mx_sliderSprites.fullBars[i],
                                    inBlurRadius,
                                    inBlurIterations );
        }
    
    for( i = 0;
         i < 3;
         i ++ ) {
        
        maxigin_initMakeGlowSprite( mx_sliderSprites.thumb[i],
                                    inBlurRadius,
                                    inBlurIterations );
        }
    }



#define  MAXIGIN_NUM_STATIC_PANELS  10


typedef struct MaxiginPanelSprites {

        /* tl, tr, bl, br */
        int  corners[4];
        
        /* l, r, t, b */
        int  sides  [4];
        
        int  fill;

        int  numFullPanels;
        int  fullPanels[ MAXIGIN_NUM_STATIC_PANELS ];

        
    } MaxiginPanelSprites;


char                   mx_panelSpritesSet  =  0;
MaxiginPanelSprites    mx_panelSprites;



void maxigin_initPanelSprites( const char  *inTopLeftSpriteResource,
                               const char  *inTopRightSpriteResource,
                               const char  *inBottomLeftSpriteResource,
                               const char  *inBottomRightSpriteResource,
                               const char  *inLeftEdgeSpriteResource,
                               const char  *inRightEdgeSpriteResource,
                               const char  *inTopEdgeSpriteResource,
                               const char  *inBottomEdgeSpriteResource,
                               const char  *inFillSpriteResource ) {
    mx_panelSprites.corners[0] =
        maxigin_initSprite( inTopLeftSpriteResource );
    
    mx_panelSprites.corners[1] =
        maxigin_initSprite( inTopRightSpriteResource );
    
    mx_panelSprites.corners[2] =
        maxigin_initSprite( inBottomLeftSpriteResource );
    
    mx_panelSprites.corners[3] =
        maxigin_initSprite( inBottomRightSpriteResource );

    mx_panelSprites.sides[0] =
        maxigin_initSprite( inLeftEdgeSpriteResource );
    
    mx_panelSprites.sides[1] =
        maxigin_initSprite( inRightEdgeSpriteResource );
    
    mx_panelSprites.sides[2] =
        maxigin_initSprite( inTopEdgeSpriteResource );
    
    mx_panelSprites.sides[3] =
        maxigin_initSprite( inBottomEdgeSpriteResource );

    mx_panelSprites.fill =
        maxigin_initSprite( inFillSpriteResource );

    mx_panelSpritesSet =
        ( mx_panelSprites.corners[0] >= 0 )
        &&
        ( mx_panelSprites.corners[1] >= 0 )
        &&
        ( mx_panelSprites.corners[2] >= 0 )
        &&
        ( mx_panelSprites.corners[3] >= 0 )
        &&
        ( mx_panelSprites.sides[0]   >= 0 )
        &&
        ( mx_panelSprites.sides[1]   >= 0 )
        &&
        ( mx_panelSprites.sides[2]   >= 0 )
        &&
        ( mx_panelSprites.sides[3]   >= 0 )
        &&
        ( mx_panelSprites.fill       >= 0 );
    }



void maxigin_initPanelSpritesStatic( int           inNumFullPanelSprites,
                                     const char  **inFullPanelSprites ) {
    int   i;
    char  success;

    
    if( inNumFullPanelSprites > MAXIGIN_NUM_STATIC_PANELS ) {
        maxigin_logInt( "Error:  maxigin_initPanelSpritesStatic called with "
                        "too many panel sprites; ",
                        inNumFullPanelSprites );
        inNumFullPanelSprites = MAXIGIN_NUM_STATIC_PANELS;
        }

    mx_panelSprites.numFullPanels = inNumFullPanelSprites;

    success = 1;
    
    for( i = 0;
         i < inNumFullPanelSprites;
         i ++ ) {

        mx_panelSprites.fullPanels[i] =
            maxigin_initSprite( inFullPanelSprites[i] );
        
        success =
            success
            &&
            ( mx_panelSprites.fullPanels[ i ] >= 0 );

        if( success ) {
            maxigin_initMakeDropShadowSprite(
                mx_panelSprites.fullPanels[ i ],
                4,
                2,
                255,
                255,
                100,
                0,
                50,
                0 );
            }
        }

    mx_panelSpritesSet = success;
    }



void maxigin_initMakePanelGlow( int  inBlurRadius,
                                int  inBlurIterations ) {
    int  i;

    /* only apply to static panels, not dynamic panel tiles */
    
    for( i = 0;
         i < mx_panelSprites.numFullPanels;
         i ++ ) {

        maxigin_initMakeGlowSprite( mx_panelSprites.fullPanels[i],
                                    inBlurRadius,
                                    inBlurIterations );
        }
    }



typedef struct MaxiginCheckboxSprites {

        /* [0] for unchecked, [1] for checked */
        int  cool[2];
        int  hot [2];
        
    } MaxiginCheckboxSprites;


char                     mx_checkboxSpritesSet  =  0;
MaxiginCheckboxSprites   mx_checkboxSprites;


void maxigin_initCheckboxSprites( const char  *inCoolUncheckedResource,
                                  const char  *inCoolCheckedResource,
                                  const char  *inHotUncheckedResource,
                                  const char  *inHotCheckedResource ) {

    mx_checkboxSprites.cool[0] = maxigin_initSprite( inCoolUncheckedResource );
    mx_checkboxSprites.cool[1] = maxigin_initSprite( inCoolCheckedResource   );
    
    mx_checkboxSprites.hot [0] = maxigin_initSprite( inHotUncheckedResource  );
    mx_checkboxSprites.hot [1] = maxigin_initSprite( inHotCheckedResource    );

    mx_checkboxSpritesSet =
        ( mx_checkboxSprites.cool[0] != -1 )
        &&
        ( mx_checkboxSprites.cool[1] != -1 )
        &&
        ( mx_checkboxSprites.hot [0] != -1 )
        &&
        ( mx_checkboxSprites.hot [1] != -1 );   
    }


void maxigin_initMakeCheckboxGlow( int  inBlurRadius,
                                   int  inBlurIterations ) {

    int  i;

    if( ! mx_checkboxSpritesSet ) {
        return;
        }
    
    for( i = 0;
         i < 2;
         i ++ ) {

        maxigin_initMakeGlowSprite( mx_checkboxSprites.cool[i],
                                    inBlurRadius,
                                    inBlurIterations );
        
        maxigin_initMakeGlowSprite( mx_checkboxSprites.hot[i],
                                    inBlurRadius,
                                    inBlurIterations );
        }
    }



typedef struct MaxiginButtonSprites {
        
        int  cool;
        int  hot;
        int  pressed;
        
    } MaxiginButtonSprites;


char                  mx_buttonSpritesSet  =  0;
MaxiginButtonSprites  mx_buttonSprites;


void maxigin_initButtonSprites( const char  *inCoolResource,
                                const char  *inHotResource,
                                const char  *inPressedResource ) {

    mx_buttonSprites.cool = maxigin_initSprite( inCoolResource );
    mx_buttonSprites.hot = maxigin_initSprite( inHotResource  );
    
    mx_buttonSprites.pressed = maxigin_initSprite( inPressedResource  );
    
    mx_buttonSpritesSet =
        ( mx_buttonSprites.cool    != -1 )
        &&
        ( mx_buttonSprites.hot     != -1 )
        &&
        ( mx_buttonSprites.pressed != -1 );   
    }



void maxigin_initMakeButtonGlow( int  inBlurRadius,
                                 int  inBlurIterations ) {

    maxigin_initMakeGlowSprite( mx_buttonSprites.cool,
                                inBlurRadius,
                                inBlurIterations );
        
    maxigin_initMakeGlowSprite( mx_buttonSprites.hot,
                                inBlurRadius,
                                inBlurIterations );

    maxigin_initMakeGlowSprite( mx_buttonSprites.pressed,
                                inBlurRadius,
                                inBlurIterations );
    }



void maxigin_initMakeGuiGlow( int  inBlurRadius,
                              int  inBlurIterations ) {

    maxigin_initMakeSliderGlow( inBlurRadius,
                                inBlurIterations );
    
    maxigin_initMakePanelGlow( inBlurRadius,
                               inBlurIterations );
    
    maxigin_initMakeCheckboxGlow( inBlurRadius,
                                  inBlurIterations );

    maxigin_initMakeButtonGlow( inBlurRadius,
                                inBlurIterations );
    }



/* strip handle is -1 to make a new strip
   
   if inStripHandle is an existing strip, inHeightPerSprite should be -1,
   since the existing height per sprite will be used.
   
   returns handle to strip (which may equal inSpriteHandle if re-making
   an existing strip) */
static int mx_regenSpriteStripChildren( int  inMainSpriteHandle,
                                        int  inStripHandle,
                                        int  inHeightPerSprite );



static void mx_regenerateSpriteKerning( int  inSpriteHandle );



static void mx_postReloadStep( int  inSpriteHandle ) {
    
    MaxiginSprite  *s;

    if( inSpriteHandle < 0 ) {
        return;
        }

    s =  &( mx_sprites[ inSpriteHandle ] );

    if( s->colorMapHandle != -1 ) {

        /* re-apply the color map to the newly-loaded sprite,
           which would have reloaded its source colors */

        maxigin_applyColorMap( inSpriteHandle,
                               s->colorMapHandle,
                               s->colorMapRow );
        }
    
    s->pendingChange       = 0;
    s->retryCount          = 0;
    s->stepsUntilNextRetry = 0;

    if( s->glowSpriteHandle != -1 ) {

        mx_regenerateGlowSprite(
            inSpriteHandle,
            s->glowRadius,
            s->glowIterations );
        }

    if( s->numShadows > 0 ) {

        int  i;

        for( i = 0;
             i < s->numShadows;
             i ++ ) {

            mx_regenerateDropShadowSprite(
                inSpriteHandle,
                i,
                s->shadowRadius       [i],
                s->shadowIterations   [i],
                s->shadowBottomAlpha  [i],
                s->shadowTopAlpha     [i],
                s->shadowBottomPercent[i],
                s->shadowTopPercent   [i],
                s->shadowDarkness     [i],
                s->shadowGrayValue    [i] );
            }
        }

    if( s->stripChildHandle != -1 ) {
        /* just reloaded a parent sprite of a strip
           need to make new pointers for child sprites */

        /* this will also re-gen glow sprites if needed */
        mx_regenSpriteStripChildren( inSpriteHandle,
                                     s->stripChildHandle,
                                     -1 );
        }

    if( s->kerningTableIndex != -1 ) {
        mx_regenerateSpriteKerning( inSpriteHandle );
        }

    
    if( s->isColorMap ) {
        /* this sprite is a color map itself
           and it has changed!
           Trigger reload of all sprites that use this map */

        int  i;

        for( i = 0;
             i < mx_numSprites;
             i ++ ) {

            if( i != inSpriteHandle ) {

                MaxiginSprite  *s2  =  &( mx_sprites[i] );

                if( s2->colorMapHandle == inSpriteHandle
                    &&
                    s2->bulkResourceName[0] != '\0' ) {

                    /* don't worry about whether this is a success
                       or not.
                       We do that during the file-changed-reload process
                       because the file may be incomplete for a bit
                       after it has changed on disk
                       But in this case, we are triggering a cascade
                       reload after a separate color map file changed */
                    mx_reloadSprite( s2->bulkResourceName,
                                     i );
                    
                    mx_postReloadStep( i );
                    }
                }
            }
        }

    s->changedOnDisk = 1;
    }



static void mx_checkSpritesNeedReload( void ) {

    int  s;

    for( s = 0;
         s < mx_numSprites;
         s ++ ) {

        if( mx_sprites[ s ].pendingChange ) {

            if( mx_sprites[ s ].stepsUntilNextRetry <= 0 ) {

                int  retry   =  mx_sprites[ s ].retryCount;
                int  handle  =  mx_reloadSprite(
                                    mx_sprites[ s ].bulkResourceName,
                                    s );

                if( handle == -1 ) {
                    /* with each failure, we wait more and more
                       steps until we try again */
                    mx_sprites[ s ].pendingChange = 1;
                    mx_sprites[ s ].retryCount ++;
                    
                    mx_sprites[ s ].stepsUntilNextRetry =
                                        mx_sprites[ s ].retryCount;
                    }
                else {
                    /* success in reloading */

                    maxigin_logInt(
                        "Success in reloading sprite after retries: ",
                        retry );

                    mx_postReloadStep( s );
                    }
                }
            else {
                /* wait another step before retrying */
                mx_sprites[ s ].stepsUntilNextRetry --;
                }
            }
        else if(
            mx_sprites[ s ].bulkResourceName[ 0 ] != '\0'
            &&
            mingin_getBulkDataChanged( mx_sprites[ s ].bulkResourceName ) ) {

            /* skip checking any with blank bulkResourceNames,
               since those are our internally-generated sprites */

            int  so;
            int  handle  =  mx_reloadSprite( mx_sprites[ s ].bulkResourceName,
                                             s );
            
            /* we see a bulk data change for this sprite
               however, the bulk data might be in the middle of being
               written by an external editor, or may contain invalid
               data for other reasons.
               If that's the case, truncated TGA data will be found
               and skipped, and the old sprite will remain in place.
               But keep trying to reload it */

            if( handle == -1 ) {
                mx_sprites[ s ].pendingChange       = 1;
                mx_sprites[ s ].retryCount          = 1;
                mx_sprites[ s ].stepsUntilNextRetry = 1;
                }
            else {
                mx_postReloadStep( s );
                }

            /* loop over other sprites and look for any that
               have same bulk data resource and reload those now too.
               Otherwise, we will miss reloading them (they won't count
               as changed since last reload). */

            for( so = 0;
                 so < mx_numSprites;
                 so ++ ) {

                int  handleO;

                if( so == s ) {
                    continue;
                    }
                
                if( mx_sprites[ so ].bulkResourceName[ 0 ] == '\0' ) {
                    continue;
                    }

                if( ! maxigin_stringsEqual(
                        mx_sprites[ s ].bulkResourceName,
                        mx_sprites[ so ].bulkResourceName ) ) {
                    continue;
                    }

                /* a match! */
                
                handleO  =  mx_reloadSprite( mx_sprites[ so ].bulkResourceName,
                                             so );
                if( handleO == -1 ) {
                    mx_sprites[ so ].pendingChange       = 1;
                    mx_sprites[ so ].retryCount          = 1;
                    mx_sprites[ so ].stepsUntilNextRetry = 1;
                    }
                else {
                    mx_postReloadStep( so );
                    }
                }
            }
        }
    }



/* each sprite strip points to sprites in the sprite pool
   the handles for these sub-sprites are stored here */
static  int  mx_stripSubSprites[ MAXIGIN_MAX_NUM_SPRITES ];

static  int  mx_numStripSubSprites  =  0;


typedef struct MaxiginSpriteStrip {

        int  numSubSprites;

        int  heightPerSprite;

        /* index of first strip sprite's handle in mx_stripSubSprites */
        int  startIndex;
        
    } MaxiginSpriteStrip;



static  MaxiginSpriteStrip  mx_spriteStrips[ MAXIGIN_MAX_NUM_SPRITE_STRIPS ];

static  int                 mx_numSpriteStrips  =  0;



int maxigin_initSpriteStrip( const char  *inBulkResourceName,
                             int          inHeightPerSprite ) {

    int                  mainSpriteHandle;
    
    if( mx_numSpriteStrips >= MAXIGIN_MAX_NUM_SPRITE_STRIPS ) {
        maxigin_logString( "Failed to load sprite strip because we already "
                           "have too many sprite strips loaded: ",
                           inBulkResourceName );
        return -1;
        }
    
    mainSpriteHandle = maxigin_initSprite( inBulkResourceName );

    if( mainSpriteHandle < 0 ) {
        return -1;
        }

    
    if( mx_resourceCacheLoaded ) {
        /* strip already loadded from cache */
        
        int  thisHandle  =  mx_nextCachedSpriteStripHandle;

        mx_nextCachedSpriteStripHandle ++;

        /* figure out how many sprite handles to skip */

        mx_nextCachedSpriteHandle +=
            mx_sprites[ mainSpriteHandle ].h  / inHeightPerSprite;
        
        return thisHandle;
        }
    

    /* generate a brand new strip */
    return mx_regenSpriteStripChildren( mainSpriteHandle,
                                        -1,
                                        inHeightPerSprite );
    }



static int mx_regenSpriteStripChildren( int  inMainSpriteHandle,
                                        int  inStripHandle,
                                        int  inHeightPerSprite ) {

    MaxiginSprite       *mainSprite;
    int                  numSubSprites;
    int                  newStripHandle;
    MaxiginSpriteStrip  *newStrip;
    int                  i;
    int                  bytesPerSubSprite;
    int                  nextSubStartByte;
    char                 exists;
    
    mainSprite = &( mx_sprites[ inMainSpriteHandle ] );

    if( inHeightPerSprite == -1 ) {
        if( inStripHandle == -1 ) {
            maxigin_logString(
                "Failed to load sprite strip because strip height "
                "per sub-sprite not specified: ",
                mainSprite->bulkResourceName );
            return -1;
            }
        /* if height not given, extract it from existing strip */
        inHeightPerSprite = mx_spriteStrips[ inStripHandle ].heightPerSprite;
        }

    numSubSprites = mainSprite->h / inHeightPerSprite;

    if( inStripHandle != -1 ) {
        if( numSubSprites * inHeightPerSprite
            != mainSprite->h
            ||
            numSubSprites != mx_spriteStrips[ inStripHandle ].numSubSprites ) {

            /* some kind of mismatch */

            /* we actually allow a taller/shorter strip if can still contain
               the same number of sub-sprites that are all of a new,
               taller/shorter same size */

            /* number of sub sprites can't change, though */
            numSubSprites = mx_spriteStrips[ inStripHandle ].numSubSprites;

            /* we'll check if an interger multiple of this fits below */
            inHeightPerSprite = mainSprite->h / numSubSprites;
            }
        }
    
    if( numSubSprites * inHeightPerSprite
        !=
        mainSprite->h ) {

        maxigin_logString( "Failed to (re) load sprite strip because strip "
                           "height is not integer multiple of supplied height: ",
                           mainSprite->bulkResourceName );
        return -1;
        }

    



    if( inStripHandle == -1 ) {

        /* make sure there's room for this many new sub-sprites */

        if( mx_numStripSubSprites + numSubSprites
            >=
            MAXIGIN_MAX_NUM_SPRITES ) {
        
            maxigin_logString( "Failed to load sprite strip because we already "
                               "have too many strip sub sprites: ",
                               mainSprite->bulkResourceName );
            return -1;
            }

        if( mx_numSprites + numSubSprites
            >=
            MAXIGIN_MAX_NUM_SPRITES ) {
        
            maxigin_logString( "Failed to load sprite strip because we already "
                               "have too many sprites: ",
                               mainSprite->bulkResourceName );
            return -1;
            };
        
        newStripHandle = mx_numSpriteStrips;
        
        mx_numSpriteStrips ++;

        exists = 0;
        }
    else {
        /* an existing strip, there's already room for it */
        
        newStripHandle = inStripHandle;

        exists = 1;
        }
    

    newStrip = &( mx_spriteStrips[ newStripHandle ] );

    if( ! exists ) {
        newStrip->numSubSprites = numSubSprites;

        newStrip->startIndex = mx_numStripSubSprites;

        newStrip->heightPerSprite = inHeightPerSprite;
    
        mx_numStripSubSprites += numSubSprites;
        }
    else {
        if( numSubSprites != newStrip->numSubSprites ) {
            maxigin_logString( "Failed to hot re-load sprite strip because "
                               "of size mismatch with old strip: ",
                               mainSprite->bulkResourceName );
            return -1;
            }
        }
    
    nextSubStartByte = mainSprite->startByte;
    
    bytesPerSubSprite = mainSprite->w * inHeightPerSprite * 4;
    
    for( i = 0;
         i < numSubSprites;
         i ++ ) {

        int             subHandle;
        MaxiginSprite  *subSprite;

        if( ! exists ) {
            subHandle = mx_numSprites;
            
            mx_numSprites ++;

            mx_stripSubSprites[ i + newStrip->startIndex ] = subHandle;
            }
        else {
            /* re-use existing sub-sprite, but point it at new data
               from main sprite */
            subHandle = mx_stripSubSprites[ i + newStrip->startIndex ];
            }
        
        subSprite = &( mx_sprites[ subHandle ] );

        subSprite->w = mainSprite->w;

        subSprite->h = inHeightPerSprite;

        subSprite->startByte = nextSubStartByte;

        nextSubStartByte += bytesPerSubSprite;

        subSprite->bulkResourceName[0] = '\0';

        subSprite->pendingChange = 0;

        subSprite->stripParentHandle = inMainSpriteHandle;
        subSprite->stripIndex = i;
        
        
        mx_recomputeSpriteAttributes( subHandle );

        if( ! exists ) {
            subSprite->glowSpriteHandle   = -1;

            mx_initEmptyShadows( subHandle );
            
            subSprite->kerningTableIndex  = -1;
            }
        }

    /* now that they are all pointing to the right spots in the new
       parent sprite strip, we can regenerate glow sprites if needed.

       If we do this inline in the loop above, the deletion of glow
       sprites can cause our parent sprite strip to move,
       causing later children to point to the wrong place */

    for( i = 0;
         i < numSubSprites;
         i ++ ) {
        
        int             subHandle;
        MaxiginSprite  *subSprite;

        subHandle = mx_stripSubSprites[ i + newStrip->startIndex ];
        subSprite = &( mx_sprites[ subHandle ] );
        
        if( subSprite->glowSpriteHandle != -1 ) {
            mx_regenerateGlowSprite(
                subHandle,
                subSprite->glowRadius,
                subSprite->glowIterations );
            }
        if( subSprite->numShadows > 0 ) {

            int  si;

            for( si = 0;
                 si < subSprite->numShadows;
                 si ++ ) {
                
                mx_regenerateDropShadowSprite(
                    subHandle,
                    si,
                    subSprite->shadowRadius       [si],
                    subSprite->shadowIterations   [si],
                    subSprite->shadowBottomAlpha  [si],
                    subSprite->shadowTopAlpha     [si],
                    subSprite->shadowBottomPercent[si],
                    subSprite->shadowTopPercent   [si],
                    subSprite->shadowDarkness     [si],
                    subSprite->shadowGrayValue    [si] );
                }
            }
        if( subSprite->kerningTableIndex != -1 ) {
            mx_regenerateSpriteKerning( subHandle );
            }
        }

    mainSprite->stripChildHandle = newStripHandle;
    
    return newStripHandle;
    }



int maxigin_getNumSpritesInStrip( int  inSpriteStripHandle ) {
    if( inSpriteStripHandle < 0 ) {
        return 0;
        }
    return mx_spriteStrips[ inSpriteStripHandle ].numSubSprites;
    }



int maxigin_getSpriteFromStrip( int  inSpriteStripHandle,
                                int  inSpriteIndex ) {
    
    if( inSpriteStripHandle < 0 ) {
        return -1;
        }
    
    return mx_stripSubSprites[
        mx_spriteStrips[ inSpriteStripHandle ].startIndex + inSpriteIndex ];
    }



void maxigin_getSpriteDimensions( int   inSpriteHandle,
                                  int  *outWide,
                                  int  *outHigh ) {
    
    MaxiginSprite *s;

    if( inSpriteHandle < 0 ) {
        *outWide = 0;
        *outHigh = 0;
        return;
        }

    s = &( mx_sprites[ inSpriteHandle ] );

    *outWide = s->w;
    *outHigh = s->h;
    }



void maxigin_initMakeGlowSpriteStrip( int  inSpriteStripHandle,
                                      int  inBlurRadius,
                                      int  inBlurIterations ) {

    int  numSubSprites;
    int  i;

    
    if( inSpriteStripHandle < 0 ) {
        return;
        }
    
    numSubSprites = mx_spriteStrips[ inSpriteStripHandle ].numSubSprites;
    
    for( i = 0;
         i < numSubSprites;
         i ++ ) {
        
        int  subSpriteHandle  =
            mx_stripSubSprites[
                mx_spriteStrips[ inSpriteStripHandle ].startIndex + i ];

        maxigin_initMakeGlowSprite( subSpriteHandle,
                                    inBlurRadius,
                                    inBlurIterations );
        }
    }



void maxigin_initMakeDropShadowSpriteStrip( int            inSpriteStripHandle,
                                            int            inBlurRadius,
                                            int            inBlurIterations,
                                            unsigned char  inBottomAlpha,
                                            unsigned char  inTopAlpha,
                                            unsigned char  inBottomPercent,
                                            unsigned char  inTopPercent,
                                            int            inDarkness,
                                            unsigned char  inGrayValue ) {

    int  numSubSprites;
    int  i;

    
    if( inSpriteStripHandle < 0 ) {
        return;
        }
    
    numSubSprites = mx_spriteStrips[ inSpriteStripHandle ].numSubSprites;
    
    for( i = 0;
         i < numSubSprites;
         i ++ ) {
        
        int  subSpriteHandle  =
            mx_stripSubSprites[
                mx_spriteStrips[ inSpriteStripHandle ].startIndex + i ];

        maxigin_initMakeDropShadowSprite( subSpriteHandle,
                                          inBlurRadius,
                                          inBlurIterations,
                                          inBottomAlpha,
                                          inTopAlpha,
                                          inBottomPercent,
                                          inTopPercent,
                                          inDarkness,
                                          inGrayValue );
        }
    }



static  char  mx_additiveBlend  =  0;



void maxigin_drawToggleAdditive( char  inAdditiveOn ) {
    mx_additiveBlend = inAdditiveOn;
    }



char maxigin_drawGetAdditive( void ) {
    return mx_additiveBlend;
    }







static MaxiginColor  mx_drawColor  =  { { 255, 255, 255, 255 } };


void maxigin_drawSetColor( unsigned char  inRed,
                           unsigned char  inGreen,
                           unsigned char  inBlue,
                           unsigned char  inAlpha ) {

    mx_drawColor.comp.red    =  inRed;
    mx_drawColor.comp.green  =  inGreen;
    mx_drawColor.comp.blue   =  inBlue;
    mx_drawColor.comp.alpha  =  inAlpha;
    
    }



void maxigin_drawGetColor( unsigned char  *outRed,
                           unsigned char  *outGreen,
                           unsigned char  *outBlue,
                           unsigned char  *outAlpha ) {
    *outRed   = mx_drawColor.comp.red;
    *outGreen = mx_drawColor.comp.green;
    *outBlue  = mx_drawColor.comp.blue;
    *outAlpha = mx_drawColor.comp.alpha;
    }



void maxigin_drawSetAlpha( unsigned char  inAlpha ) {
    
    mx_drawColor.comp.alpha  =  inAlpha;

    }



void maxigin_drawResetColor( void ) {
    mx_drawColor.comp.red    =  255;
    mx_drawColor.comp.green  =  255;
    mx_drawColor.comp.blue   =  255;
    mx_drawColor.comp.alpha  =  255;
    }



/*
  rgb in  0..255
  h   in  0..36000
  s   in  0..10000
  v   in  0..10000
*/
static void mx_convertRGBToHSV( unsigned char   inR,
                                unsigned char   inG,
                                unsigned char   inB,
                                long           *outH,
                                long           *outS,
                                long           *outV ) {
        
    /* based on forumula found here:
       
       https://www.rapidtables.com/convert/color/rgb-to-hsv.html

       Translated these formulas into fixed-point math.
    */

    
    long  h    =  0;   /* in range 0.. 36,000 */
    long  s    =  0;   /* in range 0.. 10,000 */
    long  v    =  0;   /* in range 0.. 10,000 */
    
    long  r    =  inR;
    long  g    =  inG;
    long  b    =  inB;

    long  min  =  r;
    long  max  =  r;

    long  d;
    
    if( g > max ) {
        max = g;
        }
    if( b > max ) {
        max = b;
        }
    
    if( g < min ) {
        min = g;
        }
    if( b < min ) {
        min = b;
        }

    d = max - min;

    /* round with  + 127 */
    v = ( 10000 * max + 127 ) / 255;
    
    if ( d == 0 ) {
        /* This is a gray, no chroma */
        h = 0;
        s = 0;
        }
    else {
        /* chroma present */

        long  halfD  =  d / 2;
        

        if( max > 0 ) {
            long  halfMax  =  max / 2;

            /* round with  + halfMax */
            s = ( 10000 * d + halfMax ) / max;
            }
        else {
            s = 0;
            }

        if( d == 0 ) {
            h = 0;
            }
        else if( r == max )  {
            /* round with  + halfD */
            h =         ( ( g - b ) * 6000 + halfD ) / d;
            }
        else if( g == max ) {
            h = 12000 + ( ( b - r ) * 6000 + halfD ) / d;
            }
        else if ( b == max ) {
            h = 24000 + ( ( r - g ) * 6000 + halfD ) / d;
            }
        

        while( h < 0 ) {
            h += 36000;
            }

        /* don't ever let h be 36000 */
        while( h >= 36000 ) {
            h -= 36000;
            }
        }


    *outH = h;
    *outS = s;
    *outV = v;
    }



/*
  h   in  0..36000
  s   in  0..10000
  v   in  0..10000
  rgb in  0..255
*/
static void mx_convertHSVToRGB( long           inH,
                                long           inS,
                                long           inV,
                                unsigned char  *outR,
                                unsigned char  *outG,
                                unsigned char  *outB ) {
    long  r;
    long  g;
    long  b;
    
    if( inS == 0 ) {
        /* round with  + 5000 */
        long  gray  =  ( inV * 255 + 5000 ) / 10000;
        
        r = gray;                      
        g = gray;
        b = gray;
        }
    else {

        /* round with  + 5000 */
        long  c     =  ( inV * inS + 5000 ) / 10000;
        long  m     =  inV - c;
        
        long  hBin  =  inH / 6;

        long  hMod  =  ( hBin % 2000 ) - 1000;
        long  x;
        long  r2;
        long  g2;
        long  b2;
        
        if( hMod < 0 ) {
            hMod = -hMod;
            }

        /* round with  + 500 */
        x = ( c * (1000 - hMod ) + 500 ) / 1000;


        if( inH < 6000 ) {
            r2 = c;
            g2 = x;
            b2 = 0;
            }
        else if( inH < 12000 ) {
            r2 = x;
            g2 = c;
            b2 = 0;
            }
        else if( inH < 18000 ) {
            r2 = 0;
            g2 = c;
            b2 = x;
            }
        else if( inH < 24000 ) {
            r2 = 0;
            g2 = x;
            b2 = c;
            }
        else if( inH < 30000 ) {
            r2 = x;
            g2 = 0;
            b2 = c;
            }
        else {
            r2 = c;
            g2 = 0;
            b2 = x;
            }

        /* round with  + 5000 */
        r = ( ( r2 + m ) * 255 + 5000 ) / 10000;
        g = ( ( g2 + m ) * 255 + 5000 ) / 10000;
        b = ( ( b2 + m ) * 255 + 5000 ) / 10000;
        }

    *outR = (unsigned char)r;
    *outG = (unsigned char)g;
    *outB = (unsigned char)b;
    }


                         

int maxigin_drawGetColorSaturation( void ) {

    long  h;
    long  s;
    long  v;
    
    mx_convertRGBToHSV( mx_drawColor.comp.red,
                        mx_drawColor.comp.green,
                        mx_drawColor.comp.blue,
                        &h,
                        &s,
                        &v );
    
    return (int)s;
    }



void maxigin_drawSetColorSaturation( int  inSaturation ) {

    /* convert to HSV, adjust S, and convert back */

    long  h;
    long  s;
    long  v;
    
    mx_convertRGBToHSV( mx_drawColor.comp.red,
                        mx_drawColor.comp.green,
                        mx_drawColor.comp.blue,
                        &h,
                        &s,
                        &v );
                        

    /* now adjust saturation */

    s = inSaturation;


    /* now convert back */

    mx_convertHSVToRGB( h,
                        s,
                        v,
                        &( mx_drawColor.comp.red ),
                        &( mx_drawColor.comp.green ),
                        &( mx_drawColor.comp.blue ) );
    }



static  int  mx_spriteSkewH  =  0;



void maxigin_drawSetSpriteSkew( int  inSkewH ) {
    
    mx_spriteSkewH = inSkewH;
    
    }



static  char  mx_spriteFlipV  =  0;



void maxigin_drawSetSpriteFlipVertical( char  inFlipV ) {
    mx_spriteFlipV = inFlipV;
    }



void maxigin_drawBaseSprite( int  inSpriteHandle,
                             int  inCenterX,
                             int  inCenterY ) {

    int  startImageX;
    int  startImageY;
    int  endImageX;
    int  endImageY;
    
    int  startSpriteX;
    int  startSpriteY;
    int  endSpriteX;
    int  endSpriteY;
    
    int  x;
    int  y;
    int  imY;
    int  imYDelta = 1;
    
    int  w;
    int  h;
    int  imW;
    int  imH;
    
    int  startByte;

    char drawAlphaSet;
    char drawColorSet;

    int  clipStartX     =  0;
    int  clipEndX       =  MAXIGIN_GAME_NATIVE_W - 1;
    int  clipStartY     =  0;
    int  clipEndY       =  MAXIGIN_GAME_NATIVE_H - 1;
    
    
    if( ! mx_areWeInMaxiginGameDrawFunction ) {

        mingin_log( "Game tried to call maxigin_drawSprite "
                    "from outside of maxiginGame_getNativePixels\n" );
        return;
        }

    if( inSpriteHandle < 0 ) {
        /* trying to draw a sprite that failed to load
           draw a place-holder rect so that it's not totally invisible*/

        maxigin_drawRect( inCenterX - 3,
                          inCenterY - 3,
                          inCenterX + 3,
                          inCenterY + 3 );

        maxigin_drawLine( inCenterX - 2,
                          inCenterY - 2,
                          inCenterX + 2,
                          inCenterY + 2 );
        return;
        }
    
    if( inSpriteHandle >= mx_numSprites ) {
        maxigin_logInt( "Game tried to draw an unknown sprite handle: ",
                        inSpriteHandle );
        return;
        }

    
    drawAlphaSet = 0;

    if( mx_drawColor.comp.alpha < 255 ) {
        drawAlphaSet = 1;
        
        if( mx_drawColor.comp.alpha == 0 ) {

            /* draw alpha of 0 means sprite is invisible, skip it */
            return;
            }
        }

    drawColorSet = 0;

    if( mx_drawColor.comp.red < 255
        ||
        mx_drawColor.comp.green < 255
        ||
        mx_drawColor.comp.blue < 255 ) {
        
        drawColorSet = 1;
        }
    
    
    w             =  mx_sprites[ inSpriteHandle ].w;
    h             =  mx_sprites[ inSpriteHandle ].h;
    startByte     =  mx_sprites[ inSpriteHandle ].startByte;

    imW           =  MAXIGIN_GAME_NATIVE_W;
    imH           =  MAXIGIN_GAME_NATIVE_H;
    
    startImageX   =  inCenterX - w / 2;
    startImageY   =  inCenterY - h / 2;
    endImageX     =  startImageX + w;
    endImageY     =  startImageY + h;

    if( mx_spriteSkewH != 0 ) {
        /* compensate for skew that will happen so that
           skewed sprite is still centered on the same spot
           as unskewed sprite */
        startImageX -= ( h / 2 ) * mx_spriteSkewH;
        }

    if( mx_spriteFlipV ) {
        
        int  temp  =  endImageY;
            
        endImageY = startImageY;

        startImageY = temp;
            
        imYDelta = -1;
        }
        

    startSpriteX  =  0;
    startSpriteY  =  0;
    endSpriteX    =  w;
    endSpriteY    =  h;

    /* handle case where sprite is cut off by edge of game image */

    /* also consider clipping rectangle */
    if( mx_clipStackDepth > 0 ) {
        int                    clipI  =  mx_clipStackDepth - 1;
        MaxiginClipRectangle  *clip   =  &( mx_clipStack[ clipI ] );
        
        clipStartX = clip->startX;
        clipEndX = clip->endX;
        clipStartY = clip->startY;
        clipEndY = clip->endY;
        }
        

    if( startImageX < clipStartX ) {
        startSpriteX += clipStartX - startImageX;
        startImageX = clipStartX;
        }
    
    if( endImageX > clipEndX + 1 ) {
        endSpriteX -= ( endImageX - ( clipEndX + 1 ) );
        endImageX = clipEndX;
        }

    if( mx_spriteFlipV ) {  
        if( endImageY < clipStartY ) {
            endSpriteY -= clipStartY - endImageY;
            endImageY = clipStartY;
            }

        if( startImageY > clipEndY + 1 ) {
            startSpriteY += ( startImageY - ( clipEndY + 1 ) );
            startImageY = clipEndY;
            }
        }
    else {
        
        if( startImageY < clipStartY ) {
            startSpriteY += clipStartY - startImageY;
            startImageY = clipStartY;
            }
        
        if( endImageY > clipEndY + 1 ) {
            endSpriteY -= ( endImageY - ( clipEndY + 1 ) );
            endImageY = clipEndY;
            }
        }

    
    if( mx_spriteFlipV ) {

        if( startImageX >= imW
            ||
            endImageY >= imH
            ||
            endImageX   <=  0
            ||
            startImageY   <=  0 ) {

            /* sprite drawn completely out of bounds,
               affecting no pixels at all */
            return;
            }

        }
    else {
        
        if( startImageX >= imW
            ||
            startImageY >= imH
            ||
            endImageX   <=  0
            ||
            endImageY   <=  0 ) {

            /* sprite drawn completely out of bounds,
               affecting no pixels at all */
            return;
            }
        }
    
    
    imY = startImageY;
    
    for( y = startSpriteY;
         y < endSpriteY;
         y ++ ) {

        int spriteByte  =  startByte  +    y * 4 *   w   +  4 * startSpriteX;
        int imageByte   =                imY * 3 * imW   +  3 * startImageX;

        if( mx_additiveBlend ) {
            /* different row loop for additive blending */

            for( x = startSpriteX;
                 x < endSpriteX;
                 x ++ ) {

                unsigned char  r;
                unsigned char  g;
                unsigned char  b;
                unsigned char  a  =  mx_spriteBytes[ spriteByte + 3 ];
                
                if( drawAlphaSet ) {
                    a = (unsigned char)( ( a * mx_drawColor.comp.alpha ) / 255 );
                    }
                
                if( a == 0 ) {
                    imageByte += 3;
                    spriteByte += 4;
                    continue;
                    }

                r = mx_spriteBytes[ spriteByte ++ ];
                g = mx_spriteBytes[ spriteByte ++ ];
                b = mx_spriteBytes[ spriteByte ++ ];

                if( drawColorSet ) {
                    r = (unsigned char)( ( r * mx_drawColor.comp.red   ) / 255 );
                    g = (unsigned char)( ( g * mx_drawColor.comp.green ) / 255 );
                    b = (unsigned char)( ( b * mx_drawColor.comp.blue  ) / 255 );
                    }
                
                if( a == 255 ) {

                    int  v;

                    /* red */
                    v = mx_gameImageBuffer[ imageByte  ] + r;

                    if( v > 255 ) {
                        v = 255;
                        }
                    mx_gameImageBuffer[ imageByte ] = (unsigned char)v;

                    imageByte  ++;

                    /* green */
                    v = mx_gameImageBuffer[ imageByte  ] + g;

                    if( v > 255 ) {
                        v = 255;
                        }
                    mx_gameImageBuffer[ imageByte ] = (unsigned char)v;

                    imageByte  ++;

                    /* blue */
                    v = mx_gameImageBuffer[ imageByte  ] + b;

                    if( v > 255 ) {
                        v = 255;
                        }
                    mx_gameImageBuffer[ imageByte ] = (unsigned char)v;

                    imageByte  ++;
                    }
                else {
                    /* alpha blending */

                    int  v;
                    
                    /* red */
                    v = mx_gameImageBuffer[ imageByte ]
                        +
                        ( r * a ) / 255;
                    
                    if( v > 255 ) {
                        v = 255;
                        }
                    mx_gameImageBuffer[ imageByte ] = (unsigned char)v;
                
                    imageByte  ++;

                    /* green */
                    v = mx_gameImageBuffer[ imageByte ]
                        +
                        ( g * a ) / 255;
                    
                    if( v > 255 ) {
                        v = 255;
                        }
                    mx_gameImageBuffer[ imageByte ] = (unsigned char)v;
                
                    imageByte  ++;

                    /* blue */
                    v = mx_gameImageBuffer[ imageByte ]
                        +
                        ( b * a ) / 255;
                    
                    if( v > 255 ) {
                        v = 255;
                        }
                    mx_gameImageBuffer[ imageByte ] = (unsigned char)v;
                
                    imageByte  ++;
                    }
            
                /* skip the alpha in the sprite
                   dest image has no alpha channel */
                spriteByte ++;
                }
            }
        else {
            /* non-additive blending row loop */
            
            for( x = startSpriteX;
                 x < endSpriteX;
                 x ++ ) {
            
                unsigned char  r;
                unsigned char  g;
                unsigned char  b;
                unsigned char  a  =  mx_spriteBytes[ spriteByte + 3 ];

                if( drawAlphaSet ) {
                    a = (unsigned char)( ( a * mx_drawColor.comp.alpha ) / 255 );
                    }
                                
                if( a == 0 ) {
                    imageByte += 3;
                    spriteByte += 4;
                    continue;
                    }

                r = mx_spriteBytes[ spriteByte ++ ];
                g = mx_spriteBytes[ spriteByte ++ ];
                b = mx_spriteBytes[ spriteByte ++ ];

                if( drawColorSet ) {
                    r = (unsigned char)( ( r * mx_drawColor.comp.red   ) / 255 );
                    g = (unsigned char)( ( g * mx_drawColor.comp.green ) / 255 );
                    b = (unsigned char)( ( b * mx_drawColor.comp.blue  ) / 255 );
                    }
                
                if( a == 255 ) {
                    /* RGBA bytes */
                    mx_gameImageBuffer[ imageByte  ++ ] = r;

                    mx_gameImageBuffer[ imageByte  ++ ] = g;

                    mx_gameImageBuffer[ imageByte  ++ ] = b;
                    }
                else {
                    /* alpha blending */

                    /* red */
                    mx_gameImageBuffer[ imageByte ] =
                        (unsigned char)( 
                            ( mx_gameImageBuffer[ imageByte ] * ( 255 - a )
                              +
                              r * a )
                            /
                            255 );
                
                    imageByte  ++;

                    /* green */
                    mx_gameImageBuffer[ imageByte ] =
                        (unsigned char)( 
                            ( mx_gameImageBuffer[ imageByte ] * ( 255 - a )
                              +
                              g * a )
                            /
                            255 );
                
                    imageByte  ++;

                    /* blue */
                    mx_gameImageBuffer[ imageByte ] =
                        (unsigned char)( 
                            ( mx_gameImageBuffer[ imageByte ] * ( 255 - a )
                              +
                              b * a )
                            /
                            255 );
                
                    imageByte  ++;
                    }
            
                /* skip the alpha in the sprite
                   dest image has no alpha channel */
                spriteByte ++;
                }
            }

        startImageX += mx_spriteSkewH;
        
        imY += imYDelta;
        }
    
    }



static void mx_drawGlowSprite( int  inSpriteHandle,
                               int  inCenterX,
                               int  inCenterY ) {

    char  oldAdditive  =  maxigin_drawGetAdditive();
    
    maxigin_drawBaseSprite( inSpriteHandle,
                            inCenterX,
                            inCenterY );

    if( inSpriteHandle < 0 ) {
        return;
        }

    if( mx_sprites[ inSpriteHandle ].glowSpriteHandle != -1 ) {

        maxigin_drawToggleAdditive( 1 );

        maxigin_drawBaseSprite( mx_sprites[ inSpriteHandle ].glowSpriteHandle,
                                inCenterX,
                                inCenterY );

        maxigin_drawToggleAdditive( oldAdditive );
        }
    }



void maxigin_drawSprite( int  inSpriteHandle,
                         int  inCenterX,
                         int  inCenterY ) {

    if( inSpriteHandle < 0 ) {
        return;
        }

    if( mx_sprites[ inSpriteHandle ].numShadows > 0 ) {

        int           i;
        MaxiginColor  oldColor  =  mx_drawColor;

        maxigin_drawResetColor();

        maxigin_drawSetAlpha( oldColor.comp.alpha );

        for( i = 0;
             i < mx_sprites[ inSpriteHandle ].numShadows;
             i ++ ) {
        
            maxigin_drawBaseSprite( mx_sprites[ inSpriteHandle ].
                                        shadowSpriteHandle[i],
                                    inCenterX,
                                    inCenterY );
            }

        mx_drawColor = oldColor;
        }
    
    if( mx_sprites[ inSpriteHandle ].glowSpriteHandle != -1 ) {

        mx_drawGlowSprite( inSpriteHandle,
                           inCenterX,
                           inCenterY );
        }
    else {
        maxigin_drawBaseSprite( inSpriteHandle,
                                inCenterX,
                                inCenterY );
        }
    }



void maxigin_drawSpriteGlowOnly( int  inSpriteHandle,
                                 int  inCenterX,
                                 int  inCenterY ) {

    if( inSpriteHandle < 0 ) {
        return;
        }
    
    if( mx_sprites[ inSpriteHandle ].glowSpriteHandle != -1 ) {
        
        char  oldAdditive  =  maxigin_drawGetAdditive();
        
        maxigin_drawToggleAdditive( 1 );

        maxigin_drawBaseSprite( mx_sprites[ inSpriteHandle ].glowSpriteHandle,
                                inCenterX,
                                inCenterY );

        maxigin_drawToggleAdditive( oldAdditive );
        }
    }



void maxigin_drawSpriteShadowOnly( int  inSpriteHandle,
                                   int  inCenterX,
                                   int  inCenterY ) {

    if( inSpriteHandle < 0 ) {
        return;
        }
    
    if( mx_sprites[ inSpriteHandle ].numShadows > 0 ) {

        int           i;
        MaxiginColor  oldColor  =  mx_drawColor;

        maxigin_drawResetColor();

        maxigin_drawSetAlpha( oldColor.comp.alpha );

        for( i = 0;
             i < mx_sprites[ inSpriteHandle ].numShadows;
             i ++ ) {
        
            maxigin_drawBaseSprite( mx_sprites[ inSpriteHandle ].
                                        shadowSpriteHandle[i],
                                    inCenterX,
                                    inCenterY );
            }

        mx_drawColor = oldColor;
        }
    }



void maxigin_getSpritePixel( int            inSpriteHandle,
                             int            inPixelX,
                             int            inPixelY,
                             MaxiginColor  *outColor ) {

    MaxiginSprite  *s;
    int             b;

    if( inSpriteHandle < 0 ) {
        outColor->val[0] = 0;
        outColor->val[1] = 0;
        outColor->val[2] = 0;
        outColor->val[3] = 0;
        return;
        }

    s =  &( mx_sprites[ inSpriteHandle ] );
    
    if( inPixelX < 0
        ||
        inPixelX >= s->w
        ||
        inPixelY < 0
        ||
        inPixelY >= s->h ) {

        outColor->val[0] = 0;
        outColor->val[1] = 0;
        outColor->val[2] = 0;
        outColor->val[3] = 0;
        return;
        }
    
    b = s->startByte + ( inPixelY * s->w + inPixelX ) * 4;

    outColor->val[0] = mx_spriteBytes[ b++ ];
    outColor->val[1] = mx_spriteBytes[ b++ ];
    outColor->val[2] = mx_spriteBytes[ b++ ];
    outColor->val[3] = mx_spriteBytes[ b++ ];
    }



char maxigin_isInSprite( int  inSpriteHandle,
                         int  inCenterOffsetX,
                         int  inCenterOffsetY ) {

    if( inSpriteHandle < 0 ) {
        return 0;
        }
    else {
        MaxiginSprite  *s       =  &( mx_sprites[ inSpriteHandle ] );
        int             pixelX  =  s->w / 2 + inCenterOffsetX;
        int             pixelY  =  s->h / 2 + inCenterOffsetY;
        int             b;
    
        if( pixelX < 0
            ||
            pixelX >= s->w
            ||
            pixelY < 0
            ||
            pixelY >= s->h ) {

            return 0;
            }

        b = s->startByte + ( pixelY * s->w + pixelX ) * 4;

        /* alpha byte for this pixel */
        return ( mx_spriteBytes[ b + 3 ] > 0 );
        }
    }



char maxigin_isPointerInsideSprite( int  inSpriteHandle,
                                    int  inCenterX,
                                    int  inCenterY ) {
    char  avail;
    int   pointerX;
    int   pointerY;

    avail = maxigin_getPointerLocation( &pointerX,
                                        &pointerY );

    if( ! avail ) {
        return 0;
        }

    return maxigin_isInSprite( inSpriteHandle,
                               pointerX - inCenterX,
                               pointerY - inCenterY );
    }



void maxigin_drawExplodingSprite( int            inSpriteHandle,
                                  int            inParticleHandle,
                                  int            inCenterX,
                                  int            inCenterY,
                                  int            inExplosionCenterX,
                                  int            inExplosionCenterY,
                                  int            inMaxDistance,
                                  int            inExplodeProgress,
                                  int            inExplodeProgressMax,
                                  unsigned char  inAlphaFade ) {

    if( inSpriteHandle < 0 ) {
        return;
        }
    else {
        
        MaxiginSprite  *s         =  &( mx_sprites[ inSpriteHandle ] );
        int             x;
        int             y;
        int             b         =  s->startByte;
        int             ex        =  inExplosionCenterX - inCenterX;
        int             ey        =  inExplosionCenterY - inCenterY;
        int             cx        =  s->w / 2;
        int             cy        =  s->h / 2;

        long             d;
        int              pSprite  =  inParticleHandle;

        long             red      =  mx_drawColor.comp.red;
        long             green    =  mx_drawColor.comp.green;
        long             blue     =  mx_drawColor.comp.blue;
        long             alpha    =  mx_drawColor.comp.alpha;

        alpha = ( alpha * inAlphaFade ) / 255;
    
    
        /* d is scaled by a factor of 100 */
        d = ( (long)inMaxDistance * 100 * (long) inExplodeProgress )
            / inExplodeProgressMax;
    

        for( y = 0;
             y < s->h;
             y ++ ) {

            int  dy     =  y - cy;
            int  drawY  =  (int)( ( d * ( dy - ey ) ) / 100 )
                                + inCenterY + dy;

            for( x = 0;
                 x < s->w;
                 x ++ ) {

                int dx      = x - cx;
                int  drawX  =  (int)( ( d * ( dx - ex ) ) / 100 )
                                    + inCenterX + dx;

                maxigin_drawSetColor(
                    (unsigned char)( ( mx_spriteBytes[ b     ] * red )
                                     / 255 ),
                    (unsigned char)( ( mx_spriteBytes[ b + 1 ] * green )
                                     / 255 ),
                    (unsigned char)( ( mx_spriteBytes[ b + 2 ] * blue )
                                     / 255 ),
                    (unsigned char)( ( mx_spriteBytes[ b + 3 ] * alpha )
                                     / 255 ) );

                b += 4;
            
                maxigin_drawSprite( pSprite,
                                    drawX,
                                    drawY );
                }
            }
        }
    }



void maxigin_drawSpriteSparkles( int            inSpriteHandle,
                                 int            inParticleHandle,
                                 int            inCenterX,
                                 int            inCenterY,
                                 MaxiginRand   *inRand,
                                 int            inNumSparkles,
                                 unsigned char  inAlphaFade,
                                 int            inStartX,
                                 int            inEndX,
                                 int            inStartY,
                                 int            inEndY ) {

    if( inSpriteHandle < 0 ) {
        return;
        }
    else {
        
        MaxiginSprite  *s         =  &( mx_sprites[ inSpriteHandle ] );
        long            numDrawn  =  0;
        int             pSprite   =  inParticleHandle;
        int             numFail   =  0;
        int             cx        =  s->w / 2;
        int             cy        =  s->h / 2;
        long            red       =  mx_drawColor.comp.red;
        long            green     =  mx_drawColor.comp.green;
        long            blue      =  mx_drawColor.comp.blue;
        long            alpha     =  mx_drawColor.comp.alpha;


        /* compound alpha here */
        if( inAlphaFade < 255 ) {
            alpha = ( alpha * inAlphaFade ) / 255;
            }

        if( inStartX == -1 ) {
            inStartX = 0;
            }
        if( inEndX == -1 ) {
            inEndX = s->w - 1;
            }

        if( inStartY == -1 ) {
            inStartY = 0;
            }
        if( inEndY == -1 ) {
            inEndY = s->h - 1;
            }
    
        while( numDrawn < inNumSparkles ) {

            int            y       =  maxigin_randRange( inRand,
                                                         inStartY,
                                                         inEndY );
            int            x       =  maxigin_randRange( inRand,
                                                         inStartX,
                                                         inEndX );
        
            int            aTweak  =  maxigin_randRange( inRand,
                                                         0,
                                                         255 );
            int            drawY;
            int            drawX;

            int            b       =  s->startByte + y * 4 * s->w + x * 4;

            unsigned char  a       =  mx_spriteBytes[ b + 3 ];

            if( a == 0 ) {
                numFail ++;

                if( numFail < 10 ) {
                    continue;
                    }
                else {
                    /* 10 failures in a row looking for non-transparent pixel */
                    break;
                    }
                }
            numFail = 0;

            drawY = inCenterY + ( y - cy );
            drawX = inCenterX + ( x - cx );

            maxigin_drawSetColor(
                (unsigned char)( ( mx_spriteBytes[ b     ] * red )
                                 / 255 ),
                (unsigned char)( ( mx_spriteBytes[ b + 1 ] * green )
                                 / 255 ),
                (unsigned char)( ( mx_spriteBytes[ b + 2 ] * blue )
                                 / 255 ),
                (unsigned char)( ( a * alpha * aTweak )
                                 / 65025 ) );

            
            maxigin_drawSprite( pSprite,
                                drawX,
                                drawY );

            numDrawn ++;
            }
        } 
    }



static int mx_abs( int  inValue ) {
    if( inValue < 0 ) {
        return - inValue;
        }
    else {
        return inValue;
        }
    }



static void mx_drawLineLow( int  inStartX,
                            int  inStartY,
                            int  inEndX,
                            int  inEndY ) {
    
    int  dX    =  inEndX - inStartX;
    int  dY    =  inEndY - inStartY;
    int  yDir  =  1;
    int  d;
    int  x;
    int  y;
    int  pixelStartByte;
    int  lineA            =  mx_drawColor.comp.alpha;
    
    /* color components with alpha pre-multiplied */
    int  linePreR         =  mx_drawColor.comp.red   * lineA;
    int  linePreG         =  mx_drawColor.comp.green * lineA;
    int  linePreB         =  mx_drawColor.comp.blue  * lineA;
    int  lineScaledR      =  linePreR / 255;
    int  lineScaledG      =  linePreG / 255;
    int  lineScaledB      =  linePreB / 255;

    
    if( dY < 0 ) {
        yDir = -1;
        dY   = -dY;
        }
    
    d = ( 2 * dY ) - dX;
    
    y = inStartY;


    /* easy bounds checking on end for x, truncate line */
    if( inEndX >= MAXIGIN_GAME_NATIVE_W ) {
        inEndX = MAXIGIN_GAME_NATIVE_W - 1;
        }

    /* walk through start of line until it is in-bounds in our image */
    while( inStartX < 0
           ||
           y < 0
           ||
           y >= MAXIGIN_GAME_NATIVE_H ) {

        inStartX ++;

        if( inStartX > inEndX ) {
            break;
            }
        
        if( d > 0 ) {
        
            y += yDir;
            
            d += 2 * ( dY - dX );
            }
        else {
            d += 2 * dY;
            }
        }

    if( inStartX > inEndX
        ||
        y >= MAXIGIN_GAME_NATIVE_H
        ||
        y < 0 ) {

        /* line is entirely outside of our image */
        return;
        }

    
    pixelStartByte =
        y * MAXIGIN_GAME_NATIVE_W * 3
        +
        inStartX * 3;
    
    for( x  = inStartX;
         x <= inEndX;
         x ++ ) {

        if( mx_additiveBlend ) {
            
            int  v;

            v = mx_gameImageBuffer[ pixelStartByte ] + lineScaledR;

            if( v > 255 ) {
                v = 255;
                }
            mx_gameImageBuffer[ pixelStartByte ] = (unsigned char)v;

                
            v = mx_gameImageBuffer[ pixelStartByte + 1 ] + lineScaledG;
                
            if( v > 255 ) {
                v = 255;
                }
            mx_gameImageBuffer[ pixelStartByte + 1 ] = (unsigned char)v;

                
            v = mx_gameImageBuffer[ pixelStartByte + 2 ] + lineScaledB;
                
            if( v > 255 ) {
                v = 255;
                }
            mx_gameImageBuffer[ pixelStartByte + 2 ] = (unsigned char)v;

            /* next col */
            pixelStartByte += 3;
            }
        else {
            if( lineA == 255 ) {
        
                /* no blend, pure replace */
                mx_gameImageBuffer[ pixelStartByte ++ ] =
                    mx_drawColor.comp.red;
                
                mx_gameImageBuffer[ pixelStartByte ++ ] =
                    mx_drawColor.comp.green;
                
                mx_gameImageBuffer[ pixelStartByte ++ ] =
                    mx_drawColor.comp.blue;
                
                }
            else {
                
                /* alpha weighted blend, most expensive case */
                
                mx_gameImageBuffer[ pixelStartByte ] =
                    (unsigned char)( 
                        ( mx_gameImageBuffer[ pixelStartByte ]
                          * ( 255 - lineA )
                          +
                          linePreR )
                        /
                        255 );

                mx_gameImageBuffer[ pixelStartByte + 1 ] =
                    (unsigned char)( 
                        ( mx_gameImageBuffer[ pixelStartByte + 1 ]
                          * ( 255 - lineA )
                          +
                          linePreG )
                        /
                        255 );

                
                mx_gameImageBuffer[ pixelStartByte + 2 ] =
                    (unsigned char)( 
                        ( mx_gameImageBuffer[ pixelStartByte + 2 ]
                          * ( 255 - lineA )
                          +
                          linePreB )
                        /
                        255 );
                
                /* next col */
                pixelStartByte += 3;
                }
            }
        
        if( d > 0 ) {
        
            y += yDir;


            /* bail out if y ever steps out of bounds */
            if( y < 0
                ||
                y >= MAXIGIN_GAME_NATIVE_H ) {
                break;
                }
            
            pixelStartByte += yDir * MAXIGIN_GAME_NATIVE_W * 3;
                
            d += 2 * ( dY - dX );
            }
        else {
            d += 2 * dY;
            }

        }
    }



static void mx_drawLineHigh( int  inStartX,
                             int  inStartY,
                             int  inEndX,
                             int  inEndY ) {
    
    int  dX               =  inEndX - inStartX;
    int  dY               =  inEndY - inStartY;
    int  xDir             =  1;
    int  d;
    int  x;
    int  y;
    int  pixelStartByte;
    int  lineA            =  mx_drawColor.comp.alpha;
    
    /* color components with alpha pre-multiplied */
    int  linePreR         =  mx_drawColor.comp.red   * lineA;
    int  linePreG         =  mx_drawColor.comp.green * lineA;
    int  linePreB         =  mx_drawColor.comp.blue  * lineA;
    int  lineScaledR      =  linePreR / 255;
    int  lineScaledG      =  linePreG / 255;
    int  lineScaledB      =  linePreB / 255;
    
    
    if( dX < 0 ) {
        xDir = -1;
        dX   = -dX;
        }
    
    d = ( 2 * dX ) - dY;
    
    x = inStartX;

    
    /* easy bounds checking on end for y, truncate line */
    if( inEndY >= MAXIGIN_GAME_NATIVE_H ) {
        inEndY = MAXIGIN_GAME_NATIVE_H - 1;
        }

    /* walk through start of line until it is in-bounds in our image */
    while( inStartY < 0
           ||
           x < 0
           ||
           x >= MAXIGIN_GAME_NATIVE_W ) {

        inStartY ++;

        if( inStartY > inEndY ) {
            break;
            }
        
        if( d > 0 ) {
        
            x += xDir;
            
            d += 2 * ( dX - dY );
            }
        else {
            d += 2 * dX;
            }
        }

    if( inStartY > inEndY
        ||
        x < 0
        ||
        x >= MAXIGIN_GAME_NATIVE_W ) {

        /* line is entirely outside of our image */
        return;
        }
    
    pixelStartByte =
        inStartY * MAXIGIN_GAME_NATIVE_W * 3
        +
        x * 3;
    
    for( y  = inStartY;
         y <= inEndY;
         y ++ ) {
        
        if( mx_additiveBlend ) {
            
            int  v;

            v = mx_gameImageBuffer[ pixelStartByte ] + lineScaledR;

            if( v > 255 ) {
                v = 255;
                }
            mx_gameImageBuffer[ pixelStartByte ] = (unsigned char)v;

                
            v = mx_gameImageBuffer[ pixelStartByte + 1 ] + lineScaledG;
                
            if( v > 255 ) {
                v = 255;
                }
            mx_gameImageBuffer[ pixelStartByte + 1 ] = (unsigned char)v;

                
            v = mx_gameImageBuffer[ pixelStartByte + 2 ] + lineScaledB;
                
            if( v > 255 ) {
                v = 255;
                }
            mx_gameImageBuffer[ pixelStartByte + 2 ] = (unsigned char)v;
            }
        else {
            if( lineA == 255 ) {
        
                /* no blend, pure replace */
                mx_gameImageBuffer[ pixelStartByte     ] =
                    mx_drawColor.comp.red;
                
                mx_gameImageBuffer[ pixelStartByte + 1 ] =
                    mx_drawColor.comp.green;
                
                mx_gameImageBuffer[ pixelStartByte + 2 ] =
                    mx_drawColor.comp.blue;
                
                }
            else {
                
                /* alpha weighted blend, most expensive case */
                
                mx_gameImageBuffer[ pixelStartByte ] =
                    (unsigned char)( 
                        ( mx_gameImageBuffer[ pixelStartByte ]
                          * ( 255 - lineA )
                          +
                          linePreR )
                        /
                        255 );

                mx_gameImageBuffer[ pixelStartByte + 1 ] =
                    (unsigned char)( 
                        ( mx_gameImageBuffer[ pixelStartByte + 1 ]
                          * ( 255 - lineA )
                          +
                          linePreG )
                        /
                        255 );

                
                mx_gameImageBuffer[ pixelStartByte + 2 ] =
                    (unsigned char)( 
                        ( mx_gameImageBuffer[ pixelStartByte + 2 ]
                          * ( 255 - lineA )
                          +
                          linePreB )
                        /
                        255 );
                }
            }
                
        
        if( d > 0 ) {
        
            x += xDir;

            /* bail out if x ever steps out of bounds */
            if( x < 0
                ||
                x >= MAXIGIN_GAME_NATIVE_W ) {
                break;
                }
            
            pixelStartByte += xDir * 3;
            
            d += 2 * ( dX - dY );
            }
        else {
            d += 2 * dX;
            }

        /* next row */
        pixelStartByte += MAXIGIN_GAME_NATIVE_W * 3;
        }
    }



/* Draws a horizontal line with no bounds or direction checking.

   Parameters:

       inStartX   the start x location of the line
                  >= 0
                  <  MAXIGIN_GAME_NATIVE_W
                  
       inEndX     the end x location of the line
                  >= 0
                  <  MAXIGIN_GAME_NATIVE_W
                  >= inStartX

       inY        the y location of the line
                  >= 0
                  <  MAXIGIN_GAME_NATIVE_H
*/
static void mx_drawFastHorizontalLine( int  inStartX,
                                       int  inEndX,
                                       int  inY ) {
            
    int  x;
    int  pixelStartByte;
    int  lineA            =  mx_drawColor.comp.alpha;
        
    /* color components with alpha pre-multiplied */
    int  linePreR         =  mx_drawColor.comp.red   * lineA;
    int  linePreG         =  mx_drawColor.comp.green * lineA;
    int  linePreB         =  mx_drawColor.comp.blue  * lineA;
    int  lineScaledR      =  linePreR / 255;
    int  lineScaledG      =  linePreG / 255;
    int  lineScaledB      =  linePreB / 255;
        
    pixelStartByte  =  inY * MAXIGIN_GAME_NATIVE_W * 3 + inStartX * 3;
        
    if( mx_additiveBlend ) {
        /* additive blend */
            
        for( x  = inStartX;
             x <= inEndX;
             x ++ ) {
                
            int  v;

            v = mx_gameImageBuffer[ pixelStartByte ] + lineScaledR;
            if( v > 255 ) {
                v = 255;
                }
            mx_gameImageBuffer[ pixelStartByte ] = (unsigned char)v;

            v = mx_gameImageBuffer[ pixelStartByte + 1 ] + lineScaledG;
            if( v > 255 ) {
                v = 255;
                }
            mx_gameImageBuffer[ pixelStartByte + 1 ] = (unsigned char)v;

            v = mx_gameImageBuffer[ pixelStartByte + 2 ] + lineScaledB;
            if( v > 255 ) {
                v = 255;
                }
            mx_gameImageBuffer[ pixelStartByte + 2 ] = (unsigned char)v; 

            /* next col */
            pixelStartByte += 3;
            }
        }
    else {
        if( lineA == 255 ) {
            /* no blend, pure replace */
                
            for( x  = inStartX;
                 x <= inEndX;
                 x ++ ) {
                    
                mx_gameImageBuffer[ pixelStartByte ++ ] =
                    mx_drawColor.comp.red;
                
                mx_gameImageBuffer[ pixelStartByte ++ ] =
                    mx_drawColor.comp.green;
                
                mx_gameImageBuffer[ pixelStartByte ++ ] =
                    mx_drawColor.comp.blue;
                }
            }
        else {
            /* weighted alpha blend */
                
            for( x  = inStartX;
                 x <= inEndX;
                 x ++ ) {
                    
                mx_gameImageBuffer[ pixelStartByte ] =
                    (unsigned char)( 
                        ( mx_gameImageBuffer[ pixelStartByte ]
                          * ( 255 - lineA )
                          +
                          linePreR )
                        /
                        255 );

                mx_gameImageBuffer[ pixelStartByte + 1 ] =
                    (unsigned char)( 
                        ( mx_gameImageBuffer[ pixelStartByte + 1 ]
                          * ( 255 - lineA )
                          +
                          linePreG )
                        /
                        255 );

                
                mx_gameImageBuffer[ pixelStartByte + 2 ] =
                    (unsigned char)( 
                        ( mx_gameImageBuffer[ pixelStartByte + 2 ]
                          * ( 255 - lineA )
                          +
                          linePreB )
                        /
                        255 );

                /* next col */
                pixelStartByte += 3;
                } 
            }
        }
    }



void maxigin_drawLine( int  inStartX,
                       int  inStartY,
                       int  inEndX,
                       int  inEndY ) {

    
    if( mx_drawColor.comp.alpha == 0 ) {
        return;
        }
    

    /* special case: vert line */
    if( inStartX == inEndX ) {

        int  y;
        int  temp;
        int  pixelStartByte;
        int  lineA            =  mx_drawColor.comp.alpha;
        int  rowHop;
        
        /* color components with alpha pre-multiplied */
        int  linePreR         =  mx_drawColor.comp.red   * lineA;
        int  linePreG         =  mx_drawColor.comp.green * lineA;
        int  linePreB         =  mx_drawColor.comp.blue  * lineA;
        int  lineScaledR      =  linePreR / 255;
        int  lineScaledG      =  linePreG / 255;
        int  lineScaledB      =  linePreB / 255;
        
        if( inStartX < 0
            ||
            inStartX >= MAXIGIN_GAME_NATIVE_W ) {
            
            /* vertical line outside left or right side of image */
            return;
            }

        if( inStartY < 0
            &&
            inEndY < 0 ) {
            /* completely outside top side of image */
            return;
            }
        if( inStartY >= MAXIGIN_GAME_NATIVE_H
            &&
            inEndY   >= MAXIGIN_GAME_NATIVE_H ) {
            /* completely outside bottom side of image */
            return;
            }

        /* truncate vertical line inside image */
        if( inStartY < 0 ) {
            inStartY = 0;
            }
        else if( inStartY >= MAXIGIN_GAME_NATIVE_H ) {
            inStartY = MAXIGIN_GAME_NATIVE_H - 1;
            }
        if( inEndY < 0 ) {
            inEndY = 0;
            }
        else if( inEndY >= MAXIGIN_GAME_NATIVE_H ) {
            inEndY = MAXIGIN_GAME_NATIVE_H - 1;
            }
        

        /* fix direction */
        if( inStartY > inEndY ) {
            temp     = inEndY;
            inEndY   = inStartY;
            inStartY = temp;
            }
        

        rowHop          =  MAXIGIN_GAME_NATIVE_W * 3;
        pixelStartByte  =  inStartY * rowHop + inStartX * 3;
        
        
        if( mx_additiveBlend ) {
            /* additive blend */
            
            for( y  = inStartY;
                 y <= inEndY;
                 y ++ ) {
                
                int  v;

                v = mx_gameImageBuffer[ pixelStartByte ] + lineScaledR;
                if( v > 255 ) {
                    v = 255;
                    }
                mx_gameImageBuffer[ pixelStartByte ] = (unsigned char)v;

                v = mx_gameImageBuffer[ pixelStartByte + 1 ] + lineScaledG;
                if( v > 255 ) {
                    v = 255;
                    }
                mx_gameImageBuffer[ pixelStartByte + 1 ] = (unsigned char)v;

                v = mx_gameImageBuffer[ pixelStartByte + 2 ] + lineScaledB;
                if( v > 255 ) {
                    v = 255;
                    }
                mx_gameImageBuffer[ pixelStartByte + 2 ] = (unsigned char)v; 

                /* next row */
                pixelStartByte += rowHop;
                }
            }
        else {
            if( lineA == 255 ) {
                /* no blend, pure replace */
                
                for( y  = inStartY;
                     y <= inEndY;
                     y ++ ) {
                    
                    mx_gameImageBuffer[ pixelStartByte     ] =
                        mx_drawColor.comp.red;
                
                    mx_gameImageBuffer[ pixelStartByte + 1 ] =
                        mx_drawColor.comp.green;
                
                    mx_gameImageBuffer[ pixelStartByte + 2 ] =
                        mx_drawColor.comp.blue;

                    /* next row */
                    pixelStartByte += rowHop;
                    }
                }
            else {
                /* weighted alpha blend */
                
                for( y  = inStartY;
                     y <= inEndY;
                     y ++ ) {
                    
                    mx_gameImageBuffer[ pixelStartByte ] =
                        (unsigned char)( 
                            ( mx_gameImageBuffer[ pixelStartByte ]
                              * ( 255 - lineA )
                              +
                              linePreR )
                            /
                            255 );

                    mx_gameImageBuffer[ pixelStartByte + 1 ] =
                        (unsigned char)( 
                            ( mx_gameImageBuffer[ pixelStartByte + 1 ]
                              * ( 255 - lineA )
                              +
                              linePreG )
                            /
                            255 );

                
                    mx_gameImageBuffer[ pixelStartByte + 2 ] =
                        (unsigned char)( 
                            ( mx_gameImageBuffer[ pixelStartByte + 2 ]
                              * ( 255 - lineA )
                              +
                              linePreB )
                            /
                            255 );
                    
                    /* next row */
                    pixelStartByte += rowHop;
                    }
                }
            }
        return;
        }

    
    /* special case: horizontal line */
    if( inStartY == inEndY ) {
        
        int  temp;

        if( inStartY < 0
            ||
            inStartY >= MAXIGIN_GAME_NATIVE_H ) {
            
            /* horizontal line above or below image */
            return;
            }

        if( inStartX < 0
            &&
            inEndX < 0 ) {
            /* completely outside left side of image */
            return;
            }
        if( inStartX >= MAXIGIN_GAME_NATIVE_W
            &&
            inEndX   >= MAXIGIN_GAME_NATIVE_W ) {
            /* completely outside right side of image */
            return;
            }
        
        /* truncate horizontal line inside image */
        if( inStartX < 0 ) {
            inStartX = 0;
            }
        else if( inStartX >= MAXIGIN_GAME_NATIVE_W ) {
            inStartX = MAXIGIN_GAME_NATIVE_W - 1;
            }
        if( inEndX < 0 ) {
            inEndX = 0;
            }
        else if( inEndX >= MAXIGIN_GAME_NATIVE_W ) {
            inEndX = MAXIGIN_GAME_NATIVE_W - 1;
            }

        /* fix direction */
        if( inStartX > inEndX ) {
            temp     = inEndX;
            inEndX   = inStartX;
            inStartX = temp;
            }

        mx_drawFastHorizontalLine( inStartX,
                                   inEndX,
                                   inStartY );
        return;
        }
    
    
    /* General-case Bresenham's line algorithm */

    if( mx_abs( inEndY - inStartY )
        <
        mx_abs( inEndX - inStartX ) ) {
        
        if( inStartX > inEndX ) {
            mx_drawLineLow( inEndX, inEndY, inStartX, inStartY );
            }
        else {
            mx_drawLineLow( inStartX, inStartY, inEndX, inEndY );
            }
        }
    else {
        if( inStartY > inEndY ) {
            mx_drawLineHigh( inEndX, inEndY, inStartX, inStartY );
            }
        else {
            mx_drawLineHigh( inStartX, inStartY, inEndX, inEndY );
            }
        }
    }



void maxigin_drawRect( int  inStartX,
                       int  inStartY,
                       int  inEndX,
                       int  inEndY ) {

    /* prevent overlapping pixels at corners.
       to make this easier, first ensure start is top left
       and end is bottom right. */

    int  temp;

    if( inStartX > inEndX ) {
        temp     = inEndX;
        inEndX   = inStartX;
        inStartX = temp;
        }
    if( inStartY > inEndY ) {
        temp     = inEndY;
        inEndY   = inStartY;
        inStartY = temp;
        }
        
    maxigin_drawLine( inStartX,
                      inStartY,
                      inStartX,
                      inEndY );

    if( inStartX != inEndX ) {
        maxigin_drawLine( inStartX + 1,  /* no overlap */
                          inEndY,
                          inEndX,
                          inEndY );
        }

    if( inStartY != inEndY
        &&
        inStartX != inEndX ) {
        maxigin_drawLine( inEndX,
                          inEndY - 1,    /* no overlap */
                          inEndX,
                          inStartY );

        if( inStartX < inEndX - 1 ) {
            /* last edge is 2 shorter than other edges...
               is there room for it?
            */
            
            maxigin_drawLine( inEndX - 1,    /* no overlap */
                              inStartY,
                              inStartX + 1,  /* no overlap */
                              inStartY );
            }
        }
    }



void maxigin_drawFillRect( int  inStartX,
                           int  inStartY,
                           int  inEndX,
                           int  inEndY ) {

    int  x;
    int  y;
    int  pixelStartByte;
    int  lineA            =  mx_drawColor.comp.alpha;
    int  rowHop;
    int  temp;
    
    /* color components with alpha pre-multiplied */   
    int  linePreR         =  mx_drawColor.comp.red   * lineA;
    int  linePreG         =  mx_drawColor.comp.green * lineA;
    int  linePreB         =  mx_drawColor.comp.blue  * lineA;
    int  lineScaledR      =  linePreR / 255;
    int  lineScaledG      =  linePreG / 255;
    int  lineScaledB      =  linePreB / 255;
    
    if( lineA == 0 ) {
        return;
        }

    /* skip rects that are completely out of bounds */
    if( inStartX < 0
        &&
        inEndX < 0 ) {
        
        return;
        }
    if( inStartX >= MAXIGIN_GAME_NATIVE_W
        &&
        inEndX   >= MAXIGIN_GAME_NATIVE_W ) {
        
        return;
        }
    if( inStartY < 0
        &&
        inEndY < 0 ) {
        
        return;
        }
    if( inStartY >= MAXIGIN_GAME_NATIVE_H
        &&
        inEndY   >= MAXIGIN_GAME_NATIVE_H ) {
        
        return;
        }
    
    /* trim to be in-bounds of image */
    if( inStartX < 0 ) {
        inStartX = 0;
        }
    if( inStartX >= MAXIGIN_GAME_NATIVE_W ) {
        inStartX = MAXIGIN_GAME_NATIVE_W - 1;
        }
    if( inEndX < 0 ) {
        inEndX = 0;
        }
    if( inEndX >= MAXIGIN_GAME_NATIVE_W ) {
        inEndX = MAXIGIN_GAME_NATIVE_W - 1;
        }
    if( inStartY < 0 ) {
        inStartY = 0;
        }
    if( inStartY >= MAXIGIN_GAME_NATIVE_H ) {
        inStartY = MAXIGIN_GAME_NATIVE_H - 1;
        }
    if( inEndY < 0 ) {
        inEndY = 0;
        }
    if( inEndY >= MAXIGIN_GAME_NATIVE_H ) {
        inEndY = MAXIGIN_GAME_NATIVE_H - 1;
        }

    /* fix draw direction */
    if( inStartX > inEndX ) {
        temp     = inEndX;
        inEndX   = inStartX;
        inStartX = temp;
        }
    if( inStartY > inEndY ) {
        temp     = inEndY;
        inEndY   = inStartY;
        inStartY = temp;
        }

    rowHop         = MAXIGIN_GAME_NATIVE_W * 3;
    pixelStartByte = inStartY * rowHop + inStartX * 3;

    if( mx_additiveBlend ) {
        /* additive blend */
        
        for( y =  inStartY;
             y <= inEndY;
             y ++ ) {

            pixelStartByte = y * rowHop + inStartX * 3;
            
            for( x =  inStartX;
                 x <= inEndX;
                 x ++ ) {
                
                int  v;

                v = mx_gameImageBuffer[ pixelStartByte ] + lineScaledR;
                if( v > 255 ) {
                    v = 255;
                    }
                mx_gameImageBuffer[ pixelStartByte ] = (unsigned char)v;

                v = mx_gameImageBuffer[ pixelStartByte + 1 ] + lineScaledG;
                if( v > 255 ) {
                    v = 255;
                    }
                mx_gameImageBuffer[ pixelStartByte + 1 ] = (unsigned char)v;

                v = mx_gameImageBuffer[ pixelStartByte + 2 ] + lineScaledB;
                if( v > 255 ) {
                    v = 255;
                    }
                mx_gameImageBuffer[ pixelStartByte + 2 ] = (unsigned char)v; 

                /* next col */
                pixelStartByte += 3;
                }
            }
        }
    else {

        if( lineA == 255 ) {
            /* replace color, no blend */
            
            for( y =  inStartY;
                 y <= inEndY;
                 y ++ ) {

                pixelStartByte = y * rowHop + inStartX * 3;

                for( x =  inStartX;
                     x <= inEndX;
                     x ++ ) {

                    mx_gameImageBuffer[ pixelStartByte ++ ] =
                        mx_drawColor.comp.red;
                    
                    mx_gameImageBuffer[ pixelStartByte ++ ] =
                        mx_drawColor.comp.green;
                    
                    mx_gameImageBuffer[ pixelStartByte ++ ] =
                        mx_drawColor.comp.blue;
                    }
                }
            }
        else {
            /* weighted alpha belnd */
                    
            for( y =  inStartY;
                 y <= inEndY;
                 y ++ ) {

                pixelStartByte = y * rowHop + inStartX * 3;

                for( x =  inStartX;
                     x <= inEndX;
                     x ++ ) {
                                     
                    mx_gameImageBuffer[ pixelStartByte ] =
                        (unsigned char)( 
                            ( mx_gameImageBuffer[ pixelStartByte ]
                              * ( 255 - lineA )
                              +
                              linePreR )
                            /
                            255 );

                    mx_gameImageBuffer[ pixelStartByte + 1 ] =
                        (unsigned char)( 
                            ( mx_gameImageBuffer[ pixelStartByte + 1 ]
                              * ( 255 - lineA )
                              +
                              linePreG )
                            /
                            255 );
                
                    mx_gameImageBuffer[ pixelStartByte + 2 ] =
                        (unsigned char)( 
                            ( mx_gameImageBuffer[ pixelStartByte + 2 ]
                              * ( 255 - lineA )
                              +
                              linePreB )
                            /
                            255 );

                    /* next col */
                    pixelStartByte += 3;
                    }
                }
            }
        }   
    }



void maxigin_initGUI( MaxiginGUI *inGUI ) {

    inGUI->zeroOffsetX        = MAXIGIN_GAME_NATIVE_W / 2;
    inGUI->zeroOffsetY        = MAXIGIN_GAME_NATIVE_H / 2;
    inGUI->fade               = 255;
    inGUI->hot                = 0;
    inGUI->active             = 0;
    inGUI->forceHot           = 0;
    inGUI->mouseDown          = 0;
    inGUI->activeMouseOffsetX = 0;
    inGUI->activeMouseOffsetY = 0;
    inGUI->numDrawComponents  = 0;
    }



void maxigin_drawGUI( MaxiginGUI *inGUI ) {

    int            i;
    int            drawType;
    int            xO         =  inGUI->zeroOffsetX;
    int            yO         =  inGUI->zeroOffsetY;
    unsigned char  fade       =  inGUI->fade;
    
    for( i = 0;
         i < inGUI->numDrawComponents;
         i ++ ) {

        drawType = inGUI->drawComponents[i].drawType;
        
        maxigin_drawToggleAdditive( inGUI->drawComponents[i].additiveBlend );

        if( drawType == MX_GUI_DRAW_LINE
            ||
            drawType == MX_GUI_DRAW_RECT
            ||
            drawType == MX_GUI_FILL_RECT
            ||
            drawType == MX_GUI_DRAW_SPRITE
            ||
            drawType == MX_GUI_DRAW_SPRITE_SEQUENCE
            ||
            drawType == MX_GUI_DRAW_TEXT
            ||
            drawType == MX_GUI_DRAW_LANG_TEXT ) {

            maxigin_drawSetColor(
                inGUI->drawComponents[i].red,
                inGUI->drawComponents[i].green,
                inGUI->drawComponents[i].blue,
                (unsigned char)(
                    ( inGUI->drawComponents[i].alpha * fade ) / 255 ) );
            }

        switch( drawType ) {

            case MX_GUI_SUB_PANEL_START:
                xO  += inGUI->drawComponents[i].drawParams.panelStart.plusX;
                yO  += inGUI->drawComponents[i].drawParams.panelStart.plusY;
                fade = inGUI->drawComponents[i].drawParams.panelStart.newFade;
                break;
                
            case MX_GUI_SUB_PANEL_END:
                xO  += inGUI->drawComponents[i].drawParams.panelEnd.plusX;
                yO  += inGUI->drawComponents[i].drawParams.panelEnd.plusY;
                fade = inGUI->drawComponents[i].drawParams.panelEnd.oldFade;
                break;
                
            case MX_GUI_DRAW_LINE:
                maxigin_drawLine(
                    inGUI->drawComponents[i].drawParams.line.startX + xO,
                    inGUI->drawComponents[i].drawParams.line.startY + yO,
                    inGUI->drawComponents[i].drawParams.line.endX + xO,
                    inGUI->drawComponents[i].drawParams.line.endY + yO );
                break;
                
            case MX_GUI_DRAW_RECT:
                maxigin_drawRect(
                    inGUI->drawComponents[i].drawParams.rect.startX + xO,
                    inGUI->drawComponents[i].drawParams.rect.startY + yO,
                    inGUI->drawComponents[i].drawParams.rect.endX + xO,
                    inGUI->drawComponents[i].drawParams.rect.endY + yO );
                break;
                
            case MX_GUI_FILL_RECT:
                maxigin_drawFillRect(
                    inGUI->drawComponents[i].drawParams.rect.startX + xO,
                    inGUI->drawComponents[i].drawParams.rect.startY + yO,
                    inGUI->drawComponents[i].drawParams.rect.endX + xO,
                    inGUI->drawComponents[i].drawParams.rect.endY + yO );
                break;
                
            case MX_GUI_DRAW_SPRITE:
                maxigin_drawSprite(
                    inGUI->drawComponents[i].drawParams.sprite.spriteHandle,
                    inGUI->drawComponents[i].drawParams.sprite.centerX + xO,
                    inGUI->drawComponents[i].drawParams.sprite.centerY + yO );
                break;
            case MX_GUI_DRAW_SPRITE_SEQUENCE: {

                int  s;
                int  x   =  inGUI->drawComponents[i].
                                drawParams.spriteSequence.startCenterX + xO;
                int  y   =  inGUI->drawComponents[i].
                                drawParams.spriteSequence.startCenterY + yO;
                
                for( s = 0;
                     s < inGUI->drawComponents[i].
                         drawParams.spriteSequence.count;
                     s ++ ) {

                    maxigin_drawSprite(
                        inGUI->drawComponents[i].
                            drawParams.spriteSequence.spriteHandle,
                        x,
                        y );
                
                    x += inGUI->drawComponents[i].
                        drawParams.spriteSequence.offsetX;
                    y += inGUI->drawComponents[i].
                        drawParams.spriteSequence.offsetY;
                    }
                
                }
                break;
            case MX_GUI_DRAW_TEXT:
                maxigin_drawText(
                    inGUI->drawComponents[i].drawParams.text.fontHandle,
                    inGUI->drawComponents[i].drawParams.text.textString,
                    inGUI->drawComponents[i].drawParams.text.anchorX + xO,
                    inGUI->drawComponents[i].drawParams.text.anchorY + yO,
                    inGUI->drawComponents[i].drawParams.text.align );
                break;    
            case MX_GUI_DRAW_LANG_TEXT:
                maxigin_drawLangText(
                    inGUI->drawComponents[i].drawParams.langText.phraseKey,
                    inGUI->drawComponents[i].drawParams.langText.anchorX + xO,
                    inGUI->drawComponents[i].drawParams.langText.anchorY + yO,
                    inGUI->drawComponents[i].drawParams.langText.align );
                break;
            }
        }
    }



void maxigin_startGUI( MaxiginGUI *inGUI ) {
    inGUI->zeroOffsetX        = MAXIGIN_GAME_NATIVE_W / 2;
    inGUI->zeroOffsetY        = MAXIGIN_GAME_NATIVE_H / 2;
    inGUI->fade               = 255;
    inGUI->numDrawComponents = 0;
    }



void maxigin_endGUI( MaxiginGUI *inGUI ) {
    if( ! inGUI->mouseDown ) {

        if( mingin_isButtonDown( MAXIGIN_MOUSE_BUTTON ) ) {

            /* The button was pressed fresh this step, but NONE
               of our GUI components were hit by it.
               Mark it as pressed now, so none will react to it's pressed
               state by accident next step. */

            inGUI->mouseDown = 1;
            }
        }
    else {
        /* mouse marked as held down, has it released? */
        if( ! mingin_isButtonDown( MAXIGIN_MOUSE_BUTTON ) ) {

            inGUI->mouseDown = 0;

            /* endGUI called after all of our components have had a chance
               to update and notice that the mouse is no longer down.
               Any active component should have become non-active.
               However, if our GUI state is being loaded from a saved game
               state, this might not be the case (if a component was active
               when the game was saved). */
            
            inGUI->active = 0;
            }
        }
        
    }



static void mx_guiSetColor( MaxiginGUI    *inGUI,
                            int            inDrawComponentIndex,
                            char           inAdditiveBlend,
                            MaxiginColor  *inColor ) {

    int  i  =  inDrawComponentIndex;
    
    inGUI->drawComponents[i].additiveBlend = inAdditiveBlend;

    inGUI->drawComponents[i].red   = inColor->comp.red;
    inGUI->drawComponents[i].green = inColor->comp.green;
    inGUI->drawComponents[i].blue  = inColor->comp.blue;
    inGUI->drawComponents[i].alpha = inColor->comp.alpha;
    }



static void mx_guiAddLine( MaxiginGUI    *inGUI,
                           char           inAdditiveBlend,
                           MaxiginColor  *inColor,
                           int            inStartX,
                           int            inStartY,
                           int            inEndX,
                           int            inEndY ) {

    int  i  =  inGUI->numDrawComponents;

    if( i >= MAXIGIN_MAX_TOTAL_GUI_DRAW_COMPONENTS ) {
        mingin_log( "Error:  trying to add a line to a full "
                    "MaxiginGUI instance.\n" );
        return;
        }

    mx_guiSetColor( inGUI,
                    i,
                    inAdditiveBlend,
                    inColor );

    inGUI->drawComponents[i].drawType = MX_GUI_DRAW_LINE;
    
    inGUI->drawComponents[i].drawParams.line.startX = inStartX;
    inGUI->drawComponents[i].drawParams.line.startY = inStartY;
    inGUI->drawComponents[i].drawParams.line.endX   = inEndX;
    inGUI->drawComponents[i].drawParams.line.endY   = inEndY;

    inGUI->numDrawComponents ++;
    }



static void mx_guiAddRect( MaxiginGUI    *inGUI,
                           char           inAdditiveBlend,
                           MaxiginColor  *inColor,
                           int            inStartX,
                           int            inStartY,
                           int            inEndX,
                           int            inEndY,
                           int            inDrawType ) {

    int  i  =  inGUI->numDrawComponents;

    if( i >= MAXIGIN_MAX_TOTAL_GUI_DRAW_COMPONENTS ) {
        mingin_log( "Error:  trying to add a rectangle to a full "
                    "MaxiginGUI instance.\n" );
        return;
        }

    mx_guiSetColor( inGUI,
                    i,
                    inAdditiveBlend,
                    inColor );

    inGUI->drawComponents[i].drawType = inDrawType;
    
    inGUI->drawComponents[i].drawParams.rect.startX = inStartX;
    inGUI->drawComponents[i].drawParams.rect.startY = inStartY;
    inGUI->drawComponents[i].drawParams.rect.endX   = inEndX;
    inGUI->drawComponents[i].drawParams.rect.endY   = inEndY;

    inGUI->numDrawComponents ++;
    }


static void mx_guiAddDrawRect( MaxiginGUI    *inGUI,
                               char           inAdditiveBlend,
                               MaxiginColor  *inColor,
                               int            inStartX,
                               int            inStartY,
                               int            inEndX,
                               int            inEndY ) {

    mx_guiAddRect( inGUI,
                   inAdditiveBlend,
                   inColor,
                   inStartX,
                   inStartY,
                   inEndX,
                   inEndY,
                   MX_GUI_DRAW_RECT );
    }



static void mx_guiAddFillRect( MaxiginGUI    *inGUI,
                               char           inAdditiveBlend,
                               MaxiginColor  *inColor,
                               int            inStartX,
                               int            inStartY,
                               int            inEndX,
                               int            inEndY ) {
    
    mx_guiAddRect( inGUI,
                   inAdditiveBlend,
                   inColor,
                   inStartX,
                   inStartY,
                   inEndX,
                   inEndY,
                   MX_GUI_FILL_RECT );
    }



static void mx_guiAddSprite( MaxiginGUI    *inGUI,
                             char           inAdditiveBlend,
                             unsigned char  inAlpha,
                             int            inSpriteHandle,
                             int            inCenterX,
                             int            inCenterY ) {

    int           i  =  inGUI->numDrawComponents;
    MaxiginColor  c;
    
    if( i >= MAXIGIN_MAX_TOTAL_GUI_DRAW_COMPONENTS ) {
        mingin_log( "Error:  trying to add a sprite to a full "
                    "MaxiginGUI instance.\n" );
        return;
        }

    c.val[0] = 255;
    c.val[1] = 255;
    c.val[2] = 255;
    c.val[3] = inAlpha;
    
    mx_guiSetColor( inGUI,
                    i,
                    inAdditiveBlend,
                    &c );

    inGUI->drawComponents[i].drawType = MX_GUI_DRAW_SPRITE;
    
    inGUI->drawComponents[i].drawParams.sprite.spriteHandle = inSpriteHandle;
    inGUI->drawComponents[i].drawParams.sprite.centerX      = inCenterX;
    inGUI->drawComponents[i].drawParams.sprite.centerY      = inCenterY;

    inGUI->numDrawComponents ++;
    }



static void mx_guiAddSpriteSequence( MaxiginGUI    *inGUI,
                                     char           inAdditiveBlend,
                                     unsigned char  inAlpha,
                                     int            inSpriteHandle,
                                     int            inStartCenterX,
                                     int            inStartCenterY,
                                     int            inOffsetX,
                                     int            inOffsetY,
                                     int            inCount ) {

    int           i  =  inGUI->numDrawComponents;
    MaxiginColor  c;
    
    if( i >= MAXIGIN_MAX_TOTAL_GUI_DRAW_COMPONENTS ) {
        mingin_log( "Error:  trying to add a sprite sequence to a full "
                    "MaxiginGUI instance.\n" );
        return;
        }

    c.val[0] = 255;
    c.val[1] = 255;
    c.val[2] = 255;
    c.val[3] = inAlpha;
    
    mx_guiSetColor( inGUI,
                    i,
                    inAdditiveBlend,
                    &c );

    inGUI->drawComponents[i].drawType = MX_GUI_DRAW_SPRITE_SEQUENCE;
    
    inGUI->drawComponents[i].drawParams.spriteSequence.spriteHandle
        = inSpriteHandle;
    
    inGUI->drawComponents[i].drawParams.spriteSequence.startCenterX
        = inStartCenterX;
    
    inGUI->drawComponents[i].drawParams.spriteSequence.startCenterY
        = inStartCenterY;

    inGUI->drawComponents[i].drawParams.spriteSequence.offsetX
        = inOffsetX;
    
    inGUI->drawComponents[i].drawParams.spriteSequence.offsetY
        = inOffsetY;

    inGUI->drawComponents[i].drawParams.spriteSequence.count
        = inCount;

    inGUI->numDrawComponents ++;
    }



static void mx_makeColorGray( MaxiginColor   *inC,
                              unsigned char   inGrayVal ) {

    inC->val[0] = inGrayVal;
    inC->val[1] = inGrayVal;
    inC->val[2] = inGrayVal;
    }



static void mx_guiAddText( MaxiginGUI    *inGUI,
                           MaxiginColor  *inC,
                           int            inFontHandle,
                           char          *inString,
                           int            inAnchorX,
                           int            inAnchorY,
                           MaxiginAlign   inAlign ) {
    
    int  i  =  inGUI->numDrawComponents;


    if( i >= MAXIGIN_MAX_TOTAL_GUI_DRAW_COMPONENTS ) {
        mingin_log( "Error:  trying to add text to a full "
                    "MaxiginGUI instance.\n" );
        return;
        }
    
    mx_guiSetColor( inGUI,
                    i,
                    0,
                    inC );

    inGUI->drawComponents[i].drawType = MX_GUI_DRAW_TEXT;
    
    inGUI->drawComponents[i].drawParams.text.fontHandle = inFontHandle;
    inGUI->drawComponents[i].drawParams.text.textString = inString;
    inGUI->drawComponents[i].drawParams.text.anchorX    = inAnchorX;
    inGUI->drawComponents[i].drawParams.text.anchorY    = inAnchorY;
    inGUI->drawComponents[i].drawParams.text.align      = inAlign;
    

    inGUI->numDrawComponents ++;
    }



static void mx_guiAddLangText( MaxiginGUI    *inGUI,
                               MaxiginColor  *inC,
                               int            inPhraseKey,
                               int            inAnchorX,
                               int            inAnchorY,
                               MaxiginAlign   inAlign ) {
    
    int  i  =  inGUI->numDrawComponents;


    if( i >= MAXIGIN_MAX_TOTAL_GUI_DRAW_COMPONENTS ) {
        mingin_log( "Error:  trying to add language text to a full "
                    "MaxiginGUI instance.\n" );
        return;
        }
    
    mx_guiSetColor( inGUI,
                    i,
                    0,
                    inC );

    inGUI->drawComponents[i].drawType = MX_GUI_DRAW_LANG_TEXT;
    
    inGUI->drawComponents[i].drawParams.langText.phraseKey  = inPhraseKey;
    inGUI->drawComponents[i].drawParams.langText.anchorX    = inAnchorX;
    inGUI->drawComponents[i].drawParams.langText.anchorY    = inAnchorY;
    inGUI->drawComponents[i].drawParams.langText.align      = inAlign;
    

    inGUI->numDrawComponents ++;
    }



static void mx_getSliderThumbRadius( int   inThumbWidth,
                                     int  *outLeftRadius,
                                     int  *outRightRadius ) {
    if( mx_sliderSpritesSet ) {
        
        int  thumbHandle  =  mx_sliderSprites.thumb[1];

        *outLeftRadius  = mx_sprites[ thumbHandle ].leftVisibleRadius;
        *outRightRadius = mx_sprites[ thumbHandle ].rightVisibleRadius;
        }
    else {
        *outRightRadius = inThumbWidth / 2;
        *outLeftRadius  = inThumbWidth / 2;
        }
    }



char maxigin_guiSlider( MaxiginGUI  *inGUI,
                        int         *inCurrentValue,
                        int          inMinValue,
                        int          inMaxValue,
                        int          inStartX,
                        int          inEndX,
                        int          inY,
                        int          inBarHeight,
                        int          inThumbHeight,
                        int          inThumbWidth,
                        int          inLoopStart,
                        int          inLoopEnd ) {

    MaxiginColor  c;
    int           thumbPixelCenter;
    int           v                       =  *inCurrentValue;
    int           fullRange               =   inMaxValue - inMinValue;
    int           tenPercent              =   fullRange / 10;
    int           thumbLeftR;
    int           thumbRightR;
    int           centerX;
    int           staticBarI              =   0;
    
    if( tenPercent < 1 ) {
        tenPercent = 1;
        }

    centerX = ( inStartX + inEndX ) / 2;

    if( mx_sliderSpritesSet
        &&
        mx_sliderSprites.numFullBars > 0 ) {

        /* find smallest available bar that fits requested span
           and center it on requested span */

        int  i;
        int  w             =  inEndX - inStartX;
        int  smallestBarW  =  30000;
        int  smallestI     =  -1;
        int  largestBarW   =   0;
        int  largestBarI   =  -1;
        
        for( i = 0;
             i < mx_sliderSprites.numFullBars;
             i ++ ) {

            int  barW  =
                   mx_sprites[ mx_sliderSprites.fullBars[i] ].rightVisibleRadius
                   +
                   mx_sprites[ mx_sliderSprites.fullBars[i] ].leftVisibleRadius;

            if( barW >= w
                &&
                barW < smallestBarW ) {

                smallestBarW = barW;
                smallestI    = i;
                }

            if( barW > largestBarW ) {
                largestBarW = barW;
                largestBarI = i;
                }
            }

        if( smallestI == -1 ) {
            /* no bar big enough */
            
            /* just pick largest bar in this case */
            smallestI    = largestBarI;
            }

        staticBarI = smallestI;
        i          = smallestI;

        inStartX =
            centerX -
            mx_sprites[ mx_sliderSprites.fullBars[i] ].leftVisibleRadius;
        
        inEndX =
            centerX +
            mx_sprites[ mx_sliderSprites.fullBars[i] ].rightVisibleRadius;
        }
    
    
    c.comp.red   = 255;
    c.comp.green = 255;
    c.comp.blue  = 255;
    c.comp.alpha = 255;

    if( inMaxValue == inMinValue ) {
        /* avoid divide by 0 if range zero */
        thumbPixelCenter = inStartX + ( inEndX - inStartX ) / 2;
        }
    else {
        thumbPixelCenter =
            ( ( v - inMinValue ) *
              ( inEndX - inStartX ) )
            / ( inMaxValue - inMinValue )
            + inStartX;
        }
    
    mx_getSliderThumbRadius( inThumbWidth,
                             &thumbLeftR,
                             &thumbRightR );

    if( inGUI->active == inCurrentValue ) {
        /* previously manipulated with mouse */

        if( ! mingin_isButtonDown( MAXIGIN_MOUSE_BUTTON ) ) {

            inGUI->active = 0;
            }  
        }
    

    if( inGUI->active == 0 ) {
        /* no other component active */

        char avail;
        int  x       =  0;
        int  y       =  0;
            
        avail = maxigin_getPointerLocation( &x,
                                            &y );

        x -= inGUI->zeroOffsetX;
        y -= inGUI->zeroOffsetY;

        if( avail ) {
            char  over  =  0;

            if( y >= inY - inThumbHeight / 2
                &&
                y <= inY + inThumbHeight / 2 ) {
                
                if( x >= inStartX
                    &&
                    x <= inEndX ) {

                    over = 1;
                    }
                else {
                    /* mouse is not over horizontal extent of bar
                       check if mouse over thumb, which might stick
                       off the end of bar */
                    if( x >= thumbPixelCenter - thumbLeftR
                        &&
                        x <= thumbPixelCenter + thumbRightR ) {
                        
                        over = 1;
                        }
                    }
                }

            if( over ) {
                
                /* mouse over slider */

                if( ! inGUI->mouseDown ) {
                    /* mouse hovering, unpressed */
                    
                    inGUI->hot = inCurrentValue;
                    }
                }
            else if( inGUI->hot == inCurrentValue ) {
                /* mouse was over slider, but has moved out */
                inGUI->hot = 0;
                }
            }

        if( inGUI->hot == inCurrentValue ) {
            /* mouse over slider */
            if( ! inGUI->mouseDown
                &&
                mingin_isButtonDown( MAXIGIN_MOUSE_BUTTON ) ) {
                
                /* mouse newly pressed on slider */
                
                inGUI->active    = inCurrentValue;
                inGUI->mouseDown = 1;

                /* is mouse over thumb? */

                if( x <= thumbPixelCenter + thumbRightR
                    &&
                    /* extra bit seems to help on left side */
                    x >= thumbPixelCenter - thumbLeftR - 1 ) {

                    inGUI->activeMouseOffsetX = x - thumbPixelCenter;
                    }
                else {
                    /* thumb should jump to click position */
                    inGUI->activeMouseOffsetX = 0;
                    }

                inGUI->activeMouseOffsetY = 0;
                }
            }
        }
    

    if( inGUI->active == inCurrentValue ) {
        /* mouse controlling slider */

        char avail;
        int  x       =  0;
        int  y       =  0;
            
        avail = maxigin_getPointerLocation( &x,
                                            &y );

        x -= inGUI->zeroOffsetX;
        y -= inGUI->zeroOffsetY;

        if( avail ) {

            x -= inGUI->activeMouseOffsetX;
            y -= inGUI->activeMouseOffsetY;

            thumbPixelCenter = x;
            
            if( x < inStartX ) {
                v = inMinValue;
                thumbPixelCenter = inStartX;
                }
            else if( x > inEndX ) {
                v = inMaxValue;
                thumbPixelCenter = inEndX;
                }
            else {
                /* in between min and max */

                if( ( inEndX - inStartX )
                    <=
                    2 * ( inMaxValue - inMinValue ) ) {
                    
                    /* lots of values per pixel */
                    v = ( x - inStartX ) * ( inMaxValue - inMinValue )
                        /
                        ( inEndX - inStartX )
                        + inMinValue;

                    /* tweak v so that when mouse released, slider
                       doesn't jump weirdly */
                    v += 1;
                    }
                else {
                    /* not very many values per pixel of slider */

                    /* snap to closest value */

                    int  numBins       =  inMaxValue - inMinValue;
                    int  binSize       =  ( inEndX - inStartX ) / numBins;
                    int  startBinSize  =  binSize /  2;
                    int  xOffset       =  x - inStartX;

                    v = ( xOffset + startBinSize ) / binSize
                        + inMinValue;
                    }
                

                if( v > inMaxValue ) {
                    v = inMaxValue;
                    }
                else if( v < inMinValue ) {
                    v = inMinValue;
                    }
                }
            } 
        }
    
    

    if( inGUI->forceHot == inCurrentValue ) {

        /* we're in force moving mode, which means the game has this slider
           active or selected, currently */
        
        /* listen to controller sticks, arrow keys, etc */

        if( mx_isActionFreshPressed( MAXIGIN_SLIDER_DECREASE ) ) {

            v -= tenPercent;
            }
        else if( mx_isActionFreshPressed( MAXIGIN_SLIDER_INCREASE ) ) {

            v += tenPercent;
            }
        else {

            /* move slider with sticks, potentially  */

            /* leaving these uninitialized generates
               a warning in some compilers */
            int  pos    =  0;
            int  lower  =  0;
            int  upper  =  0;
            
            if( mingin_getStickPosition( MAXIGIN_STICK_SLIDER,
                                         &pos,
                                         &lower,
                                         &upper ) ) {
                /* stick available */

                int  range           =  ( upper - lower );
                int  half            =  range / 2;
                int  mid             =  half + lower;
                int  dead            =  range / 10;
                int  stepsPerSecond  =  mingin_getStepsPerSecond();
                int  jump            =  0;


                if( dead == 0 ) {
                    dead = 1;
                    }
                
                /* baseline:
                   on a 0-100 slider at 60 fps, we should
                   move 1 step per frame if stick partway pressed
                   and 2 steps per frame if stick all the way pressed.

                   For longer sliders, we should move faster.

                   On platforms with slower frame rates, we should move
                   faster.
                */
                
                if( pos > mid + dead ) {

                    jump = 1;

                    if( pos > upper - dead ) {
                        jump = 2;
                        }
                    }
                else if( pos < mid - dead ) {

                    jump = -1;

                    if( pos < lower + dead ) {
                        jump = -2;
                        }
                    }

                if( stepsPerSecond < 60 ) {
                    /* bigger jumps if fps lower */
                    jump = ( jump * 60 ) / stepsPerSecond;
                    }
                if( fullRange > 100 ) {
                    jump = ( jump * fullRange ) / 100;
                    }
                
                v += jump;
                }
            }
        if( v < inMinValue ) {
            v = inMinValue;
            }
        if( v > inMaxValue ) {
            v = inMaxValue;
            }
        }

    
    *inCurrentValue = v;

    if( ( inEndX - inStartX )
        >
        2 * ( inMaxValue - inMinValue )
        ||
        inGUI->forceHot == inCurrentValue ) {

        /* bar has way more pixels than legal values
           thumb should snap to legal values */

        /* OR
           We're in force-hot mode, so slider thumb should insta-update
           to changing value */
        
        thumbPixelCenter =
            ( ( v - inMinValue ) *
              ( inEndX - inStartX ) )
            / ( inMaxValue - inMinValue )
            + inStartX;
        }
    /* else bar has enough resolution, thumb should move
       smoothly with mouse and then snap to actual value when dropped */
    


    /* now draw slider */

    
    if( mx_sliderSpritesSet ) {
        /* use sprites  */

        int  thumbHandle;


        if( mx_sliderSprites.numFullBars == 0 ) {
            /* dynamically-sized bar */

                    
            int  leftEndHandle;
            int  rightEndHandle;
        
            if( v > inMinValue ) {
                leftEndHandle = mx_sliderSprites.left[1];
                }
            else {
                /* completely empty, show empty left end */
                leftEndHandle = mx_sliderSprites.left[0];
                }

        
            mx_guiAddSprite( inGUI,
                             0,
                             255,
                             leftEndHandle,
                             inStartX,
                             inY );

            if( thumbPixelCenter > inStartX ) {
                /* full bar to left of thumb */

                int  consumedWidth   =  0;
                int  barSprite       =  mx_sliderSprites.bar[1];
                int  barSpriteLeftR  =
                         mx_sprites[ barSprite ].leftVisibleRadius;
            
                int  barSpriteW      =  barSpriteLeftR +
                         mx_sprites[ barSprite ].rightVisibleRadius;
            
                int  numBars         =
                         ( thumbPixelCenter - inStartX ) / barSpriteW;

            
                if( numBars > 0 ) {
                    consumedWidth = numBars * barSpriteW;
                
                    mx_guiAddSpriteSequence( inGUI,
                                             0,
                                             255,
                                             mx_sliderSprites.bar[1],
                                             inStartX + barSpriteLeftR,
                                             inY,
                                             barSpriteW,
                                             0,
                                             numBars );
                    }

                if( consumedWidth < ( thumbPixelCenter - inStartX ) ) {

                    /* fill rest with slivers */
                    mx_guiAddSpriteSequence( inGUI,
                                             0,
                                             255,
                                             mx_sliderSprites.sliver[1],
                                             inStartX + consumedWidth,
                                             inY,
                                             1,
                                             0,
                                             thumbPixelCenter - inStartX
                                             - consumedWidth );
                    }
                }

            if( thumbPixelCenter < inEndX ) {
                /* empty bar to right of thumb */
            
                int  consumedWidth   =  0;
                int  barSprite       =  mx_sliderSprites.bar[0];
                int  barSpriteLeftR  =
                         mx_sprites[ barSprite ].leftVisibleRadius;
            
                int  barSpriteW      =  barSpriteLeftR +
                    mx_sprites[ barSprite ].rightVisibleRadius;
            
                int  numBars         =
                        ( inEndX - thumbPixelCenter ) / barSpriteW;

            
                if( numBars > 0 ) {
                    consumedWidth = numBars * barSpriteW;
                
                    mx_guiAddSpriteSequence( inGUI,
                                             0,
                                             255,
                                             mx_sliderSprites.bar[0],
                                             thumbPixelCenter + barSpriteLeftR,
                                             inY,
                                             barSpriteW,
                                             0,
                                             numBars );
                    }
            
                if( consumedWidth < ( inEndX - thumbPixelCenter ) ) {

                    /* fill rest with slivers */
                    mx_guiAddSpriteSequence( inGUI,
                                             0,
                                             255,
                                             mx_sliderSprites.sliver[0],
                                             thumbPixelCenter + consumedWidth,
                                             inY,
                                             1,
                                             0,
                                             inEndX - thumbPixelCenter
                                             - consumedWidth );
                    }
                }
        

            if( v < inMaxValue ) {
                rightEndHandle = mx_sliderSprites.right[0];
                }
            else {
                /* completely fully, show full right end */
                rightEndHandle = mx_sliderSprites.right[1];
                }

        
            mx_guiAddSprite( inGUI,
                             0,
                             255,
                             rightEndHandle,
                             inEndX,
                             inY );
            }
        else {
            /* statically sized bar */

            int  barHandle  =
                mx_sliderSprites.fullBars[ staticBarI ];

            mx_guiAddSprite( inGUI,
                             0,
                             255,
                             barHandle,
                             centerX,
                             inY );
            }

        

        if( inLoopStart >= inMinValue ) {

            int loopPixCenter =
                ( ( inLoopStart - inMinValue ) *
                  ( inEndX - inStartX ) )
                / ( inMaxValue - inMinValue )
                + inStartX;

            mx_guiAddSprite( inGUI,
                             0,
                             255,
                             mx_sliderSprites.loop[0],
                             loopPixCenter,
                             inY );
            }

        if( inLoopEnd >= inMinValue ) {

            int loopPixCenter =
                ( ( inLoopEnd - inMinValue ) *
                  ( inEndX - inStartX ) )
                / ( inMaxValue - inMinValue )
                + inStartX;

            mx_guiAddSprite( inGUI,
                             0,
                             255,
                             mx_sliderSprites.loop[1],
                             loopPixCenter,
                             inY );
            }
        

        /* thumb drawn the same for both static and dynamic bars */

        if( inGUI->active   == inCurrentValue
            ||
            inGUI->forceHot == inCurrentValue ) {
            
            thumbHandle = mx_sliderSprites.thumb[2];
            }
        else if( inGUI->hot == inCurrentValue ) {
            thumbHandle = mx_sliderSprites.thumb[1];
            }
        else {
            thumbHandle = mx_sliderSprites.thumb[0];
            }

        mx_guiAddSprite( inGUI,
                         0,
                         255,
                         thumbHandle,
                         thumbPixelCenter,
                         inY );
        }
    else {
        /* no sprites set, draw directly with geometry  */


        /* bar */
        mx_makeColorGray( &c,
                          128 );
    
        mx_guiAddFillRect( inGUI,
                           0,
                           &c,
                           inStartX,
                           inY - inBarHeight / 2,
                           inEndX,
                           inY + inBarHeight / 2 );

        mx_makeColorGray( &c,
                          255 );
    
        mx_guiAddDrawRect( inGUI,
                           0,
                           &c,
                           inStartX,
                           inY - inBarHeight / 2,
                           inEndX,
                           inY + inBarHeight / 2 );

        
        if( inLoopStart >= inMinValue ) {

            int loopPixCenter =
                ( ( inLoopStart - inMinValue ) *
                  ( inEndX - inStartX ) )
                / ( inMaxValue - inMinValue )
                + inStartX;

            c.comp.red = 0;
            c.comp.green = 255;
            c.comp.blue = 0;
            c.comp.alpha = 255;

            mx_guiAddLine( inGUI,
                           0,
                           &c,
                           loopPixCenter,
                           inY - inThumbHeight,
                           loopPixCenter,
                           inY + inThumbHeight );
            }

        if( inLoopEnd >= inMinValue ) {

            int loopPixCenter =
                ( ( inLoopEnd - inMinValue ) *
                  ( inEndX - inStartX ) )
                / ( inMaxValue - inMinValue )
                + inStartX;

            c.comp.red = 255;
            c.comp.green = 0;
            c.comp.blue = 0;
            c.comp.alpha = 255;

            mx_guiAddLine( inGUI,
                           0,
                           &c,
                           loopPixCenter,
                           inY - inThumbHeight,
                           loopPixCenter,
                           inY + inThumbHeight );
            }

        /* thumb */


        /* shadow */
        mx_makeColorGray( &c,
                          64 );

        c.comp.alpha = 128;
    
        mx_guiAddFillRect( inGUI,
                           0,
                           &c,
                           thumbPixelCenter - inThumbWidth / 2 - 2,
                           inY - inBarHeight / 2,
                           thumbPixelCenter + inThumbWidth / 2 + 2,
                           inY + inBarHeight / 2 );

        c.comp.alpha = 255;
    
        if( inGUI->active   == inCurrentValue
            ||
            inGUI->forceHot == inCurrentValue ) {
            
            /* darker when moving */
            mx_makeColorGray( &c,
                              64 );
            }
        else if( inGUI->hot == inCurrentValue ) {
            /* brighter when hot */
            mx_makeColorGray( &c,
                              192 );
            }
        else {        
            mx_makeColorGray( &c,
                              128 );
            }
    
        mx_guiAddFillRect( inGUI,
                           0,
                           &c,
                           thumbPixelCenter - inThumbWidth / 2,
                           inY - inThumbHeight / 2,
                           thumbPixelCenter + inThumbWidth / 2,
                           inY + inThumbHeight / 2 );

        mx_makeColorGray( &c,
                          255 );
    
        mx_guiAddDrawRect( inGUI,
                           0,
                           &c,
                           thumbPixelCenter - inThumbWidth / 2,
                           inY - inThumbHeight / 2,
                           thumbPixelCenter + inThumbWidth / 2,
                           inY + inThumbHeight / 2 );



        }
    

    /* return 1 if slider is active */
    return ( inGUI->active == inCurrentValue );
    }



int maxigin_guiStartPanel( MaxiginGUI    *inGUI,
                           int            inCenterX,
                           int            inCenterY,
                           int            inWidth,
                           int            inHeight,
                           unsigned char  inFade ) {

    int           i  =  inGUI->numDrawComponents;

    if( i >= MAXIGIN_MAX_TOTAL_GUI_DRAW_COMPONENTS ) {
        mingin_log( "Error:  trying to add a panel to a full "
                    "MaxiginGUI instance.\n" );
        return -1;
        }
    
    inGUI->zeroOffsetX += inCenterX;
    inGUI->zeroOffsetY += inCenterY;

    inGUI->drawComponents[i].drawType = MX_GUI_SUB_PANEL_START;
    
    inGUI->drawComponents[i].drawParams.panelStart.plusX = inCenterX;
    inGUI->drawComponents[i].drawParams.panelStart.plusY = inCenterY;

    inGUI->drawComponents[i].drawParams.panelStart.oldFade = inGUI->fade;

    inGUI->drawComponents[i].additiveBlend = 0;
        
    /* compound the fades,
       so fading subpanels in fading panels get doubly faded */
    inGUI->fade = (unsigned char)( ( inGUI->fade * inFade ) / 255 );

    inGUI->drawComponents[i].drawParams.panelStart.newFade = inGUI->fade;
    
    
    inGUI->numDrawComponents ++;


    if( mx_panelSpritesSet ) {

        if( mx_panelSprites.numFullPanels > 0 ) {
            /* statically-sized panels */

            int  smallestP  =  -1;
            int  smallestW  =  30000;
            
            int  largestP   =  -1;
            int  largestW   =   0;
            int  p;
            
            for( p = 0;
                 p < mx_panelSprites.numFullPanels;
                 p ++ ) {

                MaxiginSprite  *s  =
                    &( mx_sprites[ mx_panelSprites.fullPanels[p] ] );
                int             w  =  s->leftVisibleRadius +
                                      s->rightVisibleRadius;
                int             h  =  s->upperVisibleRadius +
                                      s->lowerVisibleRadius;

                if( w >= inWidth
                    &&
                    w < smallestW
                    &&
                    h >= inHeight ) {
                    smallestP = p;
                    smallestW = w;
                    }
                
                if( w > largestW ) {
                    largestP = p;
                    largestW = w;
                    }
                }

            if( smallestP == -1 ) {
                /* found no panel that was big enough
                   use largest one instead */
                smallestP = largestP;
                }

            if( smallestP != -1 ) {
                
                mx_guiAddSprite( inGUI,
                                 0,
                                 255,
                                 mx_panelSprites.fullPanels[ smallestP ],
                                 0,
                                 0 );
                }
            }
        else {
            /* dynamically-sized panels */

            int             fill          =  mx_panelSprites.fill;
            MaxiginSprite  *fillS         =  &( mx_sprites[ fill ] );
            int             fillW         =  fillS->w;
            int             fillH         =  fillS->h;
            int             numFillRows;
            int             numFillCols;
            int             totalFillW;
            int             totalFillH;
            int             fillStartX;
            int             fillStartY;
            int             r;
        
            numFillCols = inWidth / fillW;

            if( numFillCols * fillW < inWidth ) {
                /* round up */
                numFillCols ++;
                }
        
            numFillRows = inHeight / fillH;

            if( numFillRows * fillH < inHeight ) {
                /* round up */
                numFillRows ++;
                }

            /* add extra rows/columns for edges, which might have transparent
               pixels and not "fill" in the desired area completely
               We want to guarantee that opaque fill of panel is at least as
               big as the requested size */
            numFillCols += 2;
            numFillRows += 2;

            totalFillW = numFillCols * fillW;
            totalFillH = numFillRows * fillH;

            fillStartX = ( - totalFillW / 2 ) + fillW / 2;
            fillStartY = ( - totalFillH / 2 ) + fillH / 2;

            for( r = 0;
                 r < numFillRows;
                 r ++ ) {

                int  rowStartY  =  fillStartY + r * fillH;
            
                if( r == 0 ) {
                    /* tl corner */
                    mx_guiAddSprite( inGUI,
                                     0,
                                     255,
                                     mx_panelSprites.corners[0],
                                     fillStartX,
                                     rowStartY );
                    }
                else if( r == numFillRows - 1 ) {
                    /* bl corner */
                    mx_guiAddSprite( inGUI,
                                     0,
                                     255,
                                     mx_panelSprites.corners[2],
                                     fillStartX,
                                     rowStartY );
                    }
                else {
                    /* left edge */
                    mx_guiAddSprite( inGUI,
                                     0,
                                     255,
                                     mx_panelSprites.sides[0],
                                     fillStartX,
                                     rowStartY );
                    }
            
                if( r == 0 ) {
                    /* fill with top edge */

                    mx_guiAddSpriteSequence( inGUI,
                                             0,
                                             255,
                                             mx_panelSprites.sides[2],
                                             fillStartX + fillW,
                                             fillStartY + r * fillH,
                                             fillW,
                                             0,
                                             numFillCols - 2 );
                    }
                else if( r == numFillRows - 1 ) {
                    /* fill with bottom edge */

                    mx_guiAddSpriteSequence( inGUI,
                                             0,
                                             255,
                                             mx_panelSprites.sides[3],
                                             fillStartX + fillW,
                                             fillStartY + r * fillH,
                                             fillW,
                                             0,
                                             numFillCols - 2 );
                    }
                else {
                    /* fill with fill */
            
                    mx_guiAddSpriteSequence( inGUI,
                                             0,
                                             255,
                                             fill,
                                             fillStartX + fillW,
                                             fillStartY + r * fillH,
                                             fillW,
                                             0,
                                             numFillCols - 2 );
                    }


                if( r == 0 ) {
                    /* tr corner */
                    mx_guiAddSprite( inGUI,
                                     0,
                                     255,
                                     mx_panelSprites.corners[1],
                                     fillStartX + fillW * ( numFillCols - 1 ),
                                     rowStartY );
                    }
                else if( r == numFillRows - 1 ) {
                    /* bl corner */
                    mx_guiAddSprite( inGUI,
                                     0,
                                     255,
                                     mx_panelSprites.corners[3],
                                     fillStartX + fillW * ( numFillCols - 1 ),
                                     rowStartY );
                    }
                else {
                    /* left edge */
                    mx_guiAddSprite( inGUI,
                                     0,
                                     255,
                                     mx_panelSprites.sides[1],
                                     fillStartX + fillW * ( numFillCols - 1 ),
                                     rowStartY );
                    }
                }
            }
        }
    else {
        
        MaxiginColor  c;
        
        /* no sprites, draw with rectangles */

        /* shadow */
        mx_makeColorGray( &c,
                          0 );

        c.comp.alpha = 64;
    
        mx_guiAddFillRect( inGUI,
                           0,
                           &c,
                           -inWidth  / 2 - 2,
                           -inHeight / 2 + 2,
                           inWidth   / 2 - 2 - 1,
                           inHeight  / 2 + 2 - 1 );

    
        mx_makeColorGray( &c,
                          64 );

        c.comp.alpha = 255;
    
        mx_guiAddFillRect( inGUI,
                           0,
                           &c,
                           -inWidth  / 2,
                           -inHeight / 2,
                           inWidth   / 2 - 1,
                           inHeight  / 2 - 1 );

        mx_makeColorGray( &c,
                          128 );

        c.comp.alpha = 255;
    
        mx_guiAddDrawRect( inGUI,
                           0,
                           &c,
                           -inWidth  / 2,
                           -inHeight / 2,
                           inWidth   / 2 - 1,
                           inHeight  / 2 - 1 );
        }
    

    return i;
    }



void maxigin_guiEndPanel( MaxiginGUI  *inGUI,
                          int          inPanelHandle ) {

    int            i    =  inPanelHandle;
    int            cX;
    int            cY;
    unsigned char  oldFade;
    
    if( i < 0 ) {
        return;
        }

    if( inGUI->drawComponents[i].drawType != MX_GUI_SUB_PANEL_START ) {
        mingin_log( "Error:  panel handle mismatch in "
                    "MaxiginGUI instance.\n" );
        return;
        }

    /* undo the offset setup when our panel was created */
    cX      = inGUI->drawComponents[i].drawParams.panelStart.plusX;
    cY      = inGUI->drawComponents[i].drawParams.panelStart.plusY;
    oldFade = inGUI->drawComponents[i].drawParams.panelStart.oldFade;
        
    inGUI->zeroOffsetX -= cX;
    inGUI->zeroOffsetY -= cY;
    inGUI->fade = oldFade;
    
    /* add a draw component that undoes the offset in our draw sequence */
    i  =  inGUI->numDrawComponents;

    if( i >= MAXIGIN_MAX_TOTAL_GUI_DRAW_COMPONENTS ) {
        mingin_log( "Error:  trying to end a panel in a full "
                    "MaxiginGUI instance.\n" );
        return;
        }

    inGUI->drawComponents[i].drawType = MX_GUI_SUB_PANEL_END;
    
    inGUI->drawComponents[i].drawParams.panelEnd.plusX   = -cX;
    inGUI->drawComponents[i].drawParams.panelEnd.plusY   = -cY;
    inGUI->drawComponents[i].drawParams.panelEnd.oldFade = oldFade;

    inGUI->drawComponents[i].additiveBlend = 0;

    inGUI->numDrawComponents ++;
    }



void maxigin_guiLabel( MaxiginGUI  *inGUI,
                       int           inPhraseKey,
                       int           inLocationX,
                       int           inLocationY,
                       MaxiginAlign  inAlign ) {
    
    MaxiginColor  c;

    mx_makeColorGray( &c,
                      255 );
    c.comp.alpha = 255;
    
    mx_guiAddLangText( inGUI,
                       &c,
                       inPhraseKey,
                       inLocationX,
                       inLocationY,
                       inAlign );
    }



void maxigin_guiCheckbox( MaxiginGUI  *inGUI,
                          char        *inChecked,
                          int          inLocationX,
                          int          inLocationY,
                          int          inRadius ) {

    MaxiginColor   c;
    int            r          =   inRadius;
    int            rLeft      =  -inRadius;
    int            rRight     =   inRadius;
    int            rTop       =  -inRadius;
    int            rBot       =   inRadius;
    char           mouseDown  =   mingin_isButtonDown( MAXIGIN_MOUSE_BUTTON );
    int            x          =   0;
    int            y          =   0;
    char           avail      =   maxigin_getPointerLocation( &x,
                                                              &y );
    unsigned char  frameV;

    if( mx_checkboxSpritesSet ) {
        MaxiginSprite  *s  = &( mx_sprites[ mx_checkboxSprites.cool[0] ] );

        rLeft  =  - s->leftVisibleRadius;
        rRight =    s->rightVisibleRadius;
        rTop   =  - s->upperVisibleRadius;
        rBot   =    s->lowerVisibleRadius;
        }

    x -= inGUI->zeroOffsetX;
    y -= inGUI->zeroOffsetY;

    x -= inLocationX;
    y -= inLocationY;

    /* if mouse is over us, check for new press */
    if( avail
        &&
        x >= rLeft
        &&
        x <= rRight
        &&
        y >= rTop
        &&
        y <= rBot ) {

        if( inGUI->active == 0
            ||
            inGUI->active == inChecked ) {
            /* don't become hot if mouse pressed on other component */
            inGUI->hot = inChecked;
            }
        
        if( ! inGUI->mouseDown
            &&
            mouseDown ) {
            
            inGUI->mouseDown = 1;
            inGUI->active = inChecked;
            }
        else if( inGUI->mouseDown
                 &&
                 inGUI->active == inChecked
                 &&
                 ! mouseDown ) {

            /* mouse released on us when it was pressed on us before,
               toggle checked */

            *inChecked = ! ( *inChecked );

            inGUI->mouseDown = 0;

            inGUI->active = 0;
            }
        }
    else {
        /* mouse not over us
           watch for release far away due to a press that started on us */

        if( inGUI->hot == inChecked ) {
            inGUI->hot = 0;
            }
        
        if( inGUI->mouseDown
            &&
            inGUI->active == inChecked
            &&
            ! mouseDown ) {

            /* don't toggle checked if it was released away from us */
            inGUI->mouseDown = 0;

            inGUI->active = 0;
            }
        }
    

    if( mx_checkboxSpritesSet ) {

        int  s;
        int  i   =  0;

        if( *inChecked ) {
            i = 1;
            }
        
        if( inGUI->hot      == inChecked
            ||
            inGUI->forceHot == inChecked ) {
            
            s = mx_checkboxSprites.hot[i];
            }
        else {
            s = mx_checkboxSprites.cool[i];
            }

        mx_guiAddSprite( inGUI,
                         0,
                         255,
                         s,
                         inLocationX,
                         inLocationY);
        }
    else {
        /* no sprites, draw with shapes */

        frameV = 128;

        if( inGUI->hot      == inChecked
            ||
            inGUI->forceHot == inChecked ) {
            
            frameV = 255;
            }

        mx_makeColorGray( &c,
                          frameV );

        c.comp.alpha = 255;
    
        mx_guiAddDrawRect( inGUI,
                           0,
                           &c,
                           inLocationX - r,
                           inLocationY - r,
                           inLocationX + r,
                           inLocationY + r );

        if( *inChecked ) {
            mx_guiAddLine( inGUI,
                           0,
                           &c,
                           inLocationX - r,
                           inLocationY - r,
                           inLocationX + r,
                           inLocationY + r );
            mx_guiAddLine( inGUI,
                           0,
                           &c,
                           inLocationX + r,
                           inLocationY - r,
                           inLocationX - r,
                           inLocationY + r );
            }
        }
    }



/* returns sprite handle, or -1 if no sprite (label string might be set in
   this case)

   outLabelString  set to 0 or English-language key name string, if needed

   Note that if outLabelString is a single character, sprite handle might
   be set to a blank key-cap sprite to draw under this character

   inButtonHandle is in maxigin-remapped button space
*/
static int mx_getButtonHintSprite( int           inButtonHandle,
                                   const char  **outLabelString );


static int mx_getButtonHintFont( void );



/* this guard is used around our internal menu panel so that
   hint button handles are not pushed up into external user button space */
static  char  mx_isInternalGUI  =  0;



static char mx_guiButtonBody( MaxiginGUI  *inGUI,
                              int         *inHandle,
                              int          inHintButtonHandle,
                              int          inLocationX,
                              int          inLocationY,
                              int          inRadiusX,
                              int          inRadiusY ) {

    MaxiginColor  c;
    int           rLeft      =  -inRadiusX;
    int           rRight     =   inRadiusX;
    int           rTop       =  -inRadiusY;
    int           rBot       =   inRadiusY;
    char          mouseDown  =   mingin_isButtonDown( MAXIGIN_MOUSE_BUTTON );
    int           x          =   0;
    int           y          =   0;
    char          avail      =   maxigin_getPointerLocation( &x,
                                                             &y );
    char          returnV    =   0;

    if( ! mx_isInternalGUI ) {
        /* push up into external user button handle space */
        inHintButtonHandle += LAST_MAXIGIN_USER_ACTION;
        }

    if( mx_buttonSpritesSet ) {
        MaxiginSprite  *s  = &( mx_sprites[ mx_buttonSprites.cool ] );

        rLeft  =  - s->leftVisibleRadius;
        rRight =    s->rightVisibleRadius;
        rTop   =  - s->upperVisibleRadius;
        rBot   =    s->lowerVisibleRadius;
        }

    x -= inGUI->zeroOffsetX;
    y -= inGUI->zeroOffsetY;

    x -= inLocationX;
    y -= inLocationY;

    /* if mouse is over us, check for new press */
    if( avail
        &&
        x >= rLeft
        &&
        x <= rRight
        &&
        y >= rTop
        &&
        y <= rBot ) {

        if( inGUI->active == 0
            ||
            inGUI->active == inHandle ) {
            /* don't become hot if mouse pressed on other component */
            inGUI->hot = inHandle;
            }
        
        if( ! inGUI->mouseDown
            &&
            mouseDown ) {
            
            inGUI->mouseDown = 1;
            inGUI->active = inHandle;
            }
        else if( inGUI->mouseDown
                 &&
                 inGUI->active == inHandle
                 &&
                 ! mouseDown ) {

            /* mouse released on us when it was pressed on us before,
               count as press */
            returnV = 1;
            
            inGUI->mouseDown = 0;

            inGUI->active = 0;
            }
        }
    else {
        /* mouse not over us
           watch for release far away due to a press that started on us */

        if( inGUI->hot == inHandle ) {
            inGUI->hot = 0;
            }
        
        if( inGUI->mouseDown
            &&
            inGUI->active == inHandle
            &&
            ! mouseDown ) {

            /* don't count as press if it was released away from us */
            inGUI->mouseDown = 0;

            inGUI->active = 0;
            }
        }
    

    if( mx_buttonSpritesSet ) {

        int  s;
        
        if( inGUI->hot      == inHandle
            ||
            inGUI->forceHot == inHandle ) {
            
            s = mx_buttonSprites.hot;
            }
        else {
            s = mx_buttonSprites.cool;
            }

        if( inGUI->active == inHandle ) {
            s = mx_buttonSprites.pressed;
            }

        mx_guiAddSprite( inGUI,
                         0,
                         255,
                         s,
                         inLocationX,
                         inLocationY);
        }
    else {
        /* no sprites, draw with shapes */
        unsigned char  frameV  =  128;
        unsigned char  fillV   =  64;
        
        
        if( inGUI->hot      == inHandle
            ||
            inGUI->forceHot == inHandle ) {
            
            frameV = 255;
            }
        
        if( inGUI->active == inHandle ) {
            fillV = 0;
            }


        mx_makeColorGray( &c,
                          fillV );

        c.comp.alpha = 255;
    
        mx_guiAddFillRect( inGUI,
                           0,
                           &c,
                           inLocationX - inRadiusX,
                           inLocationY - inRadiusY,
                           inLocationX + inRadiusX,
                           inLocationY + inRadiusY );
        

        mx_makeColorGray( &c,
                          frameV );

        c.comp.alpha = 255;
    
        mx_guiAddDrawRect( inGUI,
                           0,
                           &c,
                           inLocationX - inRadiusX,
                           inLocationY - inRadiusY,
                           inLocationX + inRadiusX,
                           inLocationY + inRadiusY );

        }    
    


    /* now draw button text on top */


    if( inHintButtonHandle != -1 ) {

        const char  *s;
        int          hintSprite  =  mx_getButtonHintSprite( inHintButtonHandle,
                                                            &s );
        
        /* skip drawing any that are just text labels with no sprite */
        if( hintSprite != -1 ) {
            
            int          hintX  =  inLocationX;

            if( mx_buttonSpritesSet ) {
                hintX -= mx_sprites[ mx_buttonSprites.cool ].leftVisibleRadius;
                }
            else {
                hintX -= inRadiusX;
                }

            hintX -= mx_sprites[ hintSprite ].rightVisibleRadius;

            hintX -= 3;
            
                
            mx_guiAddSprite( inGUI,
                             0,
                             255,
                             hintSprite,
                             hintX,
                             inLocationY );
            
            if( s != 0 ) {

                int  fontHandle  =  mx_getButtonHintFont();

                if( fontHandle != -1 ) {
                    
                    MaxiginColor  fc;
                    int           spriteLeftR;
                    
                    mx_makeColorGray( &fc,
                                      255 );
                    fc.comp.alpha = 255;

                    /* put label on key cap */
                            
                    spriteLeftR =
                        mx_sprites[ hintSprite ].leftVisibleRadius;
                            
                    mx_guiAddText( inGUI,
                                   &fc,
                                   fontHandle,
                                   (char*)s,
                                   hintX - spriteLeftR + 3,
                                   inLocationY  - 1,
                                   MAXIGIN_LEFT );
                    }
                }
            }
        }
    

    return returnV;
    }



char maxigin_guiLangButton( MaxiginGUI  *inGUI,
                            int         *inHandle,
                            int          inPhraseKey,
                            int          inHintButtonHandle,
                            int          inLocationX,
                            int          inLocationY,
                            int          inRadiusX,
                            int          inRadiusY ) {
    
    MaxiginColor  c;
    char          returnV  =  mx_guiButtonBody( inGUI,
                                                inHandle,
                                                inHintButtonHandle,
                                                inLocationX,
                                                inLocationY,
                                                inRadiusX,
                                                inRadiusY );

    mx_makeColorGray( &c,
                      255 );
    c.comp.alpha = 255;
    
    mx_guiAddLangText( inGUI,
                   &c,
                   inPhraseKey,
                   inLocationX,
                   inLocationY - 1,
                   MAXIGIN_CENTER );


    return returnV;
    }



char maxigin_guiButton( MaxiginGUI  *inGUI,
                        int         *inHandle,
                        int          inFontHandle,
                        char        *inString,
                        int          inHintButtonHandle,
                        int          inLocationX,
                        int          inLocationY,
                        int          inRadiusX,
                        int          inRadiusY ) {
    
    MaxiginColor  c;
    char          returnV  =  mx_guiButtonBody( inGUI,
                                                inHandle,
                                                inHintButtonHandle,
                                                inLocationX,
                                                inLocationY,
                                                inRadiusX,
                                                inRadiusY );
    mx_makeColorGray( &c,
                      255 );
    c.comp.alpha = 255;
    
    mx_guiAddText( inGUI,
                   &c,
                   inFontHandle,
                   inString,
                   inLocationX,
                   inLocationY - 1,
                   MAXIGIN_CENTER );
    
    return returnV;
    }





/*
  Note about recording/playback:

  We actually RECORD the state of this static memory to persistent storage
  after every step (only storing a sparse map of which bytes have changed)
  and then use that to do full game playback, including smooth rewinding and
  time jumping forward and back.

  The old minorGems game engine recorded input events, the system clock, etc,
  and then let the game code replay itself, which is useful for catching bugs,
  but also fragile, and doesn't allow time-jumping, which made it too much of a
  pain to use (if someone submitted a long game with a bug a the end, I didn't
  have time to watch the whole thing).

  This system allows fast forward and rewind, and pause.

  And then you can see a bug happen (or it will just end, if there was a crash).

  Then you can rewind to the frame before the bug, and then "unleash" it
  to run on the real game code again, but stop playing back, and then
  try to trigger the bug yourself.  I.e., you get to the point right before
  the bug, and then you take the reigns by clicking and pressing buttons.

  We save space by not saving entire memory each step, but just a diff from a
  periodic full keyframe.
  
  A few things to consider:

  1. This requires two extra static buffers that are at least as big as all
     of the registered memory regions, so that we can compute a diff at
     each timestep (and keep track of the diff-summed state currently in our
     file).  We give the .h user a #define that lets them set this size, or
     turn this off on platforms where we don't want 3x memory usage.
     
  2. Diff steps will vary in size, which means we can't just seek to a known
     location in the file for accurate time-jumping.  We could write a separate
     index file in parallel that records file pos offsets of keyframes every 1
     second or whatever, and then, when the recording is done, we append this
     index to our recording, with a pointer at the end of the file that points
     back into the file at the location where this index starts.  During
     playback, we do instant time-jumping by jumping around in this
     index portion of the file, which will tell us the location of the keyframe
     to jump to in the main part of the file.

  3. Since each diff step is an XOR from the previous state, we can use it
     during playback to advance forward from the previous state, but we can
     also use it to go backwards from this state back to the previous state
     (xor can do and undo changes by applying it).  This allows reverse
     playback.

  4. Fast-forward and fast-rewind are achieved by simply playing multiple diff
     steps before updating the screen.  This seems to work great for 2x, 4x,
     8x, etc. during testing.  Of course, beyond that, instant time-jumping
     can be used.

  5. After a crash, the recording is not finalized (the index is not appended
     to the end of the recording and removed as a separate file).  On the next
     run, we do crash recovery and finalize this recording file.

  6. The game's step code is skipped completely during playback.  We assume
     that the step code is where the state is updated, and we've recorded
     the entire state, so we can update it without calling the game's step.
     However, the game's drawing code is still called to draw that changing
     state.
*/


static void mx_initRecording( void );

static void mx_stepRecording( void );

static void mx_finalizeRecording( void );

static void mx_recordingCrashRecovery( void );


/* returns 1 if playback started, 0 if not */
static char mx_initPlayback( void );


/* returns 1 of playback happening, 0 if not
   ignores pause state */
static char mx_playbackStep( void );

/* executes multi-steps, or delayed steps, basked on mx_playbackSpeed
   obeys pause state */
static char mx_playbackSpeedStep( void );

static void mx_playbackJumpHalfAhead( void );
static void mx_playbackJumpHalfBack( void );

static void mx_playbackEnd( void );

static void mx_playbackJumpToFullSnapshot( int inFullSnapshotIndex );

static void mx_playbackJumpToStep( int inStepNumber );

static char mx_playbackStepForward( void );
static char mx_playbackStepBackward( void );


static void mx_gameInit( void );

static void mx_saveGame( void );

static char mx_copyIntoDataStore( int inStoreReadHandle,
                                  int inStoreWriteHandle,
                                  int inNumBytesToCopy );

static void mx_startPlayingMusic( const char  *inMusicBulkResourceName );

static void mx_stopPlayingMusic( void );



static char mx_isActionFreshPressed( MaxiginUserAction  inAction ) {

    char fresh = 0;
    
    if( mingin_isButtonDown( inAction ) ) {
        if( ! mx_buttonsDown[ inAction ] ) {
            fresh = 1;
            }
        mx_buttonsDown[ inAction ] = 1;
        }
    else {
        mx_buttonsDown[ inAction ] = 0;
        }

    return fresh;
    }



static  char           mx_playbackInterruptedRecording     =  0;
static  char           mx_playbackInstantReverseRecording  =  0;
static  char           mx_enableAutoQuit                   =  0;
static  char           mx_quitting                         =  0;
static  char           mx_quittingReady                    =  0;
static  char           mx_playbackSliderActive             =  0;
static  char           mx_playbackBlockForwardSounds       =  0;
static  char           mx_menuShowing                      =  0;
static  int            mx_menuFade                         =  0;
static  int            mx_menuFadeMax                      =  2550;
static  char           mx_langPanelShowing                 =  0;
static  char           mx_controlsPanelShowing             =  0;
static  void          *mx_menuReturnForceHot               =  0;
static  char           mx_blockMenuClose                   =  0;
static  char           mx_hotReloadSavingEnabled           =  1;



/* initiates and steps sound fade out, returning 1 when finally done
   returns 0 while still in-progress */
static char mx_stepSoundFadeOut( void );

/* maps playback speed/direction to sound speed and direction */
static void mx_setSoundSpeedAndDirection( int  inSpeed,
                                          int  inDirection );

static int mx_getMusicFilePos( void );

static void mx_setMusicFilePos( int  inPos );

static void mx_startSoundShortFadeIn( void );

static void mx_renewSoundStartFadeIn( void );

static void mx_startSoundPauseRamp( void );

static void mx_clearJustStartedSoundEffects( void );


static int mx_getNumJustStartedSoundEffects( void );
static int mx_getNumJustEndedSoundEffects( void );

/* returns sound effect handle of next, and clears it from
   list.

   returns -1 if none left */
static int mx_getNextJustStartedSoundEffect( int  *outLoudness );
static int mx_getNextJustEndedSoundEffect( int  *outLoudness );


static void mx_processDoneSoundEffects( void );


static void mx_endAllSoundEffectsNow( void );


/* passed-in buffers must have room for MAXIGIN_MAX_NUM_PLAYING_SOUND_EFFECTS */
static int mx_getLiveSoundEffects( int *outHandleBuffer,
                                   int *outLoudnessBuffer,
                                   int *outDataPosBuffer );


static void mx_nextLang( void );


static void mx_checkLangNeedsReload( void );


static void mx_populateMenuPanel( void );

static void mx_pauseAllPlayingSoundEffects( void );

static void mx_unpauseAllPlayingSoundEffects( void );



static void mx_updateLoopPoints( void );

static void mx_loadLoopPoints( void );



void maxigin_enableHotReloadSaving( char  inEnable ) {
    mx_hotReloadSavingEnabled = inEnable;
    }



void maxigin_quit( void ) {
    mx_quitting = 1;
    }



void minginGame_step( char  inFinalStep ) {

    char  playbackPausedBySlider  =  0;
    
    if( ! mx_initDone ) {
        if( inFinalStep ) {
            /* ended before we even got to init, do nothing */
            return;
            }
        
        mx_gameInit();
        mx_initDone = 1;
        }
    

    /* handle both case where platform forced us to end and
       where user decided to quit */
    if( inFinalStep ) {

        mingin_log( "Forced to quit by platform\n" );

        /* quit immediately, since this is our last step
           we can't wait for music to fade out nicely, etc. */
        mx_quitting  = 1;
        mx_quittingReady = 1;
        }

    if( ! mx_quitting
        &&
        mingin_isButtonDown( QUIT ) ) {

        mingin_log( "Got quit key, starting sound fade out\n" );
        
        mx_quitting      = 1;
        mx_quittingReady = 0;
        }

    if( ! mx_quitting
        && mx_enableAutoQuit ) {
        
        mx_quitting = maxigin_readFlagSetting( "maxigin_autoQuit.ini",
                                               0 );

        if( mx_quitting ) {
            mingin_log( "Found auto-quit in persistent data settings\n" );

            /* We normally wait for sound/music to fade out nicely when quitting
               to avoid a pop, but in case of hot-reload, speed things up
               by skipping fade-out */
            mx_quittingReady = 1;
            }
        }

    if( mx_quitting
        &&
        ! mx_quittingReady ) {

        /* wait for sound to be done fading out */
        if( mx_stepSoundFadeOut() ) {
            mx_quittingReady = 1;
            }
        }

    if( mx_quitting
        &&
        mx_quittingReady ) {

        /* one final step with flag set */
        
        maxiginGame_step( 1 );
        
        
        mx_saveGame();

        if( mx_playbackRunning ) {
            /* in the middle of playing back a recording */

            maxigin_writeIntSetting( "maxigin_resumePlayback.ini",
                                     1 );
            maxigin_writeIntSetting( "maxigin_resumePlaybackPos.ini",
                                     mx_playbackCurrentStep );

            maxigin_writeIntSetting( "maxigin_resumePlaybackSpeed.ini",
                                     mx_playbackSpeed );
            maxigin_writeIntSetting( "maxigin_resumePlaybackDirection.ini",
                                     mx_playbackDirection );
            maxigin_writeIntSetting( "maxigin_resumePlaybackPaused.ini",
                                     mx_playbackPaused );
            }
        else {
            maxigin_writeIntSetting( "maxigin_resumePlayback.ini",
                                     0 );
            }
        
        mx_finalizeRecording();

        mx_stopPlayingMusic();

        if( mx_enableAutoQuit ) {
            maxigin_writeIntSetting( "maxigin_autoQuitDone.ini",
                                     1 );
            }
        
        mingin_quit();

        return;
        }


    if( mx_isActionFreshPressed( MENU ) ) {

        if( ! mx_menuShowing
            ||
            ( mx_menuShowing
              &&
              ! mx_blockMenuClose ) ) {

            char menuWasShowing = mx_menuShowing;

            if( menuWasShowing ) {
                /* play thte do sound BEFORE closing the menu,
                   so it won't be included in recording */
                if( mx_menuDoSound != -1 ) {
            
                    maxigin_playSoundEffect( mx_menuDoSound,
                                             mx_menuDoLoudness );
                    }
                }
            
            mx_menuShowing = ! mx_menuShowing;

            if( ! menuWasShowing ) {

                /* recording paused during menu, don't want all
                   active sound effects to pile up their ending events
                   in one frame */
                
                mx_pauseAllPlayingSoundEffects();
                
                /* play thte do sound AFTER we start opening the menu,
                   so it won't be included in recording */
                if( mx_menuDoSound != -1 ) {
            
                    maxigin_playSoundEffect( mx_menuDoSound,
                                             mx_menuDoLoudness );
                    }
                }
            else {
                /* menu just closed, unpause in-process sound effects
                   that were playing when menu was opened, allowing
                   their ending events to get recorded properly */
                
                mx_unpauseAllPlayingSoundEffects();
                }
            

            /* end playback when menu opened */
            if( mx_menuShowing
                &&
                mx_playbackRunning ) {
                mx_playbackEnd();
                mx_initRecording();
                mx_playbackInterruptedRecording = 0;
                }
        
            
            }
        }
    
    

    maxigin_startGUI( &mx_internalGUI );

    if( mx_isActionFreshPressed( FULLSCREEN_TOGGLE ) ) {
        mingin_toggleFullscreen( ! mingin_isFullscreen() );
        }

    if( mx_isActionFreshPressed( CRT_TOGGLE ) ) {
        mx_crtOverlayOn = ! mx_crtOverlayOn;
        }

    if( mx_isActionFreshPressed( LANG_SWITCH ) ) {
        mx_nextLang();
        }

    if( mx_isActionFreshPressed( MAXIGIN_HIDE_GUI ) ) {
        mx_hideGUI = ! mx_hideGUI;
        }


    if( mx_isActionFreshPressed( MAXIGIN_ADD_LOOP_POINT )
        &&
        mx_playbackRunning ) {

        int  curDataPos  =
               mingin_getPersistDataPosition( mx_playbackDataStoreHandle );

        if( curDataPos != -1 ) {

            if( ! mx_playbackPaused ) {
                
                if( mx_playbackDirection == 1 ) {
                    
                    mx_loopPointHandles[ 1 ] = curDataPos;
                    mx_loopPointSteps  [ 1 ] = mx_playbackCurrentStep;

                    if( mx_loopPointHandles[ 0 ] == -1 ) {
                    
                        mx_loopPointHandles[ 0 ] = 0;
                        mx_loopPointSteps  [ 0 ] = 0;
                        }
                    mx_updateLoopPoints();
                    }
                else if( mx_playbackDirection == -1 ) {
                    mx_loopPointHandles[ 0 ] = curDataPos;
                    mx_loopPointSteps  [ 0 ] = mx_playbackCurrentStep;

                    if( mx_loopPointHandles[ 1 ] == -1 ) {
                    
                        mx_loopPointHandles[ 1 ] = mx_playbackDataLength;
                        mx_loopPointSteps  [ 1 ] = mx_playbackTotalSteps;
                        }
                    mx_updateLoopPoints();
                    }
                }
            else {
                /* paused, player might move head with mouse
                   and we let them set whichever loop point isn't set yet */

                if( mx_loopPointHandles[ 0 ] == -1
                    ||
                    mx_loopPointHandles[ 0 ] == 0 ) {
                    
                    mx_loopPointHandles[ 0 ] = curDataPos;
                    mx_loopPointSteps  [ 0 ] = mx_playbackCurrentStep;

                    if( mx_loopPointHandles[ 1 ] == -1 ) {
                        mx_loopPointHandles[ 1 ] = mx_playbackDataLength;
                        mx_loopPointSteps  [ 1 ] = mx_playbackTotalSteps;
                        }
                    mx_updateLoopPoints();
                    }
                else if( mx_loopPointHandles[ 1 ] == -1
                         ||
                         mx_loopPointHandles[ 1 ] == mx_playbackDataLength ) {
                    
                    mx_loopPointHandles[ 1 ] = curDataPos;
                    mx_loopPointSteps  [ 1] = mx_playbackCurrentStep;
                    mx_updateLoopPoints();
                    }
                else {
                    /* loop points set... are we before first one
                       or after second one ?
                     */

                    if( mx_playbackCurrentStep < mx_loopPointSteps  [ 0 ] ) {
                        mx_loopPointHandles[ 0 ] = curDataPos;
                        mx_loopPointSteps  [ 0 ] = mx_playbackCurrentStep;
                        mx_updateLoopPoints();
                        }
                    else if( mx_playbackCurrentStep >
                             mx_loopPointSteps  [ 1 ] ) {
                        mx_loopPointHandles[ 1 ] = curDataPos;
                        mx_loopPointSteps  [ 1 ] = mx_playbackCurrentStep;
                        mx_updateLoopPoints();
                        }
                    else if( mx_playbackCurrentStep == mx_loopPointSteps[ 0 ]
                             ||
                             mx_playbackCurrentStep == mx_loopPointSteps[ 1 ] ) {
                        /* on an existing point, do nothing */
                        }
                    else {
                        /* we're between loop points...
                           adjust whichever is closest to us
                        */

                        int  diff0  =  mx_playbackCurrentStep -
                                       mx_loopPointSteps[ 0 ];
                        int  diff1  =  mx_loopPointSteps[ 1 ] -
                                       mx_playbackCurrentStep;

                        if( diff0 <= diff1 ) {
                            mx_loopPointHandles[ 0 ] = curDataPos;
                            mx_loopPointSteps  [ 0 ] = mx_playbackCurrentStep;
                            }
                        else {
                            mx_loopPointHandles[ 1 ] = curDataPos;
                            mx_loopPointSteps  [ 1 ] = mx_playbackCurrentStep;
                            }
                        mx_updateLoopPoints();
                        }
                    }
                }
            }
        }

    if( mx_playbackRunning
        &&
        mx_isActionFreshPressed( MAXIGIN_CLEAR_LOOP_POINTS ) ) {

        int  p;

        for( p = 0;
             p < 2;
             p ++ ) {

            mx_loopPointHandles[ p ] = -1;
            mx_loopPointSteps  [ p ] = -1;
            }
        mx_updateLoopPoints();
        }
    
    
    if( ! mx_menuShowing
        &&
        mx_isActionFreshPressed( PLAYBACK_START_STOP ) ) {
        
        mx_playbackInstantReverseRecording = 0;
        
        if( mx_playbackRunning ) {
            mx_playbackEnd();
            mx_initRecording();
            mx_playbackInterruptedRecording = 0;
            }
        else {
            if( mx_recordingRunning ) {
                mx_finalizeRecording();
                mx_playbackInterruptedRecording = 1;
                }
            mx_initPlayback();
            }
        }

    if( ! mx_menuShowing
        &&
        mx_playbackRunning ) {

        int   oldPlaybackFrame;
        int   newPlaybackFrame;
        char  playbackSliderActive;
        int   oldSpeed               =  mx_playbackSpeed;
        int   oldDir                 =  mx_playbackDirection;
        char  oldPaused              =  mx_playbackPaused;
        
        if( mx_isActionFreshPressed( PLAYBACK_PAUSE ) ) {
            mx_playbackPaused = ! mx_playbackPaused;
            }
        if( mx_isActionFreshPressed( PLAYBACK_NORMAL ) ) {
            mx_playbackPaused = 0;
            mx_playbackSpeed = 1;
            mx_playbackDirection = 1;
            }
        if( mx_isActionFreshPressed( PLAYBACK_REVERSE ) ) {
            mx_playbackPaused = 0;
            if( mx_playbackDirection == 1 ) {
                mx_playbackDirection = -1;
                }
            else {
                mx_playbackDirection = 1;
                }
            }
        if( mx_isActionFreshPressed( PLAYBACK_JUMP_HALF_AHEAD ) ) {
            mx_playbackJumpHalfAhead();
            }
        if( mx_isActionFreshPressed( PLAYBACK_JUMP_HALF_BACK ) ) {
            mx_playbackJumpHalfBack();
            }
                        
        if( mx_isActionFreshPressed( PLAYBACK_FASTER ) ) {
            if( mx_playbackPaused ) {
                /* faster button jumps ahead by one step when paused */
                mx_playbackStep();
                }
            else {
                /* not paused, faster adjusts speed */
            
                if( mx_playbackSpeed >= 1 ) {

                    if( mx_playbackSpeed < 4096 ) {
                        /* max possible playback speed,
                           avoid overflow, which is unlikely that
                           they would speed it up 2 billion times, but... */
                        mx_playbackSpeed ++;
                        }
                    }
                else if( mx_playbackSpeed == -2 ) {
                    /* coming out of half-speed mode */
                    mx_playbackSpeed = 1;
                    }
                else if( mx_playbackSpeed <= -4 ) {
                    /* in slow down mode, get 2x faster per step
                       to get out of it */
                    
                    mx_playbackSpeed /= 2;
                    }
                }
            }
        if( mx_isActionFreshPressed( PLAYBACK_SLOWER ) ) {
            if( mx_playbackSpeed > 1 ) {
                mx_playbackSpeed--;
                }
            else if( mx_playbackSpeed == 1 ) {
                mx_playbackSpeed = -2;
                }
            else if( mx_playbackSpeed < 0 ) {

                /* lower cut-off on slowest speed, so we can't
                   keep doubling and overflow negative */
                if( mx_playbackSpeed > -4096 ) {
                    /* twice as slow */
                    mx_playbackSpeed *= 2;
                    }
                }
            }

        if( oldSpeed  != mx_playbackSpeed
            ||
            oldDir    != mx_playbackDirection
            ||
            oldPaused != mx_playbackPaused ) {

            int  setSpeed  =  mx_playbackSpeed;

            if( mx_playbackPaused ) {
                setSpeed = 0;
                }
            
            mx_setSoundSpeedAndDirection( setSpeed,
                                          mx_playbackDirection );
            }


        oldPlaybackFrame = mx_playbackCurrentStep;

        newPlaybackFrame = oldPlaybackFrame;

        playbackSliderActive =
            maxigin_guiSlider( &mx_internalGUI,
                               &newPlaybackFrame,
                               0,
                               mx_playbackTotalSteps - 1,
                               -( MAXIGIN_GAME_NATIVE_W / 2 - 20 ),
                               MAXIGIN_GAME_NATIVE_W / 2 - 20,
                               MAXIGIN_GAME_NATIVE_H / 2 - 30,
                               10,
                               20,
                               10,
                               mx_loopPointSteps[ 0 ],
                               mx_loopPointSteps[ 1 ] );

        if( ! mx_playbackPaused
            &&
            playbackSliderActive ) {
            
            /* temporarily pause playback while slider moving */
            
            mx_playbackPaused = 1;
            playbackPausedBySlider = 1;
            mx_playbackSliderActive = 1;

            /* pause sound while slider moving */
            mx_setSoundSpeedAndDirection( 0,
                                          mx_playbackDirection );
            }
        

        if( mx_playbackSliderActive
            &&
            ! playbackSliderActive ) {
            /* slider was active before, not active now */

            /* unpause sound if necessary */
            int  setSpeed  =  mx_playbackSpeed;

            if( mx_playbackPaused ) {
                setSpeed = 0;
                }
            
            mx_setSoundSpeedAndDirection( setSpeed,
                                          mx_playbackDirection );

            mx_playbackSliderActive = 0;
            }
        

        if( oldPlaybackFrame != newPlaybackFrame ) {
            /* slider caused a change */

            mx_playbackJumpToStep( newPlaybackFrame );
            }
        }
    else if( ! mx_menuShowing ) {
        /* playback not running
           watch for "reverse playback button"
           to insta-rewind the current live game from this point back */

        if( mx_isActionFreshPressed( PLAYBACK_REVERSE ) ) {
            
            
            if( mx_recordingRunning ) {
                
                char  success  =  0;
                
                /* end the recording, copy the recording file into the
                   playback file, and then start playback from there */
                
                mx_finalizeRecording();
                mx_playbackInterruptedRecording = 1;
                mx_playbackInstantReverseRecording = 1;

                if( mingin_renamePersistData( mx_recordingDataStoreName,
                                              mx_playbackDataStoreName ) ) {
                    mingin_log( "Moved recording file into playback file "
                                "for instant playback.\n" );
                    success = 1;
                    }
                else {
                    /* simple/quick rename failed, try copying data
                       between files */
                    int   recordingLength;
                    int   recordingHandle;
                    int   playbackHandle;

                    mingin_log( "Moving recording file failed, trying "
                                "data copy into playback file instead.\n" );
                    
                    recordingHandle =
                        mingin_startReadPersistData( mx_recordingDataStoreName,
                                                     &recordingLength );

                    if( recordingHandle != -1 ) {

                        playbackHandle =
                            mingin_startWritePersistData(
                                mx_playbackDataStoreName );

                        if( playbackHandle != -1 ) {

                            success = mx_copyIntoDataStore( recordingHandle,
                                                            playbackHandle,
                                                            recordingLength );
                        
                            mingin_endWritePersistData( playbackHandle );
                            }
                        
                        mingin_endReadPersistData( recordingHandle );

                        if( success ) {
                            mingin_log(
                                "Copied recording file data into playback file "
                                "for instant playback.\n" );
                            
                            mingin_deletePersistData(
                                mx_recordingDataStoreName );
                            }
                        }
                    }
                
                if( success ) {
                    
                    /* we block sound triggers here
                       because we are initing playback from the first
                       recorded frame and then

                       fast-stepping forward to the
                       last step, and then instant-reversing from there
                       we don't want recorded sounds to trigger when
                       we do this init or fast-stepping */
                    mx_playbackBlockForwardSounds = 1;
                    
                    mx_initPlayback();

                    /* jump to last step */
                    mx_playbackJumpToStep( mx_playbackTotalSteps - 1 );

                    mx_playbackBlockForwardSounds = 0;

                    
                    mx_playbackDirection = -1;
                    mx_playbackSpeed     = 1;

                    mx_setSoundSpeedAndDirection( mx_playbackSpeed,
                                                  mx_playbackDirection );
                    }
                else {
                    /* playback failed for some reason */

                    mingin_log( "Instant-reverse playback mid-game failed\n" );

                    /* start recording again */
                    
                    mx_initRecording();
                    }
                }
            }
        }

    

    if( ! mx_resourceCacheLoaded ) {
        /* have no last-modified times if sprites loaded from cache */
        mx_checkSpritesNeedReload();
        }
    
    mx_checkLangNeedsReload();
    
    mx_processDoneSoundEffects();

    mx_liveValueStep( MAXIGIN_LIVE_VALUE_UP,
                      MAXIGIN_LIVE_VALUE_DOWN,
                      MAXIGIN_LIVE_VALUE_SWITCH );

    if( ! mx_menuShowing
        &&
        ! mx_playbackSpeedStep() ) {

        if( mx_playbackInterruptedRecording ) {
            /* playback has ended, resume recording */
            mx_initRecording();
            mx_playbackInterruptedRecording = 0;
            mx_playbackInstantReverseRecording = 0;
            }
        
        mx_areWeInMaxiginGameStepFunction = 1;
    
        maxiginGame_step( 0 );
    
        mx_areWeInMaxiginGameStepFunction = 0;

        mx_stepRecording();

        mx_clearJustStartedSoundEffects();
        }

    /* if we jumped half-forward or half-back above
       we set this to 1.
       But those jumps waited for mx_playbackSpeedStep to actually
       apply the snapshot after the jump.
       So we need to leave mx_playbackJumping set until now, so
       that our music jumps correctly in mx_playbackSpeedStep.
    */
    mx_playbackJumping = 0;

    if( playbackPausedBySlider ) {
        /* unpause temporary playback slider pause */
        mx_playbackPaused = 0;
        }
    


    if( mx_menuShowing
        ||
        mx_menuFade > 0 ) {

        int            menuPanel;
        int            fadeStep;
        int            ySlideInPos;
        int            r             =   mingin_getStepsPerSecond();
        
        ySlideInPos =
            - MAXIGIN_GAME_NATIVE_H * ( mx_menuFadeMax - mx_menuFade )
            / mx_menuFadeMax;

        mx_isInternalGUI = 1;
        
        menuPanel = maxigin_guiStartPanel( &mx_internalGUI,
                                           0,
                                           ySlideInPos,
                                           MAXIGIN_GAME_NATIVE_W - 20,
                                           MAXIGIN_GAME_NATIVE_H - 40,
                                           (unsigned char)( mx_menuFade / 10 ) );

        mx_populateMenuPanel();
        
        maxigin_guiEndPanel( &mx_internalGUI,
                             menuPanel );

        mx_isInternalGUI = 0;

        if( mx_menuShowing
            &&
            mx_menuFade < mx_menuFadeMax ) {
            /* Purho easing function, go 20% of remaining distance */
            fadeStep = ( mx_menuFadeMax - mx_menuFade ) / 5;

            fadeStep = ( fadeStep * 60 ) / r;
            
            if( fadeStep < 1 ) {
                fadeStep = 1;
                }
            
            mx_menuFade += fadeStep;
            }
        else if( ! mx_menuShowing
                 &&
                 mx_menuFade > 0 ) {

            fadeStep = ( mx_menuFadeMax - mx_menuFade ) / 3;

            fadeStep = ( fadeStep * 60 ) / r;
            
            if( fadeStep < 30 ) {
                fadeStep = 30;
                }

            if( fadeStep > mx_menuFade ) {
                mx_menuFade = 0;
                }
            else {
                mx_menuFade -= fadeStep;
                }

            if( mx_menuFade == 0 ) {
                mx_langPanelShowing     = 0;
                mx_controlsPanelShowing = 0;
                mx_menuReturnForceHot   = 0;
                mx_internalGUI.forceHot = 0;
                }
            } 
        }
    
    
    maxigin_endGUI( &mx_internalGUI );
    
    }



static  MinginButton  mx_quitMapping[] = { MGN_KEY_Q,
                                           MGN_MAP_END };

static  MinginButton  mx_menuMapping[] = { MGN_KEY_ESCAPE,
                                           MGN_BUTTON_XBOX_GUIDE,
                                           MGN_BUTTON_XBOX_START,
                                           MGN_BUTTON_PS_PS,
                                           MGN_BUTTON_PS_OPTIONS,
                                           MGN_BUTTON_STEAM_MENU,
                                           MGN_MAP_END };

static  MinginButton  mx_menuBackMapping[] = { MGN_BUTTON_XBOX_B,
                                               MGN_BUTTON_PS_CIRCLE,
                                               MGN_MAP_END };

static  MinginButton  mx_menuUpMapping[] = { MGN_BUTTON_DPAD_UP,
                                             MGN_MAP_END };

static  MinginButton  mx_menuDownMapping[] = { MGN_BUTTON_DPAD_DOWN,
                                               MGN_MAP_END };

static  MinginStick  mx_menuStickNavMapping[] = { MGN_STICK_LEFT_Y,
                                                  MGN_STICK_RIGHT_Y,
                                                  MGN_MAP_END };

static  MinginButton  mx_menuPickMapping[] = { MGN_BUTTON_XBOX_A,
                                               MGN_BUTTON_XBOX_X,
                                               MGN_BUTTON_XBOX_Y,
                                               MGN_BUTTON_L1,
                                               MGN_BUTTON_R1,
                                               MGN_BUTTON_L2,
                                               MGN_BUTTON_R2,
                                               MGN_BUTTON_PS_SQUARE,
                                               MGN_BUTTON_PS_TRIANGLE,
                                               MGN_BUTTON_PS_X,
                                               MGN_MAP_END };

static  MinginButton  mx_fullscreenMapping[] = { MGN_KEY_F,
                                                 MGN_MAP_END };

static  MinginButton  mx_crtMapping[] = { MGN_KEY_C,
                                          MGN_MAP_END };

static  MinginButton  mx_langSwitchMapping[] = { MGN_KEY_L,
                                                 MGN_MAP_END };

static  MinginButton  mx_mouseButtonMapping[] = { MGN_BUTTON_MOUSE_LEFT,
                                                  MGN_MAP_END };

static  MinginButton  mx_shiftMapping[] = { MGN_KEY_SHIFT_L,
                                            MGN_KEY_SHIFT_R,
                                            MGN_MAP_END };

static  MinginButton  mx_controlMapping[] = { MGN_KEY_CONTROL_L,
                                              MGN_KEY_CONTROL_R,
                                              MGN_MAP_END };



static  MinginButton  mx_sliderIncreaseMapping[] = { MGN_KEY_RIGHT,
                                                     MGN_BUTTON_DPAD_RIGHT,
                                                     MGN_MAP_END };

static  MinginButton  mx_sliderDecreaseMapping[] = { MGN_KEY_LEFT,
                                                     MGN_BUTTON_DPAD_LEFT,
                                                     MGN_MAP_END };

static  MinginButton  mx_playbackMappings[8][2] =
    { { MGN_KEY_BACKSLASH, MGN_MAP_END },   /* start-stop */
      { MGN_KEY_EQUAL,     MGN_MAP_END },   /* faster */
      { MGN_KEY_MINUS,     MGN_MAP_END },   /* slower */
      { MGN_KEY_0,         MGN_MAP_END },   /* pause */
      { MGN_KEY_9,         MGN_MAP_END },   /* normal speed */
      { MGN_KEY_8,         MGN_MAP_END },   /* reverse playback */
      { MGN_KEY_BRACKET_L, MGN_MAP_END },   /* jump back */
      { MGN_KEY_BRACKET_R, MGN_MAP_END } }; /* jump ahead */


static  MinginButton  mx_hideGuiMapping[]  = { MGN_KEY_H,
                                               MGN_MAP_END };


static  MinginButton  mx_addLoopPointMapping[]     = { MGN_KEY_P,
                                                       MGN_MAP_END };

static  MinginButton  mx_clearLoopPointsMapping[]  = { MGN_KEY_O,
                                                       MGN_MAP_END };


static  MinginStick  mx_sliderStickMapping[] = { MGN_STICK_LEFT_X,
                                                 MGN_STICK_RIGHT_X,
                                                 MGN_MAP_END };


static  MinginButton  mx_liveUpMapping[]      = { MGN_KEY_UP,
                                                  MGN_MAP_END };

static  MinginButton  mx_liveDownMapping[]    = { MGN_KEY_DOWN,
                                                  MGN_MAP_END };

static  MinginButton  mx_liveSwitchMapping[]  = { MGN_KEY_TAB,
                                                  MGN_MAP_END };



static void mx_clearTranslationKeys( void );

static  void mx_initLanguages( void );

static int          mx_lang_settings;
static int          mx_lang_newGame;
static int          mx_lang_quit;
static int          mx_lang_resume;
static int          mx_lang_musicVolume;
static int          mx_lang_effectsVolume;
static int          mx_lang_fullscreen;
static int          mx_lang_languages;
static int          mx_lang_controls;
static int          mx_lang_back;
static int          mx_lang_press;
static int          mx_lang_defaults;


/* smaller scale for sound effects, since the volume only applies
   per play and doesn't do smooth fades */
#define       MAXIGIN_MAX_SOUND_LOUDNESS           512

/* larger scale for music, since we smoothly fade to target volume */
#define       MAXIGIN_MAX_MUSIC_LOUDNESS           8192

static  int   mx_soundEffectsVolume             =  MAXIGIN_MAX_SOUND_LOUDNESS;
static  int   mx_musicVolume                    =  MAXIGIN_MAX_MUSIC_LOUDNESS;
static  int   mx_musicVolumeTarget              =  MAXIGIN_MAX_MUSIC_LOUDNESS;


static  int          mx_buttonPhraseKeys[ MINGIN_NUM_BUTTON_MAPPINGS ];


static char mx_loadButtonMapping( const char  *inStoreName );

static void mx_saveButtonMapping( const char  *inStoreName );



static void mx_gameInit( void ) {

    int  p;
    int  i;
    
    mx_enableAutoQuit = maxigin_readFlagSetting( "maxigin_enableAutoQuit.ini",
                                                 0 );


    mx_soundEffectsVolume =
        maxigin_readIntSetting( "maxigin_soundEffectsVolume.ini",
                                MAXIGIN_MAX_SOUND_LOUDNESS );
    mx_musicVolume =
        maxigin_readIntSetting( "maxigin_musicVolume.ini",
                                MAXIGIN_MAX_MUSIC_LOUDNESS );

    mx_musicVolumeTarget = mx_musicVolume;

    for( i = 0;
         i < MINGIN_NUM_BUTTON_MAPPINGS;
         i ++ ) {

        mx_buttonPhraseKeys[i] = -1;
        
        }
    
    
    mingin_registerButtonMapping( QUIT,
                                  mx_quitMapping );
    
    mingin_registerButtonMapping( MENU,
                                  mx_menuMapping );
    
    mingin_registerButtonMapping( MENU_BACK,
                                  mx_menuBackMapping );

    mingin_registerButtonMapping( MENU_UP,
                                  mx_menuUpMapping );

    mingin_registerButtonMapping( MENU_DOWN,
                                  mx_menuDownMapping );

    mingin_registerStickAxis( MENU_STICK_NAV,
                              mx_menuStickNavMapping );

    mingin_registerButtonMapping( MENU_PICK,
                                  mx_menuPickMapping );
    
    mingin_registerButtonMapping( FULLSCREEN_TOGGLE,
                                  mx_fullscreenMapping );

    mingin_registerButtonMapping( CRT_TOGGLE,
                                  mx_crtMapping );
    
    mingin_registerButtonMapping( LANG_SWITCH,
                                  mx_langSwitchMapping );

    mingin_registerButtonMapping( MAXIGIN_MOUSE_BUTTON,
                                  mx_mouseButtonMapping );

    mingin_registerButtonMapping( MAXIGIN_SLIDER_INCREASE,
                                  mx_sliderIncreaseMapping );
    
    mingin_registerButtonMapping( MAXIGIN_SLIDER_DECREASE,
                                  mx_sliderDecreaseMapping );

    for( p =  PLAYBACK_START_STOP;
         p <= PLAYBACK_JUMP_HALF_AHEAD;
         p ++ ) {
        
        mingin_registerButtonMapping(
            p,
            mx_playbackMappings[ p - PLAYBACK_START_STOP ] );
        }

    mingin_registerButtonMapping( MAXIGIN_HIDE_GUI,
                                  mx_hideGuiMapping );

    mingin_registerButtonMapping( MAXIGIN_ADD_LOOP_POINT,
                                  mx_addLoopPointMapping );
    
    mingin_registerButtonMapping( MAXIGIN_CLEAR_LOOP_POINTS,
                                  mx_clearLoopPointsMapping );

    /* all buttons start out unpressed */
    for( p = QUIT;
         p < LAST_MAXIGIN_USER_ACTION;
         p ++ ) {
        
        mx_buttonsDown[ p ] = 0;
        }


    mingin_registerStickAxis( MAXIGIN_STICK_SLIDER,
                              mx_sliderStickMapping );

    mingin_registerButtonMapping( MAXIGIN_LIVE_VALUE_UP,
                                  mx_liveUpMapping );
    
    mingin_registerButtonMapping( MAXIGIN_LIVE_VALUE_DOWN,
                                  mx_liveDownMapping );
    
    mingin_registerButtonMapping( MAXIGIN_LIVE_VALUE_SWITCH,
                                  mx_liveSwitchMapping );

    mingin_registerButtonMapping( MAXIGIN_SHIFT,
                                  mx_shiftMapping );
    
    mingin_registerButtonMapping( MAXIGIN_CONTROL,
                                  mx_controlMapping );
    
    /* all translation keys start empty */
    mx_clearTranslationKeys();

    
    
    mx_areWeInMaxiginGameInitFunction = 1;
    
    maxigin_initGUI( &mx_internalGUI );

    mx_initResourceCache();
    
    maxiginGame_init();

    /* we save the default dynamic buttons that the game has asked for */
    mx_saveButtonMapping( "maxigin_defaultButtons.ini" );

    /* now we load any overwritten dynamic button
       settings that were saved through
       our menu in the past */
    if( ! mx_loadButtonMapping( "maxigin_savedButtons.ini" ) ) {
        /* if it failed, try re-loading the defaults */
        mingin_log( "Loading maxigin_savedButtons.ini failed, restoring "
                    "from maxigin_defaultButtons.ini\n" );

        /* delete bad button file */
        mingin_deletePersistData( "maxigin_savedButtons.ini" );

        mx_loadButtonMapping( "maxigin_defaultButtons.ini" );
        }
    

    /* our own internal translation keys */
    mx_lang_settings      = maxigin_initTranslationKey( "settings" );
    mx_lang_newGame       = maxigin_initTranslationKey( "newGame"  );
    mx_lang_quit          = maxigin_initTranslationKey( "quit" );
    mx_lang_resume        = maxigin_initTranslationKey( "resume" );
    mx_lang_musicVolume   = maxigin_initTranslationKey( "musicVolume" );
    mx_lang_effectsVolume = maxigin_initTranslationKey( "effectsVolume" );
    mx_lang_fullscreen    = maxigin_initTranslationKey( "fullscreen" );
    mx_lang_languages     = maxigin_initTranslationKey( "languages" );
    mx_lang_controls      = maxigin_initTranslationKey( "controls" );
    mx_lang_back          = maxigin_initTranslationKey( "back" );
    mx_lang_press         = maxigin_initTranslationKey( "press" );
    mx_lang_defaults      = maxigin_initTranslationKey( "defaults" );

    /* game set any translation keys during init, now we can load languages
       based on those keys */
    mx_initLanguages();

    
    mx_finalizeResourceCache();

    
    /* leave init flag set until here, b/c init languages loads sprites, etc */
    mx_areWeInMaxiginGameInitFunction = 0;

    
    mx_recordingCrashRecovery();

    mx_initRecording();


    /* supress warning
       this function generally only called when debugging */
    if( 0 ) {
        mx_dumpSpriteRGBA( 0 );

        mx_dumpRGBPixels( 0,
                          0,
                          0 );
        }
    }






char maxigin_registerButtonMapping( int                 inButtonHandle,
                                    const MinginButton  inMapping[] ) {

    char  returnV;
    
    /* push it up so it doesn't interfere with our mappings */
    inButtonHandle += LAST_MAXIGIN_USER_ACTION;

    returnV = mingin_registerButtonMapping( inButtonHandle,
                                            inMapping );
    if( returnV ) {
        mx_buttonPhraseKeys[ inButtonHandle ] = -1;
        }

    return returnV;
    }



char maxigin_registerDynamicButtonMapping( int                 inButtonHandle,
                                           const MinginButton  inMapping[],
                                           int                 inPhraseKey ) {

    char  returnV;
    
    /* push it up so it doesn't interfere with our mappings */
    inButtonHandle += LAST_MAXIGIN_USER_ACTION;

    returnV = mingin_registerButtonMapping( inButtonHandle,
                                            inMapping );
    if( returnV ) {
        mx_buttonPhraseKeys[ inButtonHandle ] = inPhraseKey;
        }

    return returnV;
    }



char maxigin_isButtonDown( int  inButtonHandle ) {
    
    /* push it up so it doesn't interfere with our mappings */
    inButtonHandle += LAST_MAXIGIN_USER_ACTION;

    return mingin_isButtonDown( inButtonHandle );
    }



MinginButton maxigin_getPlatformPrimaryButton( int  inButtonHandle ) {
    /* push it up so it doesn't interfere with our mappings */
    inButtonHandle += LAST_MAXIGIN_USER_ACTION;

    return mingin_getPlatformPrimaryButton( inButtonHandle );
    }




char maxigin_getPointerLocation( int  *outX,
                                 int  *outY ) {
    int   rawX;
    int   rawY;
    int   maxX;
    int   maxY;
    char  avail;
    int   scaleFactor;
    int   offsetX;
    int   offsetY;
        
    avail = mingin_getPointerLocation( &rawX,
                                       &rawY,
                                       &maxX,
                                       &maxY );

    if( ! avail ) {
        return 0;
        }

    mx_computeScaling( maxX,
                       maxY,
                       & scaleFactor,
                       & offsetX,
                       & offsetY );

    rawX -= offsetX;
    rawY -= offsetY;

    /* if scaleFactor is 0, screen is not big enough for our game image
       and will be cut off */
    if( scaleFactor > 0 ) {
        rawX /= scaleFactor;
        rawY /= scaleFactor;
        }

    *outX = rawX;
    *outY = rawY;

    return 1;
    }



static  int  lastActivePointerX  =  0;
static  int  lastActivePointerY  =  0;



char maxigin_getActivePointerLocation( int  *outX,
                                       int  *outY ) {
    if( ! maxigin_getPointerLocation( outX,
                                      outY ) ) {
        /* pointer simply not available, or outside fo window */
        return 0;
        }

    /* pointer available, but is it active? */

    if( ! mingin_hasAnyGamepadBeenTouched() ) {
        /* gamepad never been used at all
           count pointer as active whether it is really being used or not */

        lastActivePointerX = *outX;
        lastActivePointerY = *outY;
        
        return 1;
        }

    /* gamepad HAS been touched in the past... but maybe they've gone back
       to using the mouse? */

    if( *outX != lastActivePointerX
        ||
        *outY != lastActivePointerY ) {

        /* pointer moved */
        mingin_clearGamepadTouchedStatus();

        lastActivePointerX = *outX;
        lastActivePointerY = *outY;
        
        return 1;
        }
    
    return 0;
    }




char maxigin_registerStickAxis( int                inStickAxisHandle,
                                const MinginStick  inMapping[] ) {
    
    inStickAxisHandle += LAST_MAXIGIN_STICK;

    return mingin_registerStickAxis( inStickAxisHandle,
                                     inMapping );
    }



char maxigin_getStickPosition( int   inStickAxisHandle,
                               int  *outPosition,
                               int  *outLowerLimit,
                               int  *outUpperLimit ) {

    inStickAxisHandle += LAST_MAXIGIN_STICK;

    return mingin_getStickPosition( inStickAxisHandle,
                                    outPosition,
                                    outLowerLimit,
                                    outUpperLimit );
    }





typedef struct MaxiginMemRec {
        void        *pointer;
        int          numBytes;
        const char  *description;
    } MaxiginMemRec;


#define  MAXIGIN_MAX_MEM_RECORDS  1024

static  MaxiginMemRec  mx_memRecords[ MAXIGIN_MAX_MEM_RECORDS ];

static  int            mx_numMemRecords            =  0;
static  int            mx_totalMemoryRecordsBytes  =  0;


void maxigin_initRegisterStaticMemory( void        *inPointer,
                                       int          inNumBytes,
                                       const char  *inDescription ) {
    
    if( ! mx_areWeInMaxiginGameInitFunction ) {
        mingin_log( "Game tried to call maxigin_initRegisterStaticMemory "
                    "from outside of maxiginGame_init\n" );
        return;
        }
    
    if( mx_numMemRecords >= MAXIGIN_MAX_MEM_RECORDS ) {
        maxigin_logInt( "Game tried to register more than max memory records: ",
                        MAXIGIN_MAX_MEM_RECORDS );
        return;
        }
    mx_memRecords[ mx_numMemRecords ].pointer      =  inPointer;
    mx_memRecords[ mx_numMemRecords ].numBytes     =  inNumBytes;
    mx_memRecords[ mx_numMemRecords ].description  =  inDescription;

    mx_numMemRecords ++;
    mx_totalMemoryRecordsBytes += inNumBytes;
    }







static  const char   *mx_saveGameDataStoreName  =  "maxigin_save.bin";



static char *mx_getMemRecordsFingerprint( int  *outTotalMemBytes ) {
    
    enum{  FINGERPRINT_LENGTH  =  10,
           HEX_LENGTH          =  FINGERPRINT_LENGTH * 2 + 1  };
    
    static  unsigned char  fingerprintBuffer[ FINGERPRINT_LENGTH ];
    static  char           hexBuffer[ HEX_LENGTH ];

    MaxiginFlexHashState  s;
    int                   i;
    int                   totalNumBytes  =  0;

    
    maxigin_flexHashInit( &s,
                          FINGERPRINT_LENGTH,
                          fingerprintBuffer );
    
    for( i = 0;
         i < mx_numMemRecords;
         i ++ ) {
        
        totalNumBytes += mx_memRecords[i].numBytes;
        
        maxigin_flexHashAdd(
            &s,
            maxigin_stringLength( mx_memRecords[i].description ),
            (unsigned char *)( mx_memRecords[i].description ) );
        }
    *outTotalMemBytes = totalNumBytes;

    maxigin_flexHashFinish( &s );

    maxigin_hexEncode( FINGERPRINT_LENGTH,
                       fingerprintBuffer, 
                       hexBuffer );
    
    return hexBuffer;
    }




/*
  Reads a \0-terminated string from data store.

  inMaxBytes is the length of the buffer, including the \0 byte for termination.

  Returns 1 on success, 0 on failure.
*/
static char mx_readStringFromPersistData( int    inStoreReadHandle,
                                          int    inMaxBytes,
                                          char  *inBuffer ) {
    int  i        =  0;

    int  readNum  =  mingin_readPersistData(
                         inStoreReadHandle,
                         1,
                         (unsigned char *)&( inBuffer[i] ) );
    
    while( readNum == 1
           &&
           i < inMaxBytes - 1
           &&
           inBuffer[i] != '\0' ) {
        i++;
        readNum = mingin_readPersistData( inStoreReadHandle,
                                          1,
                                          (unsigned char *)&( inBuffer[i] ) );
        }

    if( readNum == 0
        &&
        i > 0 ) {
        /* read some chars, but last read hit EOF, back up */
        i --;
        }
    else if( readNum == 0
             &&
             i == 0 ) {
        /* never read any chars */
        return 0;
        }
    
    if( readNum == 1
        &&
        inBuffer[i] != '\0' ) {
        /* didn't find termination in data store
           because string was too long for buffer */
        mingin_log( "Error:  Buffer overflow when trying to read string from "
                    "persistent data store.\n" );
        return 0;
        }
    else if( readNum == 0
             &&
             inBuffer[i] != '\0' ) {
        /* reached end of data store without finding termination byte
           special case:  a data store that only contains one string, with
           no termination at the end (to make file editable in a text editor)
           Terminate our read string and return it */

        if( i < inMaxBytes - 1 ) {
            inBuffer[ i + 1 ] = '\0';
            return 1;
            }

        /* reached end of data store AND we reached end of buffer?
           While loop above should prevent this */
            
        mingin_log( "Error:  Reading string from persistent data store reached "
                    "unexpected case\n" );
        return 0;
        }
    else if( readNum == -1 ) {
        mingin_log( "Error:  Got read failure when trying to read string "
                    "from persistent data store.\n" );
        return 0;
        }

    return 1;
    }



/*
  Reads a \0-terminated short string (< 64 chars long) into a static buffer.

  Returns 0 on failure.
*/
static const char *mx_readShortStringFromPersistData( int  inStoreReadHandle ) {

    enum{  BUFFER_LEN  =  64  };
    
    static  char  buffer[ BUFFER_LEN ];
    
    char  success;
    
    
    success = mx_readStringFromPersistData( inStoreReadHandle,
                                            BUFFER_LEN,
                                            buffer );
    if( success ) {
        return buffer;
        }
    else {
        return 0;
        } 
    }



typedef int (*MXDataReadFunction)( int             inBulkOrPersistDataHandle,
                                   int             inNumBytesToRead,
                                   unsigned char  *inByteBuffer );


/*
  Reads a whitespace-terminated short string token (< 64 chars long) into a
  static buffer.

  Skips any whitespace before the token, and consumes the first whitespace
  character after the token.

  Valid whitespace includes ' ', '\n', '\r', and '\t'

  Has 10 internal buffers that it uses, round-robin, for interleaved calls
  
  Returns \0-terminated string token with no trailing whitespace
  Returns 0 on failure.
*/
static const char *mx_readShortTokenFromDataFunction(
                       int                 inReadHandle,
                       MXDataReadFunction  inReadFunction ) {

    enum{         NUM_BUFFERS  =  10,
                  BUFFER_LEN   =  64  };
    int           i            =   0;
    int           readNum;
    char         *returnVal;
    char          c;
    
    static  char  buffer[NUM_BUFFERS][ BUFFER_LEN ];
    static  int   n                                   =  0;
    

    /* skip white space */
    readNum = inReadFunction( inReadHandle,
                                   1,
                                   (unsigned char *)&( c ) );

    while( readNum == 1
           &&
           ( c == '\0'
             ||
             c == ' '
             ||
             c == '\n'
             ||
             c == '\r'
             ||
             c == '\t' ) ) {

        readNum = inReadFunction( inReadHandle,
                                       1,
                                       (unsigned char *)&( c ) );
        }

    if( readNum != 1 ) {
        /* read to end without finding anything but spaces */
        return 0;
        }

    /* put first non-whitespace in our buffer */
    buffer[n][i] = c;

    i++;

    
    /* now continue filling buffer with non-whitespace tokens */
    
    readNum = inReadFunction( inReadHandle,
                                   1,
                                   (unsigned char *)&( buffer[n][i] ) );
    
    while( readNum == 1
           &&
           i < BUFFER_LEN - 1
           &&
           buffer[n][i] != '\0'
           &&
           buffer[n][i] != ' '
           &&
           buffer[n][i] != '\n'
           &&
           buffer[n][i] != '\r'
           &&
           buffer[n][i] != '\t' ) {
        i++;
        readNum = inReadFunction( inReadHandle,
                                       1,
                                       (unsigned char *)&( buffer[n][i] ) );
        }

    if( readNum == 0
        &&
        i > 0 ) {
        /* read some chars, but last read hit end of data, back up */
        i --;
        }
    else if( readNum == 0
             &&
             i == 0 ) {
        /* never read any chars */
        return 0;
        }
    
    if( readNum == 1
        &&
        buffer[n][i] != '\0'
        &&
        buffer[n][i] != ' '
        &&
        buffer[n][i] != '\n'
        &&
        buffer[n][i] != '\r'
        &&
        buffer[n][i] != '\t' ) {
        /* didn't find termination in data store
           because string was too long for buffer */
        mingin_log( "Error:  Buffer overflow when trying to read string "
                    "token from bulk data store.\n" );
        return 0;
        }
    else if( readNum == 0
             &&
             buffer[n][i] != '\0'
             &&
             buffer[n][i] != ' '
             &&
             buffer[n][i] != '\n'
             &&
             buffer[n][i] != '\r'
             &&
             buffer[n][i] != '\t' ) {
        /* reached end of data store without finding whitespace
           or termination byte
           special case:  a data store that only contains one string, with
           no whitespace at end
           Terminate our read string and return it */

        if( i < BUFFER_LEN - 1 ) {
            buffer[n][ i + 1 ] = '\0';

            returnVal = buffer[n];
            
            n++;

            if( n >= NUM_BUFFERS ) {
                n = 0;
                }
            
            return returnVal;
            }

        /* reached end of data store AND we reached end of buffer?
           While loop above should prevent this */
            
        mingin_log( "Error:  Reading string token from bulk data reached "
                    "unexpected case\n" );
        return 0;
        }
    else if( readNum == -1 ) {
        
        mingin_log( "Error:  Got read failure when trying to read string "
                    "token from bulk data.\n" );
        return 0;
        }

    /* got here, safe to terminate buffer at first whitespace character
       found */
    buffer[n][i] = '\0';

    returnVal = buffer[n];
    
    n++;

    if( n >= NUM_BUFFERS ) {
        n = 0;
        }

    return returnVal; 
    }



static const char *mx_readShortTokenFromBulkData( int  inBulkReadHandle ) {
    return mx_readShortTokenFromDataFunction( inBulkReadHandle,
                                              mingin_readBulkData );
    }



static const char *mx_readShortTokenFromPersistentData(
                       int  inStoreReadHandle ) {
    
    return mx_readShortTokenFromDataFunction( inStoreReadHandle,
                                              mingin_readPersistData );
    }



/*
  Reads a \0-terminated string representation of an int from data store.

  Returns 1 on success, 0 on failure.
*/
static char mx_readIntFromPersistData( int   inStoreReadHandle,
                                       int  *outInt ) {
    
    const char  *read  =  mx_readShortStringFromPersistData( inStoreReadHandle );

    if( read == 0 ) {
        return 0;
        }
    
    *outInt = maxigin_stringToInt( read );

    return 1;
    }


/*
  Reads a whitespace-delimited string representation of an int from
  a bulk resource.

  Skips any whitespace before the int, and consumes the first whitespace
  character after the int.

  Returns 1 on success, 0 on failure.
*/
static char mx_readIntTokenFromBulkData( int   inBulkReadHandle,
                                         int  *outInt ) {
    
    const char  *read  =  mx_readShortTokenFromBulkData( inBulkReadHandle );

    if( read == 0 ) {
        return 0;
        }
    
    *outInt = maxigin_stringToInt( read );

    return 1;
    }



/*
  Writes a \0-terminated string to data store, including the \0 termination.

  Returns 1 on success, 0 on failure.
*/
static char mx_writeStringToPeristentData( int          inStoreWriteHandle,
                                           const char  *inString ) {
    
    return mingin_writePersistData( inStoreWriteHandle,
                                    maxigin_stringLength( inString ) + 1,
                                    (unsigned char*)inString );
    }


/*
  Writes a string to data store, not including the \0 termination, and
  followed by a space.

  Returns 1 on success, 0 on failure.
*/
static char mx_writeStringTokenToPeristentData( int          inStoreWriteHandle,
                                                const char  *inString ) {
    
    char  success  =
        mingin_writePersistData( inStoreWriteHandle,
                                 maxigin_stringLength( inString ),
                                 (unsigned char*)inString );

    if( ! success ) {
        return success;
        }
    success = mingin_writePersistData( inStoreWriteHandle,
                                       1,
                                       (unsigned char*)( " " ) );

    return success;
    }



/*
  Writes a \0-terminated string representation of an int to data store.

  Returns 1 on success, 0 on failure.
*/
static char mx_writeIntToPeristentData( int  inStoreWriteHandle,
                                        int  inInt ) {
    
    return mx_writeStringToPeristentData( inStoreWriteHandle,
                                          maxigin_intToString( inInt ) );
    }




static  unsigned char  mx_intPadding[ MAXIGIN_PADDED_INT_LENGTH ];




static char mx_writePaddedIntToPerisistentData( int  inStoreWriteHandle,
                                                int  inInt ) {
    
    const char  *intString  =  maxigin_intToString( inInt );
    char         success;
    int          b          =  0;
    int          len;
    
    success = mingin_writePersistData( inStoreWriteHandle,
                                       maxigin_stringLength( intString ),
                                       (unsigned char*)intString );

    if( ! success ) {
        return 0;
        }
    
    /* pad with \0     */
    len = maxigin_stringLength( intString );
    
    while( len < MAXIGIN_PADDED_INT_LENGTH ) {
        mx_intPadding[b] = '\0';
        len++;
        b++;
        }

    /* write padding out */
    return mingin_writePersistData( inStoreWriteHandle,
                                    b,
                                    mx_intPadding );
    }



static char mx_readPaddedIntFromPeristentData( int   inStoreReadHandle,
                                               int  *outInt ) {
    
    int  numRead  =  mingin_readPersistData( inStoreReadHandle,
                                             MAXIGIN_PADDED_INT_LENGTH,
                                             mx_intPadding );

    if( numRead != MAXIGIN_PADDED_INT_LENGTH ){
        return 0;
        }

    *outInt = maxigin_stringToInt( (char *)mx_intPadding );
    return 1;
    }



static  const char  *mx_resourceCacheName  =  "maxigin_resourceCache.bin";


static void mx_resourceCacheReadFailed( int  inReadHandle ) {
    mingin_endReadPersistData( inReadHandle );

    mingin_deletePersistData( mx_resourceCacheName );

    mx_numSpriteBytesUsed = 0;
    mx_numSprites         = 0;
    mx_numStripSubSprites = 0;
    mx_numSpriteStrips    = 0;

    mx_numSoundBytes   = 0;
    mx_numSoundEffects = 0;

    mingin_log( "Failed to read from resource cache: " );
    mingin_log( mx_resourceCacheName );
    mingin_log( "\n" );
    }



static void mx_initResourceCache( void ) {

    int  numBytes;
    int  readHandle;

    static char  fingerprintBuffer[ 64 ];

    if( maxigin_readFlagSetting( "maxigin_disableResourceCache.ini",
                                 0 ) ) {
        /* if we're in development and hot-reloading a bunch of sprites
           while working on them, we might set this flag.
           That means the cache is likely stale, so delete it for now,
           until the flag is turned off later and the cache can be regenerated */
        
        mingin_deletePersistData( mx_resourceCacheName );
        
        return;
        }

   

    readHandle =  mingin_startReadPersistData( mx_resourceCacheName,
                                               &numBytes );

    if( readHandle != -1 ) {

        int  readInt;

        if( maxigin_readBulkDataStringToken( "resourceCacheFingerprint.txt",
                                             sizeof( fingerprintBuffer ),
                                             fingerprintBuffer ) ) {
            /* a fingerprint file is present
               make sure our resource cache header matches it */

            const char  *readFingerprint =
                mx_readShortTokenFromPersistentData( readHandle );

            if( readFingerprint == 0 ) {
                mx_resourceCacheReadFailed( readHandle );
                return;
                }

            if( ! maxigin_stringsEqual( readFingerprint,
                                        fingerprintBuffer ) ) {
                mx_resourceCacheReadFailed( readHandle );
                return;
                }
            }
    
        
        if( ! mx_readIntFromPersistData( readHandle,
                                         & mx_numSpriteBytesUsed ) ) {
            mx_resourceCacheReadFailed( readHandle );
            return;
            }

        if( mx_numSpriteBytesUsed < 0
            ||
            mx_numSpriteBytesUsed > MAXIGIN_MAX_TOTAL_SPRITE_BYTES ) {
            maxigin_logInt(
                "Read num sprite bytes from resource cache out of range: ",
                mx_numSpriteBytesUsed );
            mx_resourceCacheReadFailed( readHandle );
            return;
            }
        
        if( mx_numSpriteBytesUsed
            !=
            mingin_readPersistData(
                readHandle,
                mx_numSpriteBytesUsed,
                mx_spriteBytes ) ) {
                
            mx_resourceCacheReadFailed( readHandle );
            return;
            }

        if( ! mx_readIntFromPersistData( readHandle,
                                         &readInt ) ) {
            mx_resourceCacheReadFailed( readHandle );
            return;
            }

        if( readInt != sizeof( MaxiginSprite ) ) {
            mx_resourceCacheReadFailed( readHandle );
            return;
            }
        
        if( ! mx_readIntFromPersistData( readHandle,
                                         &mx_numSprites ) ) {
            mx_resourceCacheReadFailed( readHandle );
            return;
            }

        if( mx_numSprites < 0
            ||
            mx_numSprites > MAXIGIN_MAX_NUM_SPRITES ) {

            maxigin_logInt(
                "Read num sprite from resource cache out of range: ",
                mx_numSprites );
            
            mx_resourceCacheReadFailed( readHandle );
            return;
            }


        if( mx_numSprites * (int)sizeof( MaxiginSprite )
            !=
            mingin_readPersistData(
                readHandle,
                mx_numSprites * (int)sizeof( MaxiginSprite ),
                (unsigned char *)mx_sprites ) ) {
                
            mx_resourceCacheReadFailed( readHandle );
            return;
            }


        if( ! mx_readIntFromPersistData( readHandle,
                                         &readInt ) ) {
            mx_resourceCacheReadFailed( readHandle );
            return;
            }

        if( readInt != (int)sizeof( int ) ) {
            mx_resourceCacheReadFailed( readHandle );
            return;
            }

        if( ! mx_readIntFromPersistData( readHandle,
                                         &mx_numStripSubSprites ) ) {
            mx_resourceCacheReadFailed( readHandle );
            return;
            }

        if( mx_numStripSubSprites < 0
            ||
            mx_numStripSubSprites > MAXIGIN_MAX_NUM_SPRITES ) {

            maxigin_logInt(
                "Read num strip sub sprites from resource cache out of range: ",
                mx_numStripSubSprites );
            
            mx_resourceCacheReadFailed( readHandle );
            return;
            }
        

        if( mx_numStripSubSprites * (int)sizeof( int )
            !=
            mingin_readPersistData(
                readHandle,
                mx_numStripSubSprites * (int)sizeof( int ),
                (unsigned char *)mx_stripSubSprites ) ) {
                
            mx_resourceCacheReadFailed( readHandle );
            return;
            }

        if( ! mx_readIntFromPersistData( readHandle,
                                         &readInt ) ) {
            mx_resourceCacheReadFailed( readHandle );
            return;
            }

        if( readInt != (int)sizeof( MaxiginSpriteStrip ) ) {
            mx_resourceCacheReadFailed( readHandle );
            return;
            }

        if( ! mx_readIntFromPersistData( readHandle,
                                         &mx_numSpriteStrips ) ) {
            mx_resourceCacheReadFailed( readHandle );
            return;
            }

        
        if( mx_numSpriteStrips < 0
            ||
            mx_numSpriteStrips > MAXIGIN_MAX_NUM_SPRITE_STRIPS ) {

            maxigin_logInt(
                "Read num sprite strips from resource cache out of range: ",
                mx_numSpriteStrips );
            
            mx_resourceCacheReadFailed( readHandle );
            return;
            }

        if( mx_numSpriteStrips * (int)sizeof( MaxiginSpriteStrip )
            !=
            mingin_readPersistData(
                readHandle,
                mx_numSpriteStrips * (int)sizeof( MaxiginSpriteStrip ),
                (unsigned char *)mx_spriteStrips ) ) {
                
            mx_resourceCacheReadFailed( readHandle );
            return;
            }



        
        
        /* next sound effects block */

        
        if( ! mx_readIntFromPersistData( readHandle,
                                         & mx_numSoundBytes ) ) {
            mx_resourceCacheReadFailed( readHandle );
            return;
            }

        if( mx_numSoundBytes < 0
            ||
            mx_numSoundBytes > MAXIGIN_MAX_TOTAL_SOUND_BYTES ) {
            maxigin_logInt(
                "Read num sound bytes from resource cache out of range: ",
                mx_numSoundBytes);
            mx_resourceCacheReadFailed( readHandle );
            return;
            }
        
        if( mx_numSoundBytes
            !=
            mingin_readPersistData(
                readHandle,
                mx_numSoundBytes,
                mx_soundBytes ) ) {
                
            mx_resourceCacheReadFailed( readHandle );
            return;
            }

        if( ! mx_readIntFromPersistData( readHandle,
                                         &readInt ) ) {
            mx_resourceCacheReadFailed( readHandle );
            return;
            }

        if( readInt != sizeof( MaxiginSoundEffect ) ) {
            mx_resourceCacheReadFailed( readHandle );
            return;
            }
        
        if( ! mx_readIntFromPersistData( readHandle,
                                         &mx_numSoundEffects ) ) {
            mx_resourceCacheReadFailed( readHandle );
            return;
            }

        if( mx_numSoundEffects < 0
            ||
            mx_numSoundEffects > MAXIGIN_MAX_NUM_SOUND_EFFECTS ) {

            maxigin_logInt(
                "Read num sounds from resource cache out of range: ",
                mx_numSoundEffects );
            
            mx_resourceCacheReadFailed( readHandle );
            return;
            }


        if( mx_numSoundEffects * (int)sizeof( MaxiginSoundEffect )
            !=
            mingin_readPersistData(
                readHandle,
                mx_numSoundEffects * (int)sizeof( MaxiginSoundEffect ),
                (unsigned char *)mx_soundEffects ) ) {
                
            mx_resourceCacheReadFailed( readHandle );
            return;
            }
        

        mingin_endReadPersistData( readHandle );


        mx_resourceCacheLoaded         = 1;
        mx_nextCachedSpriteHandle      = 0;
        mx_nextCachedSpriteStripHandle = 0;
        mx_nextCachedSoundHandle       = 0;

        mingin_log( "Loaded cached sprite and sound data.\n" );
        }

    }



static void mx_resourceCacheWriteFailed( int  inWriteHandle ) {
    mingin_endWritePersistData( inWriteHandle );

    mingin_deletePersistData( mx_resourceCacheName );

    mingin_log( "Failed to write to resource cache: " );
    mingin_log( mx_resourceCacheName );
    mingin_log( "\n" );
    }

    
static void mx_finalizeResourceCache( void ) {

    if( maxigin_readFlagSetting( "maxigin_disableResourceCache.ini",
                                 0 ) ) {
        return;
        }

    if( mx_resourceCacheBad ) {
        mingin_log( "Deleting bad resource cache.  "
                    "Cache will be regenerated on "
                    "next run.\n" );
        mingin_deletePersistData( mx_resourceCacheName );
        }

    if( ! mx_resourceCacheLoaded ) {

        /* generate a new resource cache and save it */

        int  writeHandle  =
            mingin_startWritePersistData( mx_resourceCacheName );

        mingin_log( "Regenerating new resource cache "
                    "from good sprite and sound data.\n" );
        
        if( writeHandle != -1 ) {

            static char  fingerprintBuffer[ 64 ];

            if( maxigin_readBulkDataStringToken(
                    "resourceCacheFingerprint.txt",
                    sizeof( fingerprintBuffer ),
                    fingerprintBuffer ) ) {
                /* include fingerprint as first thing in cache file header */

                /* note that we don't generate this fingerprint ourselves
                   instead, it is an opaque string that is changed during
                   the build process whenever the resource cache should be
                   rebuilt.

                   This allows the resource cache to be read quickly without
                   a lot of cross-checking against the actual sprite files
                   in the file system.

                   Build tools can use this fingerprint file to force
                   us to rebuild the resource cache when sprite files have
                   changed. */

                if( ! mx_writeStringToPeristentData( writeHandle,
                                                     fingerprintBuffer ) ) {
                    mx_resourceCacheWriteFailed( writeHandle );
                    return;
                    }
                }
            

            if( ! mx_writeIntToPeristentData( writeHandle,
                                              mx_numSpriteBytesUsed ) ) {
                mx_resourceCacheWriteFailed( writeHandle );
                return;
                }

            if( ! mingin_writePersistData( writeHandle,
                                           mx_numSpriteBytesUsed,
                                           mx_spriteBytes ) ) {
                
                mx_resourceCacheWriteFailed( writeHandle );
                return;
                }

            if( ! mx_writeIntToPeristentData(
                    writeHandle,
                    (int)sizeof( MaxiginSprite ) ) ) {
                
                mx_resourceCacheWriteFailed( writeHandle );
                return;
                }
            
            if( ! mx_writeIntToPeristentData( writeHandle,
                                              mx_numSprites ) ) {
                mx_resourceCacheWriteFailed( writeHandle );
                return;
                }

            if( ! mingin_writePersistData(
                    writeHandle,
                    mx_numSprites * (int)sizeof( MaxiginSprite ),
                    (unsigned char *)mx_sprites ) ) {
                
                mx_resourceCacheWriteFailed( writeHandle );
                return;
                }

            if( ! mx_writeIntToPeristentData( writeHandle,
                                              (int)sizeof( int ) ) ) {
                mx_resourceCacheWriteFailed( writeHandle );
                return;
                }
            
            if( ! mx_writeIntToPeristentData( writeHandle,
                                              mx_numStripSubSprites ) ) {
                mx_resourceCacheWriteFailed( writeHandle );
                return;
                }
            
            if( ! mingin_writePersistData(
                    writeHandle,
                    mx_numStripSubSprites * (int)sizeof( int ),
                    (unsigned char *)mx_stripSubSprites ) ) {
                
                mx_resourceCacheWriteFailed( writeHandle );
                return;
                }

            if( ! mx_writeIntToPeristentData(
                    writeHandle,
                    (int)sizeof( MaxiginSpriteStrip ) ) ) {
                
                mx_resourceCacheWriteFailed( writeHandle );
                return;
                }
            
            if( ! mx_writeIntToPeristentData( writeHandle,
                                              mx_numSpriteStrips ) ) {
                mx_resourceCacheWriteFailed( writeHandle );
                return;
                }

            if( ! mingin_writePersistData(
                    writeHandle,
                    mx_numSpriteStrips * (int)sizeof( MaxiginSpriteStrip ),
                    (unsigned char *)mx_spriteStrips ) ) {
                
                mx_resourceCacheWriteFailed( writeHandle );
                return;
                }


            /* next, sound data */

            if( ! mx_writeIntToPeristentData( writeHandle,
                                              mx_numSoundBytes ) ) {
                mx_resourceCacheWriteFailed( writeHandle );
                return;
                }

            if( ! mingin_writePersistData( writeHandle,
                                           mx_numSoundBytes,
                                           mx_soundBytes ) ) {
                
                mx_resourceCacheWriteFailed( writeHandle );
                return;
                }

            if( ! mx_writeIntToPeristentData(
                    writeHandle,
                    (int)sizeof( MaxiginSoundEffect ) ) ) {
                
                mx_resourceCacheWriteFailed( writeHandle );
                return;
                }
            
            if( ! mx_writeIntToPeristentData( writeHandle,
                                              mx_numSoundEffects ) ) {
                mx_resourceCacheWriteFailed( writeHandle );
                return;
                }

            if( ! mingin_writePersistData(
                    writeHandle,
                    mx_numSoundEffects * (int)sizeof( MaxiginSoundEffect ),
                    (unsigned char *)mx_soundEffects ) ) {
                
                mx_resourceCacheWriteFailed( writeHandle );
                return;
                }
            

            mingin_endWritePersistData( writeHandle );
            }
        }
    }



/* returns 1 on success, 0 on failure */
static char mx_saveGameToDataStore( int  inStoreWriteHandle ) {
    
    char  *fingerprint;
    int    numTotalBytes;
    char   success;
    int    i;

    fingerprint = mx_getMemRecordsFingerprint( &numTotalBytes );


    success = mx_writeIntToPeristentData( inStoreWriteHandle,
                                          numTotalBytes );

    if( ! success ) {
        
MAXIGIN_SAVED_GAME_WRITE_FAILURE:
        
        mingin_log( "Failed to write to saved game data to data store.\n" );
        
        return 0;
        }


    success = mx_writeIntToPeristentData( inStoreWriteHandle,
                                          mx_numMemRecords );

    if( ! success ) {
        goto MAXIGIN_SAVED_GAME_WRITE_FAILURE;
        }

    
    success = mx_writeStringToPeristentData( inStoreWriteHandle,
                                             fingerprint );
    
    if( ! success ) {
        goto MAXIGIN_SAVED_GAME_WRITE_FAILURE;
        }

    /* first write all the descriptions and sizes
       on loading, we can bail out if these don't match, before
       overwriting anything */
    for( i = 0;
         i < mx_numMemRecords;
         i ++ ) {
        
        const char *des = mx_memRecords[i].description;
    
        success = mx_writeStringToPeristentData( inStoreWriteHandle,
                                                 des );

        if( ! success ) {
            goto MAXIGIN_SAVED_GAME_WRITE_FAILURE;
            }
        
        success = mx_writeIntToPeristentData( inStoreWriteHandle,
                                              mx_memRecords[i].numBytes );
        if( ! success ) {
            goto MAXIGIN_SAVED_GAME_WRITE_FAILURE;
            }
        }

    /* now write the actual memory regions */
    for( i = 0;
         i < mx_numMemRecords;
         i ++ ) {
        
        /* write numBytes from memory location into storage */
        success = mingin_writePersistData(
            inStoreWriteHandle,
            mx_memRecords[i].numBytes,
            (unsigned char*)mx_memRecords[i].pointer );
        
        if( ! success ) {
            goto MAXIGIN_SAVED_GAME_WRITE_FAILURE;
            }
        }

    return 1;
    }



static void mx_saveGame( void ) {
    
    int  outHandle;

    if( ! mx_hotReloadSavingEnabled ) {

        mingin_log( "Saving game state disabled, skipping\n" );
        return;
        }
        
    
    if( mx_numMemRecords == 0 ) {
        return;
        }
    
    outHandle = mingin_startWritePersistData( mx_saveGameDataStoreName );

    if( outHandle == -1 ) {
        maxigin_logString( "Failed to open saved game for writing: ",
                           mx_saveGameDataStoreName );
        return;
        }

    mx_saveGameToDataStore( outHandle );
    
    mingin_endWritePersistData( outHandle );

    mingin_log( "Saved game.\n" );
    }



/* returns 1 on success, 0 on failure, -1 on corruption */
static int mx_restoreStaticMemoryFromDataStore( int inStoreReadHandle ) {
    
    char        *fingerprint;
    int          numTotalBytes;
    int          readNumTotalBytes;
    int          readNumMemRecords;
    char         success;
    int          i;
    const char  *readFingerprint;

    if( mx_numMemRecords == 0 ) {
        return 0;
        }
    
    fingerprint = mx_getMemRecordsFingerprint( &numTotalBytes );

    maxigin_logInt( "Registered live static memory total bytes:  ",
                    numTotalBytes );
 
    success = mx_readIntFromPersistData( inStoreReadHandle,
                                         &readNumTotalBytes );

    if( ! success ) {
        mingin_log( "Failed to read total num bytes from save data.\n" );
        return 0;
        }

    if( readNumTotalBytes != numTotalBytes ) {
        mingin_log( "Save data does not match current total memory bytes, "
                    "ignoring.\n" );
        
        maxigin_logInt( "Save data has numTotalBytes = ",
                        readNumTotalBytes );
        
        maxigin_logInt( "Current live numTotalBytes = ",
                        numTotalBytes );
        
        return 0;
        }

    success = mx_readIntFromPersistData( inStoreReadHandle,
                                         &readNumMemRecords );

    if( ! success ) {
        mingin_log( "Failed to read num memory records from save data.\n" );
        return 0;
        }
    
    if( readNumMemRecords != mx_numMemRecords ) {
        mingin_log( "Save data does not match current mx_numMemRecords, "
                    "ignoring.\n" );
        
        maxigin_logInt( "Save data has mx_numMemRecords = ",
                        readNumMemRecords );
        
        maxigin_logInt( "Current live mx_numMemRecords = ",
                        mx_numMemRecords );
        
        return 0;
        }
    


    readFingerprint = mx_readShortStringFromPersistData( inStoreReadHandle );
    
    if( readFingerprint == 0 ) {
        mingin_log( "Failed to read fingerprint from save data.\n" );
        return 0;
        }
    
    
    if( ! maxigin_stringsEqual( fingerprint,
                                readFingerprint ) ) {
        
        mingin_log( "Save data does not match current memory fingerprint, "
                    "ignoring.\n" );
        
        maxigin_logString( "Save data has fingerprint = ",
                           readFingerprint );
        
        maxigin_logString( "Current live has fingerprint = ",
                           fingerprint );
        
        return 0;
        }

    /* now read the memory records from the saved data */

    /* first read the descriptions and sizes to make sure they all match */
    for( i = 0;
         i < mx_numMemRecords;
         i ++ ) {
        
        const char *liveDes = mx_memRecords[i].description;
        const char *readDes =
            mx_readShortStringFromPersistData( inStoreReadHandle );
        
        int readNumBytes;
        
        if( readDes == 0 ) {
            maxigin_logInt( "Failed to read saved description for record # = ",
                            i );
            return 0;
            }
        
        if( ! maxigin_stringsEqual( liveDes,
                                    readDes ) ) {
            maxigin_logInt( "Save data has wrong description for record # = ",
                            i );
            
            maxigin_logString( "Save data has description = ",
                               readDes );

            maxigin_logString( "Live description = ",
                               liveDes );
            
            return 0;
            }
        
        
        success = mx_readIntFromPersistData( inStoreReadHandle,
                                             &readNumBytes );
        
        if( ! success ) {
            maxigin_logInt( "Failed to read saved numBytes for record # = ",
                            i );
            return 0;
            }

        if( readNumBytes != mx_memRecords[i].numBytes ) {
            maxigin_logInt( "Save data has wrong numBytes for record # = ",
                            i );
            
            maxigin_logInt( "Save data has numBytes = ",
                            readNumBytes );

            maxigin_logInt( "Live numBytes = ",
                            mx_memRecords[i].numBytes );

            return 0;
            }

        }

    
    /* Now it's safe to reach the memory regions into memory
       since everything above matches */
    
    for( i = 0;
         i < mx_numMemRecords;
         i ++ ) {
        
        /* read numBytes from memory location into storage */
        int numRead = mingin_readPersistData(
            inStoreReadHandle,
            mx_memRecords[i].numBytes,
            (unsigned char*)mx_memRecords[i].pointer );
        
        if( numRead !=  mx_memRecords[i].numBytes ) {
            /* Note that in this failure case, we may have partially
               written over the default starting value in the memory,
               since the save file was truncated.  There's not much we
               can do about this case.  Even if we were to record
               and restore the original value before attempting to load,
               we could still end up in an inconsistent state (since
               other already-loaded values may depend on this value),
               and we don't want to keep a whole snapshot of the complete
               default memory state (do we?) and waste RAM like that.

               We should return a hard error condition in this case,
               and let the game preset the situation to the user.
            */
            
            maxigin_logInt(
                "Failed to read memory data from save data for record # = ", i );

            /* corruption error condition
               memory is now in an incosistent state */
            return -1;
            }
        }

    return 1;
    }



static void mx_checkStartupPlaybackResume( void ) {

    char  resume  =  maxigin_readFlagSetting( "maxigin_resumePlayback.ini",
                                              0 );
    int   pos;
    char  playbackSuccess;
    
    if( ! resume ) {
        return;
        }

    pos = maxigin_readIntSetting( "maxigin_resumePlaybackPos.ini",
                                  -1 );

    if( pos == -1 ) {
        return;
        }

    
    mx_playbackBlockForwardSounds = 1;
    
    playbackSuccess = mx_initPlayback();

    if( ! playbackSuccess ) {
        mx_playbackBlockForwardSounds = 0;
        return;
        }

    /* jump to saved step */
    mx_playbackJumpToStep( pos );

    mx_playbackBlockForwardSounds = 0;

    
    /* start paused in that spot
       
       This is very useful when hot-reloading to tweak the position
       of something mid-move */

    mx_playbackSpeed =
        maxigin_readIntSetting( "maxigin_resumePlaybackSpeed.ini",
                                1 );
    
    
    mx_playbackDirection =
        (char)maxigin_readIntSetting( "maxigin_resumePlaybackDirection.ini",
                                      1 );
    
        
    mx_playbackPaused =
        (char)maxigin_readIntSetting( "maxigin_resumePlaybackPaused.ini",
                                      1 );
    

    /* sound speed to 0 when paused */
    if( mx_playbackPaused ) {
        mx_setSoundSpeedAndDirection( 0,
                                      mx_playbackDirection );
        }
    else {
        mx_setSoundSpeedAndDirection( mx_playbackSpeed,
                                      mx_playbackDirection );
        }

    mx_loadLoopPoints();
    
    }



/* returns a unique recovery file name in a static buffer */
static const char *mx_getBadSaveRecoveryFileName( void );



char maxigin_initRestoreStaticMemoryFromLastRun( void ) {
    
    int  success;

    int  storeSize;
    int  readHandle;
    
    if( ! mx_areWeInMaxiginGameInitFunction ) {
        mingin_log( "Game tried to call "
                    "maxigin_initRestoreStaticMemoryFromLastRun "
                    "from outside of maxiginGame_init\n" );
        return 1;
        }
    
    readHandle = mingin_startReadPersistData( mx_saveGameDataStoreName,
                                              &storeSize );

    if( readHandle == -1 ) {
        maxigin_logString( "Failed to open saved game for reading: ",
                           mx_saveGameDataStoreName );
        return 1;
        }

    success = mx_restoreStaticMemoryFromDataStore( readHandle );

    mingin_endReadPersistData( readHandle );
    

    if( success != 1 ) {

        const char  *backupString  =  mx_getBadSaveRecoveryFileName();
        
        maxigin_logString( "Saved game file mismatch, moving it to: ",
                           backupString );
        
        if( ! mingin_renamePersistData( mx_saveGameDataStoreName,
                                        backupString ) ) {
            mingin_log( "Moving saved game file failed, trying to delete\n" );

            mingin_deletePersistData( mx_saveGameDataStoreName );
            }

        if( success == -1 ) {
            mingin_log( "Corrupted saved game file left us with "
                        "an inconsistent memory state\n" );
            return 0;
            }
        else {
            return 1;
            }
        }
    mingin_log( "Restored live memory from saved game data.\n" );


    mx_checkStartupPlaybackResume();

    return 1;
    }







#if( MAXIGIN_ENABLE_RECORDING == 0 )
    /* recording is off, shrink our recording buffer down to nothing */
    #undef   MAXIGIN_RECORDING_STATIC_MEMORY_MAX_BYTES
    #define  MAXIGIN_RECORDING_STATIC_MEMORY_MAX_BYTES  1
#endif


/*
  buffer for our last state represented in the recording data store
  and our current state, used for computing the next diff.
*/
static unsigned char mx_recordingBuffers[2][
    MAXIGIN_RECORDING_STATIC_MEMORY_MAX_BYTES ];

static  int          mx_latestRecordingIndex           =  -1;
static  int          mx_recordingDataStoreHandle       =  -1;
static  int          mx_recordingIndexDataStoreHandle  =  -1;

static  char         mx_diffRecordingEnabled           =  1;

static  int          mx_numDiffsSinceLastFullSnapshot  =  0;
static  int          mx_totalStepsRecorded             =  0;

static  const char  *mx_recordingMagicFooter           =  "MX_RECORDING";
static  char         mx_newPlaybackStarting            =  0;


/*
  Copies snapshot of memory into the next rotating slot of  mx_recordingBuffers
  and updates mx_latestRecordingIndex to continue the rotation.
*/
static void mx_copyMemoryIntoRecordingBuffer( void ) {
    
    int             r;
    int             b           =  0;
    int             nextBuffer  =  mx_latestRecordingIndex + 1;
    unsigned char  *buffer;

    if( nextBuffer > 1 ) {
        nextBuffer = 0;
        }

    buffer =  mx_recordingBuffers[ nextBuffer ];
    
    
    if( ! mx_diffRecordingEnabled ) {
        return;
        }

    for( r = 0;
         r < mx_numMemRecords;
         r ++ ) {

        int             rb          =  0;
        int             recSize     =  mx_memRecords[r].numBytes;
        unsigned char  *recPointer  =
                            (unsigned char*)( mx_memRecords[r].pointer );
        
        while( rb < recSize ) {
            buffer[b] = recPointer[ rb ];
            b++;
            rb++;
            }
        }
    
    mx_latestRecordingIndex = nextBuffer; 
    }



static void mx_closeRecordingDataStores( void ) {

    if( mx_recordingDataStoreHandle != -1 ) {
        mingin_endWritePersistData( mx_recordingDataStoreHandle );
        }
    if( mx_recordingIndexDataStoreHandle != -1 ) {
        mingin_endWritePersistData( mx_recordingIndexDataStoreHandle );
        }

    mx_recordingDataStoreHandle = -1;
    mx_recordingIndexDataStoreHandle = -1;

    mx_recordingRunning = 0;
    }



/* returns 1 on success, 0 on error */
static char mx_recordSoundEffectsTriggers( int (*inCountFunction)( void ),
                                           int (*inGetNextFunction)( int* ) ) {

    int   numSoundEffects;
    char  success;
    int   s;
    int   loudness;
    
    /* write number of sound effects */

    numSoundEffects = inCountFunction();

    success = mx_writeIntToPeristentData( mx_recordingDataStoreHandle,
                                          numSoundEffects );

    if( ! success ) {
        mingin_log( "Failed to write sound effects count "
                    "in recording\n" );
        
        return 0;
        }

    /* write handle of each just-started (or ended) sound effect, and clear it
       from list */
    s = inGetNextFunction( &loudness );
    
    while( s != -1 ) {
        success = mx_writeIntToPeristentData( mx_recordingDataStoreHandle,
                                              s );

        if( ! success ) {
            mingin_log( "Failed to write sound effect handle "
                        "in recording\n" );
            return 0;
            }
        
        success = mx_writeIntToPeristentData( mx_recordingDataStoreHandle,
                                              loudness );

        if( ! success ) {
            mingin_log( "Failed to write sound effect loudness "
                        "in recording\n" );
            return 0;
            }
        
        s = inGetNextFunction( &loudness );
        }

    return 1;
    }



/* returns 1 on success, 0 on error */
static char mx_recordJustStartedSoundEffects( void ) {

    return mx_recordSoundEffectsTriggers( mx_getNumJustStartedSoundEffects,
                                          mx_getNextJustStartedSoundEffect );
    }



/* returns 1 on success, 0 on error */
static char mx_recordJustEndedSoundEffects( void ) {

    return mx_recordSoundEffectsTriggers( mx_getNumJustEndedSoundEffects,
                                          mx_getNextJustEndedSoundEffect );
    }



/* returns 1 on success, 0 on error */
static char mx_recordLiveSoundEffects( void ) {

    int   numSoundEffects;
    char  success;
    int   s;

    static  int  handles[ MAXIGIN_MAX_NUM_PLAYING_SOUND_EFFECTS ];
    static  int  loudness[ MAXIGIN_MAX_NUM_PLAYING_SOUND_EFFECTS ];
    static  int  dataPositions[ MAXIGIN_MAX_NUM_PLAYING_SOUND_EFFECTS ];
    
    
    /* write number of sound effects */

    numSoundEffects = mx_getLiveSoundEffects( handles,
                                              loudness,
                                              dataPositions );

    success = mx_writeIntToPeristentData( mx_recordingDataStoreHandle,
                                          numSoundEffects );

    if( ! success ) {
        mingin_log( "Failed to write live sound effects count "
                    "in recording\n" );
        
        return 0;
        }

    
    /* write handle and position of each */
    for( s = 0;
         s < numSoundEffects;
         s ++ ) {

        success = mx_writeIntToPeristentData( mx_recordingDataStoreHandle,
                                              handles[ s ] );

        if( ! success ) {
            mingin_log( "Failed to write live sound effect handle "
                        "in recording\n" );
            return 0;
            }

        success = mx_writeIntToPeristentData( mx_recordingDataStoreHandle,
                                              loudness[ s ] );

        if( ! success ) {
            mingin_log( "Failed to write live sound effect loudness "
                        "in recording\n" );
            return 0;
            }

        success = mx_writeIntToPeristentData( mx_recordingDataStoreHandle,
                                              dataPositions[ s ] );

        if( ! success ) {
            mingin_log( "Failed to write live sound effect data position "
                        "in recording\n" );
            return 0;
            }
        }

    return 1;
    }



/*
  Writes a full memory snapshot to mx_recordingDataStoreHandle

  Does NOT copy current memory state into rotating memory buffer
*/
static void mx_recordFullMemorySnapshot( void ) {
    
    int   r;
    int   startPos  =
              mingin_getPersistDataPosition( mx_recordingDataStoreHandle );
    char  success;
    int   musicPos;
    
    if( startPos == -1 ) {
        mingin_log( "Failed to get current recording data store postion.\n" );

        mx_closeRecordingDataStores();
        return;
        }
    
        
    /* write the step number and starting pos of this full snapshot into our
       index data store
       use a padded int so that we can jump by 12 + 12 bytes to go
       "frame by frame" through the index.
    */
    
    success =
        mx_writePaddedIntToPerisistentData( mx_recordingIndexDataStoreHandle,
                                            mx_totalStepsRecorded );
    if( ! success ) {
        maxigin_logString(
            "Failed to write step number to recording index data: ",
            mx_recordingIndexDataStoreName );
        
        mx_closeRecordingDataStores();
        return;
        }

    
    success =
        mx_writePaddedIntToPerisistentData( mx_recordingIndexDataStoreHandle,
                                            startPos );
    if( ! success ) {
        maxigin_logString(
            "Failed to write data position to recording index data: ",
            mx_recordingIndexDataStoreName );
        
        mx_closeRecordingDataStores();
        return;
        }
    

    /* write our full snapshot header */
    success = mx_writeStringToPeristentData( mx_recordingDataStoreHandle,
                                             "F" );

    if( ! success ) {
        mingin_log(
            "Failed to write full memory snapshot header in recording\n" );
        
        mx_closeRecordingDataStores();
        return;
        }


    /* write step number */
    success = mx_writeIntToPeristentData( mx_recordingDataStoreHandle,
                                          mx_totalStepsRecorded );

    if( ! success ) {
        mingin_log( "Failed to write memory full snapshot step number "
                    "in recording\n" );
        
        mx_closeRecordingDataStores();
        return;
        }

    
    /* write music position */
    musicPos = mx_getMusicFilePos();

    success = mx_writeIntToPeristentData( mx_recordingDataStoreHandle,
                                          musicPos );

    if( ! success ) {
        mingin_log( "Failed to write music position in recording\n" );
        
        mx_closeRecordingDataStores();
        return;
        }

    
    success = mx_recordJustStartedSoundEffects();

    if( ! success ) {
        mingin_log( "Failed to write just-started sound effects "
                    "in recording\n" );
        
        mx_closeRecordingDataStores();
        return;
        }


    success = mx_recordJustEndedSoundEffects();

    if( ! success ) {
        mingin_log( "Failed to write just-ended sound effects "
                    "in recording\n" );
        
        mx_closeRecordingDataStores();
        return;
        }

    
    success = mx_recordLiveSoundEffects();

    if( ! success ) {
        mingin_log( "Failed to write live sound effects "
                    "in recording\n" );
        
        mx_closeRecordingDataStores();
        return;
        }
    
    
    for( r = 0;
         r < mx_numMemRecords;
         r ++ ) {
        
        int recSize = mx_memRecords[r].numBytes;
        unsigned char *recPointer = (unsigned char*)( mx_memRecords[r].pointer );

        success =
            mingin_writePersistData( mx_recordingDataStoreHandle,
                                     recSize,
                                     recPointer );

        if( ! success ) {
            maxigin_logString( "Failed to write data block to recording data: ",
                               mx_recordingDataStoreName );
            
            mx_closeRecordingDataStores();
            return;
            }
        }
    
    /* write the position of this block start, as a padded int.
       this will help us during reverse playback */
    success = mx_writePaddedIntToPerisistentData( mx_recordingDataStoreHandle,
                                                  startPos );

    if( ! success ) {
        mingin_log( "Failed to write recording full snapshot start position "
                    " at end of snapshot block.\n" );
        mx_closeRecordingDataStores();
        return;
        }
    }



/* Returns 1 if header found matching inTargetLetter, 0 if not */
static char mx_checkHeader( int         inStoreReadHandle,
                            const char  inTargetLetter ) {
    
    const char  *header  =
                     mx_readShortStringFromPersistData( inStoreReadHandle );

    if( header == 0 ||
        header[0] != inTargetLetter ||
        header[1] != '\0' ) {
        
        /* bad header */
        return 0;
        }
    
    return 1;
    }



/*
  inStartingdOrEnding  is  1 for playing back starting sound effects
                           0 for playing back ending sound effects
                        
  returns  1 on success
           0 on error
*/
static char mx_restoreSoundEffectsTriggers( int   inStoreReadHandle,
                                            char  inStartingOrEnding ) {

    int   readInt;
    int   readIntB;
    char  success;
    int   s;
    
    success = mx_readIntFromPersistData( inStoreReadHandle,
                                         &readInt );

    if( ! success ) {
        /* failed to read num sound effects */
        return 0;
        }

    if( readInt > 0 ) {
        /* some sound effects starting */

        int  num  =  readInt;
        
        for( s = 0;
             s < num;
             s ++ ) {

            success = mx_readIntFromPersistData( inStoreReadHandle,
                                                 &readInt );
            if( ! success ) {
                /* failed to read next sound effect handle */
                return 0;
                }
            
            success = mx_readIntFromPersistData( inStoreReadHandle,
                                                 &readIntB );
            if( ! success ) {
                /* failed to read next sound effect loudness */
                return 0;
                }
            
            /* only play them if we're not paused */
            if( ! mx_playbackPaused ) {

                /* decide whether to play based on direction and
                   what kinds of sounds we're playing */
                if( inStartingOrEnding
                    &&
                    mx_playbackDirection == 1
                    &&
                    ! mx_playbackBlockForwardSounds ) {

                    /* starting sounds only if we're playing forward */
                    maxigin_playSoundEffect( readInt,
                                             readIntB );
                    }
                else if( ! inStartingOrEnding
                         &&
                         mx_playbackDirection == -1 ) {

                    /* ending sounds only if we're playing backward */
                    maxigin_playSoundEffect( readInt,
                                             readIntB );
                    }
                }
            }
        }

    return 1;
    }


/* plays a sound effect
   but jumps instantly to inDataPos in that sound effect if inDataPos != -1 */
static void mx_playSoundEffectWithPos( int inSoundEffectHandle,
                                       int inLoudness,
                                       int inDataPos );



/*                      
  returns  1 on success
           0 on error
*/
static char mx_restoreLiveSoundEffects( int   inStoreReadHandle ) {

    int   readInt;
    char  success;
    int   s;
    
    success = mx_readIntFromPersistData( inStoreReadHandle,
                                         &readInt );

    if( ! success ) {
        /* failed to read num sound effects */
        return 0;
        }

    if( mx_playbackPaused
        ||
        mx_playbackJumping ) {
        
        /* when restoring live effects, we auto-clear any playing effects
           because they're probably stale, or left over from a previously-played
           snapshot (if we're walking forward in time, trying to reach
           a desired snapshot */

        /* we are paused, so this is safe
           to do without hearing cut-off glitching */
        mx_endAllSoundEffectsNow();
        }

    if( readInt > 0 ) {
        /* some sound effects live */

        int  num  =  readInt;
        
        for( s = 0;
             s < num;
             s ++ ) {

            int  handle;
            int  loudness;
            int  dataPos;
            
            success = mx_readIntFromPersistData( inStoreReadHandle,
                                                 &handle );
            if( ! success ) {
                /* failed to read next sound effect handle */
                return 0;
                }

            success = mx_readIntFromPersistData( inStoreReadHandle,
                                                 &loudness );
            if( ! success ) {
                /* failed to read next sound effect loudness */
                return 0;
                }

            success = mx_readIntFromPersistData( inStoreReadHandle,
                                                 &dataPos );
            if( ! success ) {
                /* failed to read next sound effect dataPos */
                return 0;
                }
            
            /* only trigger them if we're paused */
            if( mx_playbackPaused
                ||
                mx_playbackJumping ) {
                
                mx_playSoundEffectWithPos( handle,
                                           loudness,
                                           dataPos );
                }
            }
        }

    return 1;
    }


/*
  Restores a full memory snapshot from current position in a data store.

  Returns 1 on success, 0 on failure.
*/
static char mx_restoreFromFullMemorySnapshot( int  inStoreReadHandle ) {
    
    int   r;
    int   startPos;
    char  success;
    int   readInt;
    
    if( ! mx_checkHeader( inStoreReadHandle, 'F' ) ) {
        return 0;
        }

    success = mx_readIntFromPersistData( inStoreReadHandle,
                                         &readInt );

    if( ! success ) {
        /* failed to read step number */
        return 0;
        }

    mx_playbackCurrentStep = readInt;


    success = mx_readIntFromPersistData( inStoreReadHandle,
                                         &readInt );

    if( ! success ) {
        /* failed to read music position */
        return 0;
        }

    if( readInt != -1 ) {
        /* a meaningful music position
           set it... */

        /* but only if we're paused, otherwise there is a lot
           of sample discontinuity and popping */
        if( mx_playbackPaused
            ||
            mx_newPlaybackStarting
            ||
            mx_playbackJumping ) {
            
            mx_setMusicFilePos( readInt );
            }
        }

    success = mx_restoreSoundEffectsTriggers( inStoreReadHandle,
                                              1 );

    if( ! success ) {
        /* failed to read starting sound effects */
        return 0;
        }

    
    success = mx_restoreSoundEffectsTriggers( inStoreReadHandle,
                                              0 );

    if( ! success ) {
        /* failed to read ending sound effects */
        return 0;
        }

    
    success = mx_restoreLiveSoundEffects( inStoreReadHandle );

    if( ! success ) {
        /* failed to read live sound effects */
        return 0;
        }

    
    for( r = 0;
         r < mx_numMemRecords;
         r ++ ) {
        
        int             recSize     =  mx_memRecords[r].numBytes;
        
        unsigned char  *recPointer  =
                            (unsigned char*)( mx_memRecords[r].pointer );
        
        int             numRead     =  mingin_readPersistData( inStoreReadHandle,
                                                               recSize,
                                                               recPointer );

        if( numRead != recSize ) {
            /* failed to read block */
            return 0;
            }
        }

    /* read all blocks */

    /* now read start position footer, just to get past it */
    success = mx_readPaddedIntFromPeristentData( inStoreReadHandle,
                                                 &startPos );

    if( ! success ) {
        return 0;
        }
    
    return 1;
    }


    
/*
  Writes a memory diff to mx_recordingDataStoreHandle

  Copies current memory state into rotating memory buffer
*/
static void mx_recordMemoryDiff( void ) {
    
    int   prevIndex    =  mx_latestRecordingIndex;
    int   newIndex     =  0;
    int   b;
    int   lastWritten  =  0;
    char  success;
    int   startPos;
    int   musicPos;
    
    if( ! mx_diffRecordingEnabled ) {
        return;
        }

    startPos = mingin_getPersistDataPosition( mx_recordingDataStoreHandle );
    
    if( startPos == -1 ) {
        mingin_log( "Failed to get current recording data store postion.\n" );

        mx_closeRecordingDataStores();
        return;
        }
    
    mx_copyMemoryIntoRecordingBuffer();

    newIndex = mx_latestRecordingIndex;

    
    if( newIndex == prevIndex ) {
        mingin_log( "Failed to update mx_latestRecordingIndex when recording "
                    "memory diff." );
        
        mx_closeRecordingDataStores();
        return;
        }
    
        

    /* header for a diff */
    success = mx_writeStringToPeristentData( mx_recordingDataStoreHandle,
                                             "D" );

    if( ! success ) {
        mingin_log( "Failed to write memory diff header in recording\n" );
        
        mx_closeRecordingDataStores();
        return;
        }

    /* write step number */
    success = mx_writeIntToPeristentData( mx_recordingDataStoreHandle,
                                          mx_totalStepsRecorded );

    if( ! success ) {
        mingin_log( "Failed to write memory diff step number in recording\n" );
        
        mx_closeRecordingDataStores();
        return;
        }

    /* write music position */
    musicPos = mx_getMusicFilePos();

    success = mx_writeIntToPeristentData( mx_recordingDataStoreHandle,
                                          musicPos );

    if( ! success ) {
        mingin_log( "Failed to write music position in recording\n" );
        
        mx_closeRecordingDataStores();
        return;
        }


    success = mx_recordJustStartedSoundEffects();

    if( ! success ) {
        mingin_log( "Failed to write just-started sound effects "
                    "in recording\n" );
        
        mx_closeRecordingDataStores();
        return;
        }


    success = mx_recordJustEndedSoundEffects();

    if( ! success ) {
        mingin_log( "Failed to write just-ended sound effects "
                    "in recording\n" );
        
        mx_closeRecordingDataStores();
        return;
        }
    
    
    success = mx_recordLiveSoundEffects();

    if( ! success ) {
        mingin_log( "Failed to write live sound effects "
                    "in recording\n" );
        
        mx_closeRecordingDataStores();
        return;
        }
    
    
    
    for( b = 0;
         b < MAXIGIN_RECORDING_STATIC_MEMORY_MAX_BYTES;
         b ++ ) {
        
        if( mx_recordingBuffers[prevIndex][b] !=
            mx_recordingBuffers[newIndex][b] ) {

            /* a byte has changed */
            
            unsigned char  xorValue  =
                mx_recordingBuffers[prevIndex][b]
                ^
                mx_recordingBuffers[newIndex][b];
            
                
            /* write its position offset from the previous one recorded */
            success = mx_writeIntToPeristentData( mx_recordingDataStoreHandle,
                                                  b - lastWritten );

            if( ! success ) {
                mingin_log( "Failed to write diff position in recording\n" );
        
                mx_closeRecordingDataStores();
                return;
                }
            
            lastWritten = b;

            /* write its xor with previous value */
            success = mingin_writePersistData(
                mx_recordingDataStoreHandle, 1,
                &( xorValue ) );
            
            if( ! success ) {
                mingin_log( "Failed to write diff byte in recording\n" );
        
                mx_closeRecordingDataStores();
                return;
                }
            }
        }

    /* write -1 to end of diff, so that we know it's over
       (each line in the diff starts with a valid non-negative position
       in our memory snapshot */
    
    success = mx_writeIntToPeristentData( mx_recordingDataStoreHandle,
                                          -1 );
    
    if( ! success ) {
        mingin_log( "Failed to write diff footer in recording\n" );
        
        mx_closeRecordingDataStores();
        return;
        }

    
    /* write the position of this block start, as a padded int.
       this will help us during reverse playback */
    success = mx_writePaddedIntToPerisistentData( mx_recordingDataStoreHandle,
                                                  startPos );

    if( ! success ) {
        mingin_log( "Failed to write recording diff snapshot start position "
                    " at end of snapshot block.\n" );
        mx_closeRecordingDataStores();
        return;
        } 
    }



/*
  Restores memory from diff at current position in a data store.

  Returns 1 on success, 0 on failure.
*/
static char mx_restoreFromMemoryDiff( int inStoreReadHandle ) {
    
    /* I learned it by watching you, John */
    char            success;
    int             readInt;
    int             curRecord          =  0;
    int             curRecordByte      =  0;
    unsigned char  *curRecordPointer;
    int             numRead;
    int             startPos;
    
    
    if( ! mx_checkHeader( inStoreReadHandle, 'D' ) ) {
        return 0;
        }

    if( mx_numMemRecords == 0 ) {
        /* trying to restore diff into no live memory records */
        return 0;
        }

    curRecordPointer = (unsigned char*)( mx_memRecords[ curRecord ].pointer );


    success = mx_readIntFromPersistData( inStoreReadHandle,
                                         &readInt );

    if( ! success ) {
        /* failed to read step number */
        return 0;
        }

    mx_playbackCurrentStep = readInt;


    success = mx_readIntFromPersistData( inStoreReadHandle,
                                         &readInt );

    if( ! success ) {
        /* failed to read music position */
        return 0;
        }

    if( readInt != -1 ) {
        /* a meaningful music position
           set it... */

        /* but only if we're paused, otherwise there is a lot
           of sample discontinuity and popping */
        if( mx_playbackPaused ) {
            mx_setMusicFilePos( readInt );
            }
        }

    
    success = mx_restoreSoundEffectsTriggers( inStoreReadHandle,
                                              1 );

    if( ! success ) {
        /* failed to read starting sound effects */
        return 0;
        }

    
    success = mx_restoreSoundEffectsTriggers( inStoreReadHandle,
                                              0 );

    if( ! success ) {
        /* failed to read ending sound effects */
        return 0;
        }

    
    success = mx_restoreLiveSoundEffects( inStoreReadHandle );

    if( ! success ) {
        /* failed to read live sound effects */
        return 0;
        }

    
    success = mx_readIntFromPersistData( inStoreReadHandle,
                                         &readInt );

    if( ! success ) {
        /* must have at least 1 int, at least the -1 at the end,
           even if diff is empty with no changes */
        return 0;
        }
    
    while( readInt != -1 ) {
        /* readInt is our offset into our full static memory space
           with static regions butted end-to-end
           This offset is relative to the position of the last byte
           in the diff */

        unsigned char  xorValue;

        if( readInt < 0 ) {
            /* negative values forbidden */
            return 0;
            }
        
        curRecordByte += readInt;

        while( curRecordByte >= mx_memRecords[ curRecord ].numBytes ) {
            /* gone past the end of our current record
               start marching into next record from 0 in that record */
            curRecordByte -= mx_memRecords[ curRecord ].numBytes;
                
            curRecord ++;
            if( curRecord >= mx_numMemRecords ) {
                /* diff includes offsets that go beyond our last
                   live memory record */
                return 0;
                }
            curRecordPointer =
                (unsigned char*)( mx_memRecords[ curRecord ].pointer );
            }
        
        /* we've found a place for the offset read from the diff to land */

        numRead = mingin_readPersistData(
            inStoreReadHandle,
            1,
            &xorValue );

        if( numRead != 1 ) {
            return 0;
            }
        
        /* apply our xor */
        curRecordPointer[ curRecordByte ] ^= xorValue;

        success = mx_readIntFromPersistData( inStoreReadHandle,
                                             &readInt );
        
        if( ! success ) {
            return 0;
            }
        }

    /* got here, then we read the -1 terminator int at the end of
       our diff block */
    
    /* now read start position footer, just to get past it */
    success = mx_readPaddedIntFromPeristentData( inStoreReadHandle,
                                                 &startPos );

    if( ! success ) {
        return 0;
        }

    

    return 1;   
    }







    


static void mx_initRecording( void ) {
    
    int  b;
    int  i;
    int  success;
    
    mx_recordingRunning    = 0;
    mx_totalStepsRecorded  = 0;
    
    if( ! MAXIGIN_ENABLE_RECORDING ) {
        return;
        }
    if( maxigin_readFlagSetting( "maxigin_disableRecording.ini",
                                 0 ) ) {
        return;
        }
    if( mx_numMemRecords == 0 ) {
        return;
        }
    if( MAXIGIN_RECORDING_STATIC_MEMORY_MAX_BYTES <
        mx_totalMemoryRecordsBytes ) {
        
        maxigin_logInt2( "Only have room for recording ",
                         MAXIGIN_RECORDING_STATIC_MEMORY_MAX_BYTES,
                         " bytes, but ",
                         mx_totalMemoryRecordsBytes,
                         " registered.  Disabling recording." );
        return;
        }

    maxigin_logString( "Starting recording into data store: ",
                       mx_recordingDataStoreName );
    
    mx_recordingDataStoreHandle =
        mingin_startWritePersistData( mx_recordingDataStoreName );

    if( mx_recordingDataStoreHandle != -1 ) {
        mx_recordingIndexDataStoreHandle =
            mingin_startWritePersistData( mx_recordingIndexDataStoreName );
        }

    if( mx_recordingDataStoreHandle == -1 ||
        mx_recordingIndexDataStoreHandle == -1 ) {

        mingin_log( "Failed to open recording data stores for writing\n" );

        mx_closeRecordingDataStores();
        return;
        }

    /* start by writing a normal saved game to the start of the recording data
       which is our current state that should be restored before playback */
    success = mx_saveGameToDataStore( mx_recordingDataStoreHandle );

    if( !success ) {
        mingin_log( "Failed to write save game header to recording data.\n" );
        
        mx_closeRecordingDataStores();
        return;
        }
    
    /* zero out both buffers */
    for( i = 0;
         i < 2;
         i ++ ) {
        
        for( b = 0;
             b < MAXIGIN_RECORDING_STATIC_MEMORY_MAX_BYTES;
             b ++ ) {
            
            mx_recordingBuffers[i][b] = 0;
            }
        }
    
    mx_recordFullMemorySnapshot();

    mx_numDiffsSinceLastFullSnapshot = 0;
    
    mx_copyMemoryIntoRecordingBuffer();

    mx_recordingRunning = 1;
    }



static void mx_stepRecording( void ) {
    if( ! MAXIGIN_ENABLE_RECORDING
        ||
        ! mx_recordingRunning ) {
        return;
        }

    
    if( mx_numDiffsSinceLastFullSnapshot < mx_diffsBetweenSnapshots ) {
        mx_recordMemoryDiff();
        mx_numDiffsSinceLastFullSnapshot ++;
        mx_totalStepsRecorded ++;
        }
    else {
        /* always record a diff right before our snapshot so that
           we can play the change recorded in our snapshot backwards */
        mx_recordMemoryDiff();

        if( ! mx_recordingRunning ) {
            /* recording the memory diff failed
               don't try to record the full snapshot */
            return;
            }
        
        mx_recordFullMemorySnapshot();
        mx_totalStepsRecorded ++;
        
        mx_numDiffsSinceLastFullSnapshot = 0;
        }
    }



/*
  Copies bytes from one open read data store into the end
  of an open write data store.

  Returns 1 on success, 0 on failure.
*/
static char mx_copyIntoDataStore( int inStoreReadHandle,
                                  int inStoreWriteHandle,
                                  int inNumBytesToCopy ) {
    
    enum{  BUFFER_LEN  =  512  };
    
    static  unsigned char  buffer[ BUFFER_LEN ];

    int  numCopied  =  0;
            

    while( numCopied < inNumBytesToCopy ) {
        
        int   numLeft      =  inNumBytesToCopy - numCopied;
        int   numThisTime  =  numLeft;
        int   numRead;
        char  success;
        
        if( numThisTime > BUFFER_LEN ) {
            numThisTime = BUFFER_LEN;
            }
        
        numRead = mingin_readPersistData( inStoreReadHandle,
                                          numThisTime,
                                          buffer );

        if( numRead == -1 || numRead < numThisTime ) {
            /* error in read, or reached end of data before we got
               inNumBytesToCopy */
            return 0;
            }
        
        success = mingin_writePersistData( inStoreWriteHandle,
                                           numRead,
                                           buffer );

        if( ! success ) {
            return 0;
            }
        numCopied += numRead;
        }
    
    return 1;
    }



static void mx_finalizeRecording( void ) {
    
    if( ! MAXIGIN_ENABLE_RECORDING ) {
        return;
        }

    if( mx_recordingRunning ) {
        
        int   indexLength;
        char  success;
        int   recordingIndexReadHandle;
        
        mingin_endWritePersistData( mx_recordingIndexDataStoreHandle );
        mx_recordingIndexDataStoreHandle = -1;

        recordingIndexReadHandle =
            mingin_startReadPersistData( mx_recordingIndexDataStoreName,
                                         &indexLength );

        if( recordingIndexReadHandle == -1 ) {
            mingin_log( "Failed to re-open recording index data at end "
                        "of recording data.\n" );

            mx_closeRecordingDataStores();
            return;
            }
        
        success = mx_copyIntoDataStore( recordingIndexReadHandle,
                                        mx_recordingDataStoreHandle,
                                        indexLength );

        mingin_endReadPersistData( recordingIndexReadHandle );
            
        if( ! success ) {
            mingin_log( "Failed to copy recording index into end "
                        "of recording data.\n" );

            mx_closeRecordingDataStores();
            return;
            }

        /* successfully added index to end, can delete index now */
        mingin_deletePersistData( mx_recordingIndexDataStoreName );
        

        /* now append length of index
           padded so we know how far to jump back to read it during playback */
        success = mx_writePaddedIntToPerisistentData(
            mx_recordingDataStoreHandle,
            indexLength );

        if( ! success ) {
            mingin_log( "Failed write length of index into end "
                        "of recording data.\n" );

            mx_closeRecordingDataStores();
            return;
            }

        /* next add total step count, also padded */
        success = mx_writePaddedIntToPerisistentData(
            mx_recordingDataStoreHandle,
            mx_totalStepsRecorded );

        if( ! success ) {
            mingin_log( "Failed write total step count into end "
                        "of recording data.\n" );

            mx_closeRecordingDataStores();
            return;
            }


        success =  mingin_writePersistData(
            mx_recordingDataStoreHandle,
            /* include the \0 termination */
            maxigin_stringLength( mx_recordingMagicFooter ) + 1,
            (unsigned char*)mx_recordingMagicFooter );

        if( ! success ) {
            mingin_log( "Failed write magic footer into end "
                        "of recording data.\n" );

            mx_closeRecordingDataStores();
            return;
            }
            
            
        mingin_endWritePersistData( mx_recordingDataStoreHandle );
        mx_recordingDataStoreHandle = -1;

        maxigin_logString( "Game recording finalized: ",
                           mx_recordingDataStoreName );
        }

    mx_closeRecordingDataStores();
    }



/* returns a unique recovery file name in a static buffer */
static const char *mx_getRecordingRecoveryFileName( void ) {
    int          recoveryNumber;
    const char  *settingName      =  "maxigin_nextRecoveryNumber.ini";

    const char  *returnVal;
    
    recoveryNumber = maxigin_readIntSetting( settingName, 0 );


    returnVal = maxigin_stringConcat(
        maxigin_stringConcat( "maxigin_crashRecording_",
                              maxigin_intToString( recoveryNumber ) ),
        ".bin" );
    

    recoveryNumber++;

    maxigin_writeIntSetting( settingName, recoveryNumber );

    return returnVal;
    }



/* returns a unique recovery file name in a static buffer */
static const char *mx_getBadSaveRecoveryFileName( void ) {
    int          recoveryNumber;
    const char  *settingName      =  "maxigin_nextRecoveryNumber.ini";

    const char  *returnVal;
    
    recoveryNumber = maxigin_readIntSetting( settingName, 0 );


    returnVal = maxigin_stringConcat(
        maxigin_stringConcat( "maxigin_badSave_",
                              maxigin_intToString( recoveryNumber ) ),
        ".bin" );
    

    recoveryNumber++;

    maxigin_writeIntSetting( settingName, recoveryNumber );

    return returnVal;
    }



static char mx_skipMusicAndSoundInfo( int  inRecordingReadHandle ) {

    int   b;
    int   s;
    int   readInt;
    char  success;
    
    /* skip music pos */
    success = mx_readIntFromPersistData( inRecordingReadHandle,
                                         &readInt );
    if( ! success ) {
        return 0;
        }

    /* starting and ending and live sounds */
    for( b = 0;
         b < 3;
         b ++ ) {

        int  numSounds;
        
        success = mx_readIntFromPersistData( inRecordingReadHandle,
                                             &numSounds );
        if( ! success ) {
            return -1;
            }

        for( s = 0;
             s < numSounds;
             s ++ ) {

            /* handle and loudness for each */

            success = mx_readIntFromPersistData( inRecordingReadHandle,
                                                 &readInt );
            if( ! success ) {
                return 0;
                }

            success = mx_readIntFromPersistData( inRecordingReadHandle,
                                                 &readInt );
            if( ! success ) {
                return 0;
                }

            if( b == 2 ) {
                /* live sounds have extra pos integer */
                success = mx_readIntFromPersistData( inRecordingReadHandle,
                                                     &readInt );
                if( ! success ) {
                    return 0;
                    }
                }
            }
        }
    return 1;
    }



/* returns -1 on failure */
static int mx_getMaxStepNumber( int  inRecordingReadHandle,
                                int  inStartSeekPos ) {

    char  success;
    int   readInt;
    int   maxStepNumber  =  0;
    int   curPos;
    int   r;
    
    success = mingin_seekPersistData( inRecordingReadHandle,
                                      inStartSeekPos );
    
    if( ! success ) {
        return -1;
        }

    if( ! mx_checkHeader( inRecordingReadHandle, 'F' ) ) {
        return -1;
        }

    success = mx_readIntFromPersistData( inRecordingReadHandle,
                                         &readInt );

    if( ! success ) {
        /* failed to read step number */
        return -1;
        }

    maxStepNumber = readInt;


    if( ! mx_skipMusicAndSoundInfo( inRecordingReadHandle ) ) {
        /* failed to read all music/sound params */
        return -1;
        }


    /* now skip over the data from this full block */
    curPos = mingin_getPersistDataPosition( inRecordingReadHandle );
    
    for( r = 0;
         r < mx_numMemRecords;
         r ++ ) {
        
        int  recSize  =  mx_memRecords[r].numBytes;

        curPos += recSize;
        }

    success = mingin_seekPersistData( inRecordingReadHandle, curPos );

    if( ! success ) {
        /* failed to seek to end of full data block position */
        return -1;
        }

    
    /* after data block, skip starPos padded int */
    success = mx_readPaddedIntFromPeristentData( inRecordingReadHandle,
                                                 &readInt );
    if( ! success ) {
        return -1;
        }

    
    /* walk through diff blocks until the last one
       updating maxStepNumber as we go */

    while( success ) {
        
        if( ! mx_checkHeader( inRecordingReadHandle, 'D' ) ) {
            break;
            }

        success = mx_readIntFromPersistData( inRecordingReadHandle,
                                             &readInt );

        if( ! success ) {
            /* failed to read step number */
            break;
            }

        maxStepNumber = readInt;

        if( ! mx_skipMusicAndSoundInfo( inRecordingReadHandle ) ) {
            /* failed to read all music/sound params */
            maxStepNumber --;
            success = 0;
            break;
            }
        

        /* now skip over the data from this diff */
        success = mx_readIntFromPersistData( inRecordingReadHandle,
                                             &readInt );
        if( ! success ) {
            /* must have at least 1 int, at least the -1 at the end,
               even if diff is empty with no changes */
            maxStepNumber --;
            break;
            }
        
        while( readInt != -1 ) {

            /* skip the xor value */
            unsigned char  xorValue;
            int            numRead;
        
            numRead = mingin_readPersistData( inRecordingReadHandle,
                                              1,
                                              &xorValue );

            if( numRead != 1 ) {
                success = 0;
                maxStepNumber --;
                break;
                }

            /* read index of next diff xor */
            success = mx_readIntFromPersistData( inRecordingReadHandle,
                                                 &readInt );

            if( ! success ) {
                maxStepNumber --;
                break;
                }
            }

        if( success ) {
            /* read a correct block so far,
               now try to read padded startPos for it */
            success = mx_readPaddedIntFromPeristentData( inRecordingReadHandle,
                                                         &readInt );
            }
        }
    

    maxigin_logInt( "\n\nMAX STEP ON RECOVERY:  ",
                    maxStepNumber );
    mingin_log( "\n\n" );
    
    return maxStepNumber;
    }



/* returns 1 on success, 0 on failure */
static char mx_seekAndReadInt( int   inStoreReadHandle,
                               int   inPos,
                               int  *outInt ) {
    
    char  success  =  mingin_seekPersistData( inStoreReadHandle,
                                              inPos );
    
    if( ! success ) {
        return 0;
        }

    return mx_readIntFromPersistData( inStoreReadHandle,
                                      outInt );
    }



void mx_recordingCrashRecovery( void ) {

    int          recordingReadHandle;
    int          indexReadHandle;
    const char  *recoveryFileName;
    int          recoveryWriteHandle;
    int          recordingLength;
    int          indexLength;
    char         success;
    int          lastFullSnapshotPos;
    int          totalSteps;

    
    indexReadHandle =
        mingin_startReadPersistData( mx_recordingIndexDataStoreName,
                                     &indexLength );

    if( indexReadHandle == -1 ) {
        /* no index found, nothing to recover */
        return;
        }

    maxigin_logString( "Found recording index file, "
                       "attempting crash recovery: ",
                       mx_recordingIndexDataStoreName );

    recordingReadHandle =
        mingin_startReadPersistData( mx_recordingDataStoreName,
                                     &recordingLength );

    if( recordingReadHandle == -1 ) {
        maxigin_logString( "Failed to open recording file, "
                           "aborting crash recovery: ",
                           mx_recordingDataStoreName );
        mingin_endReadPersistData( indexReadHandle );
        return;
        }
    

    recoveryFileName = mx_getRecordingRecoveryFileName();
    
    recoveryWriteHandle =
        mingin_startWritePersistData( recoveryFileName );

    if( recoveryWriteHandle == -1 ) {
        maxigin_logString( "Failed to open recording recovery file "
                           "for writing: ",
                           recoveryFileName );
        mingin_endReadPersistData( indexReadHandle );
        mingin_endReadPersistData( recordingReadHandle );
        return;
        }



    success = mx_copyIntoDataStore( recordingReadHandle,
                                    recoveryWriteHandle,
                                    recordingLength );
            
    if( ! success ) {
        mingin_log( "Failed to copy recording data into recovery file.\n" );

        mingin_endReadPersistData( recordingReadHandle );
        
        mingin_endReadPersistData( indexReadHandle );
        
        mingin_endWritePersistData( recoveryWriteHandle );
            
        return;
        }

    success = mx_copyIntoDataStore( indexReadHandle,
                                    recoveryWriteHandle,
                                    indexLength );
            
    if( ! success ) {
        mingin_log( "Failed to copy recording index into recovery file.\n" );

        mingin_endReadPersistData( recordingReadHandle );
        
        mingin_endWritePersistData( recoveryWriteHandle );

        mingin_endReadPersistData( indexReadHandle ); 
            
        return;
        }


    /* read last full snapshot pos from end of index */
    success = mx_seekAndReadInt( indexReadHandle,
                                 indexLength - MAXIGIN_PADDED_INT_LENGTH,
                                 &lastFullSnapshotPos );

    mingin_endReadPersistData( indexReadHandle );
    
    if( ! success ) {
        mingin_log( "Failed to seek/read last offset in recording index "
                    "during recovery\n" );
        mingin_endReadPersistData( recordingReadHandle );
        
        mingin_endWritePersistData( recoveryWriteHandle );
            
        return;
        }
    

    /* successfully added index to end, can delete index now */
    mingin_deletePersistData( mx_recordingIndexDataStoreName );
        

    /* now append length of index
       padded so we know how far to jump back to read it during playback */
    success = mx_writePaddedIntToPerisistentData(
        recoveryWriteHandle,
        indexLength );

    if( ! success ) {
        mingin_log( "Failed write length of index into end "
                    "of recording recovery file.\n" );

        mingin_endReadPersistData( recordingReadHandle );
        
        mingin_endWritePersistData( recoveryWriteHandle );
            
        return;
        }
    

    totalSteps = mx_getMaxStepNumber( recordingReadHandle,
                                      lastFullSnapshotPos );
    
    mingin_endReadPersistData( recordingReadHandle );

    if( totalSteps == -1 ) {
        mingin_log( "Failed to determine total step count during"
                    "recording recovery.\n" );
        mingin_endWritePersistData( recoveryWriteHandle );
            
        return;
        }

    success = mx_writePaddedIntToPerisistentData(
        recoveryWriteHandle,
        totalSteps );

    if( ! success ) {
        mingin_log( "Failed to write total step count during"
                    "recording recovery.\n" );
        mingin_endWritePersistData( recoveryWriteHandle );
            
        return;
        }

    success =  mingin_writePersistData(
        recoveryWriteHandle,
        /* include the \0 termination */
        maxigin_stringLength( mx_recordingMagicFooter ) + 1,
        (unsigned char*)mx_recordingMagicFooter );

    if( ! success ) {
        mingin_log( "Failed write magic footer into end "
                    "of recording recovery file.\n" );
        mingin_endWritePersistData( recoveryWriteHandle );
            
        return;
        }
            
            
    mingin_endWritePersistData( recoveryWriteHandle );

    maxigin_logString( "Recording recovery saved into: ",
                       recoveryFileName );
    }











    


static char mx_initPlayback( void ) {
    
    int    success;
    int    indexLengthDataPos;
    int    totalStepsDataPos;
    int    indexLength;
    int    magicFooterDataPos;
    char   magicFooterBuffer[ 20 ];
    int    numRead;
    
    int    firstFullSnapshotDataPos;
    int    firstFullSnapshotStepNumber;

    mx_playbackRunning      =  0;
    mx_playbackSpeed        =  1;
    mx_playbackPaused       =  0;
    mx_playbackDirection    =  1;
    mx_playbackCurrentStep  =  0;
    mx_playbackTotalSteps   =  0;
        
    if( mx_numMemRecords == 0 ) {
        return 0;
        }

    if( MAXIGIN_RECORDING_STATIC_MEMORY_MAX_BYTES <
        mx_totalMemoryRecordsBytes ) {
        
        maxigin_logInt2( "Only have room for playing back ",
                         MAXIGIN_RECORDING_STATIC_MEMORY_MAX_BYTES,
                         " bytes, but ",
                         mx_totalMemoryRecordsBytes,
                         " registered.  Disabling playback." );
        return 0;
        }
    
    /* user copies "playback" data store into place if they want playback
       
       fixme:  eventually, there's some menu option to start playback,
       and we shouldn't be overwriting last recording with new one
       (last recording should be copied to playback store at startup,
       and then they can select "playback" from the menu) */
    
    mx_playbackDataStoreHandle =
        mingin_startReadPersistData( mx_playbackDataStoreName,
                                     &mx_playbackDataLength );
    
    if( mx_playbackDataStoreHandle == -1 ) {
        /* store doesn't exist, no playback */
        return 0;
        }

    maxigin_logString( "Loading save data header from playback data store: ",
                       mx_playbackDataStoreName );
    
    success = mx_restoreStaticMemoryFromDataStore( mx_playbackDataStoreHandle );

    if( success != 1 ) {
        /* don't handle -1 corruption case separately here
           end-users won't be using playback features */
        mingin_log( "Failed to restore state from saved data "
                    "in playback data store." );
        mingin_endReadPersistData( mx_playbackDataStoreHandle );
        return 0;
        }

    /* jump to end and make sure magic footer is there */
    magicFooterDataPos = mx_playbackDataLength
                         - maxigin_stringLength( mx_recordingMagicFooter )
                         - 1;
    
    if( magicFooterDataPos < 0 ) {
        mingin_log( "Playback file too short to even contain magic footer.\n" );
        
        mingin_endReadPersistData( mx_playbackDataStoreHandle );
        return 0;
        }
    
    success = mingin_seekPersistData( mx_playbackDataStoreHandle,
                                      magicFooterDataPos );
    
    if( ! success ) {
        maxigin_logInt( "Failed to seek to this position to read magic footer "
                        "in playback data store: ",
                        magicFooterDataPos );
        
        mingin_endReadPersistData( mx_playbackDataStoreHandle );
        return 0;
        }

    numRead = mingin_readPersistData( mx_playbackDataStoreHandle,
                                      sizeof( magicFooterBuffer ),
                                      (unsigned char*)magicFooterBuffer );

    if( numRead != maxigin_stringLength( mx_recordingMagicFooter ) + 1
        ||
        ! maxigin_stringsEqual( mx_recordingMagicFooter,
                                magicFooterBuffer ) ) {

        maxigin_logString( "Failed to find magic footer string at end of "
                           "playback file: ", mx_recordingMagicFooter );
        
        mingin_endReadPersistData( mx_playbackDataStoreHandle );
        return 0;
        }

    
    /* jump back more and read padded int */
    totalStepsDataPos = magicFooterDataPos - MAXIGIN_PADDED_INT_LENGTH;

    if( totalStepsDataPos < 0 ) {
        mingin_log( "Playback file too short to even contain total steps.\n" );
        
        mingin_endReadPersistData( mx_playbackDataStoreHandle );
        return 0;
        }

    
    success = mx_seekAndReadInt( mx_playbackDataStoreHandle,
                                 totalStepsDataPos,
                                 & mx_playbackTotalSteps );
    
    if( ! success ) {
        maxigin_logInt( "Failed to seek to this position and read total steps "
                        "in playback data store: ",
                        totalStepsDataPos );
        
        mingin_endReadPersistData( mx_playbackDataStoreHandle );
        return 0;
        }
    
    
    /* jump back more and read another padded int */
    indexLengthDataPos = totalStepsDataPos - MAXIGIN_PADDED_INT_LENGTH;

    if( indexLengthDataPos < 0 ) {
        mingin_log( "Playback file too short to even contain index lenth.\n" );
        
        mingin_endReadPersistData( mx_playbackDataStoreHandle );
        return 0;
        }

    
    success = mx_seekAndReadInt( mx_playbackDataStoreHandle,
                                 indexLengthDataPos,
                                 &indexLength );
    
    if( ! success ) {
        maxigin_logInt( "Failed to seek to this position and read index "
                        "length in playback data store: ",
                        indexLengthDataPos );
        
        mingin_endReadPersistData( mx_playbackDataStoreHandle );
        return 0;
        }

    mx_playbackIndexStartPos = indexLengthDataPos - indexLength;

    success = mx_seekAndReadInt( mx_playbackDataStoreHandle,
                                 mx_playbackIndexStartPos,
                                 &firstFullSnapshotStepNumber );

    if( ! success ) {
        maxigin_logInt( "Failed to seek to this position and read first "
                        "step number in playback data store: ",
                        mx_playbackIndexStartPos );
        
        mingin_endReadPersistData( mx_playbackDataStoreHandle );
        return 0;
        }

    if( firstFullSnapshotStepNumber != 0 ) {
        maxigin_logInt( "Unexpected first full snapshot step number in "
                        "playback data store: ",
                        firstFullSnapshotStepNumber );
        
        mingin_endReadPersistData( mx_playbackDataStoreHandle );
        return 0;
        }

    success = mx_seekAndReadInt( mx_playbackDataStoreHandle,
                                 mx_playbackIndexStartPos
                                     + MAXIGIN_PADDED_INT_LENGTH,
                                 &firstFullSnapshotDataPos);

    if( ! success ) {
        mingin_log( "Failed to read first snapshot data position"
                    "playback data store\n" );
        
        mingin_endReadPersistData( mx_playbackDataStoreHandle );
        return 0;
        }

    
    /* now jump to that first full snapshot */

    success = mingin_seekPersistData( mx_playbackDataStoreHandle,
                                      firstFullSnapshotDataPos );

    if( ! success ) {
        maxigin_logInt( "Failed to seek to this position and read first "
                        "full snapshot in playback data store: ",
                        firstFullSnapshotDataPos );
        
        mingin_endReadPersistData( mx_playbackDataStoreHandle );
        return 0;
        }

    
    /* fade in at start of fresh playback,
       but not if we're doing instant reverse, because we start
       playing that backward, and the music is already in the right place */
    if( ! mx_playbackInstantReverseRecording ) {

        mx_startSoundPauseRamp();
        
        mx_renewSoundStartFadeIn();

        /* also don't do this if interrupting, because it will
           jump our music file position,
           which we don't need to do if immediatly reversing direction */
        
        mx_newPlaybackStarting = 1;
        }
    
    success = mx_restoreFromFullMemorySnapshot( mx_playbackDataStoreHandle );

    mx_newPlaybackStarting = 0;

    
    if( ! success ) {

        maxigin_logInt( "Failed to restore first full memory snapshot from "
                        "playback data store at this position: ",
                        firstFullSnapshotDataPos );
        
        mingin_endReadPersistData( mx_playbackDataStoreHandle );
        return 0;
        }

    
    mx_playbackFullSnapshotLastPlayed = 0;
    mx_playbackNumFullSnapshots =
        indexLength / ( MAXIGIN_PADDED_INT_LENGTH * 2 );
    
    maxigin_logInt( "Playback started successfully with num snapshots: ",
                    mx_playbackNumFullSnapshots );
    
    mx_playbackRunning = 1;
    
    return 1;
    }


static void mx_playbackEnd( void ) {

    int  p;
    
    if( mx_playbackDataStoreHandle != -1 ) {
        mingin_endReadPersistData( mx_playbackDataStoreHandle );
        mx_playbackDataStoreHandle = -1;
        }
    mx_playbackRunning = 0;

    mx_setSoundSpeedAndDirection( 1,
                                  1 );

    for( p = 0;
         p < 2;
         p ++ ) {

        mx_loopPointHandles[ p ] = -1;
        mx_loopPointSteps  [ p ] = -1;
        }
    mx_updateLoopPoints();
    }






static char mx_playbackSpeedStep( void ) {
    /* failure of a single step means failure of the whole thing */

    static  int   stepsSinceLastPlaybackStep  =  0;
            char  success                     =  1;

        
    if( ! mx_playbackRunning ) {
        return 0;
        }

    if( mx_playbackPaused ) {
        return 1;
        }
    
    if( mx_playbackSpeed >= 1 ) {
        int i;
        /* we can't skip steps because diffs are accumulative  */
        for( i = 0;
             i < mx_playbackSpeed;
             i ++ ) {
            
            success = success && mx_playbackStep();
            }
        }
    else if( mx_playbackSpeed < 0 ) {
        /* negative speeds mean fractional */
        int stepsPerPlaybackStep = - mx_playbackSpeed;

        if( stepsSinceLastPlaybackStep >= stepsPerPlaybackStep - 1 ) {
            success = success && mx_playbackStep();
            stepsSinceLastPlaybackStep = 0;
            }
        else {
            stepsSinceLastPlaybackStep++;
            }
        }
    
    return success;
    }



static char mx_playbackStep( void ) {
    if( mx_playbackDirection == 1 ) {
        return mx_playbackStepForward();
        }
    else if( mx_playbackDirection == -1 ) {
        return mx_playbackStepBackward();
        }
    return 0;    
    }



static char mx_playbackStepForward( void ) {
        
    int   curDataPos;
    char  success;
    
    if( ! mx_playbackRunning ) {
        return 0;
        }

    /* 
       try to read a diff from current location
       if that fails, rewind and try to read full snapshot
    */
    curDataPos = mingin_getPersistDataPosition( mx_playbackDataStoreHandle );

    if( ! mx_playbackPaused
        &&
        mx_loopPointHandles[1] != -1
        &&
        curDataPos >= mx_loopPointHandles[1] ) {
        /* hit loop point, reverse direction  */
        mx_playbackDirection = -1;

        mx_setSoundSpeedAndDirection( mx_playbackSpeed,
                                      mx_playbackDirection );
        return 1;
        }
    

    if( curDataPos == -1 ) {
        mingin_log( "Playback failed to get current position from playback "
                    "data source.\n" );
        mx_playbackEnd();
        return 0;
        }

    success = mx_restoreFromMemoryDiff( mx_playbackDataStoreHandle );
    
    if( ! success ) {
        
        /* diff reading failed
           try reading a whole snapshot */

        if( mx_playbackFullSnapshotLastPlayed ==
            mx_playbackNumFullSnapshots - 1 ) {
            
            /* reached end */

            if( mx_loopPointSteps[1] == mx_playbackTotalSteps - 1 ) {
                /* hit end-of-data loop point, reverse direction  */

                mingin_seekPersistData( mx_playbackDataStoreHandle,
                                        curDataPos );
                mx_playbackDirection = -1;

                mx_setSoundSpeedAndDirection( mx_playbackSpeed,
                                              mx_playbackDirection );
                return 1;
                }
            
            maxigin_logInt( "Reached end of playback with num snapshots: ",
                            mx_playbackNumFullSnapshots );
            
            mx_playbackEnd();
            return 0;
            }

        /* rewind */
        success = mingin_seekPersistData( mx_playbackDataStoreHandle,
                                          curDataPos );

        if( !success ) {
            mingin_log( "Seek-back failed in playback data source.\n" );

            mx_playbackEnd();
            return 0;
            }
        success = mx_restoreFromFullMemorySnapshot( mx_playbackDataStoreHandle );

        if( !success ) {
            mingin_log( "Neither full-memory snapshot nor partial diff "
                        "restored successfully from playback data source.\n" );
            mx_playbackEnd();
            return 0;
            }
        
        mx_playbackFullSnapshotLastPlayed ++;
        
        maxigin_logInt( "Just played snapshot: ",
                        mx_playbackFullSnapshotLastPlayed );

        /* Snapshot is always a redundant frame when playing forward
           (it is preceeded by a diff that takes us to the exact memory
           state in the snapshot ).
           Thus, if we failed to read a diff, and found a snapshot
           instead, we should go on to the NEXT diff and apply it now
           to actually take a step. */

        /* stepping forward again will accomplish this
           and handle all error checking, etc., if that diff isn't found */
        return mx_playbackStepForward();
        }
    
    
    return 1;
    }




static char mx_playbackStepBackward( void ) {
        
    int   curDataPos;
    char  success;
    int   blockStartPos;
    
    if( ! mx_playbackRunning ) {
        return 0;
        }

    
    curDataPos = mingin_getPersistDataPosition( mx_playbackDataStoreHandle );

    if( ! mx_playbackPaused
        &&
        mx_loopPointHandles[0] != -1
        &&
        curDataPos <= mx_loopPointHandles[0] ) {
        /* hit loop start point, reverse direction */
        mx_playbackDirection = 1;
        
        mx_setSoundSpeedAndDirection( mx_playbackSpeed,
                                      mx_playbackDirection );
        return 1;
        }

    /* read the start pos from the end of the block before this position */

    curDataPos -= MAXIGIN_PADDED_INT_LENGTH;

    success = mingin_seekPersistData( mx_playbackDataStoreHandle,
                                      curDataPos );

    if( ! success ) {
        mingin_log( "Reverse playback failed to seek back to read start "
                    "position from previous block.\n" );
        mx_playbackEnd();
        return 0;
        }

    success = mx_readIntFromPersistData( mx_playbackDataStoreHandle,
                                         &blockStartPos );

    if( ! success ) {
        mingin_log( "Reverse playback failed to read start position "
                    "from previous block.\n" );
        mx_playbackEnd();
        return 0;
        }

    success = mingin_seekPersistData( mx_playbackDataStoreHandle,
                                      blockStartPos );

    if( ! success ) {
        mingin_log( "Reverse playback failed to seek back to start "
                    "of previous block.\n" );
        mx_playbackEnd();
        return 0;
        }

    success = mx_restoreFromMemoryDiff( mx_playbackDataStoreHandle );


    if( success ) {
        /* diff reading success */
        
        /* rewind, so we're ready for next reverse playback step */
        success = mingin_seekPersistData( mx_playbackDataStoreHandle,
                                          blockStartPos );

        if( !success ) {
            mingin_log( "Seek-back failed in playback data source.\n" );

            mx_playbackEnd();
            return 0;
            }
        }
    else {
        /* diff reading failed
           try reading a whole snapshot */

        if( mx_playbackFullSnapshotLastPlayed ==
            0 ) {
            
            /* reached start (reverse end) */

            if( mx_loopPointHandles[0] == 0 ) {
                /* hit start-of-data loop point, reverse direction  */

                int   oldSpeed   =  mx_playbackSpeed;
                char  oldPaused  =  mx_playbackPaused;
                
                mx_playbackDirection = 1;
                mx_playbackCurrentStep = 0;

                /* this is a more difficult case than reaching the end
                   of the data and reversing, because normally
                   the first full snapshot is only read upon starting
                   playback...
                   so we have to actually fully restart playback here */

                mingin_endReadPersistData( mx_playbackDataStoreHandle );
                mx_playbackDataStoreHandle = -1;

                mx_initPlayback();

                mx_playbackSpeed  = oldSpeed;
                mx_playbackPaused = oldPaused;
                
                mx_setSoundSpeedAndDirection( mx_playbackSpeed,
                                              mx_playbackDirection );
                return 1;
                }

            mingin_log( "Reached start during reverse playback\n" );
            
            mx_playbackEnd();
            return 0;
            }

        /* rewind */
        success = mingin_seekPersistData( mx_playbackDataStoreHandle,
                                          blockStartPos );
        if( !success ) {
            mingin_log( "Seek-back failed in playback data source.\n" );

            mx_playbackEnd();
            return 0;
            }
        
        success = mx_restoreFromFullMemorySnapshot( mx_playbackDataStoreHandle );

        if( !success ) {
            mingin_log( "Neither full-memory snapshot nor partial diff "
                        "restored successfully from playback data source.\n" );
            mx_playbackEnd();
            return 0;
            }
        
        mx_playbackFullSnapshotLastPlayed --;
        
        maxigin_logInt( "Just reverse-played snapshot: ",
                        mx_playbackFullSnapshotLastPlayed );

        /* Snapshot is always a redundant frame when playing forward/backward
           (it is preceeded by a diff that takes us to the exact memory
           state in the snapshot ).
           Thus, if we failed to read a diff, and found a snapshot
           instead, we should go back to the previous diff and apply it now
           to actually take a step backward. */

        
        /* rewind first, to prepare for next backward step*/
        success = mingin_seekPersistData( mx_playbackDataStoreHandle,
                                          blockStartPos );
        if( !success ) {
            mingin_log( "Seek-back failed in playback data source.\n" );

            mx_playbackEnd();
            return 0;
            }

        /* now just take another backward step, which should be
           a diff step before this full snapshot */
        success = mx_playbackStepBackward();

        if( !success ) {
            mingin_log( "Failed to reverse-play diff step that should "
                        "occur before a snapshot." );
            mx_playbackEnd();
            return 0;
            }
        }
    
    
    return 1;
    }



static int mx_getSnapshotStepNumber( int inSnapshotNumber ) {

    int   indexJumpPos  =  mx_playbackIndexStartPos +
                           MAXIGIN_PADDED_INT_LENGTH * 2 * inSnapshotNumber;
    char  success;
    int   stepNumber;
    
    success = mingin_seekPersistData( mx_playbackDataStoreHandle,
                                      indexJumpPos );

    if( ! success ) {
        maxigin_logInt( "Failed to seek into index at pos: ",
                        indexJumpPos );
        return -1;
        }

    success = mx_readIntFromPersistData( mx_playbackDataStoreHandle,
                                         &stepNumber );
    
    if( ! success ) {
        mingin_log( "Failed to read step number from index\n" );
        return -1;
        }
    return stepNumber;
    }



static void mx_playbackJumpToStep( int inStepNumber ) {

    /* find closest snapshot before or at inStepNumber */
    int   snapshotGuess  =  inStepNumber / ( mx_diffsBetweenSnapshots + 1 );
    int   snapshotStepNumber;
    char  oldPaused;

    snapshotStepNumber = mx_getSnapshotStepNumber( snapshotGuess );

    while( snapshotStepNumber > inStepNumber ) {
        snapshotGuess --;
        snapshotStepNumber = mx_getSnapshotStepNumber( snapshotGuess );
        }

    if( snapshotStepNumber == -1 ) {
        maxigin_logInt( "Playback jump failed find full snapshot before step: ",
                        inStepNumber );
        mx_playbackEnd();
        return;
        }

    mx_playbackJumpToFullSnapshot( snapshotGuess );

    if( ! mx_playbackRunning ) {
        /* jumping to snapshot failed */
        return;
        }

    /* step forward will honor loop points if not paused,
       and if inStepNumber is beyond our loop point,
       this could potentially make this loop forever.
       However, we never call mx_playbackJumpToStep when we are unpaused
       and also jump beyond our loop point (we only do that when clicking
       on slider, and we always temporarily pause playback when doing that).
       Still, just to be safe, we can temporarily pause before this loop */
    oldPaused         = mx_playbackPaused;
    mx_playbackPaused = 1;
    
    while( mx_playbackRunning
           &&
           mx_playbackCurrentStep < inStepNumber ) {
        
        mx_playbackStepForward();
        }
    
    mx_playbackPaused = oldPaused;


    
    if( mx_playbackRunning ) {

        int  curDataPos  =
            mingin_getPersistDataPosition( mx_playbackDataStoreHandle );

        if( mx_loopPointHandles[1] != -1
            &&
            curDataPos > mx_loopPointHandles[1] ) {
            /* player dragged beyond our loop point
               move it to new one */
            mx_loopPointHandles[1] = curDataPos;
            mx_loopPointSteps  [1] = mx_playbackCurrentStep;
            mx_updateLoopPoints();
            }

        if( mx_loopPointHandles[0] != -1
            &&
            curDataPos < mx_loopPointHandles[0] ) {
            /* player dragged beyond our loop point
               move it to new one */
            mx_loopPointHandles[0] = curDataPos;
            mx_loopPointSteps  [0] = mx_playbackCurrentStep;
            mx_updateLoopPoints();
            }
        }

    
    if( ! mx_playbackRunning ) {
        maxigin_logInt( "Playback failed to step forward to step number "
                        "after jumping to full snapshot: ",
                        inStepNumber );
        }
    }



static void mx_playbackJumpToFullSnapshot( int inFullSnapshotIndex ) {

    int   indexJumpPos  =  mx_playbackIndexStartPos +
                           MAXIGIN_PADDED_INT_LENGTH * 2 * inFullSnapshotIndex;
    int   readPos;
    int   stepNumber;
    char  success;
    
    success = mingin_seekPersistData( mx_playbackDataStoreHandle,
                                      indexJumpPos );

    if( ! success ) {
        maxigin_logInt( "Playback jump failed to seek into index at pos: ",
                        indexJumpPos );
        mx_playbackEnd();
        return;
        }

    success = mx_readIntFromPersistData( mx_playbackDataStoreHandle,
                                         &stepNumber );
    
    if( ! success ) {
        mingin_log( "Playback jump failed to read step number from index\n" );
        mx_playbackEnd();
        return;
        }

    /* now jump to read full snapshot file position */
    indexJumpPos += MAXIGIN_PADDED_INT_LENGTH;
    
    success = mingin_seekPersistData( mx_playbackDataStoreHandle,
                                      indexJumpPos );

    if( ! success ) {
        maxigin_logInt( "Playback jump failed to seek into index at pos: ",
                        indexJumpPos );
        mx_playbackEnd();
        return;
        }
    
    
    success = mx_readIntFromPersistData( mx_playbackDataStoreHandle,
                                         &readPos );
    
    if( ! success ) {
        mingin_log( "Playback jump failed to read jump pos from index\n" );
        mx_playbackEnd();
        return;
        }

    success = mingin_seekPersistData( mx_playbackDataStoreHandle,
                                      readPos );

    if( ! success ) {
        maxigin_logInt( "Playback jump failed to seek to full frame at pos: ",
                        readPos );
        mx_playbackEnd();
        return;
        }
    mx_playbackFullSnapshotLastPlayed = inFullSnapshotIndex - 1;

    if( mx_playbackPaused ) {
        /* step now, to insta-jump to our jump snapshot and apply it
           if not paused, the next play step will do this anyway,
           and we don't want to double-step */

        /* note that we force FORWARD here, regardless of playback direction
           to fully apply our snapshot */
        mx_playbackStepForward();
        }
    else if( mx_playbackDirection == -1 ) {
        /* not paused, but playing in reverse */

        /* force a FORWARD step here to fully apply our snapshot */

        mx_playbackStepForward();
        }
    }



static void mx_playbackJumpHalfAhead( void ) {

    int numToJump =
        ( mx_playbackNumFullSnapshots - mx_playbackFullSnapshotLastPlayed ) / 2;

    if( numToJump > 0 ) {
        mx_startSoundPauseRamp();
        
        mx_startSoundShortFadeIn();

        mx_playbackJumping = 1;
        
        mx_playbackJumpToFullSnapshot(
            mx_playbackFullSnapshotLastPlayed + numToJump );
        }
    }



static void mx_playbackJumpHalfBack( void ) {

    int destToJump =
        ( mx_playbackFullSnapshotLastPlayed ) / 2;

    if( destToJump < mx_playbackFullSnapshotLastPlayed ) {
        
        mx_startSoundPauseRamp();
        
        mx_startSoundShortFadeIn();

        mx_playbackJumping = 1;
        
        mx_playbackJumpToFullSnapshot( destToJump );
        }
    }











void maxigin_logString( const char  *inLabel,
                        const char  *inVal ) {

    mingin_log( inLabel );
    mingin_log( inVal );
    mingin_log( "\n" );
    }



void maxigin_logInt( const char  *inLabel,
                     int          inVal ) {
    
    const char  *valString  =  maxigin_intToString( inVal );

    maxigin_logString( inLabel, valString );
    }



void maxigin_logInt2( const char  *inStringA,
                      int          inValB,
                      const char  *inStringC,
                      int          inValD,
                      const char  *inStringE ) {

    const char  *logString;

    logString = maxigin_stringConcat6( inStringA,
                                       maxigin_intToString( inValB ),
                                       inStringC,
                                       maxigin_intToString( inValD ),
                                       inStringE,
                                       "\n" );
    mingin_log( logString );
    }




int maxigin_stringLength( const char  *inString ) {
    
    int  len  =  0;
    
    while( inString[len] != '\0' ) {
        len++;
        }
    return len;
    }



char maxigin_stringsEqual( const char  *inStringA,
                           const char  *inStringB ) {
    
    int i  =  0;
    
    while( inStringA[i] == inStringB[i] &&
           inStringA[i] != '\0' ) {
        i++;
        }

    if( inStringA[i] == inStringB[i] ) {
        /* both terminated */
        return 1;
        }
    return 0;
    }







const char *maxigin_intToString( int  inInt ) {

    enum{  NUM_BUFFERS  =  10,
           BUFFER_LEN   =  20 };

    static  char  buffers[ NUM_BUFFERS ][ BUFFER_LEN ];
    static  int   nextBuffer                             =  0;

    unsigned int  c            =  0;
                  /* start with billions */
    int           divisor      =  1000000000;
    const char   *formatError  =  "[int_format_error]";
                  /* skip 0 digits until our first non-zero digit */
    int           qLowerLimit  =  1;
    char         *buffer;

    buffer = buffers[ nextBuffer ];
    
    
    if( inInt == 0 ) {
        return "0";
        }
    if( inInt < 0 ) {
        buffer[c] = '-';
        c++;
        /* we can't safely do this here for the negative-most value
           instead, do it for each q below */
        /*
        inInt *= -1;
        */
        }
    while( divisor >= 1 ) {
        
        int  q  =  inInt / divisor;

        int absQ = q;

        if( absQ < 0 ) {
            absQ = -absQ;
            }
        
        if( absQ >= qLowerLimit ) {
            if( absQ > 9 ) {
                return formatError;
                }
            if( c >= BUFFER_LEN - 1 ) {
                /* out of room? */
                return formatError;
                }
            
            buffer[c] = (char)( '0' + absQ );
            c++;
            /* we've seen at least one non-zero digit,
               so start allowing zeros now */
            qLowerLimit = 0;
            }
        inInt -= q * divisor;
        divisor /= 10;
        }
    
    /* terminate */
    buffer[c] = '\0';

    nextBuffer++;

    if( nextBuffer >= NUM_BUFFERS ) {
        nextBuffer = 0;
        }
    
    return buffer;  
    }



int maxigin_stringToInt( const char  *inString ) {
    
    int  sign  =  1;
    int  i     =  0;
    int  val   =  0;
    
    if( inString[i] == '-' ) {
        sign = -1;
        i++;
        }
    
    if( inString[i] < '0' || inString[i] > '9' ) {
        /* starts with non-digit */
        return 0;
        }

    /* stop after we've consumed all digits, even if there are non-digit
       characters (like spaces) afterward */
    while( inString[i] >= '0' && inString[i] <= '9' ) {
        val = val * 10 + ( inString[i] - '0' );
        i++;
        }
    
    return val * sign;
    }



static const unsigned char mx_flexHashTable[256] = {
    108,   35,   77,  207,    9,  111,  203,  175,
     70,  142,  194,  252,  115,  141,   32,  182,
    174,   15,  129,   33,   16,   43,  160,  144,
    149,   30,  197,  185,   54,  246,   75,  169,
    103,   66,   57,  240,   23,   68,  244,  232,
     81,   91,  147,  150,  223,   85,  124,  187,
    167,  110,  222,   80,   20,   95,  131,   74,
    242,   65,   49,   11,  139,   64,  181,    2,
    138,  176,   73,  239,  208,   39,  155,  163,
    168,  233,   50,  107,  173,  134,  180,  196,
      0,   69,  121,   82,  132,   17,   42,  212,
    143,   51,  192,  119,   21,   13,  137,  172,
    186,   60,  211,   47,  237,   46,   25,  254,
     53,  195,  198,    3,  250,   71,  227,  213,
    102,   78,  220,  146,  243,   37,  166,    4,
    190,   97,  178,  251,   45,  100,  159,  165,
    219,   34,  116,   22,  202,  179,  157,   38,
    230,  214,  118,  171,  151,  101,  199,   14,
    158,   98,  156,  117,   96,  231,  148,   92,
     12,  130,  161,  206,  218,  113,  193,  245,
     59,   24,    6,  112,  205,   55,  153,  247,
     88,  128,   36,  229,  170,  120,  210,  145,
    209,   26,    8,  200,  221,  177,   67,   89,
    215,  188,  235,  152,  133,  154,  136,  104,
     31,  204,   99,  241,   63,  164,   62,  109,
      1,  248,  191,  106,  140,   84,  226,  189,
    225,   40,  184,  114,   61,  122,  126,  217,
    183,  224,   93,  162,   87,   58,   83,  255,
     10,  105,   76,   28,  201,    7,   56,   52,
    123,  236,   72,  249,  216,  253,   19,   41,
     44,   48,  135,   27,   79,   29,   94,  238,
      5,   18,  228,  127,  125,   86,  234,   90
    };



void maxigin_flexHashInit( MaxiginFlexHashState  *inState,
                           int                    inHashLength,
                           unsigned char         *inHashBuffer ) {

    /*
      The following code inits the hash buffer with the following properties:

      1. Each freshly inited has buffer of a different length contains
         different values.

      2. Every freshly inited has buffer starts with the byte 0x77

      3. For very long hash buffers, the repeat cycle length of data in the
         fresly inited buffer is very very long.  This has been tested up
         to buffers with 100,000,000 bytes with no cycling.
    */
    
    int            j;
    
    unsigned char  i;
    unsigned char  n;
    unsigned char  k;
    unsigned char  m;
    unsigned char  index;
    
    int            run;
    
    int            hashLength  =  inHashLength;
    unsigned int   jBits;
    unsigned char  jBitsChar;
    
    i = 0;
    k = 199;
    n = 17;
    m = 107;
    
    /* zero our buffer to start */
    for( j = 0;
         j < hashLength;
         j ++ ) {
        
        inHashBuffer[j] = 0;
        }

    /* run twice, and xor second run into bytes from first
       we xor into our all-0 buffer in the first run */
    for( run = 0;
         run < 2;
         run++ ) {
        
        /* offset each run by 1, in case anything about the cycling
           of our variables lines up perfectly with hashLength.
           This also means that we only do one run if hashLength = 1 */
        
        for( j = run;
             j < hashLength;
             j ++ ) {
            
            /* walk through table values in order (by incrementing i)
               and use those values to mix with our running n, plus our
               current buffer value (0 at first, or what we computed last run
               later to get our next buffer value */

            /* also add in mix of bits from j, which makes our basic
               repeat cycle much longer.
               The pattern of jBits is more complex than a counter from 0..255
               that simply wraps around.  */
        
            jBits = (unsigned int)j;
            while( jBits > 255 ) {
                jBits = ( jBits >> 8 ) ^ ( jBits & 0xFF );
                }
            jBitsChar = (unsigned char)jBits;
            
            /* we increment i by 1 below, which walks through every value in the
               table in order.  But we also phase shift this walk according to k
               and m, and whenever k or m increments, this phase shift changes
               dramatically, due to the mx_flexHashTable lookups.
           
               The result is that we periodically jump to a different spot in
               the table and start incrementally walking from there,
               which makes our cycle period extremely long. */
        

            /* don't assume char is not larger than 8 bits
               so we can't count on wrap-around behavior above 255 */

            index = (unsigned char)( ( i +
                                       mx_flexHashTable[ k ] +
                                       mx_flexHashTable[m] )
                                     & 0xFF );

        
            n = n ^ mx_flexHashTable[ index ] ^ jBitsChar ^ inHashBuffer[j];
        
            inHashBuffer[j] = n;
        
        
            i = (unsigned char)( ( i + 1 ) & 0xFF );

        
            /* k increments much more slowly, roughly 1/64 as often as i
               but because we use n to decide when k increments, this happens
               on a very chaotic schedule that doesn't seem to have a pattern */
            if( n == 13 || n == 101 || n == 173  || n == 207 ) {
                k = (unsigned char)( ( k + 1 ) & 0xFF );
                }

            /* m increments roughly 1/256 as often as i */
            if( n == 67 ) {
                m = (unsigned char)( ( m + 1 ) & 0xFF );
                }
            }
        }
    

    /* push n forward one more time, so n is not equal to the first
       byte in our buffer in the inHashLength=1 case */
    n = n ^ mx_flexHashTable[i];

    inState->j              =  0;
    inState->n              =  n;
    inState->hashBuffer     =  inHashBuffer;
    inState->hashLength     =  hashLength;
    inState->lastInputByte  =  0;
    }



void maxigin_flexHashAdd( MaxiginFlexHashState  *inState,
                          int                    inNumBytes, 
                          const unsigned char   *inBytes ) {
    
    int             j           =  inState->j;
    unsigned char   n           =  inState->n;
    int             b;
    int             numBytes    =  inNumBytes;
    int             hashLength  =  inState->hashLength;
    unsigned char  *hashBuffer  =  inState->hashBuffer;
    int             bLimit;
    int             jLimit;

    
    /* mix in each byte of our hash buffer */


    /*
      This mixing opration is a multi-byte extension of Pearson Hashing,
      with the added twist that n holds the last hash buffer value
      that we touched.  This means that even with input that is all
      zero bytes, we still get complex mixing, as each byte in our buffer
      mixes with the previous byte in the buffer

      The basic form of the mixing operation for a sequence of bytes looks
      like this:

           while( b < numBytes ) {
               n = mx_flexHashTable[ hashBuffer[j] ^ inBytes[b] ^ n ];
               hashBuffer[j] = n;
        
               j++;
        
               if( j >= hashLength ) {
                   j = 0;
                   }
               b++;
               }

       We unroll this below to improve performance, but the actual algorithm
       is the above loop.
    */

    /*
      These limits tell us we're in the middle of our input buffer and
      hash buffer, which allows us to use the unrolled version.
      Note that if our hashLength is < 4, or our input data buffer is shorter
      than 4, we don't use these unrolled versions at all.
    */
    bLimit = numBytes - 4;
    jLimit = hashLength - 4;

    b = 0;

    while( b < bLimit ) {
        
        if( j < jLimit ) {
            /* safe to unroll 4x */
            
            n = mx_flexHashTable[ hashBuffer[j] ^ inBytes[b] ^ n ];
            hashBuffer[j] = n;
            j++;
            b++;
            
            n = mx_flexHashTable[ hashBuffer[j] ^ inBytes[b] ^ n ];
            hashBuffer[j] = n;
            j++;
            b++;
            
            n = mx_flexHashTable[ hashBuffer[j] ^ inBytes[b] ^ n ];
            hashBuffer[j] = n;
            j++;
            b++;
            
            n = mx_flexHashTable[ hashBuffer[j] ^ inBytes[b] ^ n ];
            hashBuffer[j] = n;
            j++;
            b++;
            } 
        

        /* back to regular loop for final j values */
        
        n = mx_flexHashTable[ hashBuffer[j] ^ inBytes[b] ^ n ];
        hashBuffer[j] = n;
        
        j++;
        
        if( j >= hashLength ) {
            j = 0;
            }
        b++;
        }


    /* and our most basic loop for final b values, toward end of buffer */
    while( b < numBytes ) {
        n = mx_flexHashTable[ hashBuffer[j] ^ inBytes[b] ^ n ];
        hashBuffer[j] = n;
        
        j++;
        
        if( j >= hashLength ) {
            j = 0;
            }
        b++;
        }
    
        

    inState->j = j;
    inState->n = n;

    if( inNumBytes > 0 ) {
        inState->lastInputByte = inBytes[ inNumBytes - 1 ];
        }
    }



void maxigin_flexHashFinish( MaxiginFlexHashState  *inState ) {
    
    int             j;
    int             run;
    unsigned char   n           =  inState->n;
    int hashLength              =  inState->hashLength;
    unsigned char  *hashBuffer  =  inState->hashBuffer;
    unsigned char   lastByte    =  inState->lastInputByte;

    
    /*
      mix last input byte in 4 more times

      We do this with lastByte to improve behavior dramatically in
      few-byte-input cases (if we only have 1 input byte, for example,
      we want it to touch every byte in our hash directly)
     */
    
    for( run = 0;
         run < 4;
         run ++ ) {
        
        for( j = 0;
             j < hashLength;
             j ++ ) {
            
            n = mx_flexHashTable[ hashBuffer[j] ^ lastByte ^ n ];
            hashBuffer[j] = n;
            }
        }
    }



void maxigin_flexHash( int                   inNumBytes,
                       const unsigned char  *inBytes,
                       int                   inHashLength, 
                       unsigned char        *inHashBuffer ) {
    
    MaxiginFlexHashState  s;
    
    maxigin_flexHashInit( &s,
                          inHashLength,
                          inHashBuffer );

    maxigin_flexHashAdd( &s,
                         inNumBytes,
                         inBytes );

    maxigin_flexHashFinish( &s );
    }





/* for 4-bit nibbles */
static char mx_nibbleToHex( unsigned char  inNibble ) {
    if( inNibble < 10 ) {
        return (char)( '0' + inNibble );
        }
    else {
        return (char)( 'A' + ( inNibble - 10 ) );
        }
    }



void maxigin_hexEncode( int                   inNumBytes,
                        const unsigned char  *inBytes, 
                        char                 *inHexBuffer ) {
    
    int  stringPos  =  0;
    int  i;
    
    for( i = 0;
         i < inNumBytes;
         i ++ ) {
        
        unsigned char  b      =  inBytes[i];
        unsigned char  upper  =  ( b >> 4 );
        unsigned char  lower  =  b & 0x0F;

        inHexBuffer[ stringPos ] = mx_nibbleToHex( upper );

        stringPos++;
        
        inHexBuffer[ stringPos ] = mx_nibbleToHex( lower );
        
        stringPos++;
        }
    
    inHexBuffer[stringPos] = '\0';
    }



const char *maxigin_stringHash8Byte( const char  *inString ) {

    enum{  NUM_BUFFERS  =  10,
           BUFFER_LEN   =  17 };

    static  char           buffers[ NUM_BUFFERS ][ BUFFER_LEN ];
    static  int            nextBuffer                             =  0;
    static  unsigned char  hashBuffer[ 8 ];
    
    char  *returnVal;


    maxigin_flexHash( maxigin_stringLength( inString ),
                      (unsigned char *)inString,
                      8,
                      hashBuffer );

    maxigin_hexEncode( 8,
                       hashBuffer,
                       buffers[ nextBuffer ] );

    returnVal = buffers[ nextBuffer ];

    nextBuffer++;

    if( nextBuffer >= NUM_BUFFERS ) {
        nextBuffer = 0;
        }

    return returnVal;
    }



int maxigin_readIntSetting( const char  *inSettingName,
                            int          inDefaultValue ) {
    
    int   readHandle;
    int   v;
    char  success;
    
    readHandle = mingin_startReadPersistData( inSettingName,
                                              &v );

    if( readHandle == -1 ) {
        return inDefaultValue;
        }

    success = mx_readIntFromPersistData( readHandle,
                                         &v );

    mingin_endReadPersistData( readHandle );
    
    if( ! success ) {
        return inDefaultValue;
        }

    return v;
    }



char maxigin_readFlagSetting( const char  *inSettingName,
                              char         inDefaultValue ) {

    int  val  =  maxigin_readIntSetting( inSettingName,
                                         inDefaultValue );

    if( val != 0 ) {
        return 1;
        }
    
    return 0;
    }




char maxigin_readBulkDataStringToken( const char  *inBulkDataName,
                                      int          inBufferSize,
                                      char        *outBuffer ) {
    int          readHandle;
    int          v;
    const char  *readToken;
    int          tokenLength;
    int          i;
    
    readHandle = mingin_startReadBulkData( inBulkDataName,
                                           &v );

    if( readHandle == -1 ) {
        return 0;
        }

    readToken = mx_readShortTokenFromBulkData( readHandle );

    mingin_endReadBulkData( readHandle );

    if( readToken == 0 ) {
        return 0;
        }

    mingin_endReadBulkData( readHandle );

    tokenLength = maxigin_stringLength( readToken );
    
    if( tokenLength + 1 > inBufferSize ) {
        /* not enough room in buffer */
        return 0;
        }

    for( i = 0;
         i < tokenLength + 1;
         i ++ ) {
        outBuffer[ i ] = readToken[ i ];
        }

    return 1;
    }



void maxigin_writeIntSetting( const char  *inSettingName,
                              int          inValue ) {
    
    int          writeHandle;
    const char  *intAsString;
    
    writeHandle = mingin_startWritePersistData( inSettingName );

    if( writeHandle == -1 ) {
        /* failed */
        return;
        }

    /* on failure, writing a setting is a no-op */

    /* special case here:
       write lone int to setting without a terminating \0
       This makes these settings files end-user editable */

    intAsString = maxigin_intToString( inValue );

    mingin_writePersistData( writeHandle,
                             maxigin_stringLength( intAsString ),
                             (unsigned char*)intAsString );

    mingin_endWritePersistData( writeHandle );
    }



const char *maxigin_stringConcat( const char  *inStringA,
                                  const char  *inStringB ) {
    
    enum{  NUM_BUFFERS  =  10,
           BUFFER_LEN   =  256 };

    static  char  buffers[ NUM_BUFFERS ][ BUFFER_LEN ];
    static  int   nextBuffer                             =  0;

    int    i           =  0;
    int    a           =  0;
    int    b           =  0;
    char  *returnVal;
    
    
    while( i < BUFFER_LEN - 1
           &&
           inStringA[ a ] != '\0' ) {

        buffers[ nextBuffer ][i] = inStringA[ a ];

        a++;
        i++;
        }

    while( i < BUFFER_LEN - 1
           &&
           inStringB[ b ] != '\0' ) {

        buffers[ nextBuffer ][i] = inStringB[ b ];

        b++;
        i++;
        }

    /* terminate */

    buffers[ nextBuffer ][i] = '\0';

    returnVal = buffers[ nextBuffer ];

    nextBuffer++;

    if( nextBuffer >= NUM_BUFFERS ) {
        nextBuffer = 0;
        }

    return returnVal;
    }



const char *maxigin_stringConcat3( const char  *inStringA,
                                   const char  *inStringB,
                                   const char  *inStringC ) {
    
    return maxigin_stringConcat( maxigin_stringConcat( inStringA,
                                                       inStringB ),
                                 inStringC );
    }



const char *maxigin_stringConcat4( const char  *inStringA,
                                   const char  *inStringB,
                                   const char  *inStringC,
                                   const char  *inStringD ) {
    
    return maxigin_stringConcat( maxigin_stringConcat3( inStringA,
                                                        inStringB,
                                                        inStringC ),
                                 inStringD );
    }



const char *maxigin_stringConcat5( const char  *inStringA,
                                   const char  *inStringB,
                                   const char  *inStringC,
                                   const char  *inStringD,
                                   const char  *inStringE ) {
    
    return maxigin_stringConcat( maxigin_stringConcat4( inStringA,
                                                        inStringB,
                                                        inStringC,
                                                        inStringD ),
                                 inStringE );
    }



const char *maxigin_stringConcat6( const char  *inStringA,
                                   const char  *inStringB,
                                   const char  *inStringC,
                                   const char  *inStringD,
                                   const char  *inStringE,
                                   const char  *inStringF ) {
    
    return maxigin_stringConcat( maxigin_stringConcat5( inStringA,
                                                        inStringB,
                                                        inStringC,
                                                        inStringD,
                                                        inStringE ),
                                 inStringF );
    }



void maxigin_stringCopy( const char  *inString,
                         char        *inDest ) {

    int  i  =  0;

    while( inString[i] != '\0' ) {
        inDest[i] = inString[i];
        i++;
        }

    inDest[i] = '\0';
    }



typedef struct MaxiginWavFormat {

        int  bulkResourceHandle;
        
        int  numChannels;
        int  sampleRate;

        /* byte location of first sample in the bulk data store */
        int  firstSampleLocation;

        int  numSampleFrames;

        /* total length of the data, including the header */
        int  totalDataLength;
        
    } MaxiginWavFormat;



static char mx_openWavData( const char        *inBulkResourceName,
                            MaxiginWavFormat  *outFormat );



static  MaxiginWavFormat  mx_musicData;
static  char              mx_musicLoaded     =     0;
static  int               mx_soundDirection  =     1;

#define  MAXIGIN_AUDIO_MIXING_NUM_SAMPLES        256
#define  MAXIGIN_WAV_READING_BYTES              1024

static  long  mx_audioMixingBuffers[2][ MAXIGIN_AUDIO_MIXING_NUM_SAMPLES ];

static  unsigned char  mx_wavReadingBuffer[ MAXIGIN_WAV_READING_BYTES ];






int maxigin_initSoundEffect( const char  *inBulkResourceName ) {

    char                 success;
    int                  newHandle;
    MaxiginWavFormat     wavFormat;
    int                  sampleBytes;
    MaxiginSoundEffect  *effect;
    int                  numRead;
    int                  b;



    if( mx_resourceCacheLoaded ) {

        if( mx_nextCachedSoundHandle < mx_numSoundEffects ) {

            if( maxigin_stringsEqual(
                    mx_soundEffects[ mx_nextCachedSoundHandle ].
                        bulkResourceName,
                    inBulkResourceName ) ) {
                int  thisHandle = mx_nextCachedSoundHandle;
                mx_nextCachedSoundHandle ++;
                return thisHandle;
                }
            }
        maxigin_logString( "Mismatch in resource cache for:  ",
                           inBulkResourceName );

        mx_resourceCacheBad = 1;
        }

    
    if( mx_numSoundEffects >= MAXIGIN_MAX_NUM_SOUND_EFFECTS ) {
        maxigin_logString( "Failed to load sound effect because too many "
                           "already loaded: ",
                           inBulkResourceName );
        return -1;
        }
    

    success = mx_openWavData( inBulkResourceName,
                              & wavFormat );

    if( ! success ) {
        maxigin_logString( "Failed to load sound effect because parsing "
                           "WAV data failed: ",
                           inBulkResourceName );
        return -1;
        }


    if( wavFormat.numChannels != 2 ) {
        mingin_endReadBulkData( wavFormat.bulkResourceHandle );

        maxigin_logString( "Failed to load sound effect because it doesn't "
                           "have two channels: ",
                           inBulkResourceName );
        return -1;
        }

    
    /* 16 bit stereo */
    sampleBytes = wavFormat.numSampleFrames * 4;

    if( sampleBytes + mx_numSoundBytes > MAXIGIN_MAX_TOTAL_SOUND_BYTES ) {

        mingin_endReadBulkData( wavFormat.bulkResourceHandle );

        maxigin_logString( "Failed to load sound effect because it would "
                           "overflow MAXIGIN_MAX_TOTAL_SOUND_BYTES: ",
                           inBulkResourceName );
        return -1;
        }

    newHandle = mx_numSoundEffects;

    

    effect = &( mx_soundEffects[ newHandle ] );
    
    effect->numSampleFrames = wavFormat.numSampleFrames;
    effect->startByte = mx_numSoundBytes;


    b = 0;
    while( inBulkResourceName[ b ] != '\0'
           &&
           b < MAXIGIN_RES_MAX_BULK_NAME_LENGTH - 1 ) {

        effect->bulkResourceName[ b ] = inBulkResourceName[ b ];
        b++;
        }
    effect->bulkResourceName[ b ] = '\0';
    

    /* now read all sample bytes into memory buffer */

    numRead = mingin_readBulkData( wavFormat.bulkResourceHandle,
                                   sampleBytes,
                                   &( mx_soundBytes[ effect->startByte ] ) );

    if( numRead != sampleBytes ) {
        mingin_endReadBulkData( wavFormat.bulkResourceHandle );

        maxigin_logString( "Failed to read all sample bytes from WAV "
                           "data when trying to read sound effect: ",
                           inBulkResourceName );
        return -1;
        }

    

    mx_numSoundEffects ++;
    mx_numSoundBytes += sampleBytes;

    mingin_endReadBulkData( wavFormat.bulkResourceHandle );
    
    return newHandle;
    }









typedef struct MaxiginPlayingSoundEffect {
    
        int   soundHandle;

        int   loudness;

        int   dataPos;

        char  done;

        char  recordable;

        char  paused;

        char  pausedRampDone;

        char  unpausedRampDone;
        
    } MaxiginPlayingSoundEffect;



static  MaxiginPlayingSoundEffect  mx_playingSoundEffects[
                                       MAXIGIN_MAX_NUM_PLAYING_SOUND_EFFECTS ];

static  int                        mx_numPlayingSoundEffects      =  0;


static  int                        mx_justStartedSoundEffects[
                                       MAXIGIN_MAX_NUM_PLAYING_SOUND_EFFECTS ];

static  int                        mx_justStartedSoundEffectsLoudness[
                                       MAXIGIN_MAX_NUM_PLAYING_SOUND_EFFECTS ];

static  int                        mx_numJustStartedSoundEffects  =  0;


static  int                        mx_justEndedSoundEffects[
                                       MAXIGIN_MAX_NUM_PLAYING_SOUND_EFFECTS ];

static  int                        mx_justEndedSoundEffectsLoudness[
                                       MAXIGIN_MAX_NUM_PLAYING_SOUND_EFFECTS ];

static  int                        mx_numJustEndedSoundEffects  =  0;



static void mx_endAllSoundEffectsNow( void ) {
    mingin_lockAudio();

    mx_numPlayingSoundEffects = 0;

    mingin_unlockAudio();
    }


static void mx_clearJustStartedSoundEffects( void ) {
    mx_numJustStartedSoundEffects = 0;
    }



static int mx_getNumJustStartedSoundEffects( void ) {
    return mx_numJustStartedSoundEffects;
    }


static int mx_getNumJustEndedSoundEffects( void ) {
    return mx_numJustEndedSoundEffects;
    }



static int mx_getNextJustStartedSoundEffect( int  *outLoudness ) {

    int  returnVal;

    if( mx_numJustStartedSoundEffects == 0 ) {
        return -1;
        }

    returnVal = mx_justStartedSoundEffects[ mx_numJustStartedSoundEffects - 1 ];

    *outLoudness =
        mx_justStartedSoundEffectsLoudness[ mx_numJustStartedSoundEffects - 1 ];

    mx_numJustStartedSoundEffects--;

    return returnVal;
    }



static int mx_getNextJustEndedSoundEffect( int  *outLoudness ) {

    int  returnVal;

    if( mx_numJustEndedSoundEffects == 0 ) {
        return -1;
        }

    returnVal = mx_justEndedSoundEffects[ mx_numJustEndedSoundEffects - 1 ];

    *outLoudness =
        mx_justEndedSoundEffectsLoudness[ mx_numJustEndedSoundEffects - 1 ];

    mx_numJustEndedSoundEffects--;

    return returnVal;
    }



static int mx_getLiveSoundEffects( int *outHandleBuffer,
                                   int *outLoudnessBuffer,
                                   int *outDataPosBuffer ) {
    int  num;
    int  i;
    
    mingin_lockAudio();

    num = 0;

    for( i = 0;
         i < mx_numPlayingSoundEffects;
         i ++ ) {

        if( ! mx_playingSoundEffects[i].done ) {
            outHandleBuffer  [num] = mx_playingSoundEffects[i].soundHandle;
            outLoudnessBuffer[num] = mx_playingSoundEffects[i].loudness;
            outDataPosBuffer [num] = mx_playingSoundEffects[i].dataPos;

            num ++;
            }
        }
    mingin_unlockAudio();

    return num;
    }



static void mx_pauseAllPlayingSoundEffects( void ) {
    
    int i;
                
    mingin_lockAudio();
                
    for( i = 0;
         i < mx_numPlayingSoundEffects;
         i ++ ) {

        if( ! mx_playingSoundEffects[ i ].paused ) {
            mx_playingSoundEffects[ i ].paused = 1;
            mx_playingSoundEffects[ i ].pausedRampDone = 0;
            mx_playingSoundEffects[ i ].unpausedRampDone = 0;
            }
        }

    mingin_unlockAudio();
    }



static void mx_unpauseAllPlayingSoundEffects( void ) {
    
    int i;
                
    mingin_lockAudio();
                
    for( i = 0;
         i < mx_numPlayingSoundEffects;
         i ++ ) {

        if( mx_playingSoundEffects[ i ].paused ) {
            mx_playingSoundEffects[ i ].paused = 0;
            mx_playingSoundEffects[ i ].pausedRampDone = 1;
            mx_playingSoundEffects[ i ].unpausedRampDone = 0;
            }
        }

    mingin_unlockAudio();
    }



static void mx_processDoneSoundEffects( void ) {

    int  i;
    
    /* clean up any that have become done */

    mingin_lockAudio();
    
    for( i = 0;
         i < mx_numPlayingSoundEffects;
         i ++ ) {

        if( mx_playingSoundEffects[ i ].done ) {

            int  handle      =  mx_playingSoundEffects[ i ].soundHandle;
            int  loudness    =  mx_playingSoundEffects[ i ].loudness;
            char recordable  =  mx_playingSoundEffects[ i ].recordable;
            
            /* swap last into this spot and shrink */

            if( i != mx_numPlayingSoundEffects - 1 ) {

                mx_playingSoundEffects[ i ] =
                    mx_playingSoundEffects[ mx_numPlayingSoundEffects - 1 ];

                /* since we're moving an un-checked sound into this
                   spot, we need to check this spot again */
                i --;
                }
             
            mx_numPlayingSoundEffects --;

            /* now log it in our just done list */
            if( recordable
                &&
                mx_numJustEndedSoundEffects <
                MAXIGIN_MAX_NUM_PLAYING_SOUND_EFFECTS ) {
        
                mx_justEndedSoundEffects[ mx_numJustEndedSoundEffects ] =
                    handle;
                mx_justEndedSoundEffectsLoudness[ mx_numJustEndedSoundEffects ] =
                    loudness;
                
                mx_numJustEndedSoundEffects++;
                }
            }
        }

    mingin_unlockAudio();
    }






void maxigin_playSoundEffect( int  inSoundEffectHandle,
                              int  inLoudness ) {

    mx_playSoundEffectWithPos( inSoundEffectHandle,
                               inLoudness,
                               -1 );
    }



void mx_playSoundEffectWithPos( int  inSoundEffectHandle,
                                int  inLoudness,
                                int  inDataPos ) {

    int  playingLoudness  =  inLoudness;
    
    if( inSoundEffectHandle == -1 ) {
        return;
        }

    mingin_lockAudio();


    if( mx_numPlayingSoundEffects >= MAXIGIN_MAX_NUM_PLAYING_SOUND_EFFECTS ) {

        mingin_unlockAudio();

        mingin_log( "Skipping sound effect because "
                    "too many already playing.\n" );
        return;
        }

    if( mx_soundEffectsVolume < MAXIGIN_MAX_SOUND_LOUDNESS ) {
        /* scale playing loudness by global setting */

        playingLoudness =
            (int)(
                ( (long)playingLoudness * (long)mx_soundEffectsVolume ) /
                MAXIGIN_MAX_SOUND_LOUDNESS );
        
        /* however, do not *record* this loudness in
           mx_justStartedSoundEffectsLoudness  */
        }
    

    mx_playingSoundEffects[ mx_numPlayingSoundEffects ].soundHandle =
                                                            inSoundEffectHandle;

    mx_playingSoundEffects[ mx_numPlayingSoundEffects ].loudness =
                                                            playingLoudness;
    
    mx_playingSoundEffects[ mx_numPlayingSoundEffects ].dataPos =
        mx_soundEffects[ inSoundEffectHandle ].startByte;

    mx_playingSoundEffects[ mx_numPlayingSoundEffects ].recordable =
        ! mx_menuShowing
        &&
        ! mx_playbackRunning;

    mx_playingSoundEffects[ mx_numPlayingSoundEffects ].paused           = 0;
    mx_playingSoundEffects[ mx_numPlayingSoundEffects ].pausedRampDone   = 1;
    mx_playingSoundEffects[ mx_numPlayingSoundEffects ].unpausedRampDone = 1;

    if( mx_soundDirection == -1 ) {
        /* play sound backward, data pos points to first byte in last
           sample frame */
        mx_playingSoundEffects[ mx_numPlayingSoundEffects ].dataPos +=
            mx_soundEffects[ inSoundEffectHandle ].numSampleFrames * 4
            - 4;
        }

    if( inDataPos != -1 ) {
        /* a data pos override */
        
        if( inDataPos < mx_soundEffects[ inSoundEffectHandle ].startByte
            ||
            inDataPos >
                mx_soundEffects[ inSoundEffectHandle ].startByte +
                mx_soundEffects[ inSoundEffectHandle ].numSampleFrames * 4
                - 4 ) {

            mingin_unlockAudio();
            
            maxigin_logInt( "Skipping playing sound effect because "
                            "supplied data position is out of range: ",
                            inDataPos );
            return;
            }
        
        mx_playingSoundEffects[ mx_numPlayingSoundEffects ].dataPos = inDataPos;
        }
    

    mx_playingSoundEffects[ mx_numPlayingSoundEffects ].done = 0;

    mx_numPlayingSoundEffects ++;
    
    mingin_unlockAudio();

    if( ! mx_menuShowing
        &&
        ! mx_playbackRunning ) {
        
        /* don't include menu sound effects in recorded sound effects
           lists, because recording is paused while menu is open */

        /* also don't include sound effects generated during playback itself,
           since no recording is running then, and they pile up, unconsumed */
        
        if( mx_numJustStartedSoundEffects <
            MAXIGIN_MAX_NUM_PLAYING_SOUND_EFFECTS ) {
        
            mx_justStartedSoundEffects[ mx_numJustStartedSoundEffects ] =
                inSoundEffectHandle;
            mx_justStartedSoundEffectsLoudness[ mx_numJustStartedSoundEffects ] =
                inLoudness;
            mx_numJustStartedSoundEffects++;
            }
        }
    }



static void mx_mixInOneSoundEffectSamples( int  inPlayingSoundIndex,
                                           int  inNumSampleFrames ) {
    int                  dataPos;
    int                  f;
    int                  numFramesToMix       =  inNumSampleFrames;
    MaxiginSoundEffect  *effect;
    char                 consumingLastFrame   =  0;
    char                 consumingFirstFrame  =  0;
    int                  numFramesUsed;
    int                  numFramesLeft;
    int                  dataPosJump;
    long                 loudness;
    long                 baseLoudness;
    char                 tweakLoudness        =  0;
    char                 rampLoudnessIn       =  0;
    char                 rampLoudnessOut      =  0;
    
    if( mx_playingSoundEffects[ inPlayingSoundIndex ].done ) {
        return;
        }

    if( mx_playingSoundEffects[ inPlayingSoundIndex ].paused
        &&
        mx_playingSoundEffects[ inPlayingSoundIndex ].pausedRampDone ) {
        
        /* sound faded out nicely, can skip playing it now */
        return;
        }

    
    /* f is frame index in our mixing buffer */
    f = 0;

    /* truncate if there's not enough room in our mixing buffer */
    if( numFramesToMix > MAXIGIN_AUDIO_MIXING_NUM_SAMPLES ) {
        numFramesToMix = MAXIGIN_AUDIO_MIXING_NUM_SAMPLES;
        }

    effect = &( mx_soundEffects[
                       mx_playingSoundEffects[
                           inPlayingSoundIndex ].soundHandle ] );
    

    /* when playing forward OR backward dataPos points first byte of next sample
       frame to read..
    */

    dataPos = mx_playingSoundEffects[ inPlayingSoundIndex ].dataPos;

    if( dataPos < 0 ) {
        mingin_log( "Bad data position stored in playing sound effect.\n" );

        mx_playingSoundEffects[ inPlayingSoundIndex ].done = 1;
        return;
        }

    numFramesUsed = ( dataPos - effect->startByte ) / 4 ;
    
    numFramesLeft = effect->numSampleFrames - numFramesUsed;
        

    if( mx_soundDirection == 1 ) {     
        if( numFramesToMix >= numFramesLeft ) {
            numFramesToMix = numFramesLeft;
            consumingLastFrame = 1;
            }
        dataPosJump = 4;
        }
    else {
        /* backwards direction */

        int  numFramesAvail  =  numFramesUsed + 1;

        if( numFramesToMix >= numFramesAvail ) {
            numFramesToMix = numFramesAvail;
            consumingFirstFrame = 1;
            }
        dataPosJump = -4;
        }

    loudness = mx_playingSoundEffects[ inPlayingSoundIndex ].loudness;

    if( loudness < MAXIGIN_MAX_SOUND_LOUDNESS ) {
        tweakLoudness = 1;
        }

    baseLoudness = loudness;
    
    if( mx_playingSoundEffects[ inPlayingSoundIndex ].paused
        &&
        ! consumingLastFrame
        &&
        ! consumingFirstFrame ) {
        
        tweakLoudness    = 1;
        rampLoudnessOut  = 1;
        }
    else if( ! mx_playingSoundEffects[ inPlayingSoundIndex ].paused
             &&
             ! mx_playingSoundEffects[ inPlayingSoundIndex ].unpausedRampDone
             &&
             ! consumingLastFrame
             &&
             ! consumingFirstFrame ) {

        tweakLoudness    = 1;
        rampLoudnessIn   = 1;
        }
    
    
    while( f < numFramesToMix ) {
                            
        unsigned short  uL;
        unsigned short  uR;
                            
        uL = (unsigned short)( 
            mx_soundBytes[ dataPos     ] |
            mx_soundBytes[ dataPos + 1 ] << 8 );
                            
        uR = (unsigned short)( 
            mx_soundBytes[ dataPos + 2 ] |
            mx_soundBytes[ dataPos + 3 ] << 8 );

        dataPos += dataPosJump;

        if( tweakLoudness ) {

            if( rampLoudnessOut) {
                loudness =
                    ( baseLoudness * (numFramesToMix - f ) ) / numFramesToMix;
                }
            else if( rampLoudnessIn ) {
                loudness =
                    ( baseLoudness * f ) / numFramesToMix;
                }
            
            mx_audioMixingBuffers[0][ f ] +=
                (short)( ( (short)uL * loudness ) / MAXIGIN_MAX_SOUND_LOUDNESS );
            mx_audioMixingBuffers[1][ f ] +=
                (short)( ( (short)uR * loudness ) / MAXIGIN_MAX_SOUND_LOUDNESS );
            }
        else {
            mx_audioMixingBuffers[0][ f ] += (short)uL;
            mx_audioMixingBuffers[1][ f ] += (short)uR;
            }
                            
        f++;
        }
 
    if( consumingLastFrame ) {
        /* this mixing batch consumes last frame in WAV data */

        mx_playingSoundEffects[ inPlayingSoundIndex ].done = 1;
        return;
        }
    else if( consumingFirstFrame ) {
        /* this backwards mixing batch consumes first frame */

        mx_playingSoundEffects[ inPlayingSoundIndex ].done = 1;
        return;
        }

    if( rampLoudnessOut ) {
        mx_playingSoundEffects[ inPlayingSoundIndex ].pausedRampDone = 1;
        }
    else if( rampLoudnessIn ) {
        mx_playingSoundEffects[ inPlayingSoundIndex ].unpausedRampDone = 1;
        }

    mx_playingSoundEffects[ inPlayingSoundIndex ].dataPos = dataPos;
    }


        

/* mix playing sound effects into mx_audioMixingBuffers
   taking music direction into account

   inNumSampleFrames should be <= MAXIGIN_AUDIO_MIXING_NUM_SAMPLES

*/
static void mx_mixInAllSoundEffectsSamples( int  inNumSampleFrames ) {

    int  i;
    
    if( mx_numPlayingSoundEffects == 0 ) {
        return;
        }

    for( i = 0;
         i < mx_numPlayingSoundEffects;
         i ++ ) {

        mx_mixInOneSoundEffectSamples( i,
                                       inNumSampleFrames );
        }
    }




/* mix music samples into mx_audioMixingBuffers
   taking music direction into account.

   inNumSampleFrames should be <= MAXIGIN_AUDIO_MIXING_NUM_SAMPLES

*/
static void mx_mixInMusicSamples( int  inNumSampleFrames ) {

    
    int  dataPos;
    int  numFramesLeft;
    int  numFramesUsed;
    int  f;
    int  numFramesToMix   =  inNumSampleFrames;
    int  numFramesMixed   =  0;
    
    /* f is frame index in our mixing buffer */
    f = 0;

    /* truncate if there's not enough room in our mixing buffer */
    if( numFramesToMix > MAXIGIN_AUDIO_MIXING_NUM_SAMPLES ) {
        numFramesToMix = MAXIGIN_AUDIO_MIXING_NUM_SAMPLES;
        }

    if( mx_soundDirection == -1 ) {
        /* f starts at end and walks backward */
        f = numFramesToMix - 1;
        }

    /* when playing forward, dataPos points to NEXT byte to read
       when playing backward, dataPos points to last byte in next block
       to read backward (last byte should be included in next backward
       read) */
    
    dataPos = mingin_getBulkDataPosition( mx_musicData.bulkResourceHandle );

    if( dataPos < 0 ) {
        mingin_log( "Getting position in WAV bulk data failed\n" );
                            
        mingin_endReadBulkData( mx_musicData.bulkResourceHandle );
        mx_musicLoaded = 0;
        return;
        }

    
    while( numFramesMixed < numFramesToMix ) {

        int   numFramesToMixThisStep  =  numFramesToMix - numFramesMixed;
        char  consumingLastFrame      =  0;
        char  consumingFirstFrame     =  0;
        int   numBytesToRead;
        int   numBytesRead            =  0;
        char  adjustVolume            =  0;
        int   moveVolume              =  0;
        numFramesUsed =
            ( dataPos - mx_musicData.firstSampleLocation )
            /
            ( mx_musicData.numChannels * 2 );
    
        numFramesLeft = mx_musicData.numSampleFrames - numFramesUsed;


        if( mx_musicVolumeTarget < MAXIGIN_MAX_MUSIC_LOUDNESS ) {
            adjustVolume = 1;

            if( mx_musicVolumeTarget > mx_musicVolume ) {
                moveVolume = +1;
                }
            else if( mx_musicVolumeTarget < mx_musicVolume ) {
                moveVolume = -1;
                }
            }
        

        if( mx_soundDirection == 1 ) {
            if( numFramesToMixThisStep > numFramesLeft ) {
                numFramesToMixThisStep = numFramesLeft;
                consumingLastFrame = 1;
                }
            }
        else {
            /* backwards direction */

            int  numFramesAvail  =  numFramesUsed + 1;

            if( numFramesToMixThisStep > numFramesAvail ) {
                numFramesToMixThisStep = numFramesAvail;
                consumingFirstFrame = 1;
                }
            }
    
        numBytesToRead = numFramesToMixThisStep * 4;
                    
        while( numBytesRead < numBytesToRead ) {

            int  numBytesToReadNow    =  numBytesToRead
                                           - numBytesRead;
            int  numRead;
            int  wavB                 =  0;
                        
            if( numBytesToReadNow > MAXIGIN_WAV_READING_BYTES ) {

                numBytesToReadNow = MAXIGIN_WAV_READING_BYTES;
                }

            if( mx_soundDirection == -1 ) {
                /* walk backward in file and read block of data from there */

                /* when walking backward, dataPos points to last byte
                   in our backward block */
                
                dataPos -= numBytesToReadNow - 4;
                
                if( ! mingin_seekBulkData( mx_musicData.bulkResourceHandle,
                                           dataPos ) ) {
                    mingin_log(
                        "Seeking backwards in WAV bulk data failed\n" );
                            
                    mingin_endReadBulkData( mx_musicData.bulkResourceHandle );
                    mx_musicLoaded = 0;
                            
                    return;
                    }
                }
                
            numRead =
                mingin_readBulkData(
                    mx_musicData.bulkResourceHandle,
                    numBytesToReadNow,
                    mx_wavReadingBuffer );

            if( numRead != numBytesToReadNow ) {

                mingin_log(
                    "Reading from music WAV bulk data failed\n" );
                            
                mingin_endReadBulkData( mx_musicData.bulkResourceHandle );
                mx_musicLoaded = 0;
                            
                return;
                }

            /* keep dataPos updated as we read file */
            if( mx_soundDirection == 1 ) {
                dataPos += numBytesToReadNow;
                }
            else {
                /* data pos is at start of block we just read
                   move it backward 1 frame so it points to end of next
                   backwards block */
                dataPos -= 4;
                
                /* but rewind back there now */
                if( ! mingin_seekBulkData( mx_musicData.bulkResourceHandle,
                                           dataPos ) ) {
                    mingin_log(
                        "Seeking backwards in WAV bulk data failed\n" );
                            
                    mingin_endReadBulkData( mx_musicData.bulkResourceHandle );
                    mx_musicLoaded = 0;
                            
                    return;
                    }
                }
            

            while( wavB < numBytesToReadNow ) {
                            
                unsigned short  uL;
                unsigned short  uR;
                            
                uL = (unsigned short)( 
                    mx_wavReadingBuffer[ wavB     ] |
                    mx_wavReadingBuffer[ wavB + 1 ] << 8 );

                wavB += 2;
                            
                uR = (unsigned short)( 
                    mx_wavReadingBuffer[ wavB     ] |
                    mx_wavReadingBuffer[ wavB + 1 ] << 8 );

                wavB += 2;

                if( adjustVolume ) {
                    uL = (unsigned short)(
                        ( (short)uL * (long)mx_musicVolume )
                        / MAXIGIN_MAX_MUSIC_LOUDNESS );
                    uR = (unsigned short)(
                        ( (short)uR * (long)mx_musicVolume )
                        / MAXIGIN_MAX_MUSIC_LOUDNESS );

                    if( moveVolume != 0 ) {
                        mx_musicVolume += moveVolume;

                        if( mx_musicVolume == mx_musicVolumeTarget ) {
                            moveVolume = 0;
                            }
                        }
                    }
                
                mx_audioMixingBuffers[0][ f ] += (short)uL;
                mx_audioMixingBuffers[1][ f ] += (short)uR;
                            
                /* next (or previous, if backward) frame of 4 bytes
                   wavB has already been advanced by 4*/
                f += mx_soundDirection;
                }
            

            numBytesRead += numBytesToReadNow;
            }

        numFramesMixed += numFramesToMixThisStep;

        if( consumingLastFrame ) {
            /* this mixing batch consumes last frame in WAV data
               rewind so it will loop from here */
            if( ! mingin_seekBulkData( mx_musicData.bulkResourceHandle,
                                       mx_musicData.firstSampleLocation ) ) {

                mingin_log(
                    "Seeking back to start of music WAV bulk data failed\n" );
                            
                mingin_endReadBulkData( mx_musicData.bulkResourceHandle );
                mx_musicLoaded = 0;
                            
                return;
                }
            dataPos = mx_musicData.firstSampleLocation;
            }
        else if( consumingFirstFrame ) {
            /* this backwards mixing batch consumes first frame
               wrap back around to end */
            dataPos =
                mx_musicData.firstSampleLocation
                + mx_musicData.numSampleFrames * 4 - 4;
            
            if( ! mingin_seekBulkData( mx_musicData.bulkResourceHandle,
                                       dataPos ) ) {
                mingin_log(
                    "Seeking to end of music WAV bulk data failed\n" );
                            
                mingin_endReadBulkData( mx_musicData.bulkResourceHandle );
                mx_musicLoaded = 0;
                            
                return;
                }
            }                                
        }
    }






    

static  int   mx_numFramesPlayedTotal   =      0;
static  int   mx_globalVolume           =      0;
static  int   mx_globalVolumeScale      =   8192;
static  int   mx_globalVolumeError      =      0;

static  int   mx_msDefaultStartFadeIn   =   5000;
static  int   mx_msDefaultShortFadeIn   =    100;
static  int   mx_msStartFadeIn          =   5000;
static  int   mx_msEndFadeOut           =    100;
static  int   mx_startFadeInDone        =      0;
static  char  mx_endFadeOutDone         =      0;
static  char  mx_endFadeOutRunning      =      0;
static  int   mx_endFadeOutStartFrame   =     -1;

/* let some extra buffers go out to sound card after we fully
   fade out to avoid interrupting audio thread and causing a pop */
static  char  mx_endFadeOutAlmostDone   =      0;
static  int   mx_buffersPostEndFadeOut  =      0;
static  int   mx_soundSpeed             =      1;
static  int   mx_soundSlowDownFactor    =      1;


/* for smooth ramping of last sample down to 0 when
   sound suddenly pauses, to avoid pop */
static  int   mx_lastSamplesPlayed[2];
static  int   mx_lastSamplesPlayedGlobalVolume  =  0;
static  int   mx_soundPauseRampRunning          =  0;



void maxigin_setSoundSlowdownFactor( int  inSoundSlowDownFactor ) {
    /* don't lock audio unless value is changing */
    if( inSoundSlowDownFactor != mx_soundSlowDownFactor ) {
        mingin_lockAudio();
        mx_soundSlowDownFactor = inSoundSlowDownFactor;
        mingin_unlockAudio();
        }
    }



static void mx_startSoundPauseRamp( void ) {
    mingin_lockAudio();
    
    mx_soundPauseRampRunning = 1;
    
    mingin_unlockAudio();
    }



static void mx_renewSoundStartFadeIn( void ) {
    mx_globalVolume = 0;
    mx_startFadeInDone = 0;
    mx_msStartFadeIn = mx_msDefaultStartFadeIn;
    }



static void mx_startSoundShortFadeIn( void ) {
    mx_globalVolume = 0;
    mx_startFadeInDone = 0;
    mx_msStartFadeIn = mx_msDefaultShortFadeIn;
    }



static void mx_setSoundSpeedAndDirection( int  inSpeed,
                                          int  inDirection ) {
    char  wasPaused  =  0;
    
    mingin_lockAudio();

    if( inDirection > 0 ) {
        mx_soundDirection = 1;
        }
    else {
        mx_soundDirection = -1;
        }

    if( mx_soundSpeed == 0 ) {
        wasPaused = 1;
        }
    
    mx_soundSpeed = inSpeed;

    if( wasPaused
        &&
        mx_soundSpeed != 0 ) {
        
        /* coming out of a pause */
        /* ramp up volume to hide pop */

        /* re-use start fade-in params for this, but make
           it much shorter than our startup fade-in */
        mx_globalVolume    =   0;
        mx_startFadeInDone =   0;
        mx_msStartFadeIn   = 100;
        }
    else if( ! wasPaused
             &&
             mx_soundSpeed == 0 ) {
        /* going into a pause
           avoid pop at end of audio that was paused */
        mx_soundPauseRampRunning = 1;
        }
    
    mingin_unlockAudio();
    }



static int mx_getMusicFilePos( void ) {

    int  pos;

    if( ! mingin_isSoundPlaying() ) {
        /* no sound playing  */
        return -1;
        }
    
    mingin_lockAudio();

    if( ! mx_musicLoaded ) {
        
        mingin_unlockAudio();
        
        return -1;
        }

    pos = mingin_getBulkDataPosition( mx_musicData.bulkResourceHandle );

    mingin_unlockAudio();

    return pos;
    }

    

static void mx_setMusicFilePos( int  inPos ) {

    if( inPos < 0 ) {
        return;
        }

    if( ! mingin_isSoundPlaying() ) {
        /* no sound playing  */
        return;
        }
    
    mingin_lockAudio();

    if( ! mx_musicLoaded
        ||
        inPos < mx_musicData.firstSampleLocation
        ||
        inPos > mx_musicData.firstSampleLocation
              + mx_musicData.numSampleFrames
                * 2 * mx_musicData.numChannels ) {

        /* inPos out of range */
        mingin_unlockAudio();
        return;
        }

    mingin_seekBulkData( mx_musicData.bulkResourceHandle,
                         inPos );
        
    mingin_unlockAudio();
    }



static char mx_stepSoundFadeOut( void ) {

    if( ! mingin_isSoundPlaying() ) {
        /* no sound playing, nothing to fade out, done */
        return 1;
        }
    
    mingin_lockAudio();


    if( mx_endFadeOutDone ) {

        mingin_unlockAudio();

        return 1;
        }

    if( ! mx_endFadeOutRunning ) {
        /* start fade out */

        /* stop any fade-in that is still not done */
        mx_startFadeInDone = 1;
        

        mx_endFadeOutStartFrame = mx_numFramesPlayedTotal;
        mx_endFadeOutRunning = 1;
        }

    mingin_unlockAudio();

    return 0;
    }


/* allow all sound effects PLUS music to mix without clipping */
static  int  mx_soundNormalizationFactor  = 3;


void minginGame_getAudioSamples( int             inNumSampleFrames,
                                 int             inSamplesPerSecond,
                                 unsigned char  *inSampleBuffer ) {
    int  f;
    int  b                      =  0;
    int  numBufferFramesFilled  =  0;
    int  fIncr                  =  1;
    int  fAccum                 =  0;
    int  fAccumThreshold        =  0;
    int  effectiveSpeed         =  0;

    if( mx_soundSpeed != 0 ) {

        effectiveSpeed = mx_soundSpeed;

        if( mx_soundSlowDownFactor > 1 ) {

            if( effectiveSpeed > 0 ) {

                if( effectiveSpeed > mx_soundSlowDownFactor ) {
                    effectiveSpeed /= mx_soundSlowDownFactor;
                    }
                else if( effectiveSpeed == mx_soundSlowDownFactor ) {
                    effectiveSpeed = 1;
                    }
                else if( effectiveSpeed < mx_soundSlowDownFactor ) {
                    int  extra  =  1 + mx_soundSlowDownFactor - effectiveSpeed;

                    effectiveSpeed = -extra;
                    }
                }
            else {
                /* effectiveSpeed already negative
                   slow it down even more */
                effectiveSpeed *= mx_soundSlowDownFactor;
                }
            }
        }
    
    while( numBufferFramesFilled < inNumSampleFrames ) {

        int   numFramesToMix   =  inNumSampleFrames - numBufferFramesFilled;

        if( effectiveSpeed > 1 ) {
            numFramesToMix *= effectiveSpeed;
            }
        else if( effectiveSpeed < 0 ) {
            numFramesToMix /= (- effectiveSpeed );
            }
        
        if( numFramesToMix == 0 ) {
            /* we only need to fill a few more frames
               but our playback is in slow mode
               Get one more frame of audio to cover this case */
            numFramesToMix = 1;
            }
            


        /* zero out our mixing buffer before mixing anything into it */
        
        if( numFramesToMix > MAXIGIN_AUDIO_MIXING_NUM_SAMPLES ) {
            numFramesToMix = MAXIGIN_AUDIO_MIXING_NUM_SAMPLES;
            }

        for( f = 0;
             f < numFramesToMix;
             f ++ ) {

            mx_audioMixingBuffers[0][ f ] = 0;
            mx_audioMixingBuffers[1][ f ] = 0;
            }

        
            
        if( mx_musicLoaded
            &&
            effectiveSpeed != 0 ) {


            mx_mixInMusicSamples( numFramesToMix );
            }


        if( effectiveSpeed != 0 ) {

            mx_mixInAllSoundEffectsSamples( numFramesToMix );
            
            }
        
        /* now normalize to prevent clipping */
        for( f = 0;
             f < numFramesToMix;
             f ++ ) {

            mx_audioMixingBuffers[0][ f ] /= mx_soundNormalizationFactor;
            mx_audioMixingBuffers[1][ f ] /= mx_soundNormalizationFactor;
            }
        
        
        
        /* now our mixing buffer contains mixed frames
           apply any global dynamic volume fades or levels */

        if( ! mx_startFadeInDone ) {

            int  volStepAmount       =  1;
            int  samplesTotalFadeIn  =  ( inSamplesPerSecond / 1000 )
                                        * mx_msStartFadeIn;
            int  samplesPerVolStep;

            if( effectiveSpeed > 1 ) {
                samplesTotalFadeIn *= effectiveSpeed;
                }
            else if( effectiveSpeed < 0 ) {
                samplesTotalFadeIn /= (- effectiveSpeed );
                }
            
            samplesPerVolStep = samplesTotalFadeIn / mx_globalVolumeScale;
           
            if( samplesPerVolStep == 0 ) {
                /* not enough fade-in samples to cover our full
                   volume scale */

                /* maybe we need to step more than one vol step per
                   frame? */
                volStepAmount = mx_globalVolumeScale / samplesTotalFadeIn;
                }
            
            for( f = 0;
                 f < numFramesToMix;
                 f ++ ) {

                if( mx_globalVolume < mx_globalVolumeScale ) {

                    /* by ticking up a volume error, and then ticking
                       up volume periodically, we can handle many
                       volume steps for smooth fades and very long
                       fade times */
                        
                    mx_globalVolumeError += 1;

                    if( mx_globalVolumeError >= samplesPerVolStep ) {
                        mx_globalVolume += volStepAmount;
                        if( mx_globalVolume > mx_globalVolumeScale ) {
                            mx_globalVolume = mx_globalVolumeScale;
                            }
                        mx_globalVolumeError = 0;
                        }
                    
                    mx_audioMixingBuffers[0][ f ] *= mx_globalVolume;
                    mx_audioMixingBuffers[1][ f ] *= mx_globalVolume;

                    mx_audioMixingBuffers[0][ f ] /= mx_globalVolumeScale;
                    mx_audioMixingBuffers[1][ f ] /= mx_globalVolumeScale;
                    }
                else {
                    /* full volume, do nothing to our mixing buffer */
                    }
                }

            if( mx_globalVolume == mx_globalVolumeScale ) {
                    
                mx_startFadeInDone = 1;
                mx_globalVolumeError = 0;
                }
            }
        else if( mx_endFadeOutRunning
                 &&
                 ! mx_endFadeOutAlmostDone ) {

            int  volStepAmount        =  1;
            int  samplesTotalFadeOut  =  ( inSamplesPerSecond / 1000 )
                * mx_msEndFadeOut;
            int  samplesPerVolStep;
            
            if( effectiveSpeed > 1 ) {
                samplesTotalFadeOut *= effectiveSpeed;
                }
            else if( effectiveSpeed < 0 ) {
                samplesTotalFadeOut /= (- effectiveSpeed );
                }
            
            samplesPerVolStep = samplesTotalFadeOut / mx_globalVolumeScale;

            if( samplesPerVolStep == 0 ) {
                /* not enough fade-out samples to cover our full
                   volume scale */

                /* maybe we need to step more than one vol step per
                   frame? */
                volStepAmount = mx_globalVolumeScale / samplesTotalFadeOut;
                }
            
            for( f = 0;
                 f < numFramesToMix;
                 f ++ ) {

                if( mx_globalVolume > 0 ) {

                    /* by ticking up a volume error, and then ticking
                       up volume periodically, we can handle many
                       volume steps for smooth fades and very long
                       fade times */
                        
                    mx_globalVolumeError += 1;

                    if( mx_globalVolumeError >= samplesPerVolStep ) {
                        mx_globalVolume -= volStepAmount;
                        if( mx_globalVolume < 0 ) {
                            mx_globalVolume = 0;
                            }
                        mx_globalVolumeError = 0;
                        }
                    
                    mx_audioMixingBuffers[0][ f ] *= mx_globalVolume;
                    mx_audioMixingBuffers[1][ f ] *= mx_globalVolume;

                    mx_audioMixingBuffers[0][ f ] /= mx_globalVolumeScale;
                    mx_audioMixingBuffers[1][ f ] /= mx_globalVolumeScale;
                    }
                else {
                    mx_audioMixingBuffers[0][ f ] = 0;
                    mx_audioMixingBuffers[1][ f ] = 0;
                    }
                }

            if( mx_globalVolume == 0 ) {
                    
                mx_endFadeOutAlmostDone = 1;
                mx_globalVolumeError = 0;
                mx_buffersPostEndFadeOut = 0;
                }

            }
        else {
            /* just apply a static global volume to our mixing buffer */
            if( mx_globalVolume <= mx_globalVolumeScale ) {
                /*  not at max volume, there's something to adjust */
                for( f = 0;
                     f < numFramesToMix;
                     f ++ ) {
                    
                    if( mx_globalVolume > 0 ) {
                        
                        mx_audioMixingBuffers[0][ f ] *= mx_globalVolume;
                        mx_audioMixingBuffers[1][ f ] *= mx_globalVolume;

                        mx_audioMixingBuffers[0][ f ] /= mx_globalVolumeScale;
                        mx_audioMixingBuffers[1][ f ] /= mx_globalVolumeScale;
                        }
                    else {
                        mx_audioMixingBuffers[0][ f ] = 0;
                        mx_audioMixingBuffers[1][ f ] = 0;
                        }
                    }
                }
            }


        if( mx_soundPauseRampRunning ) {

            /* apply ramp across numFramesToMix
               from our last-played sample to prevent a pop
               when sound stops suddenly */

            for( f = 0;
                 f < numFramesToMix;
                 f ++ ) {

                int  rampPos  =  numFramesToMix - f;
                    
                mx_audioMixingBuffers[0][ f ] +=
                    ( mx_lastSamplesPlayedGlobalVolume *
                      ( ( rampPos * mx_lastSamplesPlayed[0] )
                        / numFramesToMix ) )
                    / mx_globalVolumeScale;
                
                mx_audioMixingBuffers[1][ f ] +=
                    ( mx_lastSamplesPlayedGlobalVolume *
                      ( ( rampPos * mx_lastSamplesPlayed[1] )
                        / numFramesToMix ) )
                    / mx_globalVolumeScale;
                }
            mx_soundPauseRampRunning = 0;
            }

        /* now convert our int mixing buffers to interleaved signed
           short samples in our audio buffer */


        /* account for speed by either skipping samples or
           repeating samples */

        
        if( effectiveSpeed > 1 ) {
            
            /* at increased speed, we skip samples
               in our mixing buffer by incrementing f with
               bigger steps */
            
            fIncr = effectiveSpeed;
            fAccumThreshold = 0;
            }
        else if( effectiveSpeed < 0 ) {
            /* don't increment f in each iteration */
            fIncr = 0;

            /* instead, wait for acculator to fill and then increment f */
            fAccum = 0;
            fAccumThreshold =  - effectiveSpeed;
            }
            
        for( f = 0;
             f < numFramesToMix
                 &&
                 numBufferFramesFilled < inNumSampleFrames;
             f += fIncr ) {

            short           left;
            short           right;
            unsigned short  uL;
            unsigned short  uR;
                        
            left   =  (short)( mx_audioMixingBuffers[0][ f ] );
            right  =  (short)( mx_audioMixingBuffers[1][ f ] );

            uL = (unsigned short)left;
            uR = (unsigned short)right;
                        

            inSampleBuffer[ b++ ] =
                (unsigned char)(  uL         & 0xFF );
            inSampleBuffer[ b++ ] =
                (unsigned char)( ( uL >> 8 ) & 0xFF );

            inSampleBuffer[ b++ ] =
                (unsigned char)(  uR         & 0xFF );
            inSampleBuffer[ b++ ] =
                (unsigned char)( ( uR >> 8 ) & 0xFF );

            numBufferFramesFilled ++;

            if( fIncr == 0 ) {

                fAccum ++;

                if( fAccum >= fAccumThreshold ) {
                    fAccum = 0;
                    f++;
                    }
                }
            }

        if( effectiveSpeed != 0 ) {
            /* save the last sample played, in case we pause sound later */
            f = numFramesToMix - 1;
            
            mx_lastSamplesPlayed[0] = (int)( mx_audioMixingBuffers[0][ f ] );
            mx_lastSamplesPlayed[1] = (int)( mx_audioMixingBuffers[1][ f ] );

            mx_lastSamplesPlayedGlobalVolume = mx_globalVolume;
            }    
        
        }
    

    mx_numFramesPlayedTotal += numBufferFramesFilled;


    if( mx_endFadeOutAlmostDone ) {
        mx_buffersPostEndFadeOut ++;

        if( mx_buffersPostEndFadeOut > 5 ) {
            mx_endFadeOutDone = 1;
            }
        }
       
    }



void maxigin_initMusicLoop( const char  *inBulkResourceName ) {
    mx_startPlayingMusic( inBulkResourceName );
    }



static char mx_nextBytesEqualString( int          inBulkDataHandle,
                                     const char  *inString ) {
    unsigned char  b;
    int            i         =  0;
    int            numRead;
    char           match     =  1;

    /* keep reading number of bytes from file equal to length of inString
       so that this function will "skip" 4-byte tags in data that don't match */
    
    while( inString[i] != '\0' ) {

        numRead = mingin_readBulkData( inBulkDataHandle,
                                       1,
                                       & b );

        if( numRead != 1 ) {
            return 0;
            }
        
        if( b != inString[i] ) {
            match = 0;
            }

        i ++;
        }
    

    /* got to end of string with all bytes matching */

    return match;
    }



/* returns 0 if chunk not found, 1 if found
   if found, bulk resource position left at start of target chunk size */
static char mx_skipWavChunkUntilMatch( int          inBulkHandle,
                                       const char  *inBulkResourceName,
                                       const char  *inChunkToFind ) {
    
    while( 1 ) {
        
        char           result;
        int            numRead;
        int            chunkSize;
        int            pos;
        unsigned char  readBuffer[ 4 ];
        
        if( mx_nextBytesEqualString( inBulkHandle,
                                     inChunkToFind ) ) {
            return 1;
            }

        /* read chunk size */
        numRead = mingin_readBulkData( inBulkHandle,
                                       4,
                                       readBuffer );

        if( numRead != 4 ) {

            maxigin_logString( "Failed to read chunk size in bulk WAV data: ",
                               inBulkResourceName );
        
            return 0;
            }
        
        chunkSize =
            ( readBuffer[3] << 24 ) |
            ( readBuffer[2] << 16 ) |
            ( readBuffer[1] <<  8 ) |
            ( readBuffer[0]       );

        pos = mingin_getBulkDataPosition( inBulkHandle );

        if( pos == -1 ) {
            maxigin_logString( "Failed to get position in bulk WAV data: ",
                               inBulkResourceName );
        
            return 0;
            }

        /* skip chunk */
        pos = pos + chunkSize;

        if( ( chunkSize & 1 ) == 1 ) {
            /* odd chunk size, pad with 1 extra byte according to RIFF
               chunk format */
            pos ++;
            }   

        result = mingin_seekBulkData( inBulkHandle,
                                      pos );

        if( ! result ) {
            maxigin_logString( "Failed to seek in bulk WAV data: ",
                               inBulkResourceName );
        
            return 0;
            }
        /* ready to examine next chunk */
        }

    /* should never get here */
    return 0;
    }



/*
  Opens wav data from a bulk resource name for reading.

  Only succeeds if WAV is S16LE PCM.

  On success, puts open wav parameters in structure pointed to by outFormat
  and returns 1.

  Returns 0 on failure.
*/
static char mx_openWavData( const char        *inBulkResourceName,
                            MaxiginWavFormat  *outFormat ) {

    int            bulkSize;
    int            bulkHandle;
    unsigned char  readBuffer[ 4 ];
    int            numRead;
    int            bytesPerBlock;
    int            bitsPerSample;
    int            chunkSize;
    int            pos;
    
    bulkHandle = mingin_startReadBulkData( inBulkResourceName,
                                           & bulkSize );

    if( bulkHandle == -1 ) {
        maxigin_logString( "Failed to open WAV bulk data for reading: ",
                           inBulkResourceName );
        return 0;
        }

    if( ! mx_nextBytesEqualString( bulkHandle,
                                   "RIFF" ) ) {

        maxigin_logString( "Failed to find RIFF header in bulk WAV data: ",
                           inBulkResourceName );
        
        mingin_endReadBulkData( bulkHandle );
        return 0;
        }
    

    /* read file size - 8 bytes, and ignore */
    numRead = mingin_readBulkData( bulkHandle,
                                   4,
                                   readBuffer );

    if( numRead != 4 ) {

        maxigin_logString( "Failed to read RIFF file size in bulk WAV data: ",
                           inBulkResourceName );
        
        mingin_endReadBulkData( bulkHandle );
        return 0;
        }

    if( ! mx_nextBytesEqualString( bulkHandle,
                                   "WAVE" ) ) {

        maxigin_logString( "Failed to find RIFF 'WAVE' tag in bulk WAV data: ",
                           inBulkResourceName );
        
        mingin_endReadBulkData( bulkHandle );
        return 0;
        }

    /* skip other RIFF chunks until we encounter 'fmt' chunk */

    if( ! mx_skipWavChunkUntilMatch( bulkHandle,
                                     inBulkResourceName,
                                     "fmt " ) ) {
        maxigin_logString( "Failed to find 'fmt ' chunk in WAV data: ",
                           inBulkResourceName );
        
        mingin_endReadBulkData( bulkHandle );
        return 0;
        }


    /* read fmt chunk size */
    numRead = mingin_readBulkData( bulkHandle,
                                   4,
                                   readBuffer );

    if( numRead != 4 ) {

        maxigin_logString( "Failed to read fmt chunk size in bulk WAV data: ",
                           inBulkResourceName );
        
        mingin_endReadBulkData( bulkHandle );
        return 0;
        }

    if( readBuffer[0] != 16 ) {
        /* fmt chunk must have 16 bytes for PCM format */

        maxigin_logString( "fmt chunk not correct size in WAV data: ",
                           inBulkResourceName );
        
        mingin_endReadBulkData( bulkHandle );
        return 0;
        }

    /* read audio format tag */
    numRead = mingin_readBulkData( bulkHandle,
                                   2,
                                   readBuffer );

    if( numRead != 2 ) {

        maxigin_logString( "Failed to read audio format tag in bulk WAV data: ",
                           inBulkResourceName );
        
        mingin_endReadBulkData( bulkHandle );
        return 0;
        }

    if( readBuffer[0] != 1 ) {
        /* non-PCM WAV data encountered */
        
        maxigin_logString( "Only found unsupported non-PCM WAV data: ",
                           inBulkResourceName );

        mingin_endReadBulkData( bulkHandle );
        return 0;
        }


    /* read number of channels */
    numRead = mingin_readBulkData( bulkHandle,
                                   2,
                                   readBuffer );

    if( numRead != 2 ) {

        maxigin_logString( "Failed to read channel count from bulk WAV data: ",
                           inBulkResourceName );
        
        mingin_endReadBulkData( bulkHandle );
        return 0;
        }

    outFormat->numChannels = ( readBuffer[1] << 8 ) | readBuffer[0];


    /* read sample rate */
    numRead = mingin_readBulkData( bulkHandle,
                                   4,
                                   readBuffer );

    if( numRead != 4 ) {

        maxigin_logString( "Failed to read sample rate from bulk WAV data: ",
                           inBulkResourceName );
        
        mingin_endReadBulkData( bulkHandle );
        return 0;
        }

    outFormat->sampleRate =
        ( readBuffer[3] << 24 ) |
        ( readBuffer[2] << 16 ) |
        ( readBuffer[1] <<  8 ) |
        ( readBuffer[0]       );

    
    /* skip bytes per second */
    numRead = mingin_readBulkData( bulkHandle,
                                   4,
                                   readBuffer );

    if( numRead != 4 ) {

        maxigin_logString( "Failed to read bytes per sec from bulk WAV data: ",
                           inBulkResourceName );
        
        mingin_endReadBulkData( bulkHandle );
        return 0;
        }

    /* read bytes per block */
    numRead = mingin_readBulkData( bulkHandle,
                                   2,
                                   readBuffer );

    if( numRead != 2 ) {

        maxigin_logString( "Failed to read bytes per block from bulk WAV data: ",
                           inBulkResourceName );
        
        mingin_endReadBulkData( bulkHandle );
        return 0;
        }

    bytesPerBlock = ( readBuffer[1] << 8 ) | readBuffer[0];

    
    if( bytesPerBlock == 0 ) {
        maxigin_logString( "Bytes per block zero in bulk WAV data: ",
                           inBulkResourceName );
        
        mingin_endReadBulkData( bulkHandle );
        return 0;
        }


    /* read bits per sample */
    numRead = mingin_readBulkData( bulkHandle,
                                   2,
                                   readBuffer );

    if( numRead != 2 ) {

        maxigin_logString( "Failed to read bits per sample from bulk WAV data: ",
                           inBulkResourceName );
        
        mingin_endReadBulkData( bulkHandle );
        return 0;
        }

    bitsPerSample = ( readBuffer[1] << 8 ) | readBuffer[0];
    
    if( bitsPerSample != 16 ) {
        maxigin_logString( "Only 16-bit samples supported in bulk WAV data: ",
                           inBulkResourceName );
        
        mingin_endReadBulkData( bulkHandle );
        return 0;
        }

    /* sanity check */
    if( bytesPerBlock
        !=
        ( outFormat->numChannels * bitsPerSample ) / 8 ) {

        maxigin_logString( "Bytes-per-block mismatch with bits-per-sample "
                           "in bulk WAV data: ",
                           inBulkResourceName );
        
        mingin_endReadBulkData( bulkHandle );
        return 0;
        }


    
    /* skip other RIFF chunks until we encounter 'data' chunk */

    if( ! mx_skipWavChunkUntilMatch( bulkHandle,
                                     inBulkResourceName,
                                     "data" ) ) {
        maxigin_logString( "Failed to find 'data' chunk in WAV data: ",
                           inBulkResourceName );
        
        mingin_endReadBulkData( bulkHandle );
        return 0;
        }
        

    /* finally found data chunk */

    /* read chunk size */
    numRead = mingin_readBulkData( bulkHandle,
                                   4,
                                   readBuffer );

    if( numRead != 4 ) {

        maxigin_logString( "Failed to read data chunk size in bulk WAV data: ",
                           inBulkResourceName );
        
        mingin_endReadBulkData( bulkHandle );
        return 0;
        }
        
    chunkSize =
        ( readBuffer[3] << 24 ) |
        ( readBuffer[2] << 16 ) |
        ( readBuffer[1] <<  8 ) |
        ( readBuffer[0]       );

    pos = mingin_getBulkDataPosition( bulkHandle );

    if( bulkSize - pos < chunkSize ) {
        maxigin_logString( "WAV data too short to contain full data chunk: ",
                           inBulkResourceName );
        
        mingin_endReadBulkData( bulkHandle );
        return 0;
        }

    outFormat->firstSampleLocation = pos;

    outFormat->numSampleFrames = chunkSize / ( bytesPerBlock );

    /* sanity check */

    if( outFormat->numSampleFrames * bytesPerBlock != chunkSize ) {
        maxigin_logString( "WAV data chunk does not contain a whole number "
                           "of sample frames: ",
                           inBulkResourceName );
        
        mingin_endReadBulkData( bulkHandle );
        return 0;
        }
    

    outFormat->bulkResourceHandle = bulkHandle;
    outFormat->totalDataLength = bulkSize;
    
    return 1;
    }



static void mx_startPlayingMusic( const char  *inMusicBulkResourceName ) {

    char  success;

    success = mx_openWavData( inMusicBulkResourceName,
                              & mx_musicData );

    if( success ) {

        /* half a second of stereo 16 44100 music */
        enum{  BUFFER_SIZE  =  88200  };

        static  unsigned char  buffer[ BUFFER_SIZE ];

        if( mx_musicData.numChannels != 2 ) {
            maxigin_logString( "Can only play 2-channel WAV data as music: ",
                               inMusicBulkResourceName );

            mingin_endReadBulkData( mx_musicData.bulkResourceHandle );

            mingin_lockAudio();

            mx_musicLoaded = 0;

            mingin_unlockAudio();
        
            return;
            }

        mingin_setBulkDataReadBuffer( mx_musicData.bulkResourceHandle,
                                      BUFFER_SIZE,
                                      buffer );

        mingin_lockAudio();

        mx_musicLoaded = 1;

        mingin_unlockAudio();
        }
    }


static void mx_stopPlayingMusic( void ) {
    
    char  loaded  =  0;
    
    mingin_lockAudio();

    if( mx_musicLoaded ) {
        loaded = 1;
        mx_musicLoaded = 0;
        }
    mingin_unlockAudio();

    if( loaded ) {
        mingin_endReadBulkData( mx_musicData.bulkResourceHandle );
        }
    }




#define               MAXIGIN_MAX_NUM_HINT_SPRITES     128
static  int           mx_buttonHintStripHandle      =   -1;
static  MinginButton  mx_buttonHintMapping[ MAXIGIN_MAX_NUM_HINT_SPRITES ];

void maxigin_initKeyAndButtonHintSprites( int           inSpriteStripHandle,
                                          MinginButton  inMapping[] ) {

    int  i;

    if( inSpriteStripHandle < 0 ) {
        return;
        }
    
    mx_buttonHintStripHandle = inSpriteStripHandle;
    
    i = 0;

    while( inMapping[i] != MGN_MAP_END
           &&
           /* leave room for termination, even if list full */
           i < MAXIGIN_MAX_NUM_HINT_SPRITES - 1 ) {

        mx_buttonHintMapping[i] = inMapping[i];

        i ++;
        }

    if( inMapping[i] != MGN_MAP_END ) {
        maxigin_logInt(
            "inMapping passed into maxigin_initKeyAndButtonHintSprites "
            "has too many buttons in it.  Max is ",
            MAXIGIN_MAX_NUM_HINT_SPRITES );
        }
    
    /* terminate list */
    mx_buttonHintMapping[i] = MGN_MAP_END;

    if( maxigin_getNumSpritesInStrip( mx_buttonHintStripHandle )
        < i ) {

        /* if we have more sprites than mapping slots, that's okay */
        maxigin_logInt2(
            "inMapping contains ",
            i,
            "elements, but sprite strip contains ",
            maxigin_getNumSpritesInStrip( mx_buttonHintStripHandle ),
            "elements in maxigin_initKeyAndButtonHintSprites" );
        
        mx_buttonHintStripHandle = -1;
        }
    }


static  char         mx_buttonToNameMapReady                 =  0;
static  const char  *mx_buttonToNameMap[ MGN_NUM_BUTTONS ];

static void mx_setupButtonToNameMap( void ) {

    int  i;

    for( i = 0;
         i < MGN_NUM_BUTTONS;
         i ++ ) {
        mx_buttonToNameMap[ i ] = "";
        }
    
    mx_buttonToNameMap[ MGN_KEY_BACKSPACE ]     =  "Bckspce";
    mx_buttonToNameMap[ MGN_KEY_TAB ]           =  "Tab";
    mx_buttonToNameMap[ MGN_KEY_RETURN ]        =  "Return";
    mx_buttonToNameMap[ MGN_KEY_ESCAPE ]        =  "Escape";
    mx_buttonToNameMap[ MGN_KEY_DELETE ]        =  "Delete";
    mx_buttonToNameMap[ MGN_KEY_HOME ]          =  "Home";
    mx_buttonToNameMap[ MGN_KEY_LEFT ]          =  "Left";
    mx_buttonToNameMap[ MGN_KEY_UP ]            =  "Up";
    mx_buttonToNameMap[ MGN_KEY_RIGHT ]         =  "Right";
    mx_buttonToNameMap[ MGN_KEY_DOWN ]          =  "Down";
    mx_buttonToNameMap[ MGN_KEY_PAGE_UP ]       =  "Pg Up";
    mx_buttonToNameMap[ MGN_KEY_PAGE_DOWN ]     =  "Pg Down";
    mx_buttonToNameMap[ MGN_KEY_END ]           =  "End";
    mx_buttonToNameMap[ MGN_KEY_NUM_LOCK ]      =  "Num Lck";
    mx_buttonToNameMap[ MGN_KEY_F1 ]            =  "F1";
    mx_buttonToNameMap[ MGN_KEY_F2 ]            =  "F2";
    mx_buttonToNameMap[ MGN_KEY_F3 ]            =  "F3";
    mx_buttonToNameMap[ MGN_KEY_F4 ]            =  "F4";
    mx_buttonToNameMap[ MGN_KEY_F5 ]            =  "F5";
    mx_buttonToNameMap[ MGN_KEY_F6 ]            =  "F6";
    mx_buttonToNameMap[ MGN_KEY_F7 ]            =  "F7";
    mx_buttonToNameMap[ MGN_KEY_F8 ]            =  "F8";
    mx_buttonToNameMap[ MGN_KEY_F9 ]            =  "F9";
    mx_buttonToNameMap[ MGN_KEY_F10 ]           =  "F10";
    mx_buttonToNameMap[ MGN_KEY_F11 ]           =  "F11";
    mx_buttonToNameMap[ MGN_KEY_F12 ]           =  "F12";
    mx_buttonToNameMap[ MGN_KEY_F13 ]           =  "F13";
    mx_buttonToNameMap[ MGN_KEY_F14 ]           =  "F14";
    mx_buttonToNameMap[ MGN_KEY_F15 ]           =  "F15";
    mx_buttonToNameMap[ MGN_KEY_F16 ]           =  "F16";
    mx_buttonToNameMap[ MGN_KEY_F17 ]           =  "F17";
    mx_buttonToNameMap[ MGN_KEY_F18 ]           =  "F18";
    mx_buttonToNameMap[ MGN_KEY_F19 ]           =  "F19";
    mx_buttonToNameMap[ MGN_KEY_F20 ]           =  "F20";
    mx_buttonToNameMap[ MGN_KEY_F21 ]           =  "F21";
    mx_buttonToNameMap[ MGN_KEY_F22 ]           =  "F22";
    mx_buttonToNameMap[ MGN_KEY_F23 ]           =  "F23";
    mx_buttonToNameMap[ MGN_KEY_F24 ]           =  "F24";
    mx_buttonToNameMap[ MGN_KEY_F25 ]           =  "F25";
    mx_buttonToNameMap[ MGN_KEY_F26 ]           =  "F26";
    mx_buttonToNameMap[ MGN_KEY_F27 ]           =  "F27";
    mx_buttonToNameMap[ MGN_KEY_F28 ]           =  "F28";
    mx_buttonToNameMap[ MGN_KEY_F29 ]           =  "F29";
    mx_buttonToNameMap[ MGN_KEY_F30 ]           =  "F30";
    mx_buttonToNameMap[ MGN_KEY_F31 ]           =  "F31";
    mx_buttonToNameMap[ MGN_KEY_F32 ]           =  "F32";
    mx_buttonToNameMap[ MGN_KEY_F33 ]           =  "F33";
    mx_buttonToNameMap[ MGN_KEY_F34 ]           =  "F34";
    mx_buttonToNameMap[ MGN_KEY_F35 ]           =  "F35";
    mx_buttonToNameMap[ MGN_KEY_SHIFT_L ]       =  "Shift L";
    mx_buttonToNameMap[ MGN_KEY_SHIFT_R ]       =  "Shift R";
    mx_buttonToNameMap[ MGN_KEY_CONTROL_L ]     =  "Ctrl L";
    mx_buttonToNameMap[ MGN_KEY_CONTROL_R ]     =  "Ctrl R";
    mx_buttonToNameMap[ MGN_KEY_CAPS_LOCK ]     =  "Cap Lck";
    mx_buttonToNameMap[ MGN_KEY_META_L ]        =  "Meta L";
    mx_buttonToNameMap[ MGN_KEY_META_R ]        =  "Meta R";
    mx_buttonToNameMap[ MGN_KEY_ALT_L ]         =  "Alt L";
    mx_buttonToNameMap[ MGN_KEY_ALT_R ]         =  "Alt R";
    mx_buttonToNameMap[ MGN_KEY_SUPER_L ]       =  "Super L";
    mx_buttonToNameMap[ MGN_KEY_SUPER_R ]       =  "Super R";
    mx_buttonToNameMap[ MGN_KEY_SPACE ]         =  "Space";

    mx_buttonToNameMap[ MGN_KEY_EXCLAMATION ]   =  "!";
    mx_buttonToNameMap[ MGN_KEY_DOUBLE_QUOTE ]  =  "\"";
    mx_buttonToNameMap[ MGN_KEY_NUMBER_SIGN ]   =  "#";
    mx_buttonToNameMap[ MGN_KEY_DOLLAR ]        =  "$";
    mx_buttonToNameMap[ MGN_KEY_PERCENT ]       =  "%";
    mx_buttonToNameMap[ MGN_KEY_AMPERSAND ]     =  "&";
    mx_buttonToNameMap[ MGN_KEY_APOSTROPHE ]    =  "'";
    mx_buttonToNameMap[ MGN_KEY_PAREN_L ]       =  "(";
    mx_buttonToNameMap[ MGN_KEY_PAREN_R ]       =  ")";
    mx_buttonToNameMap[ MGN_KEY_ASTERISK ]      =  "*";
    mx_buttonToNameMap[ MGN_KEY_PLUS ]          =  "+";
    mx_buttonToNameMap[ MGN_KEY_COMMA ]         =  ",";
    mx_buttonToNameMap[ MGN_KEY_MINUS ]         =  "-";
    mx_buttonToNameMap[ MGN_KEY_PERIOD ]        =  ".";
    mx_buttonToNameMap[ MGN_KEY_SLASH ]         =  "/";
    mx_buttonToNameMap[ MGN_KEY_0 ]             =  "0";
    mx_buttonToNameMap[ MGN_KEY_1 ]             =  "1";
    mx_buttonToNameMap[ MGN_KEY_2 ]             =  "2";
    mx_buttonToNameMap[ MGN_KEY_3 ]             =  "3";
    mx_buttonToNameMap[ MGN_KEY_4 ]             =  "4";
    mx_buttonToNameMap[ MGN_KEY_5 ]             =  "5";
    mx_buttonToNameMap[ MGN_KEY_6 ]             =  "6";
    mx_buttonToNameMap[ MGN_KEY_7 ]             =  "7";
    mx_buttonToNameMap[ MGN_KEY_8 ]             =  "8";
    mx_buttonToNameMap[ MGN_KEY_9 ]             =  "9";
    mx_buttonToNameMap[ MGN_KEY_COLON ]         =  ":";
    mx_buttonToNameMap[ MGN_KEY_SEMICOLON ]     =  ";";
    mx_buttonToNameMap[ MGN_KEY_LESS ]          =  "<";
    mx_buttonToNameMap[ MGN_KEY_EQUAL ]         =  "=";
    mx_buttonToNameMap[ MGN_KEY_GREATER ]       =  ">";
    mx_buttonToNameMap[ MGN_KEY_QUESTION ]      =  "?";
    mx_buttonToNameMap[ MGN_KEY_AT_SIGN ]       =  "@";
    mx_buttonToNameMap[ MGN_KEY_BRACKET_L ]     =  "[";
    mx_buttonToNameMap[ MGN_KEY_BACKSLASH ]     =  "\\";
    mx_buttonToNameMap[ MGN_KEY_BRACKET_R ]     =  "]";
    mx_buttonToNameMap[ MGN_KEY_CIRCUMFLEX ]    =  "^";
    mx_buttonToNameMap[ MGN_KEY_UNDERSCORE ]    =  "_";
    mx_buttonToNameMap[ MGN_KEY_BACK_TICK ]     =  "`";
    mx_buttonToNameMap[ MGN_KEY_A ]             =  "A";
    mx_buttonToNameMap[ MGN_KEY_B ]             =  "B";
    mx_buttonToNameMap[ MGN_KEY_C ]             =  "C";
    mx_buttonToNameMap[ MGN_KEY_D ]             =  "D";
    mx_buttonToNameMap[ MGN_KEY_E ]             =  "E";
    mx_buttonToNameMap[ MGN_KEY_F ]             =  "F";
    mx_buttonToNameMap[ MGN_KEY_G ]             =  "G";
    mx_buttonToNameMap[ MGN_KEY_H ]             =  "H";
    mx_buttonToNameMap[ MGN_KEY_I ]             =  "I";
    mx_buttonToNameMap[ MGN_KEY_J ]             =  "J";
    mx_buttonToNameMap[ MGN_KEY_K ]             =  "K";
    mx_buttonToNameMap[ MGN_KEY_L ]             =  "L";
    mx_buttonToNameMap[ MGN_KEY_M ]             =  "M";
    mx_buttonToNameMap[ MGN_KEY_N ]             =  "N";
    mx_buttonToNameMap[ MGN_KEY_O ]             =  "O";
    mx_buttonToNameMap[ MGN_KEY_P ]             =  "P";
    mx_buttonToNameMap[ MGN_KEY_Q ]             =  "Q";
    mx_buttonToNameMap[ MGN_KEY_R ]             =  "R";
    mx_buttonToNameMap[ MGN_KEY_S ]             =  "S";
    mx_buttonToNameMap[ MGN_KEY_T ]             =  "T";
    mx_buttonToNameMap[ MGN_KEY_U ]             =  "U";
    mx_buttonToNameMap[ MGN_KEY_V ]             =  "V";
    mx_buttonToNameMap[ MGN_KEY_W ]             =  "W";
    mx_buttonToNameMap[ MGN_KEY_X ]             =  "X";
    mx_buttonToNameMap[ MGN_KEY_Y ]             =  "Y";
    mx_buttonToNameMap[ MGN_KEY_Z ]             =  "Z";
    mx_buttonToNameMap[ MGN_KEY_BRACE_L ]       =  "{";
    mx_buttonToNameMap[ MGN_KEY_VERTICAL_BAR ]  =  "|";
    mx_buttonToNameMap[ MGN_KEY_BRACE_R ]       =  "}";
    mx_buttonToNameMap[ MGN_KEY_TILDE ]         =  "~";
    
    mx_buttonToNameMapReady = 1;
    }



static int mx_getButtonHintSprite( int           inButtonHandle,
                                   const char  **outLabelString ) {
    
    MinginButton  primaryButton;
    int           spriteHandle    =  -1;
    int           i;

    *outLabelString = 0;
    
    if( mx_buttonHintStripHandle == -1 ) {
        return -1;
        }

    if( ! mx_buttonToNameMapReady ) {
        mx_setupButtonToNameMap();
        }
    
    
    primaryButton = mingin_getPlatformPrimaryButton( inButtonHandle );

    if( primaryButton == MGN_BUTTON_NONE ) {
        return -1;
        }
    
    i = 0;

    while( mx_buttonHintMapping[i] != primaryButton
           &&
           mx_buttonHintMapping[i] != MGN_MAP_END ) {
        
        i ++;
        }

    if( mx_buttonHintMapping[i] == primaryButton ) {
        /* found it */

        spriteHandle = maxigin_getSpriteFromStrip( mx_buttonHintStripHandle,
                                                   i );
        }

    if( spriteHandle != -1 ) {

        return spriteHandle;
        }
    
    if( primaryButton >= MGN_FIRST_PRINTABLE_KEY
        &&
        primaryButton <= MGN_LAST_PRINTABLE_KEY ) {

        i = 0;

        while( mx_buttonHintMapping[i] != MGN_ANY_KEY
               &&
               mx_buttonHintMapping[i] != MGN_MAP_END ) {
        
            i ++;
            }

        if( mx_buttonHintMapping[i] == MGN_ANY_KEY ) {
            /* found the blank key cap sprite */

            spriteHandle = maxigin_getSpriteFromStrip( mx_buttonHintStripHandle,
                                                       i );
            if( spriteHandle != -1 ) {
                /* single character label */
                *outLabelString = mx_buttonToNameMap[ primaryButton ];

                if( (*outLabelString)[0] == '\0' ) {
        
                    /* no label found */
                    *outLabelString = 0;
                    }
                
                return spriteHandle;
                }
            }
        return -1;
        }

    /* a non-printable key label */
    *outLabelString = mx_buttonToNameMap[ primaryButton ];

    if( (*outLabelString)[0] == '\0' ) {
        
        /* no label found */
        *outLabelString = 0;
        }

    return -1;
    }



void maxigin_drawButtonHintSprite( int  inButtonHandle,
                                   int  inCenterX,
                                   int  inCenterY ) {

    int          spriteHandle;
    const char  *labelString;
    int          fontHandle;

    maxigin_drawResetColor();
    
    /* push out beyond maxigin internal button mappings */
    inButtonHandle += LAST_MAXIGIN_USER_ACTION;
    
    spriteHandle = mx_getButtonHintSprite( inButtonHandle,
                                           &labelString );
    
    if( spriteHandle != -1 ) {
        maxigin_drawSprite( spriteHandle,
                            inCenterX,
                            inCenterY );
        }

    fontHandle = mx_getButtonHintFont();

    if( fontHandle == -1 ) {
        /* no label font available */
        return;
        }

    if( labelString != 0 ) {
        maxigin_drawText( fontHandle,
                          labelString,
                          inCenterX,
                          inCenterY,
                          MAXIGIN_CENTER );
        }
    }



typedef struct MaxiginAddedHint {
        int  buttonHandle;
        int  x;
        int  y;
    } MaxiginAddedHint;



static  MaxiginAddedHint  mxAddedHints[ MAXIGIN_MAX_NUM_ADDED_HINTS ];

static  int               mxNumAddedHints  =  0;



void maxigin_drawAddButtonHint( int  inButtonHandle,
                                int  inCenterX,
                                int  inCenterY ) {
    if( mxNumAddedHints == MAXIGIN_MAX_NUM_ADDED_HINTS ) {
        return;
        }

    mxAddedHints[ mxNumAddedHints ].buttonHandle = inButtonHandle;
    mxAddedHints[ mxNumAddedHints ].x            = inCenterX;
    mxAddedHints[ mxNumAddedHints ].y            = inCenterY;

    mxNumAddedHints ++;
    }



void maxigin_drawAllAddedButtonHints( void ) {

    int  i;

    for( i = 0;
         i < mxNumAddedHints;
         i   ++ ) {
        maxigin_drawButtonHintSprite( mxAddedHints[ i ].buttonHandle,
                                      mxAddedHints[ i ].x,
                                      mxAddedHints[ i ].y );
        }
    mxNumAddedHints = 0;
    }



typedef struct MaxiginCharacterPair {

        /* will be 0 as a marker for an empty hash table entry */
        unsigned long  codePoint;

        int            spriteHandle;
        
    } MaxiginCharacterPair;


/* hash table has room for loading at 50%
   each font uses a sub-section of this, depending on how many characters
   it needs to support */
#define  MAXIGIN_FONT_HASH_TABLE_SIZE  ( MAXIGIN_MAX_TOTAL_FONT_CHARACTERS * 2 )

static  MaxiginCharacterPair  mx_fontHashTable[ MAXIGIN_FONT_HASH_TABLE_SIZE ];

static  int                   mx_numCharHashEntries      =  0;


/*
  each character has an index i into this table, for pixel row r:

   [ i ][ 0 ][ r ]   is the leftmost non-transparent pixel for row r
   [ i ][ 1 ][ r ]   is the rightmost non-transparent pixel for row r
*/
static  int                   mx_fontKerningTable
                                  [ MAXIGIN_MAX_TOTAL_FONT_CHARACTERS ]
                                  [2]
                                  [ MAXIGIN_MAX_FONT_SPRITE_HEIGHT ];

static  int                   mx_numKerningTableEntries  =  0;



typedef struct MaxiginFont {

        /* maps one-byte UTF-8 characters directly to sprite handles,
           or -1 if that one-byte character is not supported */
        int            oneByteMap[128];

        /* index to first position in mx_fontHashTable */
        int            hashTableStart;

        /* a power of 2 bigger than 2x character count */
        int            hashTableNumEntries;

        /* bitmask to apply to 32-bit code points to map
           them into hash table */
        unsigned long  hashMask;

        
        int            spacing;
        int            spaceWidth;
        int            fixedWidth;
        int            lineSpacing;
        
    } MaxiginFont;



static int mx_getHashTableSize( int  inNumCharactes ) {

    int  powerOfTwo  =  1;
    int  target      =  inNumCharactes * 2;

    while( powerOfTwo < target ) {
        powerOfTwo *= 2;
        }
    
    return powerOfTwo;
    }



static  MaxiginFont  mx_fonts[ MAXIGIN_MAX_NUM_FONTS ];
static  int          mx_numFonts                         =  0;



/* auto-skips any white space characters (0x20, 0x0A, 0x0D, 0x09)
   (space, newline, carriage return, and tab)
   before next code point
   returns -1 on failure */
static long mx_readNextCodePoint( int  inBulkResourceHandle ) {

    unsigned char  c0;
    unsigned char  c1;
    unsigned char  c2;
    unsigned char  c3;

    c0 = 0x20;

    /* keep reading until we get past any white space characters */

    while( c0 == 0x20
           ||
           c0 == 0x0A
           ||
           c0 == 0x0D
           ||
           c0 == 0x09 ) {
        
        if( 1 != mingin_readBulkData( inBulkResourceHandle,
                                      1,
                                      &c0 ) ) {
            return -1;
            }
        }
    

    if( c0 < 128 ) {
        /* single byte case */
        return (long)( c0 );
        }
    else if( ( c0 & 0xE0 ) == 0xC0 ) {
        /* first byte is 110xxxxx
           2-byte case */
        if( 1 != mingin_readBulkData( inBulkResourceHandle,
                                      1,
                                      &c1 ) ) {
            return -1;
            }
        if( ( c1 & 0xC0 ) != 0x80 ) {
            /* invalid continuation byte */
            return -1;
            }
        /* take 5 bits from first byte, and 6 bits from continuation */
        return (long)( ( c0 & 0x1F ) << 6
                       |
                       ( c1 & 0x3F ) );
        }
    else if( ( c0 & 0xF0 ) == 0xE0 ) {
        /* first byte is 1110xxxx
           3-byte case */
        if( 1 != mingin_readBulkData( inBulkResourceHandle,
                                      1,
                                      &c1 ) ) {
            return -1;
            }
        if( ( c1 & 0xC0 ) != 0x80 ) {
            /* invalid continuation byte */
            return -1;
            }
        if( 1 != mingin_readBulkData( inBulkResourceHandle,
                                      1,
                                      &c2 ) ) {
            return -1;
            }
        if( ( c2 & 0xC0 ) != 0x80 ) {
            /* invalid continuation byte */
            return -1;
            }
        /* take 4 bits from first byte, and 6 bits from each continuation */
        return (long)( ( c0 & 0x0F ) << 12
                       |
                       ( c1 & 0x3F ) << 6
                       |
                       ( c2 & 0x3F ) );
        }
    else if( ( c0 & 0xF8 ) == 0xF0 ) {
        /* first byte is 11110xxx
           4-byte case */
        if( 1 != mingin_readBulkData( inBulkResourceHandle,
                                      1,
                                      &c1 ) ) {
            return -1;
            }
        if( ( c1 & 0xC0 ) != 0x80 ) {
            /* invalid continuation byte */
            return -1;
            }
        if( 1 != mingin_readBulkData( inBulkResourceHandle,
                                      1,
                                      &c2 ) ) {
            return -1;
            }
        if( ( c2 & 0xC0 ) != 0x80 ) {
            /* invalid continuation byte */
            return -1;
            }
        if( 1 != mingin_readBulkData( inBulkResourceHandle,
                                      1,
                                      &c3 ) ) {
            return -1;
            }
        if( ( c3 & 0xC0 ) != 0x80 ) {
            /* invalid continuation byte */
            return -1;
            }
        /* take 3 bits from first byte, and 6 bits from each continuation */
        return (long)( ( c0 & 0x07 ) << 18
                       |
                       ( c1 & 0x3F ) << 12
                       |
                       ( c2 & 0x3F ) << 6
                       |
                       ( c3 & 0x3F ) );
        }
    else {
        /* we should never get here */
        return -1;
        }
    }




int maxigin_getNextUTF8CodePointLength( char  *inBuffer ) {

    unsigned char  c0  =  (unsigned char)( inBuffer[ 0 ] );

    if( c0 == '\0' ) {
        return -1;
        }

    if( c0 < 128 ) {
        /* single byte case (ASCII) */
        return 1;
        }
    else if( ( c0 & 0xE0 ) == 0xC0 ) {
        /* first byte is 110xxxxx
           2-byte case */
        return 2;
        }
    else if( ( c0 & 0xF0 ) == 0xE0 ) {
        /* first byte is 1110xxxx
           3-byte case */
        return 3;
        }
    else if( ( c0 & 0xF8 ) == 0xF0 ) {
        /* first byte is 11110xxx
           4-byte case */
        return 4;
        }

    /* should never get here */

    return -1;
    }




/* outPoint set to the scanned code point, or -1 on failure

   returns pointer to next byte after bytes used up by scan */
static char *mx_scanNextCodePoint( char  *inBuffer,
                                   long  *outPoint ) {

    unsigned char  c0;
    unsigned char  c1;
    unsigned char  c2;
    unsigned char  c3;

    c0 = (unsigned char)( inBuffer[ 0 ] );

    if( c0 == '\0' ) {
        *outPoint = -1;
        return inBuffer;
        }
    

    if( c0 < 128 ) {
        /* single byte case */
        *outPoint = (long)( c0 );
        return &( inBuffer[ 1 ] );
        }
    else if( ( c0 & 0xE0 ) == 0xC0 ) {
        /* first byte is 110xxxxx
           2-byte case */

        c1 = (unsigned char)( inBuffer[ 1 ] );

        if( c1 == '\0' ) {
            *outPoint = -1;
            return inBuffer;
            }

        if( ( c1 & 0xC0 ) != 0x80 ) {
            /* invalid continuation byte */
            *outPoint = -1;
            return inBuffer;
            }
        
        /* take 5 bits from first byte, and 6 bits from continuation */
        *outPoint = (long)( ( c0 & 0x1F ) << 6
                            |
                            ( c1 & 0x3F ) );
        
        return &( inBuffer[ 2 ] );
        }
    else if( ( c0 & 0xF0 ) == 0xE0 ) {
        /* first byte is 1110xxxx
           3-byte case */

        c1 = (unsigned char)( inBuffer[ 1 ] );

        if( c1 == '\0' ) {
            *outPoint = -1;
            return inBuffer;
            }

        if( ( c1 & 0xC0 ) != 0x80 ) {
            /* invalid continuation byte */
            *outPoint = -1;
            return inBuffer;
            }

        c2 = (unsigned char)( inBuffer[ 2 ] );

        if( c2 == '\0' ) {
            *outPoint = -1;
            return inBuffer;
            }

        if( ( c2 & 0xC0 ) != 0x80 ) {
            /* invalid continuation byte */
            *outPoint = -1;
            return inBuffer;
            }

        /* take 4 bits from first byte, and 6 bits from each continuation */
        *outPoint =  (long)( ( c0 & 0x0F ) << 12
                             |
                             ( c1 & 0x3F ) << 6
                             |
                             ( c2 & 0x3F ) );
        
        return &( inBuffer[ 3 ] );
        }
    else if( ( c0 & 0xF8 ) == 0xF0 ) {
        /* first byte is 11110xxx
           4-byte case */
        
        c1 = (unsigned char)( inBuffer[ 1 ] );

        if( c1 == '\0' ) {
            *outPoint = -1;
            return inBuffer;
            }

        if( ( c1 & 0xC0 ) != 0x80 ) {
            /* invalid continuation byte */
            *outPoint = -1;
            return inBuffer;
            }

        c2 = (unsigned char)( inBuffer[ 2 ] );

        if( c2 == '\0' ) {
            *outPoint = -1;
            return inBuffer;
            }

        if( ( c2 & 0xC0 ) != 0x80 ) {
            /* invalid continuation byte */
            *outPoint = -1;
            return inBuffer;
            }
        
        c3 = (unsigned char)( inBuffer[ 3 ] );

        if( c3 == '\0' ) {
            *outPoint = -1;
            return inBuffer;
            }

        if( ( c3 & 0xC0 ) != 0x80 ) {
            /* invalid continuation byte */
            *outPoint = -1;
            return inBuffer;
            }
        
        /* take 3 bits from first byte, and 6 bits from each continuation */
        *outPoint = (long)( ( c0 & 0x07 ) << 18
                            |
                            ( c1 & 0x3F ) << 12
                            |
                            ( c2 & 0x3F ) << 6
                            |
                            ( c3 & 0x3F ) );
        
        return &( inBuffer[ 4 ] );
        }
    else {
        /* we should never get here */
        *outPoint = -1;
        return inBuffer;
        }
    }



/* returns index to mx_fontHashTable
   will return an index pointing to an empty entry if inCodePoint not found

   returns -1   if hash table totally full and code point not found
                (note that hash table 2x sizing should prevent this case)
*/
static int mx_fontHashLookup( MaxiginFont   *inFont,
                              unsigned long  inCodePoint ) {
    
    int            start      =  inFont->hashTableStart;
    int            size       =  inFont->hashTableNumEntries;
    unsigned long  mask       =  inFont->hashMask;

    int            next       =  (int)( inCodePoint & mask ) + start;
    int            wrapCount  =  0;
    
    while( mx_fontHashTable[ next ].codePoint != inCodePoint
           &&
           mx_fontHashTable[ next ].codePoint != 0 ) {

        next ++;

        if( next - start >= size ) {
            /* wrap around */
            next = start;
            wrapCount ++;

            if( wrapCount >= 2 ) {
                /* entire hash table is full ??
                   this should never happen */
                return -1;
                }
            }
        }

    /* found match, or found empty */

    return next;
    }


/* returns sprite handle

   returns -1   if sprite doesn't exist for code point in font
*/
static int mx_fontSpriteLookup( MaxiginFont   *inFont,
                                unsigned long  inCodePoint ) {

    if( inCodePoint < 128 ) {
        return inFont->oneByteMap[ inCodePoint ];
        }
    else {
        
        int  hashLoc  =  mx_fontHashLookup( inFont,
                                            inCodePoint );
        
        if( hashLoc == -1 ) {
            return -1;
            }
    
        if( mx_fontHashTable[ hashLoc ].codePoint == 0 ) {
            /* found empty entry, code point does not exist in table */
            return -1;
            }

        return mx_fontHashTable[ hashLoc ].spriteHandle;
        }
    }



int maxigin_initFont( int          inSpriteStripHandle,
                      const char  *inMapBulkResourceName,
                      int          inCharSpacing,
                      int          inSpaceWidth,
                      int          inFixedWidth,
                      int          inLineSpacing ) {

    int           bulkHandle;
    int           bulkSize;
    long          codePoint;
    int           numFontChars;
    int           hashTableSize;
    int           numCodePointsRead  =  0;
    int           newFontHandle;
    MaxiginFont  *f;
    int           h;
    int           b;

    if( inSpriteStripHandle < 0 ) {
        return -1;
        }
    
    if( mx_numFonts >= MAXIGIN_MAX_NUM_FONTS ) {
        maxigin_logString( "Too many fonts already loaded, "
                           "loading a new font failed: ",
                           inMapBulkResourceName );
        return -1;
        }

    newFontHandle = mx_numFonts;
    f = &( mx_fonts[ newFontHandle ] );
    
    numFontChars = maxigin_getNumSpritesInStrip( inSpriteStripHandle );;
    
    hashTableSize = mx_getHashTableSize( numFontChars );

    if( hashTableSize + mx_numCharHashEntries
        >
        MAXIGIN_FONT_HASH_TABLE_SIZE ) {
        
        maxigin_logString( "Not enough extgra room in UTF-8 lookup hash table, "
                           "loading a new font failed: ",
                           inMapBulkResourceName  );
        return -1;
        }

    
    f->hashTableStart = mx_numCharHashEntries;
    f->hashTableNumEntries = hashTableSize;
    f->hashMask = (unsigned long)( hashTableSize - 1 );

    f->spacing     = inCharSpacing;
    f->spaceWidth  = inSpaceWidth;
    f->fixedWidth  = inFixedWidth;
    f->lineSpacing = inLineSpacing;
    
    /* clear one-byte map */
    for( b = 0;
         b < 128;
         b ++ ) {
        
        f->oneByteMap[ b ] = -1;
        }
    
    
    /* zero out hash table */
    for( h = f->hashTableStart;
         h < f->hashTableStart + hashTableSize;
         h ++ ) {

        mx_fontHashTable[ h ].codePoint = 0;
        }
    
    
    bulkHandle = mingin_startReadBulkData( inMapBulkResourceName,
                                           & bulkSize );

    if( bulkHandle == -1 ) {
        maxigin_logString( "Failed to open font UTF-8 character map: ",
                           inMapBulkResourceName );
        return -1;
        }

    codePoint = mx_readNextCodePoint( bulkHandle );

    while( codePoint != -1
           &&
           numCodePointsRead < numFontChars ) {

        if( codePoint < 128 ) {
            /* a one-byte point
               don't even bother storing this in the hash table */
            f->oneByteMap[ codePoint ] =
                maxigin_getSpriteFromStrip( inSpriteStripHandle,
                                            numCodePointsRead );
            
            mx_regenerateSpriteKerning( f->oneByteMap[ codePoint ]  );
            }
        else {
            /* a multi-byte point, put in hash table */
            
            int  hashLoc  =  mx_fontHashLookup( f,
                                                (unsigned long)codePoint );

            if( hashLoc == -1 ) {
                /* this should never happen, since we have already
                   confirmed that there's 2x the needed space
                   in the table */
                maxigin_logString( "UTF-8 lookup hash table full (?), "
                                   "loading a new font failed: ",
                                   inMapBulkResourceName  );
                mingin_endReadBulkData( bulkHandle );
                return -1;
                }

            mx_fontHashTable[ hashLoc ].codePoint = (unsigned long)codePoint;
        
            mx_fontHashTable[ hashLoc ].spriteHandle =
                maxigin_getSpriteFromStrip( inSpriteStripHandle,
                                            numCodePointsRead );

            mx_regenerateSpriteKerning(
                mx_fontHashTable[ hashLoc ].spriteHandle );
            }
        
        numCodePointsRead ++;
        codePoint = mx_readNextCodePoint( bulkHandle );
        }

    if( codePoint != -1 ) {
        maxigin_logString( "Font UTF-8 character map contains more entries "
                           "than there are font sprites in the sprite strip: ",
                           inMapBulkResourceName  );
        }
    else if( numCodePointsRead < numFontChars ) {
        maxigin_logString( "Font UTF-8 character map contains fewer entries "
                           "than there are font sprites in the sprite strip: ",
                           inMapBulkResourceName  );
        }

    mingin_endReadBulkData( bulkHandle );

    /* success */

    mx_numFonts ++;

    mx_numCharHashEntries += hashTableSize;
    
    
    return newFontHandle;
    }



/* must be a power of 2 */
#define  MAXIGIN_NUM_KERNING_CACHE_ENTRIES  2048

static  unsigned long  mx_kerningCacheHashMask  =
                           MAXIGIN_NUM_KERNING_CACHE_ENTRIES - 1;


typedef struct MaxiginKerningRecord {
        
        int  prevSpriteHandle;
        int  nextSpriteHandle;

        int            sep;
        
    } MaxiginKerningRecord;


static  MaxiginKerningRecord  mx_kerningCache[
                                  MAXIGIN_NUM_KERNING_CACHE_ENTRIES ];

static  char                  mx_kerningCacheInitialized  =  0;


static void mx_clearKerningCache( void ) {

    int  i;

    for( i = 0;
         i < MAXIGIN_NUM_KERNING_CACHE_ENTRIES;
         i ++ ) {

        MaxiginKerningRecord  *r  =  &( mx_kerningCache[ i ] );

        r->prevSpriteHandle = -1;
        r->nextSpriteHandle = -1;
        r->sep              =  0;
        }

    mx_kerningCacheInitialized = 1;
    }



/* returns pointer to bin in kerning cache for a given sprite pair
   bin may already contain values for a different pair */
static MaxiginKerningRecord *mx_kerningCacheGetBin( int  inPrevSpriteHandle,
                                                    int  inNextSpriteHandle ) {
    unsigned long  key;

    /* from Knuth */
    key = (unsigned long)inPrevSpriteHandle * 2654435761;
    

    key = ( key
            ^
            (unsigned long)inNextSpriteHandle )
        & mx_kerningCacheHashMask;

    return &( mx_kerningCache[ key ] );
    }



#define  MAXIGIN_KERNING_CACHE_MISS   -9999

/* returns sep, or MAXIGIN_KERNING_CACHE_MISS if not found */
static int mx_kerningCacheLookup( int  inPrevSpriteHandle,
                                  int  inNextSpriteHandle ) {

    MaxiginKerningRecord  *r  =  mx_kerningCacheGetBin( inPrevSpriteHandle,
                                                        inNextSpriteHandle );

    if( r->prevSpriteHandle == inPrevSpriteHandle
        &&
        r->nextSpriteHandle == inNextSpriteHandle ) {
        
        return r->sep;
        }
    
    return MAXIGIN_KERNING_CACHE_MISS;
    }


static void mx_kerningCacheInsert( int  inPrevSpriteHandle,
                                   int  inNextSpriteHandle,
                                   int  sep ) {

    MaxiginKerningRecord  *r  =  mx_kerningCacheGetBin( inPrevSpriteHandle,
                                                        inNextSpriteHandle );

    r->prevSpriteHandle = inPrevSpriteHandle;
    r->nextSpriteHandle = inNextSpriteHandle;
    r->sep              = sep;
    }



static  MaxiginColor  mx_textHighlighColor  =  { { 255,
                                                   255,
                                                   255,
                                                   255 } };
static  int  mx_textHighlightGlowRepeat     =  0;



void maxigin_drawSetTextHighlighColor( unsigned char  inRed,
                                       unsigned char  inGreen,
                                       unsigned char  inBlue,
                                       unsigned char  inAlpha,
                                       int            inGlowRepeat ) {
    mx_textHighlighColor.comp.red   = inRed;
    mx_textHighlighColor.comp.green = inGreen;
    mx_textHighlighColor.comp.blue  = inBlue;
    mx_textHighlighColor.comp.alpha = inAlpha;

    mx_textHighlightGlowRepeat = inGlowRepeat;
    }



#define  MAXIGIN_SKIP_DRAW_AND_MEASURE  -99


/* special behavior on inAlign = MAXIGIN_SKIP_DRAW_AND_MEASURE:
   Don't draw anything, return total pixel width of text */
int maxigin_drawText( int           inFontHandle,
                      const char   *inText,
                      int           inLocationX,
                      int           inLocationY,
                      MaxiginAlign  inAlign ) {

    MaxiginFont  *f;
    char         *nextText        =  (char*)inText;
    int           numSprites      =  0;
    int           totalPixWidth   =  0;
    int           startX;
    int           s;
    char          fixed;
    int           spaceW;
    int           halfSpaceW;
    int           charSpaceW;
    char          highlightOn     =  0;
    
    MaxiginColor  plainColor      =  mx_drawColor;
    MaxiginColor  highlightColor  =  mx_textHighlighColor;

    long          alphaMix;
    
    
    enum{         BUFFER_LEN      =  256 };
    
    static  int  spriteHandles           [ BUFFER_LEN ];
    static  int  charCenterOffsetFromPrev[ BUFFER_LEN ];
    static  char highlights              [ BUFFER_LEN ];

    if( inFontHandle < 0 ) {
        return  0;
        }

    f          = &( mx_fonts[ inFontHandle ] );
    fixed      = ( f->fixedWidth > 0 );
    spaceW     = f->spaceWidth;
    halfSpaceW = spaceW / 2;
    charSpaceW = f->spacing;

    if( ! mx_kerningCacheInitialized ) {
        mx_clearKerningCache();
        }
    
    /* first, convert our string into sprite handles */
    while( nextText[0] != '\0' ) {

        long  codePoint;
        int   spriteHandle;
        
        nextText = mx_scanNextCodePoint( nextText,
                                         &codePoint );

        if( codePoint == -1 ) {
            break;
            }

        if( codePoint == '^' ) {
            /* toggle highlight */
            highlightOn = ! highlightOn;

            /* skip as non-printable */
            continue;
            }
            
        spriteHandle = mx_fontSpriteLookup( f,
                                            (unsigned long)codePoint );

        
        spriteHandles[ numSprites ] = spriteHandle;
        highlights   [ numSprites ] = highlightOn;
        
        if( ! fixed ) {
            /* variable width chars */

            if( numSprites == 0 ) {
                /* the first sprite */
                
                if( spriteHandle >= 0 ) {
                
                    charCenterOffsetFromPrev[ numSprites ] =
                        mx_sprites[ spriteHandle ].leftVisibleRadius;
                
                    totalPixWidth +=
                        mx_sprites[ spriteHandle ].leftVisibleRadius
                        +
                        mx_sprites[ spriteHandle ].rightVisibleRadius;  
                    }
                else {
                    /* no sprite for this char, count as a space */
                    charCenterOffsetFromPrev[ numSprites ] = halfSpaceW;
                    totalPixWidth += spaceW;
                    }
                }
            else {
                /* a subsequent sprite */

                int  prevHandle  = spriteHandles[ numSprites - 1 ];
                
                if( prevHandle == -1 ) {
                    /* prev was a space */
                    charCenterOffsetFromPrev[ numSprites ] = halfSpaceW;

                    if( spriteHandle >= 0 ) {
                        /* not space for this */
                        charCenterOffsetFromPrev[ numSprites ] +=
                            mx_sprites[ spriteHandle ].leftVisibleRadius;
                        
                        totalPixWidth +=
                            mx_sprites[ spriteHandle ].leftVisibleRadius
                            +
                            mx_sprites[ spriteHandle ].rightVisibleRadius;
                        }
                    else {
                        /* two spaces in a row */
                        charCenterOffsetFromPrev[ numSprites ] = spaceW;
                        totalPixWidth += spaceW;
                        }
                    }
                else {
                    /* prev was a non-space */

                    if( spriteHandle == -1 ) {
                        /* non-space followed by a space */
                        charCenterOffsetFromPrev[ numSprites ] =
                            mx_sprites[ prevHandle ].rightVisibleRadius;
                        
                        charCenterOffsetFromPrev[ numSprites ] += halfSpaceW;
                                                
                        totalPixWidth += spaceW;
                        }
                    else {
                        /* non-space followed by a non-space
                           kerning per pixel row! */

                        /* cached ? */

                        int  sep  = mx_kerningCacheLookup( prevHandle,
                                                           spriteHandle );

                        if( sep == MAXIGIN_KERNING_CACHE_MISS ) {

                            /* recompute it */
                            
                        
                            int   w          =  mx_sprites[ spriteHandle ].w;
                            int   h          =  mx_sprites[ spriteHandle ].h;
                            int   prevI      =
                                    mx_sprites[ prevHandle   ].kerningTableIndex;
                            int   thisI      =
                                    mx_sprites[ spriteHandle ].kerningTableIndex;
                            int  *prevRight  =
                                    mx_fontKerningTable[ prevI ][ 1 ];
                            int  *thisLeft   =
                                    mx_fontKerningTable[ thisI ][ 0 ];
                        
                            int  y;
                        
                            sep = -w;

                            for( y = 0;
                                 y < h;
                                 y ++ ) {

                                int  rowSep  = prevRight[y] - thisLeft[y];

                                if( rowSep > sep ) {
                                    sep = rowSep;
                                    }
                                
                                if( y > 0 ) {
                                    /* look up diagonally too */
                                    rowSep  = prevRight[y] - thisLeft[y - 1];
                                    if( rowSep > sep ) {
                                        sep = rowSep;
                                        }
                                    }
                                if( y < h - 1 ) {
                                    /* look down diagonally too */
                                    rowSep  = prevRight[y] - thisLeft[y + 1];
                                    if( rowSep > sep ) {
                                        sep = rowSep;
                                        }
                                    }
                                }
                            
                            sep += 1;
                            
                            mx_kerningCacheInsert( prevHandle,
                                                   spriteHandle,
                                                   sep );
                            }

                        sep += charSpaceW;
                        
                        charCenterOffsetFromPrev[ numSprites ] = sep;

                        totalPixWidth += sep;

                        totalPixWidth -=
                            mx_sprites[ prevHandle ].rightVisibleRadius;
                        
                        totalPixWidth +=
                            mx_sprites[ spriteHandle ].rightVisibleRadius;
                        }
                    }
                }
            }
        else {
            /* fixed width for all chars */
            totalPixWidth += f->fixedWidth;

            if( numSprites > 0 ) {
                /* not first sprite */
                charCenterOffsetFromPrev[ numSprites ] = f->fixedWidth;
                charCenterOffsetFromPrev[ numSprites ] += charSpaceW;
                totalPixWidth += charSpaceW;
                }
            else {
                /* first sprite
                   use half fixed width for center
                   don't use actual sprite left radius here, because
                   it causes jiggle as fixed-width displays change
                   numerical values */
                charCenterOffsetFromPrev[ numSprites ] = f->fixedWidth / 2;
                }
            }

        
        numSprites ++;

        if( numSprites >= BUFFER_LEN ) {
            /* cut off at the max string length limit */
            break;
            }
        }

    
    if( numSprites == 0
        ||
        totalPixWidth == 0 ) {
        
        return 0;
        }

    
    if( inAlign == MAXIGIN_SKIP_DRAW_AND_MEASURE ) {
        return totalPixWidth;
        }
    
    
    switch( inAlign ) {
        case MAXIGIN_LEFT:
            startX = inLocationX;

            if( fixed ) {
                /* additional 1-pixel tweak to make sure we align right
                   to our widest character */
                startX -= 1;
                }
            
            break;
        case MAXIGIN_RIGHT:
            startX = inLocationX - totalPixWidth;

            if( fixed ) {
                /* additional 1-pixel tweak to make sure we align right
                   to our widest character */
                startX += 1;
                }
            break;
        default:
            /* center */
            startX = inLocationX - totalPixWidth / 2;
            break;
        }


    highlightOn  = 0;
    mx_drawColor = plainColor;

    /* multiply alpha of plain color, so that highlight can
       possibly make text more transparent */
    alphaMix = ( highlightColor.comp.alpha * plainColor.comp.alpha ) / 255;
    
    highlightColor.comp.alpha = (unsigned char) alphaMix;
    
    for( s = 0;
         s < numSprites;
         s ++ ) {

        startX += charCenterOffsetFromPrev[ s ];

        if( highlightOn != highlights[ s ] ) {
            /* switch colors */
            highlightOn = highlights[ s ];

            if( highlightOn ) {
                mx_drawColor = highlightColor;
                }
            else {
                mx_drawColor = plainColor;
                }
            }
        
        if( spriteHandles[ s ] != -1 ) {
            maxigin_drawSprite( spriteHandles[ s ],
                                startX,
                                inLocationY );

            if( highlightOn
                &&
                mx_textHighlightGlowRepeat > 0 ) {
                
                int  r;
                
                for( r = 0;
                     r < mx_textHighlightGlowRepeat;
                     r   ++ ) {
                    maxigin_drawSpriteGlowOnly( spriteHandles[ s ],
                                                startX,
                                                inLocationY );
                    }
                }
            }
                          
        }

    /* restore non-highlight color */
    mx_drawColor = plainColor;
    
    return totalPixWidth;
    }



static  char  mx_fullKerningTableWarningPrinted  =  0;
static  char  mx_tooTallKerningWarningPrinted  =  0;


static void mx_regenerateSpriteKerning( int  inSpriteHandle ) {
    
    MaxiginSprite  *s;
    
    int             w;
    int             h;
    int             y;
    int             startByte;
    int             kerningIndex;

    if( inSpriteHandle < 0 ) {
        return;
        }

    s            =  &( mx_sprites[ inSpriteHandle ] );
    w            =  s->w;
    h            =  s->h;
    startByte    =  s->startByte;
    kerningIndex =  s->kerningTableIndex;


    if( h > MAXIGIN_MAX_FONT_SPRITE_HEIGHT ) {
        
        if( ! mx_tooTallKerningWarningPrinted ) {
            
            maxigin_logInt2( "Font character is ",
                             h,
                             " pixels tall, maxium height for kerning is ",
                             MAXIGIN_MAX_FONT_SPRITE_HEIGHT,
                             " font will not be kerned" );
            mx_tooTallKerningWarningPrinted = 1;
            }
        
        return;
        }
    
    if( kerningIndex == -1 ) {
        /* computing new entry for first time */

        kerningIndex = mx_numKerningTableEntries;

        if( kerningIndex >= MAXIGIN_MAX_TOTAL_FONT_CHARACTERS ) {
            /* kerning table is full */

            if( ! mx_fullKerningTableWarningPrinted ) {
                mingin_log( "Kerning table is full, additional font characters "
                            "will not be kerned.\n" );
                mx_fullKerningTableWarningPrinted = 1;
                }
            
            return;
            }

        mx_numKerningTableEntries ++;
        }

    s->kerningTableIndex = kerningIndex;


    /* any time we regenerate kerning for any sprite
       we must clear our kerning cache */
    mx_kerningCacheInitialized = 0;
    
    
    /* find left/right visible extents per row */
    
    for( y = 0;
         y < h;
         y ++ ) {

        int   curByte      =  startByte + y * w * 4;
        int   x;
        int  *leftmost   = &( mx_fontKerningTable[ kerningIndex ][ 0 ][ y ] );
        int  *rightmost  = &( mx_fontKerningTable[ kerningIndex ][ 1 ][ y ] );

        *leftmost  = w - 1;
        *rightmost = 0;
        
        for( x = 0;
             x < w;
             x ++ ) {

            unsigned char  a  =  mx_spriteBytes[ curByte + 3 ];

            if( a > 0 ) {

                if( x > *rightmost ) {
                    *rightmost = x;
                    }
                if( x < *leftmost ) {
                    *leftmost = x;
                    }
                }
            
            /* on to next pixel */
            curByte += 4;
            }
        }

    }







#define  MAXIGIN_LANGUAGE_FONT_MAX_NAME_LENGTH  64

static   int           mx_languageFontHandles[ MAXIGIN_MAX_NUM_LANGUAGE_FONTS ];

static   char          mx_languageFontBulkResourceNames
                           [ MAXIGIN_MAX_NUM_LANGUAGE_FONTS            ]
                           [ MAXIGIN_LANGUAGE_FONT_MAX_NAME_LENGTH + 1 ];

static   int           mx_numLanguageFonts  =  0;


#define  MAXIGIN_MAX_TRANSLATION_KEY_LENGTH  32

static   char          mx_translationKeys
                           [ MAXIGIN_MAX_NUM_TRANSLATION_KEYS ]
                           [ MAXIGIN_MAX_TRANSLATION_KEY_LENGTH + 1 ];

static   int           mx_numTranslationKeys = 0;


static   char          mx_translationStringBytes
                           [ MAXIGIN_MAX_TOTAL_TRANSLATION_STRING_BYTES ];

static   int           mx_numTranslationStringBytes = 0;



#define  MAXIGIN_LANGUAGE_NAME_MAX_LENGTH  64


typedef struct MaxiginLanguage {

        char  displayName     [ MAXIGIN_LANGUAGE_NAME_MAX_LENGTH + 1 ];
        char  bulkResourceName[ MAXIGIN_LANGUAGE_NAME_MAX_LENGTH + 1 ];

        int   numFonts;
        int   fontHandles[  MAXIGIN_MAX_NUM_LANGUAGE_FONTS ];

        /* maximum extent above and below center for any translation
           string in the language, for each font used by the language */
        int   maxAbove[ MAXIGIN_MAX_NUM_LANGUAGE_FONTS ];
        int   maxBelow[ MAXIGIN_MAX_NUM_LANGUAGE_FONTS ];
        
        /* pointers to starts of strings in mx_translationStringBytes,
           or -1 if not present */
        int   stringStartBytes[ MAXIGIN_MAX_NUM_TRANSLATION_KEYS ];

        /* some languages, like Chinese, don't have words separated by
           spaces */
        char  hasWords;
        
    } MaxiginLanguage;



static  MaxiginLanguage  mx_languages[ MAXIGIN_MAX_NUM_LANGUAGES ];
static  int              mx_numLanguages            =  0;
static  int              mx_currentLanguage         =  0;
static  int              mx_languageBlurRadius      =  0;
static  int              mx_languageBlurIterations  =  0;
static  int              mx_languageFontIndex       =  0;



static void mx_nextLang( void ) {
    if( mx_numLanguages == 0 ) {
        return;
        }
    
    mx_currentLanguage ++;

    if( mx_currentLanguage >= mx_numLanguages ) {
        mx_currentLanguage = 0;
        }


    /* set again to perform bounds checking with new language */
    maxigin_setLanguageFontIndex( mx_languageFontIndex );   
    }



void maxigin_setLanguageFontIndex( int  inFontIndex ) {
    
    mx_languageFontIndex = inFontIndex;

    if( mx_numLanguages == 0 ) {
        return;
        }
    
    if( mx_languageFontIndex >= mx_languages[ mx_currentLanguage ].numFonts
        ||
        mx_languageFontIndex < 0 ) {
        
        /* index out of bounds, back to 0, the default font index */
        mx_languageFontIndex = 0;
        }
    }



void maxigin_initSetLanguageFontGlow( int  inBlurRadius,
                                      int  inBlurIterations ) {

    if( ! mx_areWeInMaxiginGameInitFunction ) {
        mingin_log( "Error:  called maxigin_initSetLanguageFontGlow from "
                    "outside maxiginGame_init function\n" );
        return;
        }
    
    mx_languageBlurRadius     = inBlurRadius;
    mx_languageBlurIterations = inBlurIterations;
    }



static void mx_clearTranslationKeys( void ) {
    
    int  t;
    
    for( t = 0;
         t < MAXIGIN_MAX_NUM_TRANSLATION_KEYS;
         t ++ ) {
        
        mx_translationKeys[ t ][ 0 ] = '\0';
        }

    mx_numTranslationKeys = 0;
    }



/* removes a translation string from mx_translationStringBytes, slides
   later strings back, and updates languages that point to those later strings
*/
static void mx_removeTranslationString( int  inStartByte ) {

    char  *s         =  &( mx_translationStringBytes[ inStartByte ] );
    int    len       =  maxigin_stringLength( s ) + 1;
    int    b;
    int    afterPos  =  inStartByte + len;
    int    ln;
    
    for( b = afterPos;
         b < MAXIGIN_MAX_TOTAL_TRANSLATION_STRING_BYTES;
         b ++ ) {

        mx_translationStringBytes[ b - len ] =
            mx_translationStringBytes[ b ];
        }

    for( ln = 0;
         ln < mx_numLanguages;
         ln ++ ) {

        MaxiginLanguage  *lang  =  &( mx_languages[ ln ] );
        int               i;

        for( i = 0;
             i < mx_numTranslationKeys;
             i ++ ) {

            if( lang->stringStartBytes[ i ] > inStartByte ) {
                lang->stringStartBytes[ i ] -= len;
                }
            }
        
        }
    
    mx_numTranslationStringBytes -= len;
    }


    


/* returns -1 if no matching language font found */
static int mx_findLanguageFont( const char  *inBulkResourceName ) {

    int  i;


    for( i = 0;
         i < mx_numLanguageFonts;
         i ++ ) {

        if( maxigin_stringsEqual( inBulkResourceName,
                                  mx_languageFontBulkResourceNames[i] ) ) {

            return mx_languageFontHandles[ i ];
            }
        }

    return -1;
    }



/* returns index into mx_translationKeys or -1 if not found */
static int mx_findTranslationKey( const char *inPhraseKeyString ) {

    int  i;

    for( i = 0;
         i < mx_numTranslationKeys;
         i ++ ) {

        if( maxigin_stringsEqual( inPhraseKeyString,
                                  mx_translationKeys[ i ] ) ) {
            return i;
            }
        }
    
    return -1;
    }



int maxigin_initTranslationKey( const char  *inPhraseKeyString ) {

    int  key;
    
    if( ! mx_areWeInMaxiginGameInitFunction ) {
        mingin_log( "Game tried to call "
                    "maxigin_initTranslationKey "
                    "from outside of maxiginGame_init\n" );
        return -1;
        }

    key = mx_findTranslationKey( inPhraseKeyString );

    if( key != -1 ) {
        /* found existing */
        return key;
        }

    
    key = mx_numTranslationKeys;
    
    if( mx_numTranslationKeys >= MAXIGIN_MAX_NUM_TRANSLATION_KEYS ) {

        maxigin_logString( "Failed to add translation key, already full: ",
                           inPhraseKeyString );
        return -1;
        }

    if( maxigin_stringLength( inPhraseKeyString )
        >
        MAXIGIN_MAX_TRANSLATION_KEY_LENGTH ) {
        
        maxigin_logString( "Translation key too long, skipping: ",
                           inPhraseKeyString );
        return -1;
        }

    maxigin_stringCopy( inPhraseKeyString,
                        mx_translationKeys[ key ] );

    mx_numTranslationKeys ++;
    
    return key;
    }



/* inMaxStringLength is max length of string to parse
   will be truncated if longer

   inDestBuffer  must have room for inMaxStringLength + 1 bytes (for \0 end)

   closing quote is skipped in bulk resource.

   returns  1  on success
   
            0  on failure
   
            2  if we failed to find the closing quote mark before we
               ran out of space in the dest buffer
*/
static char mx_readQuotedString( int    inBulkReadHandle,
                                 int    inMaxStringLength,
                                 char  *inDestBuffer ) {

    int           i           =   0;
    int           readNum;
    char          c;
    

    /* consume up past first " mark */
    
    readNum = mingin_readBulkData( inBulkReadHandle,
                                   1,
                                   (unsigned char *)&( c ) );
    
    while( readNum == 1
           &&
           c != '"' ) {
        readNum = mingin_readBulkData( inBulkReadHandle,
                                       1,
                                       (unsigned char *)&( c ) );
        }

    if( readNum != 1 ) {
        mingin_log( "Failed to find first quote mark when scanning "
                    "for quoted string in bulk resource\n" );
        return 0;
        }

    
    /* now consume until closing " mark and fill buffer with it */
    
    readNum = mingin_readBulkData( inBulkReadHandle,
                                   1,
                                   (unsigned char *)&( c ) );
    
    while( readNum == 1
           &&
           c != '"'
           &&
           i < inMaxStringLength ) {

        inDestBuffer[i] =  c;
        i++;
        
        readNum = mingin_readBulkData( inBulkReadHandle,
                                   1,
                                   (unsigned char *)&( c ) );
        }


    /* any of the cases where we fall out of loop are okay
       either we consumed closing quote mark, or we reached the length limit,
       or we got to the end of the data resource
       In all cases, terminate whatever string we have and return */

    inDestBuffer[i] = '\0';

    if( c != '"' ) {
        /* failed to find closing quote */
        return 2;
        }

    return 1;
    }



/* Skips next quoted string in bulk resource.

   Keeps going until at least two quote characters are found,
   or until end of rsource.
   
   closing quote is skipped in bulk resource.

   returns 1 on success  (quoted string found)
           0 on failure  (end of resource reached before end of quoted string)
*/
static char mx_skipQuotedString( int  inBulkReadHandle ) {
    
    int           readNum;
    char          c;
    

    /* consume up past first " mark */
    
    readNum = mingin_readBulkData( inBulkReadHandle,
                                   1,
                                   (unsigned char *)&( c ) );
    
    while( readNum == 1
           &&
           c != '"' ) {
        readNum = mingin_readBulkData( inBulkReadHandle,
                                       1,
                                       (unsigned char *)&( c ) );
        }

    if( readNum != 1 ) {
        mingin_log( "Failed to find first quote mark when scanning "
                    "to skip quoted string in bulk resource\n" );
        return 0;
        }

    
    /* now consume until closing " */
    
    readNum = mingin_readBulkData( inBulkReadHandle,
                                   1,
                                   (unsigned char *)&( c ) );

    while( readNum == 1
           &&
           c != '"' ) {
        readNum = mingin_readBulkData( inBulkReadHandle,
                                       1,
                                       (unsigned char *)&( c ) );
        }

    if( readNum != 1 ) {
        mingin_log( "Failed to find closing quote mark when scanning "
                    "to skip quoted string in bulk resource\n" );
        return 0;
        }

    return 1;
    }



/* inits language in mx_languages in inSlot, or adds to end if inSlot is -1 */
static void mx_initLanguage( const char  *inLanguageBulkResourceName,
                             int          inSlot ) {

    MaxiginLanguage  *lang;
    int               languageReadHandle;
    int               dataLen;
    int               numFonts;
    const char       *langFontName;
    const char       *langFontTextName;
    const char       *langHasWordsHandle;
    int               fontHeight;
    int               fontCharSpacing;
    int               fontSpaceWidth;
    int               fontFixedWidth;
    int               fontLineSpacing;
    int               langHasWords;
    char              success;
    int               i;
    int               f;
    const char       *nextKey;
    char              isNewLangSlot;
    int               oldCurrent           =  mx_currentLanguage;
    int               oldFontIndex         =  mx_languageFontIndex;
    
    
    if( mx_numLanguages >= MAXIGIN_MAX_NUM_LANGUAGES ) {
        maxigin_logString( "Too many languages already loaded, skipping:  ",
                           inLanguageBulkResourceName );
        return;
        }


    if( maxigin_stringLength( inLanguageBulkResourceName )
        >
        MAXIGIN_LANGUAGE_NAME_MAX_LENGTH ) {

        maxigin_logString( "Failed to loadlanguage bulk resource with name "
                           "that is too long: ",
                           inLanguageBulkResourceName );
        return;
        }
        
    maxigin_logString( "Loading language:  ",
                       inLanguageBulkResourceName );

    isNewLangSlot = 0;
    
    if( inSlot == -1 ) {
        isNewLangSlot = 1;
        inSlot = mx_numLanguages;
        }
    
    lang = &( mx_languages[ inSlot ] );

    
    maxigin_stringCopy( inLanguageBulkResourceName,
                        lang->bulkResourceName );
    

    languageReadHandle = mingin_startReadBulkData( lang->bulkResourceName,
                                                   &dataLen );

    if( languageReadHandle == -1 ) {
        maxigin_logString( "Failed to open language bulk resource: ",
                           lang->bulkResourceName );
        return;
        }

    success = mx_readQuotedString( languageReadHandle,
                                   MAXIGIN_LANGUAGE_NAME_MAX_LENGTH,
                                   lang->displayName );

    if( success == 2 ) {
        maxigin_logString( "Display name too long in language "
                           "bulk resource: ",
                           lang->bulkResourceName );
        
        mingin_endReadBulkData( languageReadHandle );
        return;
        }
    else if( success == 0 ) {
        maxigin_logString( "Failed to read display name from language "
                           "bulk resource: ",
                           lang->bulkResourceName );
        
        mingin_endReadBulkData( languageReadHandle );
        return;
        }

    success = mx_readIntTokenFromBulkData( languageReadHandle,
                                           &numFonts );

    if( ! success ) {
        maxigin_logString( "Failed to read number of fonts from language "
                           "bulk resource: ",
                           lang->bulkResourceName );
        
        mingin_endReadBulkData( languageReadHandle );
        return;
        }

    lang->numFonts = numFonts;

    if( lang->numFonts > MAXIGIN_MAX_NUM_LANGUAGE_FONTS ) {

        maxigin_logString( "Too many fonts (",
                           maxigin_stringConcat3( 
                               maxigin_intToString( lang->numFonts ),
                               ") specified in language bulk resource: ",
                               lang->bulkResourceName ) );
        
        mingin_endReadBulkData( languageReadHandle );
        return;
        }

    if( lang->numFonts < 1 ) {
        maxigin_logString( "No fonts (",
                           maxigin_stringConcat3( 
                               maxigin_intToString( lang->numFonts ),
                               ") specified in language bulk resource: ",
                               lang->bulkResourceName ) );
        
        mingin_endReadBulkData( languageReadHandle );
        return;
        }

    for( f = 0;
         f < numFonts;
         f ++ ) {

        langFontName = mx_readShortTokenFromBulkData( languageReadHandle );

        if( langFontName == 0 ) {
            maxigin_logString( "Failed to read font TGA name from language "
                               "bulk resource: ",
                               lang->bulkResourceName );
        
            mingin_endReadBulkData( languageReadHandle );
            return;
            }

        if( maxigin_stringLength( langFontName ) >
            MAXIGIN_LANGUAGE_FONT_MAX_NAME_LENGTH ) {

            maxigin_logString( "Font TGA name too long in language "
                               "bulk resource: ",
                               lang->bulkResourceName );
        
            mingin_endReadBulkData( languageReadHandle );
            return;
            }
    

        success = mx_readIntTokenFromBulkData( languageReadHandle,
                                               &fontHeight );

        if( ! success ) {
            maxigin_logString(
                "Failed to read font character height from language "
                "bulk resource: ",
                lang->bulkResourceName );
        
            mingin_endReadBulkData( languageReadHandle );
            return;
            }

        success = mx_readIntTokenFromBulkData( languageReadHandle,
                                               &fontCharSpacing );

        if( ! success ) {
            maxigin_logString(
                "Failed to read font character spacing from language "
                "bulk resource: ",
                lang->bulkResourceName );
        
            mingin_endReadBulkData( languageReadHandle );
            return;
            }

        success = mx_readIntTokenFromBulkData( languageReadHandle,
                                               &fontSpaceWidth );

        if( ! success ) {
            maxigin_logString( "Failed to read font space width from language "
                               "bulk resource: ",
                               lang->bulkResourceName );
        
            mingin_endReadBulkData( languageReadHandle );
            return;
            }

        success = mx_readIntTokenFromBulkData( languageReadHandle,
                                               &fontFixedWidth );

        if( ! success ) {
            maxigin_logString( "Failed to read font fixed width from language "
                               "bulk resource: ",
                               lang->bulkResourceName );
        
            mingin_endReadBulkData( languageReadHandle );
            return;
            }

        success = mx_readIntTokenFromBulkData( languageReadHandle,
                                               &fontLineSpacing );

        if( ! success ) {
            maxigin_logString( "Failed to read font line spacing from language "
                               "bulk resource: ",
                               lang->bulkResourceName );
        
            mingin_endReadBulkData( languageReadHandle );
            return;
            }

        langFontTextName = mx_readShortTokenFromBulkData( languageReadHandle );

        if( langFontTextName == 0 ) {
            maxigin_logString( "Failed to read font TXT name from language "
                               "bulk resource: ",
                               lang->bulkResourceName );
        
            mingin_endReadBulkData( languageReadHandle );
            return;
            }

    
        lang->fontHandles[f] = mx_findLanguageFont( langFontName );

        if( lang->fontHandles[f] >= 0 ) {
            /* found one
               Update it's spacing settings.
               Note that if multiple languages use the same font,
               the spacing from the last one loaded (or hot-reloaded) will win.
               This enables us to hot reload and tweak these settings when
               a language file changes without completely re-making the font */
            MaxiginFont  *font  =  &( mx_fonts[ lang->fontHandles[f] ] );

            font->spacing     = fontCharSpacing;
            font->spaceWidth  = fontSpaceWidth;
            font->fixedWidth  = fontFixedWidth;
            font->lineSpacing = fontLineSpacing;
            }
        
        if( lang->fontHandles[f] == -1 ) {
            /* no matching font found, build a new one */

            int  stripHandle;
            int  fontHandle;

            if( mx_numLanguageFonts >= MAXIGIN_MAX_NUM_LANGUAGE_FONTS ) {
                maxigin_logString( "Too many language fonts already when trying "
                                   "to create new one for language: ",
                                   lang->bulkResourceName );
            
                mingin_endReadBulkData( languageReadHandle );
                return;
                }
        
            stripHandle = maxigin_initSpriteStrip( langFontName,
                                                   fontHeight );

            if( stripHandle == -1 ) {
                mingin_log(
                    maxigin_stringConcat5(
                        "Failed to read font strip ",
                        langFontName,
                        " specified in language bulk resource: ",
                        lang->bulkResourceName,
                        "\n" ) );
            
                mingin_endReadBulkData( languageReadHandle );
                return;
                }

            if( mx_languageBlurRadius > 0
                &&
                mx_languageBlurIterations > 0 ) {

                maxigin_initMakeGlowSpriteStrip( stripHandle,
                                                 mx_languageBlurRadius,
                                                 mx_languageBlurIterations );
                }
        
            fontHandle = maxigin_initFont( stripHandle,
                                           langFontTextName,
                                           fontCharSpacing,
                                           fontSpaceWidth,
                                           fontFixedWidth,
                                           fontLineSpacing );

            if( fontHandle == -1 ) {
                mingin_log(
                    maxigin_stringConcat5(
                        "Failed to read font mapping ",
                        langFontName,
                        " specified in language bulk resource: ",
                        lang->bulkResourceName,
                        "\n" ) );
            
                mingin_endReadBulkData( languageReadHandle );
                return;
                }

            lang->fontHandles[f] = fontHandle;
        
            mx_languageFontHandles[ mx_numLanguageFonts ] = fontHandle;

            maxigin_stringCopy( langFontName,
                                mx_languageFontBulkResourceNames
                                [ mx_numLanguageFonts ] );
        
            mx_numLanguageFonts ++;
            }

        }
    
    

    langHasWordsHandle = mx_readShortTokenFromBulkData( languageReadHandle );

    if( langHasWordsHandle == 0
        ||
        ! maxigin_stringsEqual( langHasWordsHandle,
                                "langHasWords" ) ) {
        maxigin_logString( "Failed to read langHasWords tag from language "
                           "bulk resource: ",
                           lang->bulkResourceName );
        
        mingin_endReadBulkData( languageReadHandle );
        return;
        }

    success = mx_readIntTokenFromBulkData( languageReadHandle,
                                           &langHasWords );

    if( ! success ) {
        maxigin_logString( "Failed to read langHasWords value from language "
                           "bulk resource: ",
                           lang->bulkResourceName );
        
        mingin_endReadBulkData( languageReadHandle );
        return;
        }

    lang->hasWords = (char)( langHasWords );
    

    /* clear all translation keys */
    for( i = 0;
         i < MAXIGIN_MAX_NUM_TRANSLATION_KEYS;
         i ++ ) {
        lang->stringStartBytes[ i ] = -1;
        }


    nextKey = mx_readShortTokenFromBulkData( languageReadHandle );

    while( nextKey != 0 ) {

        int  key  =  mx_findTranslationKey( nextKey );

        if( key == -1 ) {
            char  skipResult;
            
            mingin_log(
                maxigin_stringConcat5(
                    "Failed to find translation key ",
                    nextKey,
                    " specified in language bulk resource: ",
                    lang->bulkResourceName,
                    " (game needs to call maxigin_initTranslationKey for "
                    "each valid key during maxiginGame_init() )\n" ) );

            skipResult = mx_skipQuotedString( languageReadHandle );

            if( ! skipResult ) {
                maxigin_logString( "Failed to skip quoted translation string "
                                   "when loading language: ",
                                   lang->bulkResourceName );
            
                mingin_endReadBulkData( languageReadHandle );
                return;
                }
            
            /* bad key found in language file, but keep going with
               remaining keys */
            
            nextKey = mx_readShortTokenFromBulkData( languageReadHandle );
            
            continue;
            }
        
        if( mx_numTranslationStringBytes ==
            MAXIGIN_MAX_TOTAL_TRANSLATION_STRING_BYTES ) {

            maxigin_logString( "Ran out of room for more translation strings "
                               "when loading language: ",
                               lang->bulkResourceName );
            
            mingin_endReadBulkData( languageReadHandle );
            return;
            }
        
        success = mx_readQuotedString(
            languageReadHandle,
            MAXIGIN_MAX_TOTAL_TRANSLATION_STRING_BYTES
            -
            mx_numTranslationStringBytes
            - 1,
            &( mx_translationStringBytes[
                   mx_numTranslationStringBytes ] ) );

        if( success == 2 ) {
            maxigin_logString( "Ran out of room for more translation strings "
                               "(or failed to find closing quote) "
                               "when loading language: ",
                               lang->bulkResourceName );
            
            mingin_endReadBulkData( languageReadHandle );
            return;
            }
        else if( success == 0 ) {
            maxigin_logString( "Failed to read translation string "
                               "when loading language: ",
                               lang->bulkResourceName );
            
            mingin_endReadBulkData( languageReadHandle );
            return;
            }

        lang->stringStartBytes[ key ] = mx_numTranslationStringBytes;

        mx_numTranslationStringBytes +=
            maxigin_stringLength(
                &( mx_translationStringBytes[ mx_numTranslationStringBytes ] ) );

        /* also advance past termination byte */
        mx_numTranslationStringBytes += 1;

        nextKey = mx_readShortTokenFromBulkData( languageReadHandle );
        }
    
    
    mingin_endReadBulkData( languageReadHandle );


    /* language successfully loaded */
    if( isNewLangSlot ) {
        mx_numLanguages ++;
        }



    /* make language current temporarily so we can measure strings */
    
    mx_currentLanguage = inSlot;
    
    
    for( f = 0;
         f < lang->numFonts;
         f   ++ ) {
        
        lang->maxAbove[ f ] = 0;
        lang->maxBelow[ f ] = 0;

        /* set this font index temporarily */
        mx_languageFontIndex = f;

        for( i = 0;
             i < mx_numTranslationKeys;
             i   ++ ) {

            int  start  =  lang->stringStartBytes[ i ];

            if( start != -1 ) {

                int  above;
                int  below;

                maxigin_measureLangTextStringVertical(
                    &( mx_translationStringBytes[ start ] ),
                    &above,
                    &below );

                if( above + below
                    >
                    lang->maxAbove[ f ] + lang->maxBelow[ f ] ) {

                    lang->maxAbove[ f ] = above;
                    lang->maxBelow[ f ] = below;
                    }
                }
            }
        }

    /* retore current settings */
    mx_currentLanguage = oldCurrent;
    mx_languageFontIndex = oldFontIndex;

            
    }



static void mx_initLanguages( void ) {

    int          bulkHandle;
    int          len;
    const char  *token;

    
    if( mx_numTranslationKeys == 0 ) {
        mingin_log( "No translation keys set by game, so skipping loading "
                    "languages" );
        return;
        }

    bulkHandle = mingin_startReadBulkData( "languages.txt",
                                           &len );

    if( bulkHandle == -1 ) {
        mingin_log( "Failed to open bulk data resource:  languages.txt\n" );
        return;
        }

    token = mx_readShortTokenFromBulkData( bulkHandle );


    while( token != 0 ) {

        mx_initLanguage( token,
                         -1 );

        token = mx_readShortTokenFromBulkData( bulkHandle );
        }

    mx_currentLanguage = maxigin_readIntSetting( "maxigin_languageIndex.ini",
                                                 0 );

    mx_languageFontIndex = 0;
    
    if( mx_currentLanguage >= mx_numLanguages ) {
        mx_currentLanguage = 0;
        }
    }



static int mx_getButtonHintFont( void ) {

    if( mx_numLanguages == 0 ) {
        return -1;
        }

    if( mx_languages[ 0 ].numFonts == 0 ) {
        return -1;
        }
    
    return mx_languages[ 0 ].fontHandles[ 0 ];
    }



static  char  mx_drawLangFailureShown  =  0;



char maxigin_doesLanguageHaveWords( void ) {

    if( mx_currentLanguage >= mx_numLanguages ) {

        if( ! mx_drawLangFailureShown ) {
            mingin_log( "maxigin_doesLanguageHaveWords called when no "
                        "languages loaded\n" );
            mx_drawLangFailureShown = 1;
            }
        return 0;
        }

    return mx_languages[ mx_currentLanguage ].hasWords;
    }



const char *maxigin_getLangText( int  inPhraseKey ) {
    
    MaxiginLanguage  *lang;
    int               startByte;
    
    if( mx_currentLanguage >= mx_numLanguages ) {

        if( ! mx_drawLangFailureShown ) {
            mingin_log( "maxigin_getLangText called when no "
                        "languages loaded\n" );
            mx_drawLangFailureShown = 1;
            }
        return "";
        }

    lang = &( mx_languages[ mx_currentLanguage ] );

    if( inPhraseKey < 0
        ||
        inPhraseKey >= mx_numTranslationKeys ) {

        if( ! mx_drawLangFailureShown ) {
            maxigin_logInt( "maxigin_getLangText called with phrase key "
                            "out of range: ",
                            inPhraseKey );
            mx_drawLangFailureShown = 1;
            }
        return "";
        }


    startByte = lang->stringStartBytes[ inPhraseKey ];

    if( startByte == -1 ) {
        return "";
        }
    
    return &( mx_translationStringBytes[ startByte ] );
    }



/* special behavior on inAlign = MAXIGIN_SKIP_DRAW_AND_MEASURE:
   Don't draw anything, return total pixel width of translated text */
int maxigin_drawLangTextString( const char   *inString,
                                int           inLocationX,
                                int           inLocationY,
                                MaxiginAlign  inAlign ) {

    MaxiginLanguage  *lang;
    
    if( mx_currentLanguage >= mx_numLanguages ) {

        if( ! mx_drawLangFailureShown ) {
            mingin_log( "maxigin_drawLangText called when no "
                        "languages loaded\n" );
            mx_drawLangFailureShown = 1;
            }
        return -1;
        }

    lang = &( mx_languages[ mx_currentLanguage ] );
        
    return maxigin_drawText( lang->fontHandles[ mx_languageFontIndex ],
                             inString,
                             inLocationX,
                             inLocationY,
                             inAlign );
    }



int maxigin_drawLangText( int           inPhraseKey,
                          int           inLocationX,
                          int           inLocationY,
                          MaxiginAlign  inAlign ) {
    

    const char  *langString  =  maxigin_getLangText( inPhraseKey );

    if( langString[0] == '\0' ) {
        if( ! mx_drawLangFailureShown ) {
            maxigin_logString( "Translation string for phrase key "
                               "not found for current language: ",
                               mx_translationKeys[ inPhraseKey ] );
            mx_drawLangFailureShown = 1;
            }
        return -1;
        }

    return maxigin_drawLangTextString( langString,
                                       inLocationX,
                                       inLocationY,
                                       inAlign );
    }



int maxigin_measureLangText( int  inPhraseKey ) {
    return maxigin_drawLangText( inPhraseKey,
                                 0,
                                 0,
                                 MAXIGIN_SKIP_DRAW_AND_MEASURE );
    }



int maxigin_measureLangTextString( const char  *inString ) {
    return maxigin_drawLangTextString( inString,
                                       0,
                                       0,
                                       MAXIGIN_SKIP_DRAW_AND_MEASURE );
    }



void maxigin_measureLangTextStringVertical( const char  *inString,
                                            int         *outAboveH,
                                            int         *outBelowH ) {
    MaxiginLanguage  *lang;
    char             *nextText;
    MaxiginFont      *f;
    int               maxUpper    =  0;
    int               maxLower    =  0;
    
    
    if( mx_currentLanguage >= mx_numLanguages ) {

        if( ! mx_drawLangFailureShown ) {
            mingin_log( "maxigin_drawLangText called when no "
                        "languages loaded\n" );
            mx_drawLangFailureShown = 1;
            }
        return;
        }

    lang = &( mx_languages[ mx_currentLanguage ] );

    f = &( mx_fonts[ lang->fontHandles[ mx_languageFontIndex ] ] );

    nextText = (char*)inString;
    
    while( nextText[0] != '\0' ) {

        long  codePoint;
        int   spriteHandle;
        int   upper;
        int   lower;
        
        nextText = mx_scanNextCodePoint( nextText,
                                         &codePoint );

        if( codePoint == -1 ) {
            break;
            }
        spriteHandle = mx_fontSpriteLookup( f,
                                            (unsigned long)codePoint );

        upper = mx_sprites[ spriteHandle ].upperVisibleRadius;
        lower = mx_sprites[ spriteHandle ].lowerVisibleRadius;

        if( upper > maxUpper ) {
            maxUpper = upper;
            }
        if( lower > maxLower ) {
            maxLower = lower;
            }
        }

    *outAboveH = maxUpper;
    *outBelowH = maxLower;
    }



void maxigin_measureLangTextVertical( int   inPhraseKey,
                                      int  *outAboveH,
                                      int  *outBelowH ) {

    const char  *langString  =  maxigin_getLangText( inPhraseKey );

    if( langString[0] == '\0' ) {
        if( ! mx_drawLangFailureShown ) {
            maxigin_logString( "Translation string for phrase key "
                               "not found for current language: ",
                               mx_translationKeys[ inPhraseKey ] );
            mx_drawLangFailureShown = 1;
            }
        return;
        }

    maxigin_measureLangTextStringVertical( langString,
                                           outAboveH,
                                           outBelowH );
    }



void maxigin_getMaxLangTextVertical( int  *outAboveH,
                                     int  *outBelowH ) {
    MaxiginLanguage  *lang;
    
    if( mx_currentLanguage >= mx_numLanguages ) {

        if( ! mx_drawLangFailureShown ) {
            mingin_log( "maxigin_drawLangText called when no "
                        "languages loaded\n" );
            mx_drawLangFailureShown = 1;
            }

        *outAboveH = 0;
        *outBelowH = 0;
        
        return;
        }

    
    lang = &( mx_languages[ mx_currentLanguage ] );

    *outAboveH = lang->maxAbove[ mx_languageFontIndex ];
    *outBelowH = lang->maxBelow[ mx_languageFontIndex ];
    }



int maxigin_getLangLineSpacing( void ) {
    MaxiginLanguage  *lang;
    
    if( mx_currentLanguage >= mx_numLanguages ) {
        return -1;
        }

    lang = &( mx_languages[ mx_currentLanguage ] );

    return maxigin_getFontLineSpacing(
        lang->fontHandles[ mx_languageFontIndex ] );
    }



void maxigin_adjustFontSpacing( int  inFont,
                                int  inCharSpacing,
                                int  inSpaceWidth,
                                int  inFixedWidth,
                                int  inLineSpacing ) {
    
    MaxiginFont  *font  =  &( mx_fonts[ inFont ] );

    font->spacing     = inCharSpacing;
    font->spaceWidth  = inSpaceWidth;
    font->fixedWidth  = inFixedWidth;
    font->lineSpacing = inLineSpacing;
    }



int maxigin_getFontLineSpacing( int  inFont ) {
    
    MaxiginFont  *font  =  &( mx_fonts[ inFont ] );

    return font->lineSpacing;
    }



static void mx_checkLangNeedsReload( void ) {
    int  ln;

    for( ln = 0;
         ln < mx_numLanguages;
         ln ++ ) {

        MaxiginLanguage  *lang  =  &( mx_languages[ ln ] );
        
        if( mingin_getBulkDataChanged( lang->bulkResourceName ) ) {

            int  k;

            char  bulkName[ MAXIGIN_LANGUAGE_NAME_MAX_LENGTH + 1 ];

            maxigin_stringCopy( lang->bulkResourceName,
                                bulkName );
            
            for( k = 0;
                 k < mx_numTranslationKeys;
                 k ++ ) {

                if( lang->stringStartBytes[ k ] != -1 ) {

                    mx_removeTranslationString( lang->stringStartBytes[ k ] );

                    lang->stringStartBytes[ k ] = -1;
                    }
                }

            /* re-init in same spot */
            mx_initLanguage( lang->bulkResourceName,
                             ln );
            }
        }
    }



static char mx_pointerAvailable( void ) {

    int  x;
    int  y;
    int  maxX;
    int  maxY;
    
    return mingin_getPointerLocation( &x,
                                      &y,
                                      &maxX,
                                      &maxY );
    }


static char mx_useGamepadMenuNav( void ) {
    
    if( ! mx_pointerAvailable() ) {
        /* no pointer, gamepad is only option */
        return 1;
        }

    if( mingin_hasAnyGamepadBeenTouched() ) {
        /* pointer available, but the user has been manipulating the game pad */
        return 1;
        }

    /* pointer available, and they've never touched the game pad */
    return 0;
    }



static char mx_getMenuUpHeld( void ) {

    if( mingin_isButtonDown( MENU_UP ) ) {
        return 1;
        }
    else {
        int   pos;
        int   min;
        int   max;
        char  avail  =  mingin_getStickPosition( MENU_STICK_NAV,
                                                 &pos,
                                                 &min,
                                                 &max );
        if( ! avail ) {
            return 0;
            }
        else {
            /* up is negative on sticks */
            int   mid     =  ( max - min ) / 2 + min;
            int   thresh  =  ( min - mid ) / 3 + mid;
        
            if( pos <= thresh ) {
                return 1;
                }
            }
        }
    
    return 0;
    }



static char mx_getMenuDownHeld( void ) {

    if( mingin_isButtonDown( MENU_DOWN ) ) {
        return 1;
        }
    else {
        int   pos;
        int   min;
        int   max;
        char  avail  =  mingin_getStickPosition( MENU_STICK_NAV,
                                                 &pos,
                                                 &min,
                                                 &max );
        if( ! avail ) {
            return 0;
            }
        else {
            /* down is positive on sticks */
            int   mid     =  ( max - min ) / 2 + min;
            int   thresh  =  ( max - mid ) / 3 + mid;
        
            if( pos >= thresh ) {
                return 1;
                }
            }
        }
    
    return 0;
    }



static char mx_getMenuNavAction( int  inIndex ) {

    char  held;
    int   i      =  inIndex;

    static  int   heldCount[2]  =  { 0, 0 };
    static  char  stillHeld[2]  =  { 0, 0 };

    if( inIndex == 0 ) {
        held = mx_getMenuUpHeld();
        }
    else {
        held = mx_getMenuDownHeld();
        }

    if( held ) {
        
        if( ! stillHeld[i]
            &&
            heldCount[i] == 0 ) {
            /* fresh press */
            
            heldCount[i] ++;
            stillHeld[i] = 0;
            return 1;
            }

        if( stillHeld[i]
            &&
            heldCount[i] > mingin_getStepsPerSecond() / 15 ) {
            /* short delay before repeat-repeat */
            
            heldCount[i] = 0;
            return 1;
            }
        else if( heldCount[i] > mingin_getStepsPerSecond() / 3 ) {
            /* long delay before first repeat */
            
            heldCount[i] = 0;
            stillHeld[i] = 1;
            return 1;  
            }
        else {
            heldCount[i] ++;
            }
        }
    else {
        heldCount[i] = 0;
        stillHeld[i] = 0;
        }
    
    return 0;
    }



static char mx_getMenuUp( void ) {
    return mx_getMenuNavAction( 0 );
    }



static char mx_getMenuDown( void ) {
    return mx_getMenuNavAction( 1 );
    }



static void mx_populateLangPanel( void ) {

    char   backPressed  =    0;
    int    i;
    int    buttonY      =  -90;
    int   *oldHot       =  mx_internalGUI.hot;
    int   *oldForceHot  =    0;
    int    pressI       =   -1;
    
    static  int   backButtonHandle  =  0;
    static  int   langButtonHandles[ MAXIGIN_MAX_NUM_LANGUAGES ];

    if( mx_useGamepadMenuNav() ) {
 
        if( mx_internalGUI.forceHot == 0 ) {
            /* start with back hot */
            mx_internalGUI.forceHot = &backButtonHandle;
            }

        oldForceHot = mx_internalGUI.forceHot;

        if( mx_getMenuUp() ) {

            if( mx_internalGUI.forceHot == &backButtonHandle ) {
                mx_internalGUI.forceHot =
                    &( langButtonHandles[ mx_numLanguages - 1 ] );
                }
            else if( mx_internalGUI.forceHot == &( langButtonHandles[ 0 ] ) ) {
                mx_internalGUI.forceHot = &backButtonHandle;
                }
            else {
                for( i = 1;
                     i < mx_numLanguages;
                     i ++ ) {
                    if( mx_internalGUI.forceHot ==
                        &( langButtonHandles[ i ] ) ) {
                        mx_internalGUI.forceHot =
                            &( langButtonHandles[ i - 1 ] );
                        }
                    }
                }
            }
        else if( mx_getMenuDown() ) {
            if( mx_internalGUI.forceHot == &backButtonHandle ) {
                mx_internalGUI.forceHot = &( langButtonHandles[ 0 ] );
                }
            else if( mx_internalGUI.forceHot ==
                     &( langButtonHandles[ mx_numLanguages - 1 ] ) ) {
                mx_internalGUI.forceHot = &backButtonHandle;
                }
            else {
                for( i = 0;
                     i < mx_numLanguages - 1;
                     i ++ ) {
                    if( mx_internalGUI.forceHot ==
                        &( langButtonHandles[ i ] ) ) {
                        mx_internalGUI.forceHot =
                            &( langButtonHandles[ i + 1 ] );
                        break;
                        }
                    }
                }
            }

        if( oldForceHot != mx_internalGUI.forceHot ) {
            if( mx_menuHoverSound != -1 ) {
                maxigin_playSoundEffect( mx_menuHoverSound,
                                         mx_menuHoverLoudness );
                }
            }

        if( mx_isActionFreshPressed( MENU_PICK ) ) {
            
            if( mx_internalGUI.forceHot == &backButtonHandle ) {
                
                if(  mx_menuDoSound != -1 ) {
                    maxigin_playSoundEffect( mx_menuDoSound,
                                             mx_menuDoLoudness );
                    }
                mx_langPanelShowing = 0;
                }
            else {
                
                for( i = 0;
                     i < mx_numLanguages;
                     i ++ ) {
                    
                    if( mx_internalGUI.forceHot == &
                        ( langButtonHandles[ i ] ) ) {

                        pressI = i;
                        }
                    }
                }
            }
        }

    
    if( mx_internalGUI.forceHot != 0
        &&
        mx_internalGUI.hot      != 0 ) {

        /* active hot, with mouse, overrides forceHot */

        mx_internalGUI.forceHot = 0;
        }
    
    backPressed = maxigin_guiLangButton( &mx_internalGUI,
                                         &backButtonHandle,
                                         mx_lang_back,
                                         MENU_BACK,
                                         0,
                                         buttonY,
                                         50,
                                         10 );
    
    if( backPressed
        ||
        mx_isActionFreshPressed( MENU_BACK ) ) {
        
        if( mx_menuDoSound != -1 ) {
            maxigin_playSoundEffect( mx_menuDoSound,
                                     mx_menuDoLoudness );
            }

        mx_langPanelShowing = 0;
        }

    buttonY += 5;

    for( i = 0;
         i < mx_numLanguages;
         i ++ ) {

        char  buttonPressed  =  0;
        
        buttonY += 25;

        buttonPressed = maxigin_guiButton( &mx_internalGUI,
                                           &( langButtonHandles[i] ),
                                           mx_languages[i].fontHandles[ 0 ],
                                           mx_languages[i].displayName,
                                           -1,
                                           0,
                                           buttonY,
                                           50,
                                           10 );

        if( buttonPressed
            ||
            pressI == i ) {
            
            mx_currentLanguage = i;

            /* re-do bounds-checking */
            maxigin_setLanguageFontIndex( mx_languageFontIndex );
            
            if( mx_menuDoSound != -1 ) {
                maxigin_playSoundEffect( mx_menuDoSound,
                                         mx_menuDoLoudness );
                }

            maxigin_writeIntSetting( "maxigin_languageIndex.ini",
                                     mx_currentLanguage );
            }
        
        }

    if( mx_internalGUI.hot != 0
        &&
        mx_internalGUI.hot != oldHot
        &&
        mx_menuShowing
        &&
        mx_menuFade >= ( mx_menuFadeMax * 98 ) / 100 ) {

        /* don't play hover sound while menu still
           moving into place, wait till 98% there */
        
        if( mx_menuHoverSound != -1 ) {
            maxigin_playSoundEffect( mx_menuHoverSound,
                                     mx_menuHoverLoudness );
            }
        }
    }


static void mx_populateControlsPanel( void ) {

    int    i;
    char   backPressed     =                   0;
    char   defaultPressed  =                   0;
    int    buttonY         =                 -90;
    int   *oldHot          =  mx_internalGUI.hot;
    int    upPressed       =                   0;
    int    downPressed     =                   0;
    int    pickPressed     =                   0;
    void  *oldForceHot     =                   0;
    void  *prev            =                   0;
    void  *next            =                   0;
    void  *first           =                   0;
    void  *last            =                   0;
    char   setNext         =                   0;
    char   setPrev         =                   1;
    
    static  int            livePokeI            =   -1;
    static  int            backButtonHandle     =    0;
    static  int            defaultButtonHandle  =    0;
    static  unsigned char  pressFade            =  255;
    static  int            pressFadeDir         =   -1;
    static  int            controlButtonHandles[ MINGIN_NUM_BUTTON_MAPPINGS ];


    if( mx_useGamepadMenuNav() ) {
 
        if( mx_internalGUI.forceHot == 0 ) {
            /* start with back hot */
            mx_internalGUI.forceHot = &backButtonHandle;
            }

        oldForceHot = mx_internalGUI.forceHot;
        
        if( mx_getMenuUp() ) {
            if( livePokeI == -1 ) {
                upPressed = 1;
                }
            }
        else if( mx_getMenuDown() ) {
            if( livePokeI == -1 ) {
                downPressed = 1;
                }
            }

        if( mx_isActionFreshPressed( MENU_PICK ) ) {
            if( livePokeI == -1 ) {
                pickPressed = 1;
                }
            }  
        }

    
    if( mx_internalGUI.forceHot != 0
        &&
        mx_internalGUI.hot      != 0 ) {

        /* active hot, with mouse, overrides forceHot */

        mx_internalGUI.forceHot = 0;
        }
    
    backPressed = maxigin_guiLangButton( &mx_internalGUI,
                                         &backButtonHandle,
                                         mx_lang_back,
                                         MENU_BACK,
                                         0,
                                         buttonY,
                                         50,
                                         10 );
    
    if( backPressed
        ||
        mx_isActionFreshPressed( MENU_BACK )
        ||
        ( mx_internalGUI.forceHot == &backButtonHandle
          &&
          pickPressed ) ) {

        if( livePokeI == -1 ) {
        
            if( mx_menuDoSound != -1 ) {
                maxigin_playSoundEffect( mx_menuDoSound,
                                         mx_menuDoLoudness );
                }

            mx_controlsPanelShowing = 0;
            }
        }

    buttonY += 5;

    for( i = 0;
         i < MINGIN_NUM_BUTTON_MAPPINGS;
         i ++ ) {

        if( mx_buttonPhraseKeys[ i ] != -1 ) {

            char         buttonPressed  =  0;
            int          buttonRadX     =  50;
            int          controlX       =   0;
            int          spriteHandle;
            const char  *labelString;
            
            buttonY += 21;

            if( mx_internalGUI.forceHot != &( controlButtonHandles[i] )
                &&
                setPrev ) {
                prev = &( controlButtonHandles[i] );
                }
            else {
                setPrev = 0;
                }
            if( setNext ) {
                next = &( controlButtonHandles[i] );
                setNext = 0;
                }
            else if( mx_internalGUI.forceHot == &( controlButtonHandles[i] ) ) {
                setNext = 1;
                }

            if( first == 0 ) {
                first = &( controlButtonHandles[i] );
                }
            
            last = &( controlButtonHandles[i] );

            
            buttonPressed = maxigin_guiLangButton( &mx_internalGUI,
                                                   &( controlButtonHandles[i] ),
                                                   mx_buttonPhraseKeys[i],
                                                   -1,
                                                   0,
                                                   buttonY,
                                                   buttonRadX,
                                                   10 );

            if( mx_buttonSpritesSet ) {
                buttonRadX =
                    mx_sprites[ mx_buttonSprites.cool ].rightVisibleRadius;
                }
            

            controlX = buttonRadX + 40;

            if( livePokeI == i ) {
                MinginButton  lastPressed  =  mingin_getLastButtonPressed();

                if( lastPressed == MGN_BUTTON_NONE ) {
                    /* show press prompt */
                    MaxiginColor  c;

                    int           fadeJump  =
                                      ( 10 * 60 ) / mingin_getStepsPerSecond();

                    if( pressFadeDir == 1 ) {
                        if( pressFade + fadeJump >= 255 ) {
                            pressFade = 255;
                            pressFadeDir = -1;
                            }
                        else {
                            pressFade = (unsigned char)( pressFade + fadeJump );
                            }
                        }
                    else {
                        if( pressFade - fadeJump <= 64 ) {
                            pressFade = 64;
                            pressFadeDir = 1;
                            }
                        else {
                            pressFade = (unsigned char)( pressFade - fadeJump );
                            }
                        }

                    mx_makeColorGray( &c,
                                      255 );
                    c.comp.alpha = pressFade;
                
                    mx_guiAddLangText( &mx_internalGUI,
                                       &c,
                                       mx_lang_press,
                                       controlX - 1,
                                       buttonY  - 1,
                                       MAXIGIN_CENTER );
                    }
                else {
                    /* map the new button */

                    MinginButton  mapping[2];

                    mapping[ 0 ] = lastPressed;
                    mapping[ 1 ] = MGN_MAP_END;

                    mingin_registerButtonMapping( i,
                                                  mapping );

                    livePokeI         = -1;
                    mx_blockMenuClose =  0;
                    
                    /* save it to settings */

                    mx_saveButtonMapping( "maxigin_savedButtons.ini" );

                    if( mx_menuDoSound != -1 ) {
                        maxigin_playSoundEffect( mx_menuDoSound,
                                                 mx_menuDoLoudness );
                        }
                    }
                }
            else {
                /* show set control sprite */
                
                spriteHandle = mx_getButtonHintSprite( i,
                                                       &labelString );
            
                if( spriteHandle != -1 ) {
                    mx_guiAddSprite( &mx_internalGUI,
                                     0,
                                     255,
                                     spriteHandle,
                                     controlX,
                                     buttonY );
                    }
                if( labelString != 0 ) {

                    int  fontHandle  =  mx_getButtonHintFont();

                    if( fontHandle != -1 ) {
                    
                        MaxiginColor  c;
                        int           spriteLeftR;

                        
                        
                        mx_makeColorGray( &c,
                                          255 );
                        c.comp.alpha = 255;

                        if( spriteHandle != -1 ) {
                            
                            /* put label on key cap */
                            
                            spriteLeftR =
                                mx_sprites[ spriteHandle ].leftVisibleRadius;
                            
                            mx_guiAddText( &mx_internalGUI,
                                           &c,
                                           fontHandle,
                                           (char*)labelString,
                                           controlX - spriteLeftR + 3,
                                           buttonY  - 1,
                                           MAXIGIN_LEFT );
                            }
                        else {
                            /* no key cap, just a label, center it */
                            mx_guiAddText( &mx_internalGUI,
                                           &c,
                                           fontHandle,
                                           (char*)labelString,
                                           controlX,
                                           buttonY  - 1,
                                           MAXIGIN_CENTER );
                            }
                        }
                    }
                }
            
            

            if( buttonPressed
                ||
                ( ( mx_internalGUI.forceHot == &( controlButtonHandles[i] ) )
                  &&
                  pickPressed ) ) {
                /* enable live poke of new control */

                livePokeI         = i;
                mx_blockMenuClose = 1;
                
                pressFade    = 255;
                pressFadeDir =  -1;
                
                /* clear last-pressed memory to prepare for a live poke*/
                mingin_getLastButtonPressed();
                
                if( mx_menuDoSound != -1 ) {
                    maxigin_playSoundEffect( mx_menuDoSound,
                                             mx_menuDoLoudness );
                    }
                }
            }
        }

    if( upPressed ) {

        if( mx_internalGUI.forceHot == &backButtonHandle ) {
            mx_internalGUI.forceHot = &defaultButtonHandle;
            }
        else if( mx_internalGUI.forceHot == &defaultButtonHandle ) {
            mx_internalGUI.forceHot = last;
            }
        else if( mx_internalGUI.forceHot == first ) {
            mx_internalGUI.forceHot = &backButtonHandle;
            }
        else {
            mx_internalGUI.forceHot = prev;
            }
        }
    else if( downPressed ) {
        if( mx_internalGUI.forceHot == &defaultButtonHandle ) {
            mx_internalGUI.forceHot = &backButtonHandle;
            }
        else if( mx_internalGUI.forceHot == &backButtonHandle ) {
            mx_internalGUI.forceHot = first;
            }
        else if( mx_internalGUI.forceHot == last ) {
            mx_internalGUI.forceHot = &defaultButtonHandle;
            }
        else {
            mx_internalGUI.forceHot = next;
            }
        }

    if( upPressed
        ||
        downPressed ) {
        
        if( oldForceHot != mx_internalGUI.forceHot ) {
            if( mx_menuHoverSound != -1 ) {
                maxigin_playSoundEffect( mx_menuHoverSound,
                                         mx_menuHoverLoudness );
                }
            }
        }
    
    
    defaultPressed = maxigin_guiLangButton( &mx_internalGUI,
                                            &defaultButtonHandle,
                                            mx_lang_defaults,
                                            -1,
                                            0,
                                            88,
                                            50,
                                            10 );
    
    if( defaultPressed
        ||
        ( mx_internalGUI.forceHot == &defaultButtonHandle
          &&
          pickPressed ) ) {
        
        if( mx_menuDoSound != -1 ) {
            maxigin_playSoundEffect( mx_menuDoSound,
                                     mx_menuDoLoudness );
            }

        mx_loadButtonMapping( "maxigin_defaultButtons.ini" );

        mingin_deletePersistData( "maxigin_savedButtons.ini" );
        }

    
    if( mx_internalGUI.hot != 0
        &&
        mx_internalGUI.hot != oldHot
        &&
        mx_menuShowing
        &&
        mx_menuFade >= ( mx_menuFadeMax * 98 ) / 100 ) {

        /* don't play hover sound while menu still
           moving into place, wait till 98% there */
        
        if( mx_menuHoverSound != -1 ) {
            maxigin_playSoundEffect( mx_menuHoverSound,
                                     mx_menuHoverLoudness );
            }
        }
    }



void mx_populateMenuPanel( void ) {

    void  *oldHot           =  mx_internalGUI.hot;
    void  *oldActive        =  mx_internalGUI.active;
    int    oldEffectsVol    =  mx_soundEffectsVolume;
    int    oldMusicVol      =  mx_musicVolumeTarget;
    char   resumePressed    =  0;
    char   quitPressed      =  0;
    char   controlsPressed  =  0;
    char   langPressed      =  0;
    
    
    static  char   fullscreenChecked             =  0;
    static  char   fullscreenQueried             =  0;
    static  char   canToggleFullscreen           =  0;
    static  int    stepsSinceLastEffectsExample  =  1000;
    static  int    resumeButtonHandle            =  0;
    static  int    quitButtonHandle              =  0;
    static  int    controlsButtonHandle          =  0;
    static  int    langButtonHandle              =  0;

    if( mx_langPanelShowing ) {
        mx_populateLangPanel();
        return;
        }

    if( mx_controlsPanelShowing ) {
        mx_populateControlsPanel();
        return;
        }
    
    stepsSinceLastEffectsExample ++;
    
    if( ! fullscreenQueried ) {

        canToggleFullscreen =
            mingin_toggleFullscreen( mingin_isFullscreen() );

        if( canToggleFullscreen ) {
            
            /* init our checkbox with the actual fullscreen status */
            fullscreenChecked = mingin_isFullscreen();
            }
            
        fullscreenQueried = 1;
        }

    if( mx_useGamepadMenuNav() ) {
        
        void  *oldForceHot  =  0;

        if( mx_menuReturnForceHot != 0 ) {
            mx_internalGUI.forceHot = mx_menuReturnForceHot;
            mx_menuReturnForceHot = 0;
            }
            
        if( mx_internalGUI.forceHot == 0 ) {
            /* start with resume hot */
            mx_internalGUI.forceHot = &resumeButtonHandle;
            }

        oldForceHot = mx_internalGUI.forceHot;

        if( mx_getMenuUp() ) {

            if( mx_internalGUI.forceHot == &resumeButtonHandle ) {
                mx_internalGUI.forceHot = &quitButtonHandle;
                }
            else if( mx_internalGUI.forceHot == &quitButtonHandle ) {
                mx_internalGUI.forceHot = &langButtonHandle;
                }
            else if( mx_internalGUI.forceHot == &langButtonHandle ) {
                mx_internalGUI.forceHot = &controlsButtonHandle;
                }
            else if( mx_internalGUI.forceHot == &controlsButtonHandle ) {
                mx_internalGUI.forceHot = &mx_soundEffectsVolume;
                stepsSinceLastEffectsExample = 1000;
                }
            else if( mx_internalGUI.forceHot == &mx_soundEffectsVolume ) {
                mx_internalGUI.forceHot = &mx_musicVolumeTarget;
                }
            else if( mx_internalGUI.forceHot == &mx_musicVolumeTarget ) {
                if( canToggleFullscreen ) {
                    mx_internalGUI.forceHot = &fullscreenChecked;
                    }
                else {
                    /* skip full screen toggle */
                    mx_internalGUI.forceHot = &resumeButtonHandle;
                    }
                }
            else if( mx_internalGUI.forceHot == &fullscreenChecked ) {
                mx_internalGUI.forceHot = &resumeButtonHandle;
                }
            else {
                mx_internalGUI.forceHot = &resumeButtonHandle;
                }
            }
        else if( mx_getMenuDown() ) {

            if( mx_internalGUI.forceHot == &resumeButtonHandle ) {
                if( canToggleFullscreen ) {
                    mx_internalGUI.forceHot = &fullscreenChecked;
                    }
                else {
                    /* skip full screen toggle */
                    mx_internalGUI.forceHot = &mx_musicVolumeTarget;
                    }
                }
            else if( mx_internalGUI.forceHot == &quitButtonHandle ) {
                mx_internalGUI.forceHot = &resumeButtonHandle;
                }
            else if( mx_internalGUI.forceHot == &langButtonHandle ) {
                mx_internalGUI.forceHot = &quitButtonHandle;
                }
            else if( mx_internalGUI.forceHot == &controlsButtonHandle ) {
                mx_internalGUI.forceHot = &langButtonHandle;
                }
            else if( mx_internalGUI.forceHot == &mx_soundEffectsVolume ) {
                mx_internalGUI.forceHot = &controlsButtonHandle;
                }
            else if( mx_internalGUI.forceHot == &mx_musicVolumeTarget ) {
                mx_internalGUI.forceHot = &mx_soundEffectsVolume;
                stepsSinceLastEffectsExample = 1000;
                }
            else if( mx_internalGUI.forceHot == &fullscreenChecked ) {
                mx_internalGUI.forceHot = &mx_musicVolumeTarget;
                }
            else {
                mx_internalGUI.forceHot = &resumeButtonHandle;
                }
            }

        if( oldForceHot != mx_internalGUI.forceHot ) {
            if( mx_menuHoverSound != -1 ) {
                maxigin_playSoundEffect( mx_menuHoverSound,
                                         mx_menuHoverLoudness );
                }
            }

        if( mx_isActionFreshPressed( MENU_PICK ) ) {

            char  actionTaken  =  0;

            if( mx_internalGUI.forceHot == &resumeButtonHandle ) {
                /* special case, closing menu,
                   play sound BEFORE menu closes so it's not recorded */
                if( mx_menuDoSound != -1 ) {
                    maxigin_playSoundEffect( mx_menuDoSound,
                                             mx_menuDoLoudness );
                    }
                mx_menuShowing = 0;
                mx_internalGUI.forceHot = 0;

                mx_unpauseAllPlayingSoundEffects();
                }
            else if( mx_internalGUI.forceHot == &quitButtonHandle ) {
                mingin_log( "Got quit button, starting sound fade out\n" );
        
                mx_quitting      = 1;
                mx_quittingReady = 0;
                actionTaken      = 1;
                }
            else if( mx_internalGUI.forceHot == &langButtonHandle ) {
                mx_langPanelShowing = 1;
                mx_menuReturnForceHot = &langButtonHandle;
                mx_internalGUI.forceHot = 0;
                actionTaken = 1;
                }
            else if( mx_internalGUI.forceHot == &controlsButtonHandle ) {
                mx_controlsPanelShowing = 1;
                mx_menuReturnForceHot = &controlsButtonHandle;
                mx_internalGUI.forceHot = 0;
                actionTaken = 1;
                }
            else if( mx_internalGUI.forceHot == &fullscreenChecked ) {
                fullscreenChecked = ! fullscreenChecked;
                mingin_toggleFullscreen( fullscreenChecked );
                
                actionTaken = 1;
                }
            

            if( actionTaken ) {
                if( mx_menuDoSound != -1 ) {
                    maxigin_playSoundEffect( mx_menuDoSound,
                                             mx_menuDoLoudness );
                    }
                }
            }
        }

    if( mx_internalGUI.forceHot != 0
        &&
        mx_internalGUI.hot      != 0 ) {

        /* active hot, with mouse, overrides forceHot */

        mx_internalGUI.forceHot = 0;
        }
    

    resumePressed = maxigin_guiLangButton( &mx_internalGUI,
                                           &resumeButtonHandle,
                                           mx_lang_resume,
                                           MENU_BACK,
                                           0,
                                           -90,
                                           50,
                                           10 );
    
    if( resumePressed
        ||
        mx_isActionFreshPressed( MENU_BACK ) ) {
        
        if( mx_menuDoSound != -1 ) {
            maxigin_playSoundEffect( mx_menuDoSound,
                                     mx_menuDoLoudness );
            }
        mx_menuShowing = 0;
        mx_internalGUI.forceHot = 0;

        mx_unpauseAllPlayingSoundEffects();
        }

    
    
    if( canToggleFullscreen ) {

        char  oldChecked;

        int   labelW       =   maxigin_measureLangText( mx_lang_fullscreen );
        int   offset       =   10;
        int   yPos         =  -65;
        if( mx_checkboxSpritesSet ) {
            MaxiginSprite *s = &( mx_sprites[ mx_checkboxSprites.cool[0] ] );
            
            offset = s->leftVisibleRadius + 7;
            }
        
        maxigin_guiLabel( &mx_internalGUI,
                          mx_lang_fullscreen,
                          0,
                          yPos,
                          MAXIGIN_CENTER );
        
        oldChecked = fullscreenChecked;
    
        maxigin_guiCheckbox( &mx_internalGUI,
                             &fullscreenChecked,
                             labelW / 2 + offset,
                             yPos + 1,
                             3 );

        if( oldChecked != fullscreenChecked ) {
            /* checkbox just toggled */

            if( mx_menuDoSound != -1 ) {
                maxigin_playSoundEffect( mx_menuDoSound,
                                         mx_menuDoLoudness );
                }
            
            mingin_toggleFullscreen( fullscreenChecked );
            }
        }
    
    
    maxigin_guiLabel( &mx_internalGUI,
                      mx_lang_musicVolume,
                      0,
                      -40,
                      MAXIGIN_CENTER );
    
    maxigin_guiSlider( &mx_internalGUI,
                       &mx_musicVolumeTarget,
                       0,
                       MAXIGIN_MAX_MUSIC_LOUDNESS,
                       -50,
                       50,
                       -25,
                       10,
                       20,
                       10,
                       -1,
                       -1 );
    

    maxigin_guiLabel( &mx_internalGUI,
                      mx_lang_effectsVolume,
                      0,
                      -5,
                      MAXIGIN_CENTER );
    
    maxigin_guiSlider( &mx_internalGUI,
                       &mx_soundEffectsVolume,
                       0,
                       MAXIGIN_MAX_SOUND_LOUDNESS,
                       -50,
                       50,
                       10,
                       10,
                       20,
                       10,
                       -1,
                       -1 );

    
    if( oldActive != mx_internalGUI.active
        &&
        mx_internalGUI.active == &mx_soundEffectsVolume ) {
        /* slider newly active, force sound to play now */
        stepsSinceLastEffectsExample = 1000;
        }


    if( oldEffectsVol != mx_soundEffectsVolume
        &&
        stepsSinceLastEffectsExample > mingin_getStepsPerSecond() / 3 ) {
        stepsSinceLastEffectsExample = 0;
        
        maxigin_playSoundEffect( mx_menuExampleSound,
                                 MAXIGIN_MAX_SOUND_LOUDNESS );
        }

    if( oldEffectsVol != mx_soundEffectsVolume ) {
        maxigin_writeIntSetting( "maxigin_soundEffectsVolume.ini",
                                 mx_soundEffectsVolume );
        }

    if( oldMusicVol != mx_musicVolumeTarget ) {
        maxigin_writeIntSetting( "maxigin_musicVolume.ini",
                                 mx_musicVolumeTarget );
        }


    controlsPressed = maxigin_guiLangButton( &mx_internalGUI,
                                             &controlsButtonHandle,
                                             mx_lang_controls,
                                             -1,
                                             0,
                                             38,
                                             50,
                                             10 );
    
    if( controlsPressed ) {
        if( mx_menuDoSound != -1 ) {
            maxigin_playSoundEffect( mx_menuDoSound,
                                     mx_menuDoLoudness );
            }
        mx_controlsPanelShowing = 1;
        mx_internalGUI.forceHot = 0;
        }

    
    langPressed = maxigin_guiLangButton( &mx_internalGUI,
                                         &langButtonHandle,
                                         mx_lang_languages,
                                         -1,
                                         0,
                                         63,
                                         50,
                                         10 );
    
    if( langPressed ) {
        if( mx_menuDoSound != -1 ) {
            maxigin_playSoundEffect( mx_menuDoSound,
                                     mx_menuDoLoudness );
            }
        mx_langPanelShowing = 1;
        mx_internalGUI.forceHot = 0;
        }

    
    quitPressed = maxigin_guiLangButton( &mx_internalGUI,
                                         &quitButtonHandle,
                                         mx_lang_quit,
                                         QUIT,
                                         0,
                                         88,
                                         50,
                                         10 );
    
    if( quitPressed ) {
        if( mx_menuDoSound != -1 ) {
            maxigin_playSoundEffect( mx_menuDoSound,
                                     mx_menuDoLoudness );
            }
        
        mingin_log( "Got quit button, starting sound fade out\n" );
        
        mx_quitting      = 1;
        mx_quittingReady = 0;
        }
    
    

    if( mx_internalGUI.hot != 0
        &&
        mx_internalGUI.hot != oldHot
        &&
        mx_menuShowing
        &&
        mx_menuFade >= ( mx_menuFadeMax * 98 ) / 100 ) {

        /* don't play hover sound while menu still
           moving into place, wait till 98% there */
        
        if( mx_menuHoverSound != -1 ) {
            maxigin_playSoundEffect( mx_menuHoverSound,
                                     mx_menuHoverLoudness );
            }
        }
            
    
    }



void maxigin_initSetMenuSounds( int  inHoverSound,
                                int  inHoverLoudness,
                                int  inDoSound,
                                int  inDoLoudness,
                                int  inExampleSound ) {

    if( inHoverLoudness > 512 ) {
        inHoverLoudness = 512;
        }
    if( inHoverLoudness < 0 ) {
        inHoverLoudness = 0;
        }
    if( inDoLoudness > 512 ) {
        inDoLoudness = 512;
        }
    if( inDoLoudness < 0 ) {
        inDoLoudness = 0;
        }
    
    mx_menuHoverSound    = inHoverSound;
    mx_menuHoverLoudness = inHoverLoudness;
    mx_menuDoSound       = inDoSound;
    mx_menuDoLoudness    = inDoLoudness;
    mx_menuExampleSound  = inExampleSound;
    }



/* writes an int as an ASCII token, followed by a space.

   returns 1 on succes, 0 on failure */
static char mx_writeIntTokenToStore( int  inStoreHandle,
                                     int  inInt ) {
    
    const char  *iString      =  maxigin_intToString( inInt );
    int          iLen         =  maxigin_stringLength( iString );
    char         success;
        
    success = mingin_writePersistData( inStoreHandle,
                                       iLen,
                                       (unsigned char*)iString );

    if( ! success ) {
        return 0;
        }

    success = mingin_writePersistData( inStoreHandle,
                                       1,
                                       (unsigned char *)" " );
    
    if( ! success ) {
        return 0;
        }
    
    return 1;
    }



/* returns 1 on succes, 0 on failure */
static char mx_readIntTokenFromStore( int   inStoreHandle,
                                      int  *outInt ) {

    unsigned char  c;
    int            numRead;
    int            intAccume  =  0;
    int            sign       =  1;
    
    numRead = mingin_readPersistData( inStoreHandle,
                                      1,
                                      &c );

    /* skip non-int chars */
    while( numRead == 1
           &&
           ( c < '0'
             ||
             c > '9' )
           &&
           c != '-' ) {

        numRead = mingin_readPersistData( inStoreHandle,
                                          1,
                                          &c );
        }

    if( numRead != 1 ) {
        return 0;
        }

    /* process int chars and - sign */
    while( numRead == 1
           &&
           ( ( c >= '0'
               &&
               c <= '9' )
             ||
             c == '-' ) ) {

        if( c == '-' ) {
            sign = -1;
            }
        else {
            intAccume *= 10;
            intAccume += (c - '0');
            }
        
        numRead = mingin_readPersistData( inStoreHandle,
                                          1,
                                          &c );
        }

    if( numRead == -1 ) {
        return 0;
        }

    *outInt = sign * intAccume;

    return 1;
    }



static char  mx_loadButtonMapping( const char  *inStoreName ) {
    
    int          numBytes;
    int          store      =  mingin_startReadPersistData( inStoreName,
                                                            &numBytes );
    int          i;
    char         success;
    int          readInt;
    const char  *readName;
        
    if( store == -1 ) {
        return 0;
        }

    success = mx_readIntTokenFromStore( store,
                                        &i );

    while( success ) {
        
        int    j;

        MinginButton mapping[ MINGIN_MAX_BUTTON_MAPPING_ELEMENTS ];
        
        mapping[0] = MGN_MAP_END;

        readName = mx_readShortTokenFromPersistentData( store );

        if( readName == 0
            ||
            readName[0] == '\0' ) {
            mingin_log( "Failed to read button mapping from "
                        "persistent data store\n" );
            
            mingin_endReadPersistData( store );
            return 0;
            }

        if( mx_buttonPhraseKeys[i] == -1 ) {
            maxigin_logInt( "Ran into non-dynamic mapping "
                            "when trying to read button mapping from "
                            "persistent data storefor button ",
                            i );
            
            mingin_endReadPersistData( store );
            return 0;
            }
        
        if( ! maxigin_stringsEqual(
                mx_translationKeys[ mx_buttonPhraseKeys[i] ],
                readName ) ) {

            mingin_log( "Found " );
            mingin_log( readName );
            mingin_log( " but expecting " );
            mingin_log( mx_translationKeys[ mx_buttonPhraseKeys[i] ] );
            
            
            maxigin_logInt( " when reading "
                            "mapping from persistent data store for button ",
                            i );

            mingin_endReadPersistData( store );
            return 0;
            }
        
        for( j = 0;
             j < MINGIN_MAX_BUTTON_MAPPING_ELEMENTS;
             j ++ ) {
            
            readInt  =  -1;
        
            if( ! mx_readIntTokenFromStore( store,
                                            &readInt ) ) {
            
                mingin_log( "Failed to read button mapping from "
                            "persistent data store\n" );
            
                mingin_endReadPersistData( store );
                return 0;
                }
        
            mapping[ j ] = readInt;

            if( readInt == MGN_MAP_END ) {
                break;
                }
            }


        mingin_registerButtonMapping( i,
                                      mapping );
        
        /* start reading next mapping */
        
        success = mx_readIntTokenFromStore( store,
                                            &i );
        }
    
    mingin_endReadPersistData( store );

    return 1;
    }



static void mx_saveButtonMapping( const char  *inStoreName ) {

    int  store  =  mingin_startWritePersistData( inStoreName );
    int  i;
    
    if( store == -1 ) {
        return;
        }

    for( i = 0;
         i < MINGIN_NUM_BUTTON_MAPPINGS;
         i ++ ) {

        if( mx_buttonPhraseKeys[i] != -1 ) {

            MinginButton *mapping = mingin_getButtonMapping( i );

            if( mapping != 0 ) {
                
                int    j;
        
                if( ! mx_writeIntTokenToStore( store,
                                               i ) ) {
                    mingin_log( "Failed to write button mapping to "
                                "persistent data store\n" );
            
                    mingin_endWritePersistData( store );
                    return;
                    }

                if( ! mx_writeStringTokenToPeristentData(
                        store,
                        mx_translationKeys[ mx_buttonPhraseKeys[i] ] ) ) {
                    
                    mingin_log( "Failed to write button mapping to "
                                "persistent data store\n" );
            
                    mingin_endWritePersistData( store );
                    return;
                    }

                for( j = 0;
                     j < MINGIN_MAX_BUTTON_MAPPING_ELEMENTS;
                     j ++ ) {

                    MinginButton  b  =  mapping[ j ];

                    if( ! mx_writeIntTokenToStore( store,
                                                   b ) ) {
                        mingin_log(
                            "Failed to write button mapping to "
                            "persistent data store\n" );
            
                        mingin_endWritePersistData( store );
                        return;
                        }

                    if( b == MGN_MAP_END ) {
                        int  numWritten =
                            mingin_writePersistData( store,
                                                     1,
                                                     (unsigned char *)"\n" );
                        if( numWritten != 1 ) {
                            mingin_log(
                                "Failed to write button mapping to "
                                "persistent data store\n" );
            
                            mingin_endWritePersistData( store );
                            return;
                            }
                
                        break;
                        }
                    }
                }
            }
        }
    
    mingin_endWritePersistData( store );
    }



/*
 * Implementation of random source based on Bob Jenkins smallprng:
 *
 * http://burtleburtle.net/bob/rand/smallprng.html
 *
 * The algorithm has been modified to account for varying sizes of long.
 *
 */


#define MX_MASK32( x )  ( (x) & 0xFFFFFFFFUL )

void maxigin_randSeed( MaxiginRand    *inRand,
                       unsigned long   inSeed ) {
    int  i;
    
    inRand->a = 0xF1EA5EEDUL;
    inRand->b = MX_MASK32( inSeed );
    inRand->c = inRand->b;
    inRand->d = inRand->b;
    
    for( i = 0;
         i < 20;
         i ++ ) {
        maxigin_rand32( inRand );
        }
    }



/* the results of MX_ROT are not necessarily 32-bits
   must mask after */
#define MX_ROT( x, k ) ( ( (x) << (k) )  |  ( (x) >> ( 32 - (k) ) ) )



unsigned long maxigin_rand32( MaxiginRand  *inRand ) {

    unsigned long  e;

    e         = MX_MASK32( inRand->a - MX_ROT( inRand->b, 27 ) );
    
    inRand->a = MX_MASK32( inRand->b ^ MX_ROT( inRand->c, 17 ) );
    inRand->b = MX_MASK32( inRand->c + inRand->d );
    inRand->c = MX_MASK32( inRand->d + e );
    inRand->d = MX_MASK32( e         + inRand->a );
    
    return inRand->d;
    }



/* So-called "Java" version of this algorithm, which
   saves one % operation during common cases, but can do more % operations
   during extreme cases where lots of rejections happen.  Lots of rejections
   are only expected for huge spans, and we don't usually call randRange
   with huge spans.  For small spans, we expect one % operation per call.

   The "normal" algorithm always does two % operations in every case, regardless
   of span size.

   This ends up being about 7% faster, but produces identical streams
   of integers compared to the "normal" algorithm.
 */
int maxigin_randRange( MaxiginRand  *inRand,
                       int           inStart,
                       int           inEnd ) {

    unsigned long  span;
    unsigned long  offset;
    unsigned long  pick;

    /* use rejection sampling */

    span = (unsigned long)inEnd - (unsigned long)inStart;

    if( span >= 0xFFFFFFFFUL ) {
        /* only possible if the entire 32-bit range is requested, which
           is not supported, since adding 1 below (to get full span) would
           overflow */
        
        maxigin_logInt2( "maxigin_randRange called with range that can "
                         "only be represented by a full 32 bits (or more): ",
                         inStart,
                         ", ",
                         inEnd,
                         "" );
        return 0;
        }
    
    span += 1UL;

    pick = maxigin_rand32( inRand );

    offset = pick % span;

    /* this rejection condition equivalent to:
       pick - offset  >  2^32 - span

       Doing it this way to avoid using a 33-bit constant */
    while( pick - offset
           >
           0xFFFFFFFFUL - span + 1 ) {
        
        pick = maxigin_rand32( inRand );
        
        offset = pick % span;
        }

    return inStart + (int)offset;
    }



void maxigin_shuffle( MaxiginRand  *inRand,
                      int           inNumElements,
                      int           inArray[] ) {
    int  i;

    for( i = inNumElements - 1;
         i > 0;
         i -- ) {
        
        int temp  =  inArray[i];
        int j     =  maxigin_randRange( inRand,
                                        0,
                                        i );
        inArray[i] = inArray[j];
        inArray[j] = temp;
        }
    }



int *maxigin_genShuffle( MaxiginRand  *inRand,
                         int           inMin,
                         int           inMax ) {

    enum{        arraySize                  =  256 };
    
    static  int  resultArray[ arraySize ];

    
    int  rangeSize  =  ( inMax - inMin ) + 1;
    int  i          =  0;
    int  r;
    
    if( rangeSize > arraySize ) {
        return 0;
        }

    for( r = inMin;
         r <= inMax;
         r ++ ) {

        resultArray[ i ] = r;

        i ++;
        }

    maxigin_shuffle( inRand,
                     rangeSize,
                     resultArray );

    return resultArray;
    }



MaxiginTimer maxigin_startTimer( void ) {

    MaxiginTimer  t;

    mingin_getRunningTime( &( t.sec ),
                           &( t.msec ) );

    return t;
    }



int maxigin_getElapsedMilliseconds( MaxiginTimer  inTimer ) {

    long  curSec;
    long  curMsec;
    
    mingin_getRunningTime( &curSec,
                           &curMsec );

    curSec  -= inTimer.sec;
    /* this can be negative */
    curMsec -= inTimer.msec;


    return (int)( curSec * 1000 + curMsec );
    }




    
static  const char  *mx_loopDataName  =  "maxigin_playbackLoopPoints.bin";
    


static void mx_updateLoopPoints( void ) {


    if( mx_loopPointHandles[0] == -1 ) {
        /* cleared loop points */
        mingin_deletePersistData( mx_loopDataName );
        
        return;
        }
    else {
        int  handle  =  mingin_startWritePersistData( mx_loopDataName );

        if( handle != -1 ) {

            int  i;

            for( i = 0;
                 i < 2;
                 i ++ ) {

                mx_writeIntToPeristentData( handle,
                                            mx_loopPointHandles[i] );
                mx_writeIntToPeristentData( handle,
                                            mx_loopPointSteps[i] );
                }
            mingin_endWritePersistData( handle );
            }
        }
    }



static void mx_loadLoopPoints( void ) {

    int   len;
    int   handle  =  mingin_startReadPersistData( mx_loopDataName,
                                                 &len );
    char  success  =  1;
    
    if( handle != -1 ) {

        int  i;

        for( i = 0;
             i < 2;
             i ++ ) {

            success  =  success & mx_readIntTokenFromBulkData(
                                  handle,
                                  &( mx_loopPointHandles[i] ) );
            
            success  =  success & mx_readIntTokenFromBulkData(
                                  handle,
                                  &( mx_loopPointSteps  [i] ) );
            
            }
        mingin_endReadPersistData( handle );
        }
    else {
        success = 0;
        }
    
    if( ! success ) {

        mx_loopPointHandles[0] = -1;
        mx_loopPointHandles[1] = -1;
        mx_loopPointSteps  [0] = -1;
        mx_loopPointSteps  [1] = -1;
        }
    }



#define MAXIGIN_MAX_NUM_LIVE_VALUES  6

static  int          mx_liveIndex       =  -1;
static  char         mx_isLive        [ MAXIGIN_MAX_NUM_LIVE_VALUES ]  =
                                          {  0,  0,  0,  0,  0,  0 };
static  int          mx_liveValueMap  [ MAXIGIN_MAX_NUM_LIVE_VALUES ];
static  const char  *mx_liveValueNames[ MAXIGIN_MAX_NUM_LIVE_VALUES ]  =
                                          { "", "", "", "", "", "" };
static  char         mx_liveButtonHeld  =  0;


int maxigin_liveValue( const char  *inValueName,
                       int          inDefaultValue ) {
    int   index  =  -1;
    char  empty  =   0;
    int   i;

    for( i = 0;
         i < MAXIGIN_MAX_NUM_LIVE_VALUES;
         i   ++ ) {
        if( mx_isLive[ i ]
            &&
            maxigin_stringsEqual( mx_liveValueNames[ i ],
                                  inValueName ) ) {
            index = i;
            empty = 0;
            break;
            }
        else if( index == -1
                 &&
                 ! mx_isLive[ i ] ) {
            /* first empty live value */
            index = i;
            empty = 1;
            }
        }

    if( index == -1 ) {
        /* never found a match or an empty spot */
        return inDefaultValue;
        }

    if( empty ) {
        /* fill it */
        mx_liveValueNames[ index ] = inValueName;
        mx_isLive        [ index ] = 1;
        mx_liveValueMap  [ index ] = inDefaultValue;

        if( mx_liveIndex == -1 ) {
            mx_liveIndex = index;
            }
        return inDefaultValue;
        }
    else {
        /* already full, return current value */
        return mx_liveValueMap[ index ];
        }
    }



static void mx_liveValueStep( int  inUpActionHandle,
                              int  inDownActionHandle,
                              int  inNextActionHandle  ) {

    int  jump  =  1;

    if( mx_liveIndex == -1 ) {
        return;
        }
    
    if( mx_liveButtonHeld
        &&
        ! mingin_isButtonDown( inUpActionHandle )
        &&
        ! mingin_isButtonDown( inDownActionHandle )
        &&
        ! mingin_isButtonDown( inNextActionHandle ) ) {
        
        mx_liveButtonHeld = 0;
        }

    if( mx_liveButtonHeld ) {
        return;
        }

    if( mingin_isButtonDown( MAXIGIN_SHIFT ) ) {
        jump *= 5;
        }
    if( mingin_isButtonDown( MAXIGIN_CONTROL ) ) {
        jump *= 5;
        }

    if( mingin_isButtonDown( inUpActionHandle ) ) {
        mx_liveButtonHeld = 1;
        mx_liveValueMap[ mx_liveIndex ] += jump;
        }
    else if( mingin_isButtonDown( inDownActionHandle ) ) {
        mx_liveButtonHeld = 1;
        mx_liveValueMap[ mx_liveIndex ] -= jump;
        }
    else if( mingin_isButtonDown( inNextActionHandle ) ) {
        mx_liveButtonHeld = 1;

        mx_liveIndex ++;
        if( mx_liveIndex >= MAXIGIN_MAX_NUM_LIVE_VALUES ) {
            mx_liveIndex = 0;
            }
        while( ! mx_isLive[ mx_liveIndex ] ) {
            mx_liveIndex ++;
            if( mx_liveIndex >= MAXIGIN_MAX_NUM_LIVE_VALUES ) {
                mx_liveIndex = 0;
                }
            }
        }
    }



static void mx_liveValueDraw( int  inPosX,
                              int  inPosY ) {
    int  i;

    int  font  =  mx_getButtonHintFont();

    if( mx_liveIndex == -1 ) {
        return;
        }
    
    if( font == -1 ) {
        return;
        }

    

    for( i = 0;
         i < MAXIGIN_MAX_NUM_LIVE_VALUES;
         i   ++ ) {
        if( mx_isLive[ i ] ) {

            maxigin_drawResetColor();

            if( i == mx_liveIndex ) {
                maxigin_drawSetColor( 255,
                                      255,
                                      0,
                                      255 );
                }

            maxigin_drawText( font,
                              mx_liveValueNames[ i ],
                              inPosX - 10,
                              inPosY + 15 * i,
                              MAXIGIN_RIGHT );

            maxigin_drawText( font,
                              maxigin_intToString( mx_liveValueMap[ i ] ),
                              inPosX,
                              inPosY + 15 * i,
                              MAXIGIN_LEFT );
            }
        }
    }



/* end #ifdef MAXIGIN_IMPLEMENTATION */
#endif





/* end of #ifndef MAXIGIN_H_INCLUDED */
#endif
