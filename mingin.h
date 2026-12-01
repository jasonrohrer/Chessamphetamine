/*
  Mingin: a minimal single-header pure C89 single-player video game engine
          by Jason Rohrer
          
  This work is not copyrighted.  I place it into the public domain.

  
  ===================================================
  Table of Contents                    [jumpContents]
  ===================================================

  Jump to a section by searching for the corresponding [keyString]
  

  -- How to compile                    [jumpCompile]

  -- Static settings                   [jumpSettings]

  -- Why Mingin?                       [jumpWhy]

  -- How to make a Mingin game         [jumpGame]

  -- What Mingin provides              [jumpMingin]

  -- How to make a Mingin platform     [jumpPlatform]

  -- Mingin internal code              [jumpInternal]

  -- Mingin platform implementations   [jumpSystems]

     -- Linux implementation           [jumpLinux]

     -- Windows implementation         [jumpWindows]

     -- Dummy example implementation   [jumpExample]
*/



/*
  ==================================================
  How to compile                       [jumpCompile]
  ==================================================
  
  Include in your C code wherever like so:

      #include "mingin.h"

  Include exactly once, in one .c file, like so, to compile in the
  implementation:

      #define MINGIN_IMPLEMENTATION
      #include "mingin.h"

*/



#ifndef MINGIN_H_INCLUDED
#define MINGIN_H_INCLUDED



/*
  ===================================================
  Static settings                      [jumpSettings]
  ===================================================

  The following compile-time settings can be changed for each game that
  is built against Mingin.

  If these are defined in your C file before #include "mingin.h"
  your settings will be used instead.

  Each setting is tagged below with   [jumpSettings]
*/



/*
  On platforms with variable screen sizes, what is the maximum size supported?

  This is used to allocate static pixel buffers, so it affects the static
  memory footprint of the game.

  Note that on platforms that do not support variable screen sizes, this
  setting might not be used, and thus might not affect the static memory
  footprint.

  To set the max screen size to 1280x720, do this:

      #define  MINGIN_MAX_SCREEN_W  1280
      #define  MINGIN_MAX_SCREEN_H  720

  [jumpSettings]
*/
#ifndef  MINGIN_MAX_SCREEN_W
#define  MINGIN_MAX_SCREEN_W  1920
#endif

#ifndef  MINGIN_MAX_SCREEN_H
#define  MINGIN_MAX_SCREEN_H  1080
#endif





/*
  ==============================================
  Why Mingin?                          [jumpWhy]
  ==============================================
  
  Mingin is a single C89 include file that provides the platform-specific
  infrastructure necessary to make a single-player video game.  Mingin aims to
  outlive any specific OS, SDK, library, or hardware system.  A Mingin game
  should be compilable and runnable forever, since it should be easy to get
  Mingin running on any platform.
  
  Doom is widely celebrated for its portability.  Doom will compile and run
  on your toaster.  Mingin aims to make games just as portable, if not more
  portable, than Doom.

  In order to achieve maximum portability across past and future platforms
  that support compiling C89 code, we make no assumptions about the platforms
  themselves and what features they have, beyond providing a C89 compiler.

  For example:

  --This code makes no includes that are assumed to be available on every
    platform.  Any includes present are strictly platform-specific for
    accessing operating system resources and are surrounded
    by #ifdef's that will remove them from compilation on other platforms.
    None of the C Standard Library includes are used, not even the
    "freestanding" subset.  Mingin never calls malloc, free, fopen, printf,
    assert, etc.  If you want to use these in your game, you're free to do so,
    but Mingin doesn't force your game to depend on these.

  --This code makes no assumptions about any particular metaphors or program
    structures, and works just fine on platforms without "filesystems" or
    "heap allocation" or "threads"

  --This code makes no assumptions about availability of specialized hardware
    across platforms, so it works just fine on platforms without floating
    point units or clocks or persistent storage or 3D graphics cards.

  --This code makes no assumptions about entry points (like main) that must
    be present on every platform.  Platform-specific entry points are possible.

  --The code makes no assumptions about what platform features are present,
    and Mingin can be used to run games on platforms that can only provide a
    subset of the suggested infrastructure.  For example, some platforms might
    not have sound output, and other platforms might not have mouse input.


    

  Single-player video games need seven things to function, which they
  can't do on their own in pure C code without the help of the underlying
  platform, in order of importance:

  1.  A way to have regular time steps pass so that game logic can update.

  2.  A way to receive input from the user (mouse, keyboard, controller,
      buttons, joystick, knob, tilt-sensor, treadmill, etc.).
  
  3.  A way to draw pixels to a rectangular window or screen.
  
  4.  A way to play a stream of audio samples to some kind of audio output.
  
  5.  A way to read bulk data resources, like graphics and sounds, that
      aren't practical to compile into the program code itself.  For example,
      a game might stream music audio data that is too big to fit in RAM.
      
  6.  A way to read and write data that persists between runs of the game,
      for saved games, settings, caches, recordings, and so on.

  7.  A way to log messages for the purposes of troubleshooting.


  
  Note that a given platform might not provide all of these things for real,
  yet the game can still function on that platform.

  For example, a platform without speakers can run a silent version of the game,
  or a platform with no persistent data store can still run a memoryless
  version of the game that starts fresh each time it is launched, or a platform
  with no bulk data device at all might compile needed bulk data resources
  directly into the program code for access by the game---remember Resource
  Forks on ancient versions of Mac OS?

  As long as regular time steps pass, the game can still function in some
  capacity.
*/




/*
  ===============================================
  How to make a Mingin game            [jumpGame]
  ===============================================
  
  The game itself must implement these four functions:
  
      void minginGame_step( char  inFinalStep );
      
      
      void minginGame_getMinimumViableScreenSize( int  *outWide,
                                                  int  *outHigh );

                                                  
      void minginGame_getScreenPixels( int             inWide,
                                       int             inHigh,
                                       unsigned char  *inRGBBuffer );

                                       
      void minginGame_getAudioSamples( int             inNumSamples,
                                       int             inSamplesPerSecond,
                                       unsigned char  *inSampleBuffer );
  
  Each function is tagged below with   [jumpGameRequired]
  
  These are called by the engine, and the engine is in charge
  of doing any necessary color or sample format conversions with the
  data provided by the game.

  For example, this interface is in 24-bit color, so a platform that
  only supports 8-bit color must do the color conversion.  The game code
  itself can assume 24-bit color on every platform.

  Only minginGame_step is guaranteed to be called.

  The other three minginGame_ functions might not be called on every platform
  (for example, a headless test mode, or a platform without speakers).
  
  minginGame_step is guaranteed to be called at least once, before
  any other minginGame_ functions are called.
  
  The order and frequency of these function calls are not guaranteed.
  minginGame_getScreenPixels might be called after multiple calls to
  minginGame_step, or multiple times between each call to minginGame_step, etc.

  The only guarantee is that the first three functions will never be called
  concurrently.

  On some platforms where audio runs in a separate thread,
  minginGame_getAudioSamples might be called concurrently with the other
  minginGame functions.  Lock functions are provided to prevent getAudioSamples
  from being called at inconvenient times.
*/






/*
  Steps to the next time frame of the game.
  
  Note that this is the ONLY function of a game that a platform must
  actually call, so all game logic must be executed by this function.
  
  The game must not depend on being asked for screens of pixels
  or buffers of audio to advance things.

  The rate at which mingin_gameStep is called can be found by calling

      mingin_getStepsPerSecond()

  Note that there is no "init" function that the platform will call.

  A game that needs special init code can do that the first time its
  minginGame_step is called (and minginGame_step will be called at least
  once before the other minginGame_ functions are called).

  On platforms that can force the game to quit against its will,
  inFinalStep will be set to 1 on the final step call.

  Otherwise, a game is expected to do its own shutdown steps *before* calling
  mingin_quit().  minginGame_step will never be called after mingin_quit()
  has been called.

  ****
  This is the ONLY minginGame_function where you can call
  mingin-provided "mingin_" functions.
  ****
  
  Will be called at least once, and before any other minginGame_ calls.

  Parameters:
  
      inFinalStep   1 if this is the final step of the game before exit
                    0 otherwise
                    
  [jumpGameRequired]
*/
void minginGame_step( char  inFinalStep );



/*
  Gets this minimum screen size that would allow the game graphics
  to be legible.  For a pixel art game, this would be the minimum pixel
  resolution with no upscaling.  For a smoothly-scalable game, this
  might be the minimum resolution at which text/icons are legible.

  Platforms can assume that this value does not change over time, so this
  function should return the same static value every time it is called.

  Note that this minium screen size is not guaranteed by a given platform,
  and getScreenPixels may be called with smaller sizes.  However,
  the game doesn't need to produce legible output in those cases (it could
  downscale in a crude way, or crop its display, perhaps).

  On platforms that operate with a flexible window size, windows with
  interger multiples of this miniumum viable size might be used.

  ****
  Do not call mingin-provided "mingin_" functions from this function.
  ****
  
  Will not necessarily be called.

  If called, it will be called before any calls to minginGame_step,
  minginGame_getScreenPixels, or minginGame_getAudioSamples.

  Parameters:
 
      outWide   pointer to where minum viable width should be returned

      outHigh   pointer to where minum viable height should be returned
      
  [jumpGameRequired]
*/
void minginGame_getMinimumViableScreenSize( int  *outWide,
                                            int  *outHigh );



/*
  Get the next screen full of pixels
  Each R, G, and B color component is 8 bytes, interleaved in
  RGBRGBRGB... in row-major order, starting from the top left corner
  of the screen and going left-to-right and top-to-bottom.

  Note that inWide and inHigh may change from call to call and aren't
  necessarily fixed across the entire run of a game (for example,
  the game may be switched between windowed and fullscreen mode mid-run,
  and the platform may want to use a different window size after the switch).

  ****
  Do not call mingin-provided "mingin_" functions from this function.
  ****
  
  Will not necessarily be called.

  If called, it will be called after at least one call to minginGame_step().

  Parameters:

      inWide        width of the image to fill in pixels

      inHigh        height of the image to fill in pixels

      inRGBBuffer   buffer of (inWide * inHigh * 3) bytes to fill in
                    RGBRGB... row major order starting at the top left corner.
                    
  [jumpGameRequired]
*/
void minginGame_getScreenPixels( int             inWide,
                                 int             inHigh,
                                 unsigned char  *inRGBBuffer );



/*
  Get the next buffer full of audio samples.
  Samples are in Signed 16-bit little-endian, with Left and Right channels
  interleaved.

  inSampleBuffer will have inNumSampleFrames * 2 * 2 bytes.

  inNumSamples, inNumChannels, and inSamplesPerSecond may all change from
  call to call and aren't necessarily fixed across the entire run of the game.

  ****
  Do not call mingin-provided "mingin_" functions from this function.
  ****
  
  Will not necessarily be called.

  If called, it will be called after at least one call to minginGame_step().

  On some platforms, this may be called from another thread, which means it
  might be called DURING minginGame_step().  Use these functions to block
  the audio call from running when modifying parameters that modify audio
  generation behavior:

      mingin_lockAudio();
      
      mingin_unlockAudio();

  Parameters:
  
      inNumSampleFrames         number of sample frames to write to the buffer

      inSampleFramesPerSecond   number of sample frames per second (also known
                                as the sound sample rate)
                                
      inSampleBuffer            buffer of
                                (inNumSampleFrames * 2 * 2) bytes
                                to fill.  Each sample is in signed 16-bit
                                little-endian PCM.  Channels in each
                                frame are interleaved  LRLRLR...
      
  [jumpGameRequired]
*/
void minginGame_getAudioSamples( int             inNumSampleFrames,
                                 int             inSamplesPerSecond,
                                 unsigned char  *inSampleBuffer );



/*
  This is the end of the requirements for what a game must implement
  to run on Mingin.

  [jumpGameRequired]
*/






/*
  =================================================
  What Mingin provides                 [jumpMingin]
  =================================================
  
  Mingin provides these functions, which the game can call from inside
  its minginGame_step function.

  ****
  If you call these functions from outside of your minginGame_step function,
  platforms are permitted to ignore the function calls, and return unexpected
  (though safe) results.  Platforms are also permitted to write error messages
  to the log in this case.
  ****

  Each function is tagged with   [jumpMinginProvides]

  All of these functions are available on all platforms, though some of them
  might not do anything real on certain platforms.  For maximum portability,
  the game should boldly march on regardless of what these functions do.
*/



/*
  What's the step rate, in steps per second, that the platform
  is running the game at?

  Every platform will return a positive value here, even if it's not accurate.

  This value may change over time as the platform adjusts the game step time
  for any variety of reasons.

  Returns:

      the number of steps per second
      
  [jumpMinginProvides]
*/
int mingin_getStepsPerSecond( void );



/*
  How many milliseconds are left in the current step?

  Returns:

      the number of milliseconds left

          or

      -1  on platforms where this measurement is not supported.
            
  [jumpMinginProvides]
*/
int mingin_getMillisecondsLeftInStep( void );



/*
  How many seconds and milliseconds has the program been running?

  Values might be set to -1 on platforms that don't have clocks.

  Parameters:
  
      outSeconds         pointer to where the elapsed seconds should be returned

      outMilliseconds    pointer to where the elapsed milliseconds should be
                         returned
            
  [jumpMinginProvides]                         
*/
void mingin_getRunningTime( long  *outSeconds,
                            long  *outMilliseconds );



/*
  How many milliseconds total has the program been running?

  Value might be set to -1 on platforms that don't have clocks.

  NOTE:

  This value caps-out at  2,147,483,647 ms, beyond which it returns
  that fixed value forever.  This is approximately 24 days.

  Returns:

      the elapsed milliseconds
            
  [jumpMinginProvides]                         
*/
long mingin_getRunningTimeMilliseconds( void );




/*
  Gets a seed value from an entropy source.

  A static value might be returned on some platforms.

  Returns:

      a seed value.
            
  [jumpMinginProvides]                         
*/
unsigned long mingin_getEntropySeed( void );



/*
  Prevents minginGame_getAudioSamples() from being called until
  mingin_unlockAudio() is called.

  [jumpMinginProvides]
*/
void mingin_lockAudio( void );



/*
  Allows minginGame_getAudioSamples() to be called after
  mingin_lockAudio() was called previously.

  [jumpMinginProvides]
*/
void mingin_unlockAudio( void );



/*
  Checks whether sound is active and playing on this platform.

  Returns:

      1  if sound playing

      0  if sound not playing

  [jumpMinginProvides]
*/
char mingin_isSoundPlaying( void );



/*
  Used to end button mapping arrays in calls to:
     mingin_registerButtonMapping
       (see below)

  [jumpMinginProvides]
*/  
#define  MGN_MAP_END  -1



/*
  This enum lists all the buttons and keys that can possibly be checked
  on some potential platforms.

  These values are used in calls:
  
     mingin_registerButtonMapping
         and
     mingin_getLastButtonPressed
         (see below)

  For a game to function on as many platforms as possible in an intelligent way,
  the game should cast a wide net for each call to mingin_registerButtonMapping
  below.  Platforms will auto-map their actual controls to the symbols
  in this enum, but they won't automatically cross-map.

  For example, a platform with a weird "star button" might map that to
  MGN_BUTTON_SQUARE, but a Playstation won't auto map MGN_BUTTON_SQUARE to
  MGN_BUTTON_A.  If a game wants a particular control to be triggered by *both*
  "square" on Playstation and "A" on XBox, it needs to say so.

  Games can map MGN_ANY_KEY_OR_BUTTON if they are interested in asking about
  any button at all, like for one-button games, or for advancing through
  opening title screens.
  
  Note that not all keys are pressable, even on platforms with keyboards
  that show those symbols.
  
  For example, on US keyboards, it's impossible to hit the % key, since
  that's just the 5 key while SHIFT is held down.
  
  Platforms are generally expected to report only raw button presses and
  will not automatically map multi-key combos like SHIFT-5 to %

  [jumpMinginProvides]
*/
typedef enum MinginButton {
    MGN_BUTTON_MAP_END = MGN_MAP_END,
    MGN_BUTTON_NONE    = 0,
    MGN_ANY_KEY_OR_BUTTON,   /* maps to any and every key or button pressed */
    MGN_ANY_KEY,             /* maps to any keyboard key pressed */
    MGN_KEY_BACKSPACE,
    MGN_KEY_TAB,
    MGN_KEY_RETURN,
    MGN_KEY_ESCAPE,
    MGN_KEY_DELETE,
    MGN_KEY_HOME,
    MGN_KEY_LEFT,
    MGN_KEY_UP,
    MGN_KEY_RIGHT,
    MGN_KEY_DOWN,
    MGN_KEY_PAGE_UP,
    MGN_KEY_PAGE_DOWN,
    MGN_KEY_END,
    MGN_KEY_NUM_LOCK,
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
    MGN_KEY_F13,
    MGN_KEY_F14,
    MGN_KEY_F15,
    MGN_KEY_F16,
    MGN_KEY_F17,
    MGN_KEY_F18,
    MGN_KEY_F19,
    MGN_KEY_F20,
    MGN_KEY_F21,
    MGN_KEY_F22,
    MGN_KEY_F23,
    MGN_KEY_F24,
    MGN_KEY_F25,
    MGN_KEY_F26,
    MGN_KEY_F27,
    MGN_KEY_F28,
    MGN_KEY_F29,
    MGN_KEY_F30,
    MGN_KEY_F31,
    MGN_KEY_F32,
    MGN_KEY_F33,
    MGN_KEY_F34,
    MGN_KEY_F35,
    MGN_KEY_SHIFT_L,
    MGN_KEY_SHIFT_R,
    MGN_KEY_CONTROL_L,
    MGN_KEY_CONTROL_R,
    MGN_KEY_CAPS_LOCK,
    MGN_KEY_META_L,
    MGN_KEY_META_R,
    MGN_KEY_ALT_L,
    MGN_KEY_ALT_R,
    MGN_KEY_SUPER_L,
    MGN_KEY_SUPER_R,
    MGN_KEY_SPACE,
    MGN_KEY_EXCLAMATION,
    MGN_KEY_DOUBLE_QUOTE,
    MGN_KEY_NUMBER_SIGN,
    MGN_KEY_DOLLAR,
    MGN_KEY_PERCENT,
    MGN_KEY_AMPERSAND,
    MGN_KEY_APOSTROPHE,
    MGN_KEY_PAREN_L,
    MGN_KEY_PAREN_R,
    MGN_KEY_ASTERISK,
    MGN_KEY_PLUS,
    MGN_KEY_COMMA,
    MGN_KEY_MINUS,
    MGN_KEY_PERIOD,
    MGN_KEY_SLASH,
    MGN_KEY_0,
    MGN_KEY_1,
    MGN_KEY_2,
    MGN_KEY_3,
    MGN_KEY_4,
    MGN_KEY_5,
    MGN_KEY_6,
    MGN_KEY_7,
    MGN_KEY_8,
    MGN_KEY_9,
    MGN_KEY_COLON,
    MGN_KEY_SEMICOLON,
    MGN_KEY_LESS,
    MGN_KEY_EQUAL,
    MGN_KEY_GREATER,
    MGN_KEY_QUESTION,
    MGN_KEY_AT_SIGN,
    MGN_KEY_BRACKET_L,
    MGN_KEY_BACKSLASH,
    MGN_KEY_BRACKET_R,
    MGN_KEY_CIRCUMFLEX,
    MGN_KEY_UNDERSCORE,
    MGN_KEY_BACK_TICK,
    MGN_KEY_A,
    MGN_KEY_B,
    MGN_KEY_C,
    MGN_KEY_D,
    MGN_KEY_E,
    MGN_KEY_F,
    MGN_KEY_G,
    MGN_KEY_H,
    MGN_KEY_I,
    MGN_KEY_J,
    MGN_KEY_K,
    MGN_KEY_L,
    MGN_KEY_M,
    MGN_KEY_N,
    MGN_KEY_O,
    MGN_KEY_P,
    MGN_KEY_Q,
    MGN_KEY_R,
    MGN_KEY_S,
    MGN_KEY_T,
    MGN_KEY_U,
    MGN_KEY_V,
    MGN_KEY_W,
    MGN_KEY_X,
    MGN_KEY_Y,
    MGN_KEY_Z,
    MGN_KEY_BRACE_L,
    MGN_KEY_VERTICAL_BAR,
    MGN_KEY_BRACE_R,
    MGN_KEY_TILDE,
    
    MGN_BUTTON_PS_X,
    MGN_BUTTON_PS_CIRCLE,
    MGN_BUTTON_PS_TRIANGLE,
    MGN_BUTTON_PS_SQUARE,
    MGN_BUTTON_L1,
    MGN_BUTTON_R1,
    MGN_BUTTON_L2,
    MGN_BUTTON_R2,
    MGN_BUTTON_PS_SHARE,
    MGN_BUTTON_PS_OPTIONS,
    MGN_BUTTON_PS_PS,
    MGN_BUTTON_STICK_LEFT_PRESS,
    MGN_BUTTON_STICK_RIGHT_PRESS,

    MGN_BUTTON_DPAD_LEFT,
    MGN_BUTTON_DPAD_RIGHT,
    MGN_BUTTON_DPAD_UP,
    MGN_BUTTON_DPAD_DOWN,
    
    MGN_BUTTON_XBOX_A,
    MGN_BUTTON_XBOX_B,
    MGN_BUTTON_XBOX_X,
    MGN_BUTTON_XBOX_Y,
    MGN_BUTTON_XBOX_BACK,
    MGN_BUTTON_XBOX_START,
    MGN_BUTTON_XBOX_GUIDE,

    /* on Steam Deck, the XB360 Back and Start buttons are View and Menu */
    MGN_BUTTON_STEAM_VIEW,
    MGN_BUTTON_STEAM_MENU,
    
    MGN_BUTTON_MOUSE_LEFT,
    MGN_BUTTON_MOUSE_MIDDLE,
    MGN_BUTTON_MOUSE_RIGHT,
    MGN_DUMMY_LAST_BUTTON
    } MinginButton;



#define  MGN_NUM_BUTTONS          MGN_DUMMY_LAST_BUTTON

#define  MGN_FIRST_KEYBOARD_KEY   MGN_KEY_BACKSPACE
#define  MGN_LAST_KEYBOARD_KEY    MGN_KEY_TILDE

#define  MGN_FIRST_MOUSE_BUTTON   MGN_BUTTON_MOUSE_LEFT
#define  MGN_LAST_MOUSE_BUTTON    MGN_BUTTON_MOUSE_RIGHT


#define  MGN_FIRST_PRINTABLE_KEY  MGN_KEY_EXCLAMATION
#define  MGN_LAST_PRINTABLE_KEY   MGN_KEY_TILDE

#define MINGIN_NUM_BUTTON_MAPPINGS          256
#define MINGIN_MAX_BUTTON_MAPPING_ELEMENTS   32



/*
  Registers a set of button types that should get mapped to one button
  handle that the game can check for press/release status with
  mingin_isButtonDown().

  The idea here is that the game can define action constants as-needed, like
  JUMP, and then map them to expected inputs on various platforms,
  like { MGN_KEY_SPACE, MGN_BUTTON_SQUARE, MGN_BUTTON_A, MGN_MAP_END }.

  So this would set up the int constant JUMP on keyboards and two different
  types of controllers.

  The game can also use this to map mutiple controls on the same platform
  to the same action constant.  For example, if FIRE can be triggered
  by both left mouse button and the X keyboard key with
  { MGN_BUTTON_MOUSE_LEFT, MGN_KEY_X, MGN_MAP_END }

  The above examples could be accomplished with the following code:

      const int JUMP = 1;
      const int FIRE = 2;
  
      const MinginButton jumpMapping[] = { MGN_KEY_SPACE,
                                           MGN_BUTTON_SQUARE,
                                           MGN_BUTTON_A,
                                           MGN_MAP_END };
                                
      const MinginButton fireMapping[] = { MGN_BUTTON_MOUSE_LEFT,
                                           MGN_KEY_X,
                                           MGN_MAP_END };
                            
      mingin_registerButtonMapping( JUMP,
                                    jumpMapping );
                                    
      mingin_registerButtonMapping( FIRE,
                                    fireMapping );

  In for more complex control schemes, an enum can be used, like so:
  
      enum UserAction {
          QUIT,
          JUMP,
          FIRE,
          ROLL,
          BOMB,
          FULLSCREEN_TOGGLE };
  
  inButtonHandle can be in the range 0..255, which means 256 distinct
  user actions can be mapped to buttons.

  However, these can be remapped as many times as needed, allowing for
  modal changes to controls, giving way more than 256 user actions if needed.

  inMapping can contain at most 32 elements, including the final MGN_MAP_END

  If there are more than 31 non-END elements in a mapping, the extra ones
  will be ignored.
  
  Parameters:

      inButtonHandle   the game-defined button action to map

      inMapping        an array of MinginButton values, ending with MGN_MAP_END,
                       that should trigger this game-defined action
                       
  Returns:

      1   on success
      
      0   on failure (if inButtonHandle is out of the supported range)

  [jumpMinginProvides]
*/
char mingin_registerButtonMapping( int                 inButtonHandle,
                                   const MinginButton  inMapping[] );



/*
  Gets button mapping.
  
  Parameters:

      inButtonHandle   the game-defined button action to get

      inMapping        an array of MinginButton values, ending with MGN_MAP_END,
                       that should trigger this game-defined action
                       
  Returns:

      an array of MinginButton values, ending with MGN_MAP_END,
      that trigger this game-defined action
      
      0   on failure (if inButtonHandle is out of the supported range)

  [jumpMinginProvides]
*/
MinginButton *mingin_getButtonMapping( int  inButtonHandle );



/*
  Check whether a previously-mapped button handle is currently held down.

  Continuing the above examples with JUMP and FIRE, we might check these
  in our minginGame_step() function with the following code:

      if( mingin_isButtonDown( JUMP ) ) {
          ... do jump logic ...
          }
      else if( mingin_isButtonDown( FIRE ) ) {
          ... do fire logic ...
          }

  Parameters:

      inButtonHandle   the game-defined button action to check

  Returns:

      1   if pressed

      0   if not pressed.

  [jumpMinginProvides]
*/
char mingin_isButtonDown( int  inButtonHandle );



/*
  Reports the primary button for triggering a previously registered button
  handle on this platform.

  A game might map JUMP to SPACE on a keyboard, TRIANGLE on a PS4, and
  the Y button on an XBox.  This function would report which of these is
  actually available on the current platform, and if multiple are available
  (like a Linux machine with a keyboard AND a PS4 controller plugged in),
  which on is preferred.

  The results of this function can be used to display on-screen control hints
  that vary by platform, and also for control remapping screens.

  Parameters:

      inButtonHandle   the game-defined button action to check

  Returns:

      the primary assigned button   if one is available

      MGN_BUTTON_NONE               if none of the assigned buttons are
                                    available on this platform.
                        
  [jumpMinginProvides]
*/
MinginButton mingin_getPlatformPrimaryButton( int  inButtonHandle );



/*
  Gets the last button pressed before this function was called, and clears
  the memory of the last button pressed.

  This is useful for games that have control settings panels and want to let
  the user "live poke" a key or button to change an assigned button.

  In that case, this function would normally be called once to clear the memory
  (which would return whatever button was pressed last, like the mouse
  button for clicking the setting),
  and then repeatedly every minginGame_step until a value is returned.

  Returns:

      the last button pressed   since the memory has been cleared

      MGN_BUTTON_NONE           if no button has been pressed since the last
                                time the memory was cleared

  [jumpMinginProvides]
*/
MinginButton mingin_getLastButtonPressed( void );



/*
  Gets the current on-screen pointer location, if any.
  
  Pointer location spans the game screen, with (0,0) at the top left corner
  of the screen, and (outMaxX,outMaxY) at the bottom right corner of the screen.

  Parameters:

      outX      pointer to where the x location should be returned

      outY      pointer to where the y location should be returned

      outMaxX   pointer to where the max x range value should be returned

      outMaxY   pointer to where the max y range value should be returned

  Returns:

      1   if pointer location is available

      0   if not

  [jumpMinginProvides]
*/
char mingin_getPointerLocation( int  *outX,
                                int  *outY,
                                int  *outMaxX,
                                int  *outMaxY );



/*
  This enum lists all the joystick axes that can possibly be checked
  on some potential platforms.

  These values are used in call:
     mingin_registerStickAxis
       (see below)

  [jumpMinginProvides]
*/
typedef enum MinginStick {
    MGN_STICK_MAP_END = MGN_MAP_END,
    MGN_STICK_NONE    = 0,
    MGN_STICK_LEFT_X,
    MGN_STICK_LEFT_Y,
    MGN_STICK_RIGHT_X,
    MGN_STICK_RIGHT_Y,
    MGN_STICK_LEFT_TRIGGER,
    MGN_STICK_RIGHT_TRIGGER,
    MGN_STICK_DPAD_X,
    MGN_STICK_DPAD_Y,
    MGN_DUMMY_LAST_STICK
    } MinginStick;

#define MGN_NUM_STICKS  MGN_DUMMY_LAST_STICK

#define MINGIN_NUM_STICK_MAPPINGS           256
#define MINGIN_MAX_STICK_MAPPING_ELEMENTS    32



/*
  Similar to registering a button mapping, game can define constants as-needed
  to refer to the stick axes that it is interested in.  For example,
  it might define AIM_UP and then map it to
  { MGN_LEFT_STICK_Y, MGN_RIGHT_STICK_Y, MGN_MAP_END }

  The above examples could be accomplished with the following code:

      const int AIM_UP = 1;
  
      const MinginButton aimUpMapping[] = { MGN_LEFT_STICK_Y,
                                            MGN_RIGHT_STICK_Y,
                                            MGN_MAP_END };
                            
      mingin_registerStickAxis( AIM_UP,
                                aimUpMapping );

  inStickAxisHandle can be in the range 0..255, which means 256 distinct
  user actions can be mapped to sticks.

  However, these can be remapped as many times as needed, allowing for
  modal changes to controls, giving way more than 256 user actions if needed.

  inMapping can contain at most 32 elements, including the final MGN_MAP_END

  If there are more than 31 non-END elements in a mapping, the extra ones
  will be ignored.
  
  Parameters:

      inStickAxisHandle   the game-defined stick axis to map

      inMapping           an array of MinginStick values, ending with
                          MGN_MAP_END, that should map to the game-defined
                          stick axis.
                          
  Returns:

      1   on success
      
      0   on failure (if inStickAxisHandle is out of the supported range)
                       
  [jumpMinginProvides]
*/
char mingin_registerStickAxis( int                inStickAxisHandle,
                               const MinginStick  inMapping[] );



/*
  Checks the position of a previously-mapped joystick axis handle.

  The returned value in outPosition will be in the range
      [outLowerLimit, outUpperLimit]

  Note that if multiple mapped sticks are present on the active joystick
  (for example, AIM_UP is mapped to both MGN_STICK_LEFT_Y and MGN_STICK_RIGHT_Y,
  and both are present), the position of the stick with the largest current
  magnitude value is returned.  This allows the player to switch back and
  forth between the sticks to control aiming, for example.
  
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
                          
  [jumpMinginProvides]
*/
char mingin_getStickPosition( int   inStickAxisHandle,
                              int  *outPosition,
                              int  *outLowerLimit,
                              int  *outUpperLimit );



/*
  Checks if any gamepad has ever been manipulated by player during this run.
  Only button presses or more extreme stick movements count
  (since there might be some stick noise from
   an idle gamepad sitting on the user's desk).
  
  Returns:

      1   if any gamepad has been touched

      0   if no gamepad has been touched

  [jumpMinginProvides]
*/
char mingin_hasAnyGamepadBeenTouched( void );



/*
  Resets the status tracked by mingin_hasAnyGamepadBeenTouched, causing it
  not to return 1 until gamepad touched again.

  [jumpMinginProvides]
*/
void mingin_clearGamepadTouchedStatus( void );



/*
  Toggle between fullscreen and windowed mode on platforms that support
  this.

  Note that some platforms might recall the last setting on future startups.

  Note that you can check if toggling is supported before toggling
  by calling:

      mingin_toggleFullscreen( mingin_isFullscreen() )

  Parameters:

      inFullscreen   1 to switch to full screen, 0 to switch to windowed mode

  Returns:

      1   if toggling supported

      0   if toggling not supported

  [jumpMinginProvides]
*/
char mingin_toggleFullscreen( char  inFullscreen );



/*
  Checks current fullscreen status.
  
  Returns:

      1   if fullscreen

      0   if windowed

  [jumpMinginProvides]
*/
char mingin_isFullscreen( void );



/*
  Writes a string to the log.

  Parameters:

      inString   the \0-terminated string to write to the log

  [jumpMinginProvides]
*/
void mingin_log( const char  *inString );



/*
  Exits the game program.

  Guarantees that no additional calls to minginGame_step or other minginGame_
  functions will be made.

  [jumpMinginProvides]
*/
void mingin_quit( void );



/*
  Opens a named persistent data store for writing.

  Call mingin_endWritePersistData to end writing.

  Parameters:

      inStoreName   the name of the store as a \0-terminated string.

  Returns:

      store handle   on success

      -1             on failure
  
  [jumpMinginProvides]
*/
int mingin_startWritePersistData( const char  *inStoreName );



/*
  Opens a named persistent data store for writing in append mode.
  
  Call mingin_endWritePersistData to end writing.

  Parameters:

      inStoreName   the name of the store as a \0-terminated string.

  Returns:

      store handle   on success

      -1             on failure
  
  [jumpMinginProvides]
*/
int mingin_startAppendPersistData( const char  *inStoreName );



/*
  Opens a named persistent data store for reading.

  Parameters:

      inStoreName     the name of the store as a \0-terminated string.

      outTotalBytes   pointer to where the number of bytes in the data
                      store should be returned
  Returns:

      store handle   on success

      -1             on failure
  
  [jumpMinginProvides]
*/
int mingin_startReadPersistData( const char  *inStoreName,
                                 int         *outTotalBytes );



/*
  Writes more data to an open persistent data store.

  Parameters:

      inStoreWriteHandle   handle of the store to write to

      inNumBytesToWrite    the number of bytes to write

      inByteBuffer         the buffer of bytes to write
      
  Returns:

      1   on success
      
      0   on failure
  
  [jumpMinginProvides]
*/
char mingin_writePersistData( int                   inStoreWriteHandle,
                              int                   inNumBytesToWrite,
                              const unsigned char  *inByteBuffer );



/*
  Reads more data from an open persistent data store.

  Parameters:

      inStoreReadHandle   handle of the store to read from

      inNumBytesToRead    the number of bytes to read

      inByteBuffer        the buffer where read bytes should be returned
      
  Returns:

      number of bytes read   on success

      -1                     on failure
      
      returns a non-negative number < inNumBytesToRead ONLY if we've reached
      the end of the data store and no more bytes can be read.
  
  [jumpMinginProvides]
*/
int mingin_readPersistData( int             inStoreReadHandle,
                            int             inNumBytesToRead,
                            unsigned char  *inByteBuffer );



/*
  Seeks to a byte position in a persistent data store that is being read.

  Parameters:

      inStoreReadHandle        handle of the read store to seek in

      inAbsoluteBytePosition   position relative to 0 at the start of the
                               data store.
  Returns:

      1   on success

      0   on failure
  
  [jumpMinginProvides]
*/
char mingin_seekPersistData( int  inStoreReadHandle,
                             int  inAbsoluteBytePosition );



/*
  Gets the current byte position in a data store that is being read.

  Parameters:

      inStoreReadHandle        handle of the read store to seek in

  Returns:

      position   relative to 0 at the start of the store

      -1         on failure
  
  [jumpMinginProvides]
*/
int mingin_getPersistDataPosition( int  inStoreReadHandle );



/*
  Ends writing persistent data store.
  
  Parameters:

      inStoreWriteHandle   handle of the write store to end writing
  
  [jumpMinginProvides]
*/
void mingin_endWritePersistData( int  inStoreWriteHandle );



/*
  Ends reading persistent data store.
   
  Parameters:

      inStoreReadHandle   handle of the read store to end reading 
  
  [jumpMinginProvides]
*/
void mingin_endReadPersistData( int  inStoreReadHandle );



/*
  Deletes a persistent data store by name, if it exists.

  Parameters:

      inStoreName   the name of the store to delete as a \0-terminated string.

  [jumpMinginProvides]
*/
void mingin_deletePersistData( const char  *inStoreName );



/*
  Renames a persistent data store, if it exists.

  Parameters:

      inStoreName      the name of the store to rename as a \0-terminated string.

      inStoreNewName   the new name for the store as a \0-terminated string.

  Returns:

      1   if renaming succeeded

      0   if renaming failed or renaming is not supported on the platform.
      
  [jumpMinginProvides]
*/
char mingin_renamePersistData( const char  *inStoreName,
                               const char  *inStoreNewName );



/*
  Opens a named bulk data resource for reading.

  
  Parameters:

      inBulkName      the name of the bulk resource as a \0-terminated string.

      outTotalBytes   pointer to where the number of bytes in the data
                      resource should be returned
  Returns:

      resource handle   on success

      -1                on failure
  
  [jumpMinginProvides]
*/
int mingin_startReadBulkData( const char  *inBulkName,
                              int         *outTotalBytes );



/*
  Sets up a buffer for pre-fetch bulk data reading on platforms that support
  it, which will make mingin_readBulkData calls less likely to block if the
  data resource is slow to access.  This call might not have any effect on some
  platforms (though other platforms may implement a background I/O thread, etc.)

  How this buffer is used internally depends on the platform.

  This is useful for mission-critical real-time data reads, like streaming music
  from a WAV file, where a blocking read could cause a problem (like a missed
  audio buffer being played by the sound system).

  Parameters:

      inBulkDataHandle    handle of the bulk data resource that will use
                          the buffer

      inBufferSize        the size of the buffer in bytes

      inBuffer            the buffer to use

  [jumpMinginProvides]
*/
void mingin_setBulkDataReadBuffer( int             inBulkDataHandle,
                                   int             inBufferSize,
                                   unsigned char  *inBuffer );


/*
  Reads more data from an open bulk data resource.

  Parameters:

      inBulkDataHandle    handle of the bulk data resource to read from

      inNumBytesToRead    the number of bytes to read

      inByteBuffer        the buffer where read bytes should be returned
      
  Returns:

      number of bytes read   on success

      -1                     on failure
      
      returns a non-negative number < inNumBytesToRead ONLY if we've reached
      the end of the bulk data resource and no more bytes can be read.
  
  [jumpMinginProvides]
*/
int mingin_readBulkData( int             inBulkDataHandle,
                         int             inNumBytesToRead,
                         unsigned char  *inByteBuffer );



/*
  Seeks to a byte position in a bulk data resource.
  
  Parameters:

      inBulkDataHandle         handle of the bulk data resource to seek in

      inAbsoluteBytePosition   position relative to 0 at the start of the
                               bulk data resource.
  Returns:

      1   on success
      
      0   on failure
  
  [jumpMinginProvides]
*/
char mingin_seekBulkData( int  inBulkDataHandle,
                          int  inAbsoluteBytePosition );



/*
  Gets the current byte position in a bulk data resource.

  Parameters:

      inBulkDataHandle   handle of the bulk resource to seek in

  Returns:

      position   relative to 0 at the start of the bulk data resource

      -1         on failure
  
  [jumpMinginProvides]
*/
int mingin_getBulkDataPosition( int  inBulkDataHandle );




/*
  Ends reading bulk data resource.
  
  Parameters:

      inBulkDataHandle   handle of the bulk data resource to end reading 
  
  [jumpMinginProvides]
*/
void mingin_endReadBulkData( int  inBulkDataHandle );



/*
  Gets whether a bulk data resource has changed since the last time
  mingin_startReadBulkData was called for that resource.

  Parameters:
  
      inBulkName   the name of the bulk resource as a \0-terminated string.

  Returns:

      1   if the resource has changed

      0   if not
          or
          if checking for changes is not supported on this platform
  
  [jumpMinginProvides]
*/
char mingin_getBulkDataChanged( const char  *inBulkName );



/*
  This is the end of Mingin functions that a game can call.

  [jumpMinginProvides]
*/








#endif



#ifdef  MINGIN_IMPLEMENTATION

#ifndef MINGIN_IMPLEMENTATION_INCLUDED
#define MINGIN_IMPLEMENTATION_INCLUDED




/*
  ===================================================
  How to make a Mingin platform        [jumpPlatform]
  ===================================================

  Porting Mingin to a new platform involves four aspects:

  1.  Providing a program entry point (main or whatever the platform needs).
      All platform-specific initialization can be done in this entry point,
      and the platform can also potentially use this to "run the show" in terms
      of calling the game's minginGame_step( 0 ) function in a loop
      along with the other various minginGame_ functions, etc., though some
      platforms may trigger minginGame_step on some kind of system interrupt
      callback or some other mechanism.

      
  2.  Initializing mingin itself at startup with a call to ONE function,

          minginInternal_init
  
      This is tagged below with       [jumpPlatformCalls]

      
  3.  Implementing TWO minginPlatform_ functions,

          minginPlatform_isButtonDown

          minginPlatform_getStickPosition
      
      These are tagged below with      [jumpPlatformRequired]

      
  4.  Implementing almost all of the mingin_ functions above
      (a few are implemented in a platform-independent way).

      Explanation tagged below with   [jumpPlatformRequired]

      
   = Design Notes =

   
   == Button handling and callbacks ==
   
   We don't ask for a callback from the platform when any button is pressed or
   released, to support platforms that don't have button events.  Instead,
   we specifically poll for the DOWN state of a given button of interest.
   
   This works on platforms that DO have button events (since they can
   track press/release events internally and report the DOWN state when polled),
   but it also works on platforms that only support button state polling.

   This also places the platform in charge of remembering the last button
   for calls to minginPlatform_getLastButtonPressed(), if the platform supports
   that, since Mingin is not going to poll for every possible button's DOWN
   state to track this itself.

   
   == Separation of persistent data and bulk data and logging ==

   There are separate functions that must be implemented for read-only bulk
   data (like graphics and sounds) and read/write persistent data (like saved
   games).  On many plaforms, these might be implemented internally with
   the same function for reading/writing files.

   However, separating them makes it possible to support platforms where
   they really are separate (like catridges that load graphics from a ROM
   area, and keep a small flash area for saved games).

   Keeping the logging separate also allows platforms that log remotely
   through a network or devkit cable.

*/



/*
  Platform must call this function once at startup.

  [jumpPlatformCalls]
*/
static void minginInternal_init( void );



/*
  Returns 1 if a given button currently held down on the platform, 0 if not.

  If inButton is MGN_ANY_KEY_OR_BUTTON, then this function should return 1
  if any button on the platform is currently held down, and 0 if no buttons
  are held down.

  Parameters:

      inButton   the platform button to check

  Returns:

      1   if pressed

      0   if not pressed.
  
  [jumpPlatformRequired]
*/
static char minginPlatform_isButtonDown( MinginButton  inButton );



/*
  Checks the position of a joystick axis.

  The returned value in outPosition will be in the range
      [outLowerLimit, outUpperLimit]

  Parameters:

      inStick         the stick to check   

      outPosition     pointer to where the stick position should be returned

      outLowerLimit   pointer to where the lower limit for that stick
                      should be returned

      outUpperLimit   pointer to where the upper limit for that stick
                      should be returned                    
  Returns:

      1   if stick is available on the active gamepad

      0   if not
                          
  [jumpMinginProvides]
*/
char minginPlatform_getStickPosition( MinginStick   inStick,
                                      int          *outPosition,
                                      int          *outLowerLimit,
                                      int          *outUpperLimit );



/*
  NOTE:

  Platform must implement all mingin_ functions above, except for these,
  which Mingin implements internally:

    mingin_registerButtonMapping

    mingin_getButtonMapping
    
    mingin_isButtonDown

    mingin_registerStickAxis
    
    mingin_getStickPosition
    
  [jumpPlatformRequired]
*/




/*
  This is the end of the requirements for what a platform must implement
  to run Mingin.

  [jumpPlatformRequired]
*/






/*
  ===================================================
  Mingin internal code                 [jumpInternal]
  ===================================================

  The following code is Minin's internal platform-independent implementation.

*/










static MinginButton minginButtonMappings
                        [ MINGIN_NUM_BUTTON_MAPPINGS         ]
                        [ MINGIN_MAX_BUTTON_MAPPING_ELEMENTS ];




static MinginStick minginStickMappings
                        [ MINGIN_NUM_STICK_MAPPINGS         ]
                        [ MINGIN_MAX_STICK_MAPPING_ELEMENTS ];



static void minginInternal_init( void ) {

    int i = 0;

    for( i = 0;
         i < MINGIN_NUM_BUTTON_MAPPINGS;
         i ++ ) {
        
        minginButtonMappings[ i ][ 0 ] = MGN_MAP_END;
        }

    for( i = 0;
         i < MINGIN_NUM_STICK_MAPPINGS;
         i ++ ) {
        
        minginStickMappings[ i ][ 0 ] = MGN_MAP_END;
        }
    
    }



char mingin_registerButtonMapping( int                 inButtonHandle,
                                   const MinginButton  inMapping[] ) {
    int i = 0;
    
    if( inButtonHandle < 0
        ||
        inButtonHandle >= MINGIN_NUM_BUTTON_MAPPINGS ) {
        
        return 0;
        }

    /* leave room at end of our internal mapping for MGN_MAP_END */
    while( i < MINGIN_MAX_BUTTON_MAPPING_ELEMENTS - 1
           &&
           inMapping[i] != MGN_MAP_END ) {

        if( inMapping[i] <= MGN_BUTTON_NONE
            ||
            inMapping[i] >= MGN_DUMMY_LAST_BUTTON ) {
            /* out of enum range
               end the mapping now */
            break;
            }
        minginButtonMappings[ inButtonHandle ][i] = inMapping[i];
        i++;
        }
    
    /* terminate */
    minginButtonMappings[ inButtonHandle ][i] = MGN_MAP_END;
    
    return 1;
    }



MinginButton *mingin_getButtonMapping( int  inButtonHandle ) {
    if( inButtonHandle < 0
        ||
        inButtonHandle >= MINGIN_NUM_BUTTON_MAPPINGS ) {
        
        return 0;
        }

    return minginButtonMappings[ inButtonHandle ];
    }



char mingin_isButtonDown( int  inButtonHandle ) {

    int i = 0;
    
    if( inButtonHandle < 0
        ||
        inButtonHandle >= MINGIN_NUM_BUTTON_MAPPINGS ) {
        
        return 0;
        }
    
    while( minginButtonMappings[ inButtonHandle ][i] != MGN_MAP_END ) {
        if( minginPlatform_isButtonDown(
                minginButtonMappings[ inButtonHandle ][i] ) ) {
            return 1;
            }
        i++;
        }
    
    /* got through all possible buttons in mapping, and none
       are considered pressed by the platform */
    return 0;
    }



char mingin_registerStickAxis( int                inStickAxisHandle,
                               const MinginStick  inMapping[] ) {
    int i = 0;
    
    if( inStickAxisHandle < 0
        ||
        inStickAxisHandle >= MINGIN_NUM_STICK_MAPPINGS ) {
        
        return 0;
        }

    /* leave room at end of our internal mapping for MGN_MAP_END */
    while( i < MINGIN_MAX_STICK_MAPPING_ELEMENTS - 1
           &&
           inMapping[i] != MGN_MAP_END ) {

        if( inMapping[i] <= MGN_STICK_NONE
            ||
            inMapping[i] >= MGN_DUMMY_LAST_STICK ) {
            /* out of enum range
               end the mapping now */
            break;
            }
        minginStickMappings[ inStickAxisHandle ][i] = inMapping[i];
        i++;
        }
    
    /* terminate */
    minginStickMappings[ inStickAxisHandle ][i] = MGN_MAP_END;
    
    return 1;
    }



static int  mn_abs( int inVal ) {
    if( inVal < 0 ) {
        inVal = - inVal;
        }
    return inVal;
    }



char mingin_getStickPosition( int   inStickAxisHandle,
                              int  *outPosition,
                              int  *outLowerLimit,
                              int  *outUpperLimit ) {

    int  i                =   0;
    int  maxPosMagnitude  =  -1;
    int  maxPosIndex      =  -1;
    
    if( inStickAxisHandle < 0
        ||
        inStickAxisHandle >= MINGIN_NUM_STICK_MAPPINGS ) {
        
        return 0;
        }

    /* find present mapped stick axis with largest magnitude position */
    while( minginStickMappings[ inStickAxisHandle ][i] != MGN_MAP_END ) {

        int   pos;
        int   lowerLimit;
        int   upperLimit;
        char  present;

        present = minginPlatform_getStickPosition(
                      minginStickMappings[ inStickAxisHandle ][ i ],
                      & pos,
                      & lowerLimit,
                      & upperLimit );

        if( present ) {
            int  absPos = mn_abs( pos );

            if( absPos > maxPosMagnitude ) {
                
                maxPosMagnitude = absPos;
                maxPosIndex     = i;
                }
            }
        i++;
        }

    if( maxPosIndex == -1 ) {
        return 0;
        }

    /* now that we've found the stick with the maximum magnitude,
       return its values */
    
    minginPlatform_getStickPosition(
        minginStickMappings[ inStickAxisHandle ][ maxPosIndex ],
        outPosition,
        outLowerLimit,
        outUpperLimit );
    
    return 1;
    }



long mingin_getRunningTimeMilliseconds( void ) {

    long  sec;
    long  msec;

    /* long can at least hold this value on every c89 platform */
    long  maxMSec  =  2147483647L;

    mingin_getRunningTime( &sec,
                           &msec );

    if( sec  < 0
        ||
        msec < 0 ) {
        return -1;
        }

    if( sec > ( maxMSec - msec ) / 1000 ) {
        return maxMSec;
        }

    return sec * 1000 + msec;
    }

    

/*
  Returns a static buffer that must be used before next call to mn_intToString
*/
static const char *mn_intToString( int  inInt ) {
    
    static  char           buffer[20];
            const char    *formatError  =  "[int_format_error]";
            unsigned int   c            =  0;         
            int            divisor      =  1000000000;  /* start w/ billions */
            int            qLowerLimit  =  1;           /* skip 0 digits until
                                                           our first non-zero
                                                           digit */
    if( inInt == 0 ) {
        return "0";
        }
    if( inInt < 0 ) {
        buffer[c] = '-';
        c++;
        inInt *= -1;

        if( inInt < 0 ) {
            /* still less than zero after mult by -1
               might be lowest-possible negative value, which can't
               itself be negated */
            return formatError;
            }  
        }
    while( divisor >= 1 ) {
        
        int q = inInt / divisor;
        
        if( q >= qLowerLimit ) {
            if( q > 9 ) {
                return formatError;
                }
            if( c >= sizeof( buffer ) - 1 ) {
                /* out of room? */
                return formatError;
                }
            buffer[c] = (char)( '0' + q );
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
    
    return buffer;  
    }



static int mn_stringLength( const char  *inString ) {
    
    int i = 0;
    
    while( inString[i] != '\0' ) {
        i++;
        }
    
    return i;
    }



static char mn_stringsEqual( const char  *inStringA,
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



/* 0 for no limit */
static char mn_stringsEqualLimit( const char  *inStringA,
                                  const char  *inStringB,
                                  int          inLimit ) {
    
    int i  =  0;

    if( inLimit <= 0 ) {
        return mn_stringsEqual( inStringA,
                                inStringB );
        }
    
    
    while( i < inLimit
           &&
           inStringA[i] == inStringB[i]
           &&
           inStringA[i] != '\0' ) {
        i++;
        }

    if( i == inLimit ) {
        /* hit limit without finding any mismatch */
        return 1;
        }
    
    if( inStringA[i] == inStringB[i] ) {
        /* didn't hit limit, but both terminated */
        return 1;
        }
    return 0;
    }



static char mn_stringStartsWith( const char  *inString,
                                 const char  *inPrefix ) {
    
    int i  =  0;
    
    while( inString[i] == inPrefix[i]
           &&
           inPrefix[i] != '\0' ) {
        i++;
        }

    if( inPrefix[i] == '\0' ) {
        /* reached end of prefix */
        return 1;
        }
    return 0;
    }



/* saves a 1 or 0 flag to persistent storage */
static void mn_saveFlagSetting( const char  *inFlagName,
                                char         inValue ) {

    int          handle  =  mingin_startWritePersistData( inFlagName );
    const char  *s;
    
    if( handle == -1 ) {
        return;
        }

    
    if( inValue ) {
        s = "1";
        }
    else {
        s = "0";
        }
    
    mingin_writePersistData( handle,
                             1,
                             (unsigned char*)s );

    mingin_endWritePersistData( handle );                        
    }



/* reads a 0 or 1 flag from peristent storage */
static char mn_getFlagSetting( const char  *inFlagName,
                               char         inDefault ) {

    int            numBytes;
    int            handle  =  mingin_startReadPersistData( inFlagName,
                                                           &numBytes );
    unsigned char  s[1];

    if( handle == -1 ) {
        return inDefault;
        }

    if( numBytes < 1 ) {
        mingin_endReadPersistData( handle );
        
        return inDefault;
        }

    numBytes = mingin_readPersistData( handle,
                                       1,
                                       s );

    mingin_endReadPersistData( handle ); 

    if( numBytes != 1 ) {
        return inDefault;
        }

    if( s[0] == '1' ) {
        return 1;
        }
    
    return 0;
    }



/* reads a string setting from peristent storage into a static buffer */
static const char *mn_getShortStringSetting( const char  *inFlagName,
                                             const char  * inDefault ) {

    enum{  bufferSize  =  128 };
    int    numBytes;
    int    numRead;
    int    handle;

    static  unsigned char  buffer[ bufferSize ];
    
    
    handle = mingin_startReadPersistData( inFlagName,
                                          &numBytes );

    if( handle == -1 ) {
        return inDefault;
        }

    if( numBytes < 1 ) {
        mingin_endReadPersistData( handle );
        
        return inDefault;
        }

    if( numBytes > bufferSize - 1 ) {
        numBytes = bufferSize - 1;
        }

    numRead = mingin_readPersistData( handle,
                                      numBytes,
                                      buffer );

    mingin_endReadPersistData( handle );

    if( numRead != numBytes ) {
        return inDefault;
        }

    buffer[ numRead ] = '\0';
    
    return (char *)buffer;
    }



static const char *mn_getWindowTitle( void ) {

    return mn_getShortStringSetting( "mingin_windowTitle.ini",
                                     "Game Window" );
    }





/*
  This is the end of Mingin's internal code.

  [jumpInternal]
*/




/*
  ==================================================
  Mingin platform implementations      [jumpSystems]
  ==================================================

  The following #ifdefs selectively compile platform-specific implmentation
  code.

*/




#ifdef __linux__


/*
  ================================================
  Linux implementation                 [jumpLinux]
  ================================================
  
  Linux platform with X11 windows
  Supports only 24-bit color
*/




#define  MINGIN_LINUX_MAX_WIN_W              MINGIN_MAX_SCREEN_W
#define  MINGIN_LINUX_MAX_WIN_H              MINGIN_MAX_SCREEN_H

/* this should be set to be larger than the total number of bulk resource
   files the game will read.  If this is too small, tracking of bulk resource
   changes may become less reliable
*/
#define  MINGIN_MAX_NUM_BULK_CHANGE_RECORDS   256


/* make inline keyword disappear in asoundlib header so it can compile
   in a C89 environment */
#ifndef  inline
#define  inline
#endif

/* asoundlib depends on timespec struct
   we need timespec for sleeping
   we also need clock_nanosleep */
#ifndef  _POSIX_C_SOURCE
#define  _POSIX_C_SOURCE  200112L
#endif

/* we also need syscall from unistd */
#ifndef _DEFAULT_SOURCE
#define _DEFAULT_SOURCE
#endif


/* for creating an audio thread */
#include <pthread.h>




/* for ALSA sound */
#include <alsa/asoundlib.h>


/* for creating an X11 window */
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/Xatom.h>
#include <X11/extensions/Xrandr.h>

/* for binding gl context to X11 window for fast display of game image */
#define GLX_GLXEXT_PROTOTYPES 1
#include <GL/glx.h>

#include <unistd.h>
#include <errno.h>
#include <sys/time.h>
#include <time.h>
#include <sys/syscall.h>


/* provide a prototype of rename here,
   which will be linked along with the other linux-specific stuff,
   but it's only defined in stdio.h, which is not included */
int  rename( const char  *oldpath,
             const char  *newpath );


#include <fcntl.h>
#include <sys/stat.h>
#include <sys/ioctl.h>
#include <sys/ioctl.h>
#include <linux/joystick.h>



/* game's expected buffer is RGB */
static unsigned char mn_gameScreenBuffer[ MINGIN_LINUX_MAX_WIN_W *
                                          MINGIN_LINUX_MAX_WIN_H * 3 ];

static  char            mn_shouldQuit           =  0;

/* these are w/h we are actually using, constrained by our static buffer
   size */
static  int             mn_windowW              =  0;
static  int             mn_windowH              =  0;

/* these are the true w/h we'd want to have if buffer size wasn't an issue */
static  int             mn_realWindowW          =  0;
static  int             mn_realWindowH          =  0;

/* these are only used if mn_realWindowW/H is too big for our buffer.
   These are used to scale and offset mouse coordinates */
static  int             mn_windowScaleFactor    =  1;
static  int             mn_windowOffsetX        =  0;
static  int             mn_windowOffsetY        =  0;


static  char            mn_areWeInStepFunction  =  0;
static  char            mn_xFullscreen          =  0;
static  int             mn_screenRefreshRate    =  0;
static  struct timeval  mn_lastRedrawTime;
static  struct timeval  mn_programStartTime;
static  const char     *mn_settingsDirName      =  "settings";
static  const char     *mn_bulkDataDirName      =  "data";
static  char            mn_steamDeck            =  0;

static  char            mn_actualFPSMeasured    =  0;
static  int             mn_measuredRefreshRate  =  0;


static void mn_getMonitorSize( Display  *inXDisplay,
                               int      *outW,
                               int      *outH ) {
    
    Window             win      =  DefaultRootWindow( inXDisplay );
    XWindowAttributes  winAttr;
    
    XGetWindowAttributes( inXDisplay, win, &winAttr );

    *outW = winAttr.width;
    *outH = winAttr.height;
    }



static char mn_isRunningOnSteamDeck( void );






int mingin_getStepsPerSecond( void ) {

    if( mn_actualFPSMeasured ) {
        if( mn_measuredRefreshRate > 0 ) {
            return mn_measuredRefreshRate;
            }
        else {
            return 1;
            }
        }

    if( mn_screenRefreshRate > 0 ) {
        return mn_screenRefreshRate;
        }
    else {
        return 1;
        }
    }



int mingin_getMillisecondsLeftInStep( void ) {

    static  struct timeval  currentTime;

    int  msPassed;
    int  msPerStep  =  1000 / mn_screenRefreshRate;
    
    gettimeofday( & currentTime,
                  NULL );

    msPassed =
        (int)(
            1000 * ( currentTime.tv_sec - mn_lastRedrawTime.tv_sec )
            +
            ( currentTime.tv_usec - mn_lastRedrawTime.tv_usec ) / 1000 );


    if( msPassed > msPerStep ) {
        return 0;
        }
    else {
        return msPerStep - msPassed;
        }
    }



void mingin_getRunningTime( long  *outSeconds,
                            long  *outMilliseconds ) {

    static  struct timeval  currentTime;

    gettimeofday( & currentTime,
                  NULL );

    *outSeconds = (long)( currentTime.tv_sec - mn_programStartTime.tv_sec );
    *outMilliseconds =
        (long)( ( currentTime.tv_usec - mn_programStartTime.tv_usec ) / 1000 );

    if( *outMilliseconds < 0 ) {
        
        *outMilliseconds += 1000;
        *outSeconds      -=    1;
        }
        
    }



unsigned long mingin_getEntropySeed( void ) {

    unsigned  long  v;
    long            result  = syscall( SYS_getrandom,
                                       &v,
                                       sizeof( v ),
                                       0 );
    if( result != sizeof( v ) ) {

        v = 0x9E3779B9UL;
        }
    
    return v;
    }



void mingin_quit( void ) {
    if( ! mn_areWeInStepFunction ) {
        mingin_log( "Error:  calling mingin_quit from "
                    "outside minginGame_step function\n" );
        return;
        }
    mn_shouldQuit = 1;
    }



static  const char  *fullscreenSetting  =  "mingin_fullscreen.ini";



char mingin_toggleFullscreen( char  inFullscreen ) {
    if( ! mn_areWeInStepFunction ) {
        mingin_log( "Error:  calling mingin_toggleFullscreen from "
                    "outside minginGame_step function\n" );
        return 1;
        }

    if( mn_steamDeck ) {
        /* don't allow fullscreen toggle on Steam Deck */
        return 0;
        }
    
    mn_xFullscreen = inFullscreen;

    mn_saveFlagSetting( fullscreenSetting,
                        inFullscreen );
    
    return 1;
    }



char mingin_isFullscreen( void ) {
    return mn_xFullscreen;
    }

    

/* memory for getLastButtonPressed call */
static  MinginButton  mn_lastButtonPressed  =  MGN_BUTTON_NONE;

/* status tracking pressed/released state */
static  char          mn_buttonDown[ MGN_NUM_BUTTONS ];

/* tracking whether button was pressed down since last call
   to minginGame_step
   If so, we should report button as down for at least one potential call
   to isButtonDown (during next minginGame_step call)
*/
static  char          mn_buttonWasDownSinceLastStep[ MGN_NUM_BUTTONS ];

/* maps each Mingin key to an X11 XK_ keysym */
static  KeySym        mn_buttonToXKeyMap[ MGN_NUM_BUTTONS ];




#define  MGN_FIRST_GAMEPAD   0

typedef enum MinginGamepad {
    MGN_NO_GAMEPAD          =  -1,
    MGN_PS_DUALSHOCK_4      =  MGN_FIRST_GAMEPAD,
    MGN_XBOX_360,
    MGN_NUM_GAMEPADS
    } MinginGamepad;


static  const char   *mn_gamepadIDStrings[ MGN_NUM_GAMEPADS ] = {
    "Sony Interactive Entertainment Wireless Controller",
    "Microsoft X-Box 360 pad"
    };


#define  MINGIN_MAX_NUM_GAMEPAD_BUTTONS  32

#define  MINGIN_MAX_NUM_GAMEPAD_STICKS   32


/*
  Maps /dev/input/js  button numbers (0, 1, 2, etc.) to MGN_BUTTON_ symbols
  for a specific gamepad.
   
  Any js buttons that are unmapped map to MGN_BUTTON_NONE.
  
  The list for a given gamepad is terminated and padded with MGN_MAP_END.
*/
static  MinginButton        mn_jsButtonToButtonMap
                                [ MGN_NUM_GAMEPADS ]
                                [ MINGIN_MAX_NUM_GAMEPAD_BUTTONS ];


/*
  Maps /dev/input/js  stick numbers (0, 1, 2, etc.) to MGN_BUTTON_ symbols
  becaus some "sticks", like D-pads, are actually behaving like binary buttons
  on certain gamepads.

  2 indices at end are 0 for negative direction and 1 for positive direction
  on the stick that maps to binary button presses

  Sticks that don't map to buttons map to MGN_BUTTON_NONE
   
  Each the list for each game pad is terminated and padded with
    { MGN_MAP_END, MGN_MAP_END }
*/
static  MinginButton        mn_jsStickToButtonMap
                                [ MGN_NUM_GAMEPADS ]
                                [ MINGIN_MAX_NUM_GAMEPAD_BUTTONS ]
                                [ 2 ];



/*
  Maps /dev/input/js  stick numbers (0, 1, 2, etc.) to MGN_BUTTON_ symbols
  becaus some "buttons", like triggers, are actually behaving like sticks only,
  and not sending button press/release events, on certain gamepads.

  Since these aren't binary on/off like D-pads, we need to set a threshold
  above which we want a press and below which we want a release
   
  Each list of buttons is padded with MGN_MAP_END
*/
static  MinginButton        mn_jsStickThresholdToButtonMap
                                [ MGN_NUM_GAMEPADS ]
                                [ MINGIN_MAX_NUM_GAMEPAD_BUTTONS ];

/*
  The threshold values for buttons mapped in mn_jsStickThresholdToButtonMap

  At or above this value, the button is pressed.
  
  Below this value, the button is released.
*/
static  int                 mn_jsStickThresholdToButtonThresholds
                                [ MGN_NUM_GAMEPADS ]
                                [ MINGIN_MAX_NUM_GAMEPAD_BUTTONS ];



/*
  Maps /dev/input/js  stick numbers (0, 1, 2, etc.) to MGN_STICK_ symbols
  for a specific gamepad.
   
  Each list of sticks is padded with MGN_MAP_END
*/
static  MinginStick         mn_jsStickToStickMap
                                [ MGN_NUM_GAMEPADS ]
                                [ MINGIN_MAX_NUM_GAMEPAD_STICKS ];



/*
  Which sticks are present on each gamepad.
*/
static  char                mn_stickPresent
                                [ MGN_NUM_GAMEPADS ]
                                [ MGN_NUM_STICKS ];

/*
  Tracks range of each stick for each gamepad.

  2 indices at end are 0 for lower limit and 1 for upper limit.

  If a gamepad doesn't have a stick, both values will be 0.
*/
static  int                 mn_stickRange
                                [ MGN_NUM_GAMEPADS ]
                                [ MGN_NUM_STICKS ]
                                [ 2 ];




static  MinginGamepad  mn_activeGamepad  =  MGN_NO_GAMEPAD;


/*
  Tracks each stick position for our active gamepad.

  If active gamepad doesn't have this stick, value will be 0.
*/
static  int                 mn_stickPosition
                                [ MGN_NUM_STICKS ];

/*
  Tracks min and max seen by each stick,
  for use in determining if a gamepad has been touched */
static  int                 mn_stickMinSeenPosition
                                [ MGN_NUM_STICKS ];
static  int                 mn_stickMaxSeenPosition
                                [ MGN_NUM_STICKS ];

/*
  Set the first time any gamepad event happens.
*/
static char  mn_gamepadTouched  =  0;



/*
  Looks through  /dev/input/js  devices for the first gamepad that matches
  one of our mn_gamepadIDStrings.

  Side Effects:

      mn_activeGamepad   set to an index in MinginGamepad if found
      
      mn_activeGamepad   set to MGN_NO_GAMEPAD of not found

  Returns:

      file descriptor   for open gamepad if found

      -1                if not found
*/
static int mn_openActiveGamepad( void );




static char minginPlatform_isButtonDown( MinginButton  inButton ) {
    
    if( inButton <= MGN_BUTTON_NONE
        ||
        inButton >= MGN_DUMMY_LAST_BUTTON ) {
        return 0;
        }
    
    if( mn_buttonDown[ inButton ]
        ||
        mn_buttonWasDownSinceLastStep[ inButton ] ) {
        
        return 1;
        }

    if( inButton == MGN_ANY_KEY_OR_BUTTON ) {
        /* loop through entire list and see if anything is currently down */

        int i;

        for( i = 0;
             i < MGN_NUM_BUTTONS;
             i ++ ) {
            
            if( mn_buttonDown[i]
                ||
                mn_buttonWasDownSinceLastStep[i] ) {
                
                return 1;
                }
            }
        }
    if( inButton == MGN_ANY_KEY ) {
        /* loop through entire list of keys
           and see if anything is currently down */

        int i;

        for( i = MGN_FIRST_KEYBOARD_KEY;
             i <= MGN_LAST_KEYBOARD_KEY;
             i ++ ) {
            
            if( mn_buttonDown[i]
                ||
                mn_buttonWasDownSinceLastStep[i] ) {
                
                return 1;
                }
            }
        }
    
    return 0;
    }



char minginPlatform_getStickPosition( MinginStick   inStick,
                                      int          *outPosition,
                                      int          *outLowerLimit,
                                      int          *outUpperLimit ) {

    if( mn_activeGamepad == MGN_NO_GAMEPAD ) {
        return 0;
        }

    if( ! mn_stickPresent[ mn_activeGamepad ][ inStick ] ) {
        return 0;
        }

    *outPosition    =  mn_stickPosition[ inStick ];

    *outLowerLimit  =  mn_stickRange[ mn_activeGamepad ][ inStick ][ 0 ];
    *outUpperLimit  =  mn_stickRange[ mn_activeGamepad ][ inStick ][ 1 ];

    return 1;
    }



static char mn_doesActiveGamepadHaveButton( MinginButton inButton ) {

    int i;
        
    if( mn_activeGamepad == MGN_NO_GAMEPAD ) {
        return 0;
        }

    i = 0;

    while( mn_jsButtonToButtonMap[ mn_activeGamepad ][ i ]
           !=
           MGN_MAP_END ) {

        if( mn_jsButtonToButtonMap[ mn_activeGamepad ][ i ] == inButton ) {
            return 1;
            }
        i ++;
        }
    
    i = 0;

    while( mn_jsStickToButtonMap[ mn_activeGamepad ][ i ][ 0 ]
           !=
           MGN_MAP_END ) {

        if( mn_jsStickToButtonMap[ mn_activeGamepad ][ i ][ 0 ] == inButton ) {
            return 1;
            }
        i ++;
        }

    i = 0;
    
    while( mn_jsStickToButtonMap[ mn_activeGamepad ][ i ][ 1 ]
           !=
           MGN_MAP_END ) {

        if( mn_jsStickToButtonMap[ mn_activeGamepad ][ i ][ 1 ] == inButton ) {
            return 1;
            }
        i ++;
        }

    i = 0;
    
    while( mn_jsStickThresholdToButtonMap[ mn_activeGamepad ][ i ]
           !=
           MGN_MAP_END ) {

        if( mn_jsStickThresholdToButtonMap[ mn_activeGamepad ][ i ]
            == inButton ) {
            
            return 1;
            }
        i ++;
        }
    
    return 0;
    }



MinginButton mingin_getPlatformPrimaryButton( int inButtonHandle ) {

    int i;

    if( inButtonHandle < 0
        ||
        inButtonHandle >= MINGIN_NUM_BUTTON_MAPPINGS ) {
        
        return MGN_BUTTON_NONE;
        }
    
    if( mn_activeGamepad != MGN_NO_GAMEPAD ) {
        /* gamepad active */

        i = 0;

        while( minginButtonMappings[ inButtonHandle ][ i ]
               !=
               MGN_MAP_END ) {
            
            MinginButton  b  =  minginButtonMappings[ inButtonHandle ][ i ];

            if( b > MGN_LAST_KEYBOARD_KEY
                &&
                b < MGN_FIRST_MOUSE_BUTTON ) {

                /* gamepad buttons are above keyboard and below
                   mouse in our button enum */
            
                if( mn_doesActiveGamepadHaveButton( b ) ) {
                    return b;
                    }
                }         
            i ++;
            }
        }

    /* didn't find a mapped gamepad button, or gamepad not active
       consider keyboard */

    /* but never keyboard on steamdeck */

    if( mn_steamDeck ) {
        return MGN_BUTTON_NONE;
        }

    i = 0;

    while( minginButtonMappings[ inButtonHandle ][ i ]
           !=
           MGN_MAP_END ) {
        
        MinginButton  b  =  minginButtonMappings[ inButtonHandle ][ i ];

        if( ( b >= MGN_FIRST_KEYBOARD_KEY
              &&
              b <= MGN_LAST_KEYBOARD_KEY )
            ||
            ( b >= MGN_FIRST_MOUSE_BUTTON
              &&
              b <= MGN_LAST_MOUSE_BUTTON ) ) {

            /* all keys are possible on Linux keyboard, along with
               all mouse buttons.

               return first mapped key or mouse button found */

            return b;
            }
        i++;
        }

    return MGN_BUTTON_NONE;
    }



char mingin_hasAnyGamepadBeenTouched( void ) {
    return mn_gamepadTouched;
    }



void mingin_clearGamepadTouchedStatus( void ) {

    int  i;

    for( i = 0;
         i < MGN_NUM_STICKS;
         i   ++ ) {

        mn_stickMinSeenPosition[ i ] = 0;
        mn_stickMaxSeenPosition[ i ] = 0;
        }
     
    mn_gamepadTouched = 0;
    }



static MinginButton mn_mapXKeyToButton( KeySym  inXKey ) {

    int i;

    for( i = 0;
         i < MGN_NUM_BUTTONS;
         i ++ ) {
        
        if( mn_buttonToXKeyMap[ i ] == inXKey ) {
            return i;
            }
        }
    
    return MGN_BUTTON_NONE;
    }



static MinginButton mn_mapXButtonToButton( unsigned int inButton ) {

    switch( inButton ) {
        case 1:
            return MGN_BUTTON_MOUSE_LEFT;
            break;
        case 2:
            return MGN_BUTTON_MOUSE_MIDDLE;
            break;
        case 3:
            return MGN_BUTTON_MOUSE_RIGHT;
            break;  
        }

    return MGN_BUTTON_NONE;
    }



/*
  Maps button index read from a /dev/input/js event to a MinginButton,
  based on the current active gamepad.

  Returns MGN_BUTTON_NONE on failure.
*/
static MinginButton mn_mapJSButtonToButton( int inJSButton ) {
    
    MinginButton  b;

    if( inJSButton >= MINGIN_MAX_NUM_GAMEPAD_BUTTONS ) {
        return MGN_BUTTON_NONE;
        }
    
    if( mn_activeGamepad == MGN_NO_GAMEPAD ) {
        return MGN_BUTTON_NONE;
        }

    b = mn_jsButtonToButtonMap[ mn_activeGamepad ][ inJSButton ];

    if( b == MGN_MAP_END ) {
        return MGN_BUTTON_NONE;
        }

    return b;
    }



/*
  Maps stick index and position read from a /dev/input/js event to a
  MinginButton, based on the current active gamepad.

  (Some "sticks" are actually binary on/off buttons, like the d-pad)

  Returns MGN_BUTTON_NONE on failure.
*/
static MinginButton mn_mapJSStickToButton( int  inJSStick,
                                           int  inStickPosition ) {
    
    MinginButton  b;
    int           posIndex;
    
    if( inJSStick >= MINGIN_MAX_NUM_GAMEPAD_STICKS
        ||
        inJSStick < 0  ) {
        
        return MGN_BUTTON_NONE;
        }

    
    if( mn_activeGamepad == MGN_NO_GAMEPAD ) {
        return MGN_BUTTON_NONE;
        }

    if( inStickPosition < 0 ) {
        posIndex = 0;
        }
    else {
        posIndex = 1;
        }
    
    b = mn_jsStickToButtonMap[ mn_activeGamepad ][ inJSStick ][ posIndex ];

    if( b == MGN_MAP_END ) {
        return MGN_BUTTON_NONE;
        }

    return b;
    }



/*
  Maps stick index and position read from a /dev/input/js event to a
  MinginButton, based on the current active gamepad.

  (Some "sticks" are actually thresholded on/off buttons, like the LT/RT
   triggers on an XBox360 controller)

  Parameters:

     inJSStick         the stick index read from the /dev/input/js device.

     inStickPosition   the position reported by the /dev/input/js device.

     outPressed        pointer to where pressed state should be returned
                       Set to 1 if pressed
                       set to 0 if not pressed
                       
  Returns:

      The button        if mapped 
     
      MGN_BUTTON_NONE   if not mapped
*/
static MinginButton mn_mapJSStickThresholdToButton( int    inJSStick,
                                                    int    inStickPosition,
                                                    char  *outPressed ) {
    MinginButton  b;
    
    if( inJSStick >= MINGIN_MAX_NUM_GAMEPAD_STICKS
        ||
        inJSStick < 0  ) {
        
        return MGN_BUTTON_NONE;
        }

    
    if( mn_activeGamepad == MGN_NO_GAMEPAD ) {
        return MGN_BUTTON_NONE;
        }
    
    b = mn_jsStickThresholdToButtonMap[ mn_activeGamepad ][ inJSStick ];

    if( b == MGN_MAP_END ) {
        return MGN_BUTTON_NONE;
        }

    if( inStickPosition
        <
        mn_jsStickThresholdToButtonThresholds[ mn_activeGamepad ]
                                             [ inJSStick ] ) {
        *outPressed = 0;
        }
    else {
        *outPressed = 1;
        }
    
    return b;
    }



/*
  Maps a stick index position from /dev/input/js event and records
  that stick position in the appropriate slot in mn_stickPosition
  for the active gamepad.
*/
static void mn_registerJSStickPosition( int inJSStick,
                                        int inStickPosition ) {
    
    MinginStick  s;
    
    if( inJSStick >= MINGIN_MAX_NUM_GAMEPAD_STICKS
        ||
        inJSStick < 0 ) {
        
        return;
        }
    
    if( mn_activeGamepad == MGN_NO_GAMEPAD ) {
        return;
        }

    s = mn_jsStickToStickMap[ mn_activeGamepad ][ inJSStick ];

    
    if( s == MGN_MAP_END ) {
        return;
        }

    mn_stickPosition[ s ] = inStickPosition;

    
    if( inStickPosition < mn_stickMinSeenPosition[ s ] ) {
        mn_stickMinSeenPosition[ s ] = inStickPosition;
        }
    if( inStickPosition > mn_stickMaxSeenPosition[ s ] ) {
        mn_stickMaxSeenPosition[ s ] = inStickPosition;
        }
    
    if( ! mn_gamepadTouched ) {

        /* check if this stick movement is extreme enough to count
           as touching the gamepad */

        int  range =  mn_stickRange[ mn_activeGamepad ][ s ][ 1 ] -
                      mn_stickRange[ mn_activeGamepad ][ s ][ 0 ];
        
        int  moveRange = mn_stickMaxSeenPosition[ s ] -
                         mn_stickMinSeenPosition[ s ];
        
        if( moveRange > range / 4 ) {
            
            /* stick has moved through at least a quarter of its range */
            mn_gamepadTouched = 1;
            }
        }
    }
    



MinginButton mingin_getLastButtonPressed( void ) {
    
    MinginButton last = mn_lastButtonPressed;
    
    mn_lastButtonPressed = MGN_BUTTON_NONE;
    return last;
    }






void mingin_log( const char  *inString ) {

    ssize_t  numWritten;
    
    numWritten = write( STDOUT_FILENO,
                        inString,
                        (unsigned int)mn_stringLength( inString ) );

    if( numWritten == -1 ) {
        /* error, but logging just failed, so there's nothing we can do
           about this error
           We're checking this mostly to supress a warning */
        }
    }








static void mn_setupX11KeyMap( void );


static void mn_setupLinuxGamepadMaps( void );


/*
  Maps an id string to an index in MinginGamepad, or -1 if no match
*/
static int mn_getGamepadIndex( const char  *inIDString );




static void mn_xSetFullscreen( Display  *inXDisplay,
                               Window    inXWindow,
                               char      inToggle ) {
    XEvent          ev;
    Atom            atom;

    unsigned char  *p      =  (unsigned char *)( &ev );
    int             i;

    /* zero the XEvent structure that we're going to use */
    for( i = 0;
         i < (int)sizeof( ev );
         i++ ) {
        
        p[ i ] = 0;
        }
        
    
    ev.type                  =  ClientMessage;
    ev.xclient.window        =  inXWindow;
    ev.xclient.message_type  =  XInternAtom( inXDisplay,
                                             "_NET_WM_STATE",
                                             False );
    ev.xclient.format        =  32;
    ev.xclient.data.l[0]     =  inToggle;
    atom                     =  XInternAtom( inXDisplay,
                                             "_NET_WM_STATE_FULLSCREEN",
                                             False );
    ev.xclient.data.l[1]     =  (long int)atom;
    ev.xclient.data.l[2]     =  0;
    ev.xclient.data.l[2]     =  1;
    
    XSendEvent( inXDisplay,
                DefaultRootWindow( inXDisplay ),
                False,
                SubstructureNotifyMask | SubstructureRedirectMask,
                &ev );
    }




/*
  reconfigures based on mn_xFullscreen and game's minimum viable screen size
*/
static void mn_reconfigureWindowSize( Display  *inXDisplay ) {
    
    mn_realWindowW = 0;
    mn_realWindowH = 0;
    
    if( mn_xFullscreen ) {
        mn_getMonitorSize( inXDisplay,
                           &mn_realWindowW,
                           &mn_realWindowH );
        mn_windowW = mn_realWindowW;
        mn_windowH = mn_realWindowH;
        }
    else {
        
        int  monW;
        int  monH;
        int  gameW;
        int  gameH;
        int  smallestMult;
        
        mn_getMonitorSize( inXDisplay,
                           &monW,
                           &monH );
        
        minginGame_getMinimumViableScreenSize( &gameW,
                                               &gameH );

        if( monW < gameW
            ||
            monH < gameH ) {
            /* physical monitor too small for game
               have window fill monitor */
            mn_windowW = monW;
            mn_windowH = monH;
            }
        else {
            /* monitor big enough for game */
            int  wMult  =  monW / gameW;
            int  hMult  =  monH / gameH;

            smallestMult = wMult;
            
            if( hMult < smallestMult ) {
                smallestMult = hMult;
                }
            
            mn_windowW = smallestMult * gameW;
            mn_windowH = smallestMult * gameH;

            while( smallestMult > 1
                   &&
                   ( mn_windowW > ( 9 * monW ) / 10
                     ||
                     mn_windowH > ( 9 * monH ) / 10 ) ) {

                /* window filling more than 90% of monitor, too big */
                smallestMult --;
                
                mn_windowW = smallestMult * gameW;
                mn_windowH = smallestMult * gameH;
                }
            }
        }
    
    /* make sure we're never bigger than our statically allocated
       framebuffer */
    if( mn_windowW > MINGIN_LINUX_MAX_WIN_W ) {

        mingin_log( "Desired window width " );
        mingin_log( mn_intToString( mn_windowW ) );
        mingin_log( " larger that static max (" );
        mingin_log( mn_intToString( MINGIN_LINUX_MAX_WIN_W ) );
        mingin_log( "), reducing to " );
        mingin_log( mn_intToString( MINGIN_LINUX_MAX_WIN_W ) );
        mingin_log( "\n" );
        
        mn_windowW = MINGIN_LINUX_MAX_WIN_W;
        }
    if( mn_windowH > MINGIN_LINUX_MAX_WIN_H ) {

        mingin_log( "Desired window height " );
        mingin_log( mn_intToString( mn_windowH ) );
        mingin_log( " larger that static max (" );
        mingin_log( mn_intToString( MINGIN_LINUX_MAX_WIN_H ) );
        mingin_log( "), reducing to " );
        mingin_log( mn_intToString( MINGIN_LINUX_MAX_WIN_H ) );
        mingin_log( "\n" );
        
        mn_windowH = MINGIN_LINUX_MAX_WIN_H;
        }

    if( mn_realWindowW == 0 ) {
        /* real only set above if we're in fullscreen mode
           if we're in windowed mode, our "real" size matches our
           actual window size */
        mn_realWindowW = mn_windowW;
        mn_realWindowH = mn_windowH;
        }
    
    mingin_log( "Settling on Linux window size = " );
    mingin_log( mn_intToString( mn_windowW ) );
    mingin_log( "," );
    mingin_log( mn_intToString( mn_windowH ) );
    mingin_log( "\n" );

    mingin_log( "Settling on Linux real window size = " );
    mingin_log( mn_intToString( mn_realWindowW ) );
    mingin_log( "," );
    mingin_log( mn_intToString( mn_realWindowH ) );
    mingin_log( "\n" );
    }



typedef struct MinginXWindowSetup {
        
        Display      *xDisplay;
        Window        xWindow;
        Window        xRoot;
        int           xScreen;
        XVisualInfo  *xVisual;
        GLXContext    glxContext;
        
    } MinginXWindowSetup;



static  char                 mn_XSetupLive  =  0;
static  MinginXWindowSetup   mn_XSetup;



/* returns 1 on success, 0 on failure */
static char mn_openXWindow( MinginXWindowSetup  *inSetup ) {
    
    MinginXWindowSetup      *s                 =  inSetup;
    int                      glxAttributes[]   = { GLX_RGBA,
                                                  GLX_DOUBLEBUFFER,
                                                  None };
    unsigned long            xBlackColor;
    XRRScreenResources      *xrrRes;
    XRROutputInfo           *xrrOutput         =  0;
    XRRCrtcInfo             *xrrCrtc           =  0;
    int                      i;
    int                      winX;
    int                      winY;
    unsigned int             winW;
    unsigned int             winH;
    unsigned int             winBorderW;
    unsigned int             winDepth;
    XTextProperty            winTitleProperty;
    const char              *winTitle           =  mn_getWindowTitle();
    Status                   returnCode;
    
    s->xDisplay = XOpenDisplay( NULL );

    if( s->xDisplay == NULL ) {
        mingin_log( "Failed to open X display with XOpenDisplay\n" );
        return 0;
        }

    mn_reconfigureWindowSize( s->xDisplay );

    
    s->xRoot = DefaultRootWindow( s->xDisplay );
    
    s->xScreen = DefaultScreen( s->xDisplay );

    
    s->xVisual = glXChooseVisual( s->xDisplay,
                                  s->xScreen,
                                  glxAttributes );

    if( ! s->xVisual ) {
        mingin_log( "No Visual found for GLX\n" );
        XCloseDisplay( s->xDisplay );
        return 0;
        }

    xBlackColor = BlackPixel( s->xDisplay,
                              s->xScreen );
    

    s->xWindow = XCreateSimpleWindow(
        s->xDisplay,
        s->xRoot,
        0, 0,
        (unsigned int)mn_realWindowW,
        (unsigned int)mn_realWindowH,
        0,
        xBlackColor,
        xBlackColor );

    returnCode = XStringListToTextProperty( (char**)( &winTitle ),
                                            1,
                                            &winTitleProperty);
    if( returnCode != 0) {
        XSetWMName(s->xDisplay,
                   s->xWindow,
                   &winTitleProperty );
        
        XFree( winTitleProperty.value );
        }
    
    
    XSelectInput( s->xDisplay,
                  s->xWindow,
                  StructureNotifyMask |
                  KeyPressMask        |
                  KeyReleaseMask      |
                  ButtonPressMask     |
                  ButtonReleaseMask );

    XMapWindow( s->xDisplay,
                s->xWindow );

    s->glxContext = glXCreateContext( s->xDisplay,
                                      s->xVisual,
                                      NULL,
                                      GL_TRUE );
    
    if( ! s->glxContext ) {
        mingin_log( "Failed to create GLX context\n" );
        XDestroyWindow( s->xDisplay,
                        s->xWindow );
        XFree( s->xVisual );
        XCloseDisplay( s->xDisplay );
        
        return 0;
        }

    glXSwapIntervalMESA( 1 );
    

    /* wait for MapNotify */
    while( 1 ) {
        XEvent e;
        XNextEvent( s->xDisplay,
                    &e);
        if( e.type == MapNotify ) {
            break;
            }
        }

    

    if( !XGetGeometry( s->xDisplay,
                       s->xWindow,
                       &( s->xRoot ),
                       &winX,
                       &winY,
                       &winW,
                       &winH,
                       &winBorderW,
                       &winDepth ) ) {

        mingin_log( "Failed to get X Window geometry\n" );

        glXDestroyContext( s->xDisplay,
                           s->glxContext );

        XDestroyWindow( s->xDisplay,
                        s->xWindow );
        XFree( s->xVisual );
        XCloseDisplay( s->xDisplay );
        
        return 0;
        }
    

    xrrRes = XRRGetScreenResourcesCurrent( s->xDisplay,
                                           s->xRoot );

    if( ! xrrRes ) {
        mingin_log( "Failed to get XRR ScreenResources\n" );

        glXDestroyContext( s->xDisplay,
                           s->glxContext );

        XDestroyWindow( s->xDisplay,
                        s->xWindow );
        XFree( s->xVisual );
        XCloseDisplay( s->xDisplay );
        
        return 0;
        }

    for( i = 0;
         i < xrrRes->noutput;
         i ++ ) {
        
        xrrOutput = XRRGetOutputInfo( s->xDisplay,
                                  xrrRes,
                                  xrrRes->outputs[ i ] );

        if( ! xrrOutput
            ||
            xrrOutput->connection != RR_Connected
            ||
            xrrOutput->crtc == None ) {

            if( xrrOutput ) {
                XRRFreeOutputInfo( xrrOutput );
                xrrOutput = 0;
                }
            continue;   
            }
        

        xrrCrtc = XRRGetCrtcInfo( s->xDisplay,
                                  xrrRes,
                                  xrrOutput->crtc );

        if( ! xrrCrtc ) {
            XRRFreeOutputInfo( xrrOutput );
            xrrOutput = 0;
            continue;
            }

        if( winX >= xrrCrtc->x
            &&
            winY >= xrrCrtc->y
            &&
            winX < xrrCrtc->x + (int)( xrrCrtc->width )
            &&
            winY < xrrCrtc->y + (int)( xrrCrtc->height ) ) {

            /* found crtc that our window is on */
            break;
            }
        XRRFreeCrtcInfo( xrrCrtc );
        XRRFreeOutputInfo( xrrOutput );
        xrrCrtc = 0;
        xrrOutput = 0;
        }

    mn_screenRefreshRate = 0;
    
    if( xrrCrtc ) {

        for( i = 0;
             i < xrrRes->nmode;
             i ++ ) {

            XRRModeInfo  *mode  = &( xrrRes->modes[ i ] );

            if( mode->id == xrrCrtc->mode ) {

                if( mode->hTotal != 0
                    &&
                    mode->vTotal != 0 ) {

                    mn_screenRefreshRate =
                        (int)( mode->dotClock /
                               ( mode->hTotal * mode->vTotal ) );
                    }
                break;
                }
            
            }
        
        
        }
    
    if( mn_screenRefreshRate == 0 ) {
        /* use older way that sometimes produces bogus results */

        XRRScreenConfiguration  *conf  =
            XRRGetScreenInfo( s->xDisplay, s->xRoot );

        mn_screenRefreshRate = XRRConfigCurrentRate( conf );

        XRRFreeScreenConfigInfo( conf );
        }

    
    if( mn_screenRefreshRate <= 0 ) {
        mn_screenRefreshRate = 60;
        }
    
    
    if( xrrCrtc ) {
        XRRFreeCrtcInfo( xrrCrtc );
        }
    if( xrrOutput ) {
        XRRFreeOutputInfo( xrrOutput );
        }
    
    XRRFreeScreenResources( xrrRes );
    
    mingin_log( "Found monitor refresh reate " );
    mingin_log( mn_intToString( mn_screenRefreshRate ) );
    mingin_log( "\n" );
    
    
    mn_xSetFullscreen( s->xDisplay,
                       s->xWindow,
                       mn_xFullscreen );

    
    glXMakeCurrent( s->xDisplay,
                    s->xWindow,
                    s->glxContext );

    glViewport( 0,
                0,
                (GLsizei)mn_realWindowW,
                (GLsizei)mn_realWindowH );

    return 1;
    }



static void mn_closeXWindow( MinginXWindowSetup  *inSetup ) {
    
    MinginXWindowSetup  *s  =  inSetup;

    XFree( s->xVisual );
    
    glXMakeCurrent( s->xDisplay,
                    None,
                    NULL );

    glXDestroyContext( s->xDisplay,
                       s->glxContext );

    
    XDestroyWindow( s->xDisplay,
                    s->xWindow );

    XCloseDisplay( s->xDisplay );
    }



char mingin_getPointerLocation( int  *outX,
                                int  *outY,
                                int  *outMaxX,
                                int  *outMaxY ) {

    Window        currentRoot;
    Window        currentChild;
    int           rootX;
    int           rootY;
    int           winX;
    int           winY;
    unsigned int  mask;
    Bool          result;
    Window        focusedWindow;
    int           revertTo;
    
    if( ! mn_XSetupLive ) {
        return 0;
        }

    if( mn_steamDeck ) {
        return 0;
        }

    XGetInputFocus( mn_XSetup.xDisplay,
                    &focusedWindow,
                    &revertTo );

    if( focusedWindow != mn_XSetup.xWindow ) {
        return 0;
        }
    
    result = XQueryPointer( mn_XSetup.xDisplay,
                            mn_XSetup.xWindow,
                            & currentRoot,
                            & currentChild,
                            & rootX,
                            & rootY,
                            & winX,
                            & winY,
                            & mask );

    if( result != True ) {
        return 0;
        }
        
    if( currentRoot != mn_XSetup.xRoot ) {
        return 0;
        }
    

    if( mn_windowOffsetX > 0 ) {
        winX -= mn_windowOffsetX;
        }
    if( mn_windowOffsetY > 0 ) {
        winY -= mn_windowOffsetY;
        }
    

    if( mn_windowScaleFactor > 1 ) {
        winX /= mn_windowScaleFactor;
        winY /= mn_windowScaleFactor;
        }
    
    if( winX < 0
        ||
        winX > mn_windowW
        ||
        winY < 0
        ||
        winY > mn_windowH ) {

        return 0;
        }

    *outX    = winX;
    *outY    = winY;
    *outMaxX = mn_windowW;
    *outMaxY = mn_windowH;

    return 1;
    }



static void mn_setButtonState( MinginButton  inButton,
                               char          inDown ) {

    mn_buttonDown[ inButton ] = inDown;

    if( inDown ) {
        mn_buttonWasDownSinceLastStep[ inButton ] = 1;
        mn_lastButtonPressed = inButton;
        }
    }



static void mn_releaseAllButtons( void ) {

    int  b;
    
    for( b = 0;
         b < MGN_NUM_BUTTONS;
         b ++ ) {
        
        mn_buttonDown[b] = 0;
        mn_buttonWasDownSinceLastStep[b] = 0;
        }
    }



/* whether or not first call to minginGame_step has been called
   we don't initilize sound thread until after that */
static  char  mn_firstStepRun  =  0;


static void mn_openSound( void );

static void *mn_audioThreadFunction( void *inArg );

static void mn_stepSound( void );

static void mn_closeSound( void );

static void mn_endBulkReadThread( void );

/* returns  1  if we can count on vsync to maintian mn_screenRefreshRate
   returns  0  otherwise */
static char mn_detectVsync( void );


        
int main( void ) {

    int   b;
    char  currentlyFullscreen  =   0;
    int   gamepadFD            =  -1;
    char  vsyncOn              =   0;
    long  frameNS              =   0;
    long  loopStartMS          =   0;
    char  firstStepDone        =   0;
    long  stepCount            =   0;
    
    struct timespec  nextFrameTime;

    
    gettimeofday( & mn_programStartTime,
                  NULL );
    
    mingin_log( "Linux mingin platform starting up\n" );
    
    mn_steamDeck = mn_isRunningOnSteamDeck();
    
    currentlyFullscreen = mn_getFlagSetting( fullscreenSetting,
                                             -1 );

    if( currentlyFullscreen != -1 ) {
        mn_xFullscreen = currentlyFullscreen;
        }
    else {
        /* default to fullscreen on all linux platforms */
        currentlyFullscreen = 1;
        mn_xFullscreen      = currentlyFullscreen;
        }
    
    
    minginInternal_init();

    for( b = 0;
         b < MGN_NUM_BUTTONS;
         b ++ ) {
        
        mn_buttonDown[b] = 0;
        mn_buttonWasDownSinceLastStep[b] = 0;
        mn_buttonToXKeyMap[b] = 0;
        }

    mn_setupX11KeyMap();

    mn_setupLinuxGamepadMaps();
    

    if( ! mn_openXWindow( & mn_XSetup ) ) {
        mingin_log( "Opening X Window failed\n" );
        return 1;
        }
    
    
    mn_XSetupLive = 1;

    vsyncOn = mn_detectVsync();
    
    clock_gettime( CLOCK_MONOTONIC, &nextFrameTime );

    frameNS = 1000000000L / mn_screenRefreshRate;
    
        
    gamepadFD = mn_openActiveGamepad();

    
    while( ! mn_shouldQuit ) {
        
        /* pump all X11 events */
        while( XPending( mn_XSetup.xDisplay ) > 0 ) {
            
            XEvent  e;
            
            XNextEvent( mn_XSetup.xDisplay,
                        &e );

            if( e.type == KeyPress ) {
                KeySym        ks      =  XLookupKeysym( &( e.xkey ),
                                                        0 );
                MinginButton  button  =  mn_mapXKeyToButton( ks );
                
                if( button > MGN_BUTTON_NONE ) {
                    mn_setButtonState( button, 1 );
                    }
                }
            else if( e.type == KeyRelease ) {
                KeySym        ks      =  XLookupKeysym( &(e.xkey),
                                                        0 );
                MinginButton  button  =  mn_mapXKeyToButton( ks );
                
                if( button > MGN_BUTTON_NONE ) {
                    mn_setButtonState( button, 0 );
                    }
                }
            else if( e.type == ButtonPress ) {
                MinginButton  button  =  mn_mapXButtonToButton(
                                             e.xbutton.button );
                
                if( button > MGN_BUTTON_NONE ) {
                    mn_setButtonState( button, 1 );
                    }
                }
            else if( e.type == ButtonRelease ) {
                MinginButton  button  =  mn_mapXButtonToButton(
                                             e.xbutton.button );
                
                if( button > MGN_BUTTON_NONE ) {
                    mn_setButtonState( button, 0 );
                    }
                }
            }

        /* pump all events for open joystick */
        if( gamepadFD != -1 ) {

            char             readMore  =  1;
            ssize_t          numRead;
            struct js_event  e;
            
            while( readMore ) {
                numRead = read( gamepadFD,
                                & e,
                                sizeof( struct js_event ) );
                
                if( numRead == sizeof( struct js_event ) ) {

                    MinginButton  button;
                    char          pressed;
                    
                    /* for stick axes that act like binary button
                       presses, the axis will return 0 when either
                       directional button is released, so we need
                       to release both of them */
                    MinginButton  buttonMinus;
                    MinginButton  buttonPlus;
                    
                    switch( e.type ) {
                        case JS_EVENT_BUTTON:
                            mn_gamepadTouched = 1;
                            
                            button = mn_mapJSButtonToButton( e.number );

                            if( button > MGN_BUTTON_NONE ) {
                                if( e.value ) {
                                    /* press */
                                    mn_setButtonState( button, 1 );
                                    }
                                else {
                                    /* release */
                                    mn_setButtonState( button, 0 );
                                    }
                                }
                            break;
                        case JS_EVENT_AXIS:
                            if( e.value == 0 ) {
                                /* might be a release of a stick
                                   that behaves like a binary button */
                                buttonPlus = mn_mapJSStickToButton( e.number,
                                                                    1 );
                                buttonMinus = mn_mapJSStickToButton( e.number,
                                                                     -1 );

                                if( buttonPlus > MGN_BUTTON_NONE ) {
                                    mn_gamepadTouched = 1;
                                    /* release */
                                    mn_setButtonState( buttonPlus, 0 );
                                    }
                                if( buttonMinus > MGN_BUTTON_NONE ) {
                                    mn_gamepadTouched = 1;
                                    /* release */
                                    mn_setButtonState( buttonMinus, 0 );
                                    }
                                }
                            else {
                                button = mn_mapJSStickToButton( e.number,
                                                                e.value );
                                /* negate the value to see
                                   opposite side that might need to be
                                   released */
                                buttonMinus = mn_mapJSStickToButton( e.number,
                                                                     -e.value );

                                if( button > MGN_BUTTON_NONE ) {
                                    mn_gamepadTouched = 1;
                                    /* press */
                                    mn_setButtonState( button, 1 );
                                    }
                                if( buttonMinus > MGN_BUTTON_NONE ) {
                                    mn_gamepadTouched = 1;
                                    /* release opposite side */
                                    mn_setButtonState( buttonMinus, 0 );
                                    }
                                }

                            
                            button = mn_mapJSStickThresholdToButton( e.number,
                                                                     e.value,
                                                                     & pressed );
                            if( button > MGN_BUTTON_NONE ) {
                                mn_gamepadTouched = 1;
                                mn_setButtonState( button, pressed );
                                }

                            
                            mn_registerJSStickPosition( e.number,
                                                        e.value );

                            break;
                        }
                    }
                else if( numRead == -1 ) {
                    readMore = 0;
                    
                    if( errno == EAGAIN
                        ||
                        errno == EINTR
                        ||
                        errno == EWOULDBLOCK ) {

                        
               
                        /* no event ready, we've read all available */
                        }
                    else {
                        /* error on reading... maybe joystick unplugged */
                        close( gamepadFD );
                        
                        /* try to re-open, maybe switch joysticks */
                        gamepadFD = mn_openActiveGamepad();
                        }
                    }
                }
            }
        
            

        mn_areWeInStepFunction = 1;

        minginGame_step( 0 );

        mn_areWeInStepFunction = 0;


        /* any "was pressed at all" flags have been consumed by step
           clear them */
        for( b = 0;
             b < MGN_NUM_BUTTONS;
             b ++ ) {
            mn_buttonWasDownSinceLastStep[b] = 0;
            }
        
        
        if( mn_shouldQuit ) {
            /* mingin_quit called in the most recent step,
               so we can't call any minginGame_ functions again */
            break;
            }


        if( ! mn_firstStepRun ) {
            /* first step has been run now, can start sound thread */
            mn_openSound();

            mn_firstStepRun = 1;
            }
        
        
        minginGame_getScreenPixels( mn_windowW,
                                    mn_windowH,
                                    mn_gameScreenBuffer );

        

        if( (mn_realWindowW == mn_windowW
            &&
             mn_realWindowH == mn_windowH )) {

            glRasterPos2f( -1,
                            1 );
            
            glPixelZoom(  1,
                         -1 );

            mn_windowScaleFactor = 1;
            mn_windowOffsetX     = 0;
            mn_windowOffsetY     = 0;
            }
        else {
            /* we must be in fullscreen mode, and fullscreen size
               is too big for our static buffer... scale up the
               best we can */

            /* use smallest scale factor to keep game image
               entirely on screen */
            int scaleFactorW;
            int scaleFactorH;
            
            scaleFactorW = mn_realWindowW / mn_windowW;
            scaleFactorH = mn_realWindowH / mn_windowH;

            mn_windowScaleFactor = scaleFactorW;

            if( scaleFactorH < mn_windowScaleFactor ) {
                mn_windowScaleFactor = scaleFactorH;
                }

            mn_windowOffsetX =
                ( mn_realWindowW - mn_windowW * mn_windowScaleFactor );
            mn_windowOffsetY =
                ( mn_realWindowH - mn_windowH * mn_windowScaleFactor );

            glRasterPos2f(
                -1 + (GLfloat)mn_windowOffsetX / (GLfloat)mn_realWindowW,
                 1 - (GLfloat)mn_windowOffsetY / (GLfloat)mn_realWindowH );
            
            glPixelZoom(   (GLfloat)mn_windowScaleFactor,
                         - (GLfloat)mn_windowScaleFactor );

            mn_windowOffsetX /= 2;
            mn_windowOffsetY /= 2;
            }

        glClearColor( 0, 0, 0, 1 );
        
        glClear( GL_COLOR_BUFFER_BIT );

        glPixelStorei( GL_UNPACK_ALIGNMENT,
                       1 );
 
        glDrawPixels( (GLsizei)mn_windowW,
                      (GLsizei)mn_windowH,
                      GL_RGB,
                      GL_UNSIGNED_BYTE,
                      mn_gameScreenBuffer );

        glXSwapBuffers( mn_XSetup.xDisplay,
                        mn_XSetup.xWindow ); 

        if( ! vsyncOn ) {

            nextFrameTime.tv_nsec += frameNS;

            /* watch out for nsec overflow */
            while( nextFrameTime.tv_nsec >= 1000000000L ) {
                nextFrameTime.tv_nsec   -= 1000000000L;
                nextFrameTime.tv_sec ++;
                }

            clock_nanosleep( CLOCK_MONOTONIC,
                             TIMER_ABSTIME,
                             &nextFrameTime,
                             0 );
            }
        
        

        
        if( currentlyFullscreen != mn_xFullscreen ) {
            
            int  oldW  =  mn_realWindowW;
            int  oldH  =  mn_realWindowH;

            /* when toggling fullscreen, we tend to miss button
               release events that happen during toggle, which
               takes some time.
               Force all buttons to be released now */
            mn_releaseAllButtons();

            mn_reconfigureWindowSize( mn_XSetup.xDisplay );

            if( oldW != mn_realWindowW
                ||
                oldH != mn_realWindowH ) {
                /* need to destroy and re-make window */

                mingin_log( "Calling resize window with " );
                mingin_log( mn_intToString( mn_realWindowW ) );
                mingin_log( "," );
                mingin_log( mn_intToString( mn_realWindowH ) );
                mingin_log( "\n" );

                mn_closeXWindow( & mn_XSetup );

                if( ! mn_openXWindow( & mn_XSetup ) ) {
                    mingin_log( "Failed to re-open X Window after toggling "
                                "fullscreen mode\n" );
                    return 1;
                    }
                }
            else {
                /* same window size after fullscreen toggle,
                   no need to remake it */
                mn_xSetFullscreen( mn_XSetup.xDisplay,
                                   mn_XSetup.xWindow,
                                   mn_xFullscreen );
                }


            
            currentlyFullscreen = mn_xFullscreen;

            }

        /* do this after resizing window (if we do that)
           to give us a fresh start on our next step timing */
        gettimeofday( & mn_lastRedrawTime,
                      NULL );


        if( ! firstStepDone ) {

            /* first step may contain a bunch of slow init code
               don't include this in measurment of actual refresh rate */

            loopStartMS = mingin_getRunningTimeMilliseconds();
            
            firstStepDone = 1;
            }
        else {

            stepCount ++;
        
            if( ! mn_actualFPSMeasured
                &&
                loopStartMS != -1 ) {

                long  loopRunMS  =
                    mingin_getRunningTimeMilliseconds() - loopStartMS;

                if( loopRunMS > 3000 ) {
                    /* ran for at least 3 seconds */

                    mn_measuredRefreshRate =
                        (int)( ( stepCount * 1000 ) / loopRunMS );

                    mingin_log( "Mingin measured actual steps per second: " );
                    mingin_log( mn_intToString( mn_measuredRefreshRate ) );
                    mingin_log( "\n" );

                    mn_actualFPSMeasured = 1;
                    }
                }
            }
        
        
        } /* end of  while( ! mn_shouldQuit )  */


    mn_closeSound();

    mn_endBulkReadThread();
    
    mn_closeXWindow( & mn_XSetup );

    if( gamepadFD != -1 ) {
        close( gamepadFD );
        gamepadFD = -1;
        }
    
    return 0;
    }



static void mn_testSwapScreen( void ) {
    glRasterPos2f( -1, 1 );
    
    glPixelZoom( 1, -1 );
    
    glDrawPixels( (GLsizei)mn_windowW,
                  (GLsizei)mn_windowH,
                  GL_RGB,
                  GL_UNSIGNED_BYTE,
                  mn_gameScreenBuffer );
    
    glXSwapBuffers( mn_XSetup.xDisplay,
                    mn_XSetup.xWindow ); 
    }



static char mn_detectVsync( void ) {

    int  numPixelBytes  =  mn_windowW * mn_windowH * 3;
    int  i;
    int  msPassed;
    
    struct timeval  timeA;
    struct timeval  timeB;    
    
    /* make buffer black */
    for( i = 0;
         i < numPixelBytes;
         i ++ ) {

        mn_gameScreenBuffer[ i ] = 0;
        }
    


    /* swap 5x to warm up */

    for( i = 0;
         i < 5;
         i++ ) {
        mn_testSwapScreen();
        }
    
    /* now start timing before next swap */
    
    gettimeofday( & timeA,
                  NULL );
    
    mn_testSwapScreen();

    gettimeofday( & timeB,
                  NULL );
    
    msPassed =
        (int)(
            1000 * ( timeB.tv_sec - timeA.tv_sec )
            +
            ( timeB.tv_usec - timeA.tv_usec ) / 1000 );

    mingin_log( "MS measured between frames = " );
    mingin_log( mn_intToString( msPassed ) );
    mingin_log( "\n" );
    

    if( msPassed <
        1000 / mn_screenRefreshRate - 2 ) {
        /* time between swaps substantially quicker than our swap interval */

        mingin_log( "VSync is OFF\n" );
        return 0;
        }
    else {
        mingin_log( "VSync is ON\n" );
        return 1;
        }    
    }


static void mn_setupX11KeyMap( void ) {
    mn_buttonToXKeyMap[ MGN_KEY_BACKSPACE ]     =  XK_BackSpace;
    mn_buttonToXKeyMap[ MGN_KEY_TAB ]           =  XK_Tab;
    mn_buttonToXKeyMap[ MGN_KEY_RETURN ]        =  XK_Return;
    mn_buttonToXKeyMap[ MGN_KEY_ESCAPE ]        =  XK_Escape;
    mn_buttonToXKeyMap[ MGN_KEY_DELETE ]        =  XK_Delete;
    mn_buttonToXKeyMap[ MGN_KEY_HOME ]          =  XK_Home;
    mn_buttonToXKeyMap[ MGN_KEY_LEFT ]          =  XK_Left;
    mn_buttonToXKeyMap[ MGN_KEY_UP ]            =  XK_Up;
    mn_buttonToXKeyMap[ MGN_KEY_RIGHT ]         =  XK_Right;
    mn_buttonToXKeyMap[ MGN_KEY_DOWN ]          =  XK_Down;
    mn_buttonToXKeyMap[ MGN_KEY_PAGE_UP ]       =  XK_Page_Up;
    mn_buttonToXKeyMap[ MGN_KEY_PAGE_DOWN ]     =  XK_Page_Down;
    mn_buttonToXKeyMap[ MGN_KEY_END ]           =  XK_End;
    mn_buttonToXKeyMap[ MGN_KEY_NUM_LOCK ]      =  XK_Num_Lock;
    mn_buttonToXKeyMap[ MGN_KEY_F1 ]            =  XK_F1;
    mn_buttonToXKeyMap[ MGN_KEY_F2 ]            =  XK_F2;
    mn_buttonToXKeyMap[ MGN_KEY_F3 ]            =  XK_F3;
    mn_buttonToXKeyMap[ MGN_KEY_F4 ]            =  XK_F4;
    mn_buttonToXKeyMap[ MGN_KEY_F5 ]            =  XK_F5;
    mn_buttonToXKeyMap[ MGN_KEY_F6 ]            =  XK_F6;
    mn_buttonToXKeyMap[ MGN_KEY_F7 ]            =  XK_F7;
    mn_buttonToXKeyMap[ MGN_KEY_F8 ]            =  XK_F8;
    mn_buttonToXKeyMap[ MGN_KEY_F9 ]            =  XK_F9;
    mn_buttonToXKeyMap[ MGN_KEY_F10 ]           =  XK_F10;
    mn_buttonToXKeyMap[ MGN_KEY_F11 ]           =  XK_F11;
    mn_buttonToXKeyMap[ MGN_KEY_F12 ]           =  XK_F12;
    mn_buttonToXKeyMap[ MGN_KEY_F13 ]           =  XK_F13;
    mn_buttonToXKeyMap[ MGN_KEY_F14 ]           =  XK_F14;
    mn_buttonToXKeyMap[ MGN_KEY_F15 ]           =  XK_F15;
    mn_buttonToXKeyMap[ MGN_KEY_F16 ]           =  XK_F16;
    mn_buttonToXKeyMap[ MGN_KEY_F17 ]           =  XK_F17;
    mn_buttonToXKeyMap[ MGN_KEY_F18 ]           =  XK_F18;
    mn_buttonToXKeyMap[ MGN_KEY_F19 ]           =  XK_F19;
    mn_buttonToXKeyMap[ MGN_KEY_F20 ]           =  XK_F20;
    mn_buttonToXKeyMap[ MGN_KEY_F21 ]           =  XK_F21;
    mn_buttonToXKeyMap[ MGN_KEY_F22 ]           =  XK_F22;
    mn_buttonToXKeyMap[ MGN_KEY_F23 ]           =  XK_F23;
    mn_buttonToXKeyMap[ MGN_KEY_F24 ]           =  XK_F24;
    mn_buttonToXKeyMap[ MGN_KEY_F25 ]           =  XK_F25;
    mn_buttonToXKeyMap[ MGN_KEY_F26 ]           =  XK_F26;
    mn_buttonToXKeyMap[ MGN_KEY_F27 ]           =  XK_F27;
    mn_buttonToXKeyMap[ MGN_KEY_F28 ]           =  XK_F28;
    mn_buttonToXKeyMap[ MGN_KEY_F29 ]           =  XK_F29;
    mn_buttonToXKeyMap[ MGN_KEY_F30 ]           =  XK_F30;
    mn_buttonToXKeyMap[ MGN_KEY_F31 ]           =  XK_F31;
    mn_buttonToXKeyMap[ MGN_KEY_F32 ]           =  XK_F32;
    mn_buttonToXKeyMap[ MGN_KEY_F33 ]           =  XK_F33;
    mn_buttonToXKeyMap[ MGN_KEY_F34 ]           =  XK_F34;
    mn_buttonToXKeyMap[ MGN_KEY_F35 ]           =  XK_F35;
    mn_buttonToXKeyMap[ MGN_KEY_SHIFT_L ]       =  XK_Shift_L;
    mn_buttonToXKeyMap[ MGN_KEY_SHIFT_R ]       =  XK_Shift_R;
    mn_buttonToXKeyMap[ MGN_KEY_CONTROL_L ]     =  XK_Control_L;
    mn_buttonToXKeyMap[ MGN_KEY_CONTROL_R ]     =  XK_Control_R;
    mn_buttonToXKeyMap[ MGN_KEY_CAPS_LOCK ]     =  XK_Caps_Lock;
    mn_buttonToXKeyMap[ MGN_KEY_META_L ]        =  XK_Meta_L;
    mn_buttonToXKeyMap[ MGN_KEY_META_R ]        =  XK_Meta_R;
    mn_buttonToXKeyMap[ MGN_KEY_ALT_L ]         =  XK_Alt_L;
    mn_buttonToXKeyMap[ MGN_KEY_ALT_R ]         =  XK_Alt_R;
    mn_buttonToXKeyMap[ MGN_KEY_SUPER_L ]       =  XK_Super_L;
    mn_buttonToXKeyMap[ MGN_KEY_SUPER_R ]       =  XK_Super_R;
    mn_buttonToXKeyMap[ MGN_KEY_SPACE ]         =  XK_space;
    mn_buttonToXKeyMap[ MGN_KEY_EXCLAMATION ]   =  XK_exclam;
    mn_buttonToXKeyMap[ MGN_KEY_DOUBLE_QUOTE ]  =  XK_quotedbl;
    mn_buttonToXKeyMap[ MGN_KEY_NUMBER_SIGN ]   =  XK_numbersign;
    mn_buttonToXKeyMap[ MGN_KEY_DOLLAR ]        =  XK_dollar;
    mn_buttonToXKeyMap[ MGN_KEY_PERCENT ]       =  XK_percent;
    mn_buttonToXKeyMap[ MGN_KEY_AMPERSAND ]     =  XK_ampersand;
    mn_buttonToXKeyMap[ MGN_KEY_APOSTROPHE ]    =  XK_apostrophe;
    mn_buttonToXKeyMap[ MGN_KEY_PAREN_L ]       =  XK_parenleft;
    mn_buttonToXKeyMap[ MGN_KEY_PAREN_R ]       =  XK_parenright;
    mn_buttonToXKeyMap[ MGN_KEY_ASTERISK ]      =  XK_asterisk;
    mn_buttonToXKeyMap[ MGN_KEY_PLUS ]          =  XK_plus;
    mn_buttonToXKeyMap[ MGN_KEY_COMMA ]         =  XK_comma;
    mn_buttonToXKeyMap[ MGN_KEY_MINUS ]         =  XK_minus;
    mn_buttonToXKeyMap[ MGN_KEY_PERIOD ]        =  XK_period;
    mn_buttonToXKeyMap[ MGN_KEY_SLASH ]         =  XK_slash;
    mn_buttonToXKeyMap[ MGN_KEY_0 ]             =  XK_0;
    mn_buttonToXKeyMap[ MGN_KEY_1 ]             =  XK_1;
    mn_buttonToXKeyMap[ MGN_KEY_2 ]             =  XK_2;
    mn_buttonToXKeyMap[ MGN_KEY_3 ]             =  XK_3;
    mn_buttonToXKeyMap[ MGN_KEY_4 ]             =  XK_4;
    mn_buttonToXKeyMap[ MGN_KEY_5 ]             =  XK_5;
    mn_buttonToXKeyMap[ MGN_KEY_6 ]             =  XK_6;
    mn_buttonToXKeyMap[ MGN_KEY_7 ]             =  XK_7;
    mn_buttonToXKeyMap[ MGN_KEY_8 ]             =  XK_8;
    mn_buttonToXKeyMap[ MGN_KEY_9 ]             =  XK_9;
    mn_buttonToXKeyMap[ MGN_KEY_COLON ]         =  XK_colon;
    mn_buttonToXKeyMap[ MGN_KEY_SEMICOLON ]     =  XK_semicolon;
    mn_buttonToXKeyMap[ MGN_KEY_LESS ]          =  XK_less;
    mn_buttonToXKeyMap[ MGN_KEY_EQUAL ]         =  XK_equal;
    mn_buttonToXKeyMap[ MGN_KEY_GREATER ]       =  XK_greater;
    mn_buttonToXKeyMap[ MGN_KEY_QUESTION ]      =  XK_question;
    mn_buttonToXKeyMap[ MGN_KEY_AT_SIGN ]       =  XK_at;
    mn_buttonToXKeyMap[ MGN_KEY_BRACKET_L ]     =  XK_bracketleft;
    mn_buttonToXKeyMap[ MGN_KEY_BACKSLASH ]     =  XK_backslash;
    mn_buttonToXKeyMap[ MGN_KEY_BRACKET_R ]     =  XK_bracketright;
    mn_buttonToXKeyMap[ MGN_KEY_CIRCUMFLEX ]    =  XK_asciicircum;
    mn_buttonToXKeyMap[ MGN_KEY_UNDERSCORE ]    =  XK_underscore;
    mn_buttonToXKeyMap[ MGN_KEY_BACK_TICK ]     =  XK_grave;
    mn_buttonToXKeyMap[ MGN_KEY_A ]             =  XK_a;
    mn_buttonToXKeyMap[ MGN_KEY_B ]             =  XK_b;
    mn_buttonToXKeyMap[ MGN_KEY_C ]             =  XK_c;
    mn_buttonToXKeyMap[ MGN_KEY_D ]             =  XK_d;
    mn_buttonToXKeyMap[ MGN_KEY_E ]             =  XK_e;
    mn_buttonToXKeyMap[ MGN_KEY_F ]             =  XK_f;
    mn_buttonToXKeyMap[ MGN_KEY_G ]             =  XK_g;
    mn_buttonToXKeyMap[ MGN_KEY_H ]             =  XK_h;
    mn_buttonToXKeyMap[ MGN_KEY_I ]             =  XK_i;
    mn_buttonToXKeyMap[ MGN_KEY_J ]             =  XK_j;
    mn_buttonToXKeyMap[ MGN_KEY_K ]             =  XK_k;
    mn_buttonToXKeyMap[ MGN_KEY_L ]             =  XK_l;
    mn_buttonToXKeyMap[ MGN_KEY_M ]             =  XK_m;
    mn_buttonToXKeyMap[ MGN_KEY_N ]             =  XK_n;
    mn_buttonToXKeyMap[ MGN_KEY_O ]             =  XK_o;
    mn_buttonToXKeyMap[ MGN_KEY_P ]             =  XK_p;
    mn_buttonToXKeyMap[ MGN_KEY_Q ]             =  XK_q;
    mn_buttonToXKeyMap[ MGN_KEY_R ]             =  XK_r;
    mn_buttonToXKeyMap[ MGN_KEY_S ]             =  XK_s;
    mn_buttonToXKeyMap[ MGN_KEY_T ]             =  XK_t;
    mn_buttonToXKeyMap[ MGN_KEY_U ]             =  XK_u;
    mn_buttonToXKeyMap[ MGN_KEY_V ]             =  XK_v;
    mn_buttonToXKeyMap[ MGN_KEY_W ]             =  XK_w;
    mn_buttonToXKeyMap[ MGN_KEY_X ]             =  XK_x;
    mn_buttonToXKeyMap[ MGN_KEY_Y ]             =  XK_y;
    mn_buttonToXKeyMap[ MGN_KEY_Z ]             =  XK_z;
    mn_buttonToXKeyMap[ MGN_KEY_BRACE_L ]       =  XK_braceleft;
    mn_buttonToXKeyMap[ MGN_KEY_VERTICAL_BAR ]  =  XK_bar;
    mn_buttonToXKeyMap[ MGN_KEY_BRACE_R ]       =  XK_braceright;
    mn_buttonToXKeyMap[ MGN_KEY_TILDE ]         =  XK_asciitilde;
    }



static void mn_setupLinuxGamepadMaps( void ) {

    int            i;
    int            j;
    MinginGamepad  ps4Gamepad   =  MGN_PS_DUALSHOCK_4;
    MinginGamepad  xboxGamepad  =  MGN_XBOX_360;
    
    /* start by filling all with MGN_MAP_END padding */
    for( i = MGN_FIRST_GAMEPAD;
         i < MGN_NUM_GAMEPADS;
         i ++ ) {

        for( j = 0;
             j < MINGIN_MAX_NUM_GAMEPAD_BUTTONS;
             j ++ ) {
            
            mn_jsButtonToButtonMap[ i ][ j ] = MGN_MAP_END;
            }
        
        for( j = 0;
             j < MINGIN_MAX_NUM_GAMEPAD_STICKS;
             j ++ ) {

            /* all stick maps are padded and terminated with MGN_MAP_END
               so we fill them with that to start.  Then active values,
               for the few buttons/sticks that a controller actually has,
               will create non-MGN_MAP_END values at the starts of these lists */
            
            mn_jsStickToButtonMap[ i ][ j ][0]               =  MGN_MAP_END;
            mn_jsStickToButtonMap[ i ][ j ][1]               =  MGN_MAP_END;
            
            mn_jsStickToStickMap [ i ][ j ]                  =  MGN_MAP_END;
            
            mn_jsStickThresholdToButtonMap[ i ][ j ]         =  MGN_MAP_END;

            mn_jsStickThresholdToButtonThresholds[ i ][ j ]  =  0;

            }

        for( j = 0;
             j < MGN_NUM_STICKS;
             j ++ ) {
            
            /* default to no sticks being present */
            mn_stickPresent[ i ][ j ] = 0;
                
            /* default range of 0 for all sticks on all gamepads */
            mn_stickRange[ i ][ j ][ 0 ] = 0;
            mn_stickRange[ i ][ j ][ 1 ] = 0;
            }
        
        }


    
    /* First, setup PS Dualshock 4 controller */
    
    mn_jsButtonToButtonMap[ ps4Gamepad ][  0 ]  =  MGN_BUTTON_PS_X;
    mn_jsButtonToButtonMap[ ps4Gamepad ][  1 ]  =  MGN_BUTTON_PS_CIRCLE;
    mn_jsButtonToButtonMap[ ps4Gamepad ][  2 ]  =  MGN_BUTTON_PS_TRIANGLE;
    mn_jsButtonToButtonMap[ ps4Gamepad ][  3 ]  =  MGN_BUTTON_PS_SQUARE;
    mn_jsButtonToButtonMap[ ps4Gamepad ][  4 ]  =  MGN_BUTTON_L1;
    mn_jsButtonToButtonMap[ ps4Gamepad ][  5 ]  =  MGN_BUTTON_R1;
    mn_jsButtonToButtonMap[ ps4Gamepad ][  6 ]  =  MGN_BUTTON_L2;
    mn_jsButtonToButtonMap[ ps4Gamepad ][  7 ]  =  MGN_BUTTON_R2;
    mn_jsButtonToButtonMap[ ps4Gamepad ][  8 ]  =  MGN_BUTTON_PS_SHARE;
    mn_jsButtonToButtonMap[ ps4Gamepad ][  9 ]  =  MGN_BUTTON_PS_OPTIONS;
    mn_jsButtonToButtonMap[ ps4Gamepad ][ 10 ]  =  MGN_BUTTON_PS_PS;
    mn_jsButtonToButtonMap[ ps4Gamepad ][ 11 ]  =  MGN_BUTTON_STICK_LEFT_PRESS;
    mn_jsButtonToButtonMap[ ps4Gamepad ][ 12 ]  =  MGN_BUTTON_STICK_RIGHT_PRESS;

    /* thumb sticks and triggers don't map to buttons (L2 and R2 are already
       reported as buttons by PS controller) */
    for( j = 0;
         j < 6;
         j ++ ) {
        mn_jsStickToButtonMap[ ps4Gamepad ][ j ][ 0 ]  =  MGN_BUTTON_NONE;
        mn_jsStickToButtonMap[ ps4Gamepad ][ j ][ 1 ]  =  MGN_BUTTON_NONE;
        }
    
    /* map d-pad "stick" positive/negative directions to Mingin d-pad buttons */
    mn_jsStickToButtonMap[ ps4Gamepad ][ 6 ][ 0 ]  =  MGN_BUTTON_DPAD_LEFT;
    mn_jsStickToButtonMap[ ps4Gamepad ][ 6 ][ 1 ]  =  MGN_BUTTON_DPAD_RIGHT;
    mn_jsStickToButtonMap[ ps4Gamepad ][ 7 ][ 0 ]  =  MGN_BUTTON_DPAD_UP;
    mn_jsStickToButtonMap[ ps4Gamepad ][ 7 ][ 1 ]  =  MGN_BUTTON_DPAD_DOWN;

    mn_jsStickToStickMap[ ps4Gamepad ][ 0 ]  =  MGN_STICK_LEFT_X;
    mn_jsStickToStickMap[ ps4Gamepad ][ 1 ]  =  MGN_STICK_LEFT_Y;
    mn_jsStickToStickMap[ ps4Gamepad ][ 2 ]  =  MGN_STICK_LEFT_TRIGGER;
    mn_jsStickToStickMap[ ps4Gamepad ][ 3 ]  =  MGN_STICK_RIGHT_X;
    mn_jsStickToStickMap[ ps4Gamepad ][ 4 ]  =  MGN_STICK_RIGHT_Y;
    mn_jsStickToStickMap[ ps4Gamepad ][ 5 ]  =  MGN_STICK_RIGHT_TRIGGER;
    mn_jsStickToStickMap[ ps4Gamepad ][ 6 ]  =  MGN_STICK_DPAD_X;
    mn_jsStickToStickMap[ ps4Gamepad ][ 7 ]  =  MGN_STICK_DPAD_Y;

    /* all 8 sticks on PS4 controller have same range */
    for( j =  0;
         j <= 7;
         j ++ ) {
        
        MinginStick s  =  mn_jsStickToStickMap[ ps4Gamepad ][ j ];

        mn_stickPresent[ ps4Gamepad ][ s ]       =       1;
        mn_stickRange  [ ps4Gamepad ][ s ][ 0 ]  =  -32767;
        mn_stickRange  [ ps4Gamepad ][ s ][ 1 ]  =   32767;
        }


    /* Next, setup XBox 360 controller */
        
    mn_jsButtonToButtonMap[ xboxGamepad ][  0 ]  =  MGN_BUTTON_XBOX_A;
    mn_jsButtonToButtonMap[ xboxGamepad ][  1 ]  =  MGN_BUTTON_XBOX_B;
    mn_jsButtonToButtonMap[ xboxGamepad ][  2 ]  =  MGN_BUTTON_XBOX_X;
    mn_jsButtonToButtonMap[ xboxGamepad ][  3 ]  =  MGN_BUTTON_XBOX_Y;
    mn_jsButtonToButtonMap[ xboxGamepad ][  4 ]  =  MGN_BUTTON_L1;
    mn_jsButtonToButtonMap[ xboxGamepad ][  5 ]  =  MGN_BUTTON_R1;
    /* xbox360 doesn't send button press/release events for LT and RT triggers */

    if( mn_steamDeck ) {
       /* all controls are XB360 controlls on SteamDeck except for these
          two (Back becomes View and Start becomes Menu ) */
        mn_jsButtonToButtonMap[ xboxGamepad ][  6 ]  =  MGN_BUTTON_STEAM_VIEW;
        mn_jsButtonToButtonMap[ xboxGamepad ][  7 ]  =  MGN_BUTTON_STEAM_MENU;
        }
    else {
        mn_jsButtonToButtonMap[ xboxGamepad ][  6 ]  =  MGN_BUTTON_XBOX_BACK;
        mn_jsButtonToButtonMap[ xboxGamepad ][  7 ]  =  MGN_BUTTON_XBOX_START;
        }
    
    mn_jsButtonToButtonMap[ xboxGamepad ][  8 ]  =  MGN_BUTTON_XBOX_GUIDE;
    mn_jsButtonToButtonMap[ xboxGamepad ][  9 ]  =  MGN_BUTTON_STICK_LEFT_PRESS;
    mn_jsButtonToButtonMap[ xboxGamepad ][ 10 ]  =  MGN_BUTTON_STICK_RIGHT_PRESS;

    /* thumb sticks and triggers don't map to buttons (L2 and R2 are already
       reported as buttons by PS controller) */
    for( j = 0;
         j < 6;
         j ++ ) {
        mn_jsStickToButtonMap[ xboxGamepad ][ j ][ 0 ]  =  MGN_BUTTON_NONE;
        mn_jsStickToButtonMap[ xboxGamepad ][ j ][ 1 ]  =  MGN_BUTTON_NONE;
        }
    
    /* map d-pad "stick" positive/negative directions to Mingin d-pad buttons */
    mn_jsStickToButtonMap[ xboxGamepad ][ 6 ][ 0 ]  =  MGN_BUTTON_DPAD_LEFT;
    mn_jsStickToButtonMap[ xboxGamepad ][ 6 ][ 1 ]  =  MGN_BUTTON_DPAD_RIGHT;
    mn_jsStickToButtonMap[ xboxGamepad ][ 7 ][ 0 ]  =  MGN_BUTTON_DPAD_UP;
    mn_jsStickToButtonMap[ xboxGamepad ][ 7 ][ 1 ]  =  MGN_BUTTON_DPAD_DOWN;

    /* clear all stick threshold maps to MGN_BUTTON_NONE
       We re-map the triggers as a special case below */
    for( j =  0;
         j <= 7;
         j ++ ) {
        mn_jsStickThresholdToButtonMap[ xboxGamepad ][ j ] = MGN_BUTTON_NONE;
        }
    
    /* map LT/RT trigger "sticks" to button presses */
    mn_jsStickThresholdToButtonMap[ xboxGamepad ][ 2 ]  =  MGN_BUTTON_L2;
    mn_jsStickThresholdToButtonMap[ xboxGamepad ][ 5 ]  =  MGN_BUTTON_R2;

    /* set thresholds just above max negative value reported by these triggers */
    mn_jsStickThresholdToButtonThresholds[ xboxGamepad ][ 2 ]  =  -32766;
    mn_jsStickThresholdToButtonThresholds[ xboxGamepad ][ 5 ]  =  -32766;

    
    mn_jsStickToStickMap[ xboxGamepad ][ 0 ]  =  MGN_STICK_LEFT_X;
    mn_jsStickToStickMap[ xboxGamepad ][ 1 ]  =  MGN_STICK_LEFT_Y;
    mn_jsStickToStickMap[ xboxGamepad ][ 2 ]  =  MGN_STICK_LEFT_TRIGGER;
    mn_jsStickToStickMap[ xboxGamepad ][ 3 ]  =  MGN_STICK_RIGHT_X;
    mn_jsStickToStickMap[ xboxGamepad ][ 4 ]  =  MGN_STICK_RIGHT_Y;
    mn_jsStickToStickMap[ xboxGamepad ][ 5 ]  =  MGN_STICK_RIGHT_TRIGGER;
    mn_jsStickToStickMap[ xboxGamepad ][ 6 ]  =  MGN_STICK_DPAD_X;
    mn_jsStickToStickMap[ xboxGamepad ][ 7 ]  =  MGN_STICK_DPAD_Y;

    /* all 8 sticks on XBox360 controller have same range */
    for( j =  0;
         j <= 7;
         j ++ ) {
        
        MinginStick s  =  mn_jsStickToStickMap[ xboxGamepad ][ j ];

        mn_stickPresent[ xboxGamepad ][ s ]       =       1;
        mn_stickRange  [ xboxGamepad ][ s ][ 0 ]  =  -32767;
        mn_stickRange  [ xboxGamepad ][ s ][ 1 ]  =   32767;
        }

    }



static int mn_getGamepadIndex( const char  *inIDString ) {

    int i  =  MGN_FIRST_GAMEPAD;
    
    while( i < MGN_NUM_GAMEPADS ) {
        if(  mn_stringStartsWith( inIDString,
                                  mn_gamepadIDStrings[ i ] ) ) {
            return i;
            }
        i ++;
        }
    
    return -1;
    }



/*
  Returns static string.

  Only indexes 0..9 supported.
*/
static const char *mn_getJSPath( int  inIndex ) {

    static  char  pathString[15]  = "/dev/input/js0";

    int  digitPos  =  13;

    
    pathString[ digitPos ] = (char)( '0' + inIndex );
    
    return pathString;
    }



static int mn_openActiveGamepad( void ) {

    int   fd;
    char  name[ 128 ];
    int   i             =  0;
    int   result;

    
    /* init name buffer to avoid valgrind errors */
    for( i = 0;
         i < 128;
         i ++ ) {
        name[ i ] = '\0';
        }
    
    /* whenever we open or re-open a gamepad, zero out our stick positions */
    for( i = 0;
         i < MGN_NUM_STICKS;
         i ++ ) {
        
        mn_stickPosition[ i ] = 0;
        mn_stickMinSeenPosition[ i ] = 0;
        mn_stickMaxSeenPosition[ i ] = 0;
        }

    for( i =  0;
         i <= 9;
         i ++ ) {
        
        fd = open( mn_getJSPath( i ),
                   O_RDONLY | O_NONBLOCK );

        if( fd != -1 ) {
            /* opened a joystick device */

            /* does it match one of our strings? */

            result = ioctl( fd,
                            JSIOCGNAME( sizeof( name ) ),
                            name );

            if( result >= 0 ) {
                
                int gamepadIndex  =
                    mn_getGamepadIndex( name );

                if( gamepadIndex != -1 ) {

                    mingin_log( "Active gamepad opened: " );
                    mingin_log( name );
                    mingin_log( "\n" );
                    
                    mn_activeGamepad = gamepadIndex;

                    return fd;
                    }
                }

            /* not a match */
            close( fd );
            }
        }

    /* got through all of /dev/input/js0 through /dev/input/js9
       without finding one */

    mn_activeGamepad = MGN_NO_GAMEPAD;

    return -1;
    }


    



static char *mn_linuxGetFilePath( const char  *inFolderName,
                                  const char  *inFileName ) {
    
    enum{  MAX_PATH_LEN  =  255,
           NUM_BUFFERS   =    2   };

    static  int   curBuffer  = 0;
    
    static  char  buffer[ NUM_BUFFERS ][ MAX_PATH_LEN + 1 ];

    
    int  i  =  0;
    int  j  =  0;

    
    curBuffer ++;

    if( curBuffer >= NUM_BUFFERS ) {
        curBuffer = 0;
        }
    
    while( i < MAX_PATH_LEN
           &&
           inFolderName[i] != '\0' ) {
        
        buffer[curBuffer][i] = inFolderName[i];
        i++;
        }
    
    /* now separator */
    if( i < MAX_PATH_LEN ) {
        buffer[curBuffer][i] = '/';
        i++;
        }
    
    while( i < MAX_PATH_LEN
           &&
           inFileName[j] != '\0' ) {
        
        buffer[curBuffer][i] = inFileName[j];
        i++;
        j++;
        }

    /* now terminate */
    if( i < MAX_PATH_LEN ) {
        buffer[curBuffer][i] = '\0';
        }
    
    return buffer[curBuffer];
    }



static int mn_linuxFileOpenRead( const char  *inFolderName,
                                 const char  *inFileName,
                                 int         *outTotalBytes ) {
    struct stat   statStruct;
    int           fd;
    char         *path         =  mn_linuxGetFilePath( inFolderName,
                                                       inFileName );

    *outTotalBytes = 0;
    
    if( stat( path, &statStruct ) == 0 ) {
        
        *outTotalBytes = (int)( statStruct.st_size );
        }
    else {
        /* stat failed, file does not exist */
        return -1;
        }
    
    fd = open( path,
               O_RDONLY );

    return fd;
    }



static int mn_linuxFileOpenWrite( const char  *inFolderName,
                                  const char  *inFileName,
                                  char         inAppend ) {
    struct stat  statStruct;
    char         folderExists  =  0;
    int          modeFlag      =  O_TRUNC;

    if( inAppend ) {
        modeFlag = O_APPEND;
        }

    /* make sure folder exists */
    
    /* Check if the path exists and retrieve its stat */
    if( stat( inFolderName, &statStruct ) == 0 ) {
        /* use macro to check if it's a dir */
        folderExists = S_ISDIR( statStruct.st_mode );
        }
    if( ! folderExists ) {
        if( mkdir( inFolderName, 0755 ) == 0 ) {
            folderExists = 1;
            }
        }
    if( folderExists ) {
        
        char  *path  =  mn_linuxGetFilePath( inFolderName,
                                             inFileName );
        
        /* file is readable and writeable by user, but not executable */
        int    fd    =  open( path,
                              O_CREAT | O_WRONLY | modeFlag,
                              (S_IRUSR | S_IWUSR) );

        return fd;
        }
    else {
        return -1;
        }
    }



static char mn_linuxFileWrite( int                   inFD,
                               int                   inNumBytesToWrite,
                               const unsigned char  *inByteBuffer ) {
    
    int  numWritten  =  0;
    
    while( numWritten < inNumBytesToWrite ) {
        size_t   numLeftToWrite      =  (size_t)( inNumBytesToWrite -
                                                  numWritten );
        ssize_t  numWrittenThisTime  =  write( inFD,
                                               &( inByteBuffer[ numWritten ] ),
                                               numLeftToWrite );
        if( numWrittenThisTime == -1 ) {

            if( errno == EINTR ) {
                /* write failed due to an interrupt, keep trying */
                continue;
                }

            /* write failed for some other reason, return error */
            return 0;
            }

        if( numWrittenThisTime == 0 ) {
            /* write didn't return an error, but 0 bytes were written.
               treat this as an error (so we don't loop forever if we're
               stuck not making progress)  */
            return 0;
            }
        
        numWritten += (int)numWrittenThisTime;
        }

    return 1;
    }



static int mn_linuxFileRead( int             inFD,
                             int             inNumBytesToRead,
                             unsigned char  *inByteBuffer ) {
    int  numRead  =  0;
    
    while( numRead < inNumBytesToRead ) {
        size_t   numLeftToRead    =  (size_t)( inNumBytesToRead - numRead );
        
        ssize_t  numReadThisTime  =  read( inFD,
                                           &( inByteBuffer[numRead] ),
                                           numLeftToRead );

        if( numReadThisTime == 0 ) {
            /* truly reached end of file */
            return numRead;
            }
        else if( numReadThisTime == -1 ) {
            /* error on read */
            return -1;
            }
        numRead += (int)numReadThisTime;
        }

    return numRead;
    }



static char mn_linuxFileSeek( int  inFD,
                              int  inAbsoluteBytePosition ) {

    off_t  offset  =  lseek( inFD,
                             inAbsoluteBytePosition,
                             SEEK_SET );
    
    if( offset == (off_t)( -1 ) ) {
        return 0;
        }
    return 1;
    }



static int mn_linuxFileGetPos( int  inFD ) {
    
    off_t  offset  =  lseek( inFD,
                             0,
                             SEEK_CUR );
    
    if( offset == (off_t)( -1 ) ) {
        return -1;
        }
    return (int)offset;
    }



int mingin_startWritePersistData( const char  *inStoreName ) {
    return mn_linuxFileOpenWrite( mn_settingsDirName,
                                  inStoreName,
                                  0 );
    }



int mingin_startAppendPersistData( const char  *inStoreName ) {
    return mn_linuxFileOpenWrite( mn_settingsDirName,
                                  inStoreName,
                                  1 );
    }


#define  MN_FILE_BUFFER_SIZE  4096

typedef struct MinginBufferedFile {

        int            fd;

        unsigned char  buffer[ MN_FILE_BUFFER_SIZE ];

        int            inPos;
        int            outPos;
        
    } MinginBufferedFile;

#define  MN_MAX_NUM_BUFFERED_FILES  1000

static  MinginBufferedFile  mnBufferedFiles[ MN_MAX_NUM_BUFFERED_FILES ];

static  int                 mnNumBufferedFiles  =  0;



int mingin_startReadPersistData( const char  *inStoreName,
                                 int         *outTotalBytes ) {
    int  fd;
    int  handle;

    if( mnNumBufferedFiles >= MN_MAX_NUM_BUFFERED_FILES ) {
        mingin_log( "Mingin:  too many open files.\n" );
        
        return -1;
        }

    fd =  mn_linuxFileOpenRead( mn_settingsDirName,
                                inStoreName,
                                outTotalBytes );

    if( fd < 0 ) {
        return fd;
        }

    handle = mnNumBufferedFiles;
    
    mnNumBufferedFiles ++;
    
    mnBufferedFiles[ handle ].fd = fd;
    mnBufferedFiles[ handle ].inPos = 0;
    mnBufferedFiles[ handle ].outPos = 0;

    return handle;
    }



char mingin_writePersistData( int                   inStoreWriteHandle,
                              int                   inNumBytesToWrite,
                              const unsigned char  *inByteBuffer ) {
    
    return mn_linuxFileWrite( inStoreWriteHandle,
                              inNumBytesToWrite,
                              inByteBuffer );
    }



int mingin_readPersistData( int             inStoreReadHandle,
                            int             inNumBytesToRead,
                            unsigned char  *inByteBuffer ) {

    int  i       =  0;
    int  inPos   =  mnBufferedFiles[ inStoreReadHandle ].inPos;
    int  outPos  =  mnBufferedFiles[ inStoreReadHandle ].outPos;
    
    while( inPos < outPos
           &&
           i < inNumBytesToRead ) {

        inByteBuffer[ i ] =
            mnBufferedFiles[ inStoreReadHandle ].buffer[ inPos ];
        
        inPos ++;
        i     ++;
        }

    if( inPos == outPos ) {
        /* buffer data fully consumed */
        inPos = 0;
        outPos = 0;
        }

    if( i < inNumBytesToRead ) {

        int  numRead  =
            mn_linuxFileRead( mnBufferedFiles[ inStoreReadHandle ].fd,
                              inNumBytesToRead - i,
                              &( inByteBuffer[ i ] ) );

        if( numRead == -1 ) {
            return -1;
            }
        i += numRead;
        }

    if( i == inNumBytesToRead
        &&
        i < MN_FILE_BUFFER_SIZE
        &&
        outPos == 0 ) {
        /* small completed read
           read to fill buffer */
        int  numRead  =
            mn_linuxFileRead(
                mnBufferedFiles[ inStoreReadHandle ].fd,
                MN_FILE_BUFFER_SIZE,
                mnBufferedFiles[ inStoreReadHandle ].buffer );

        if( numRead != -1 ) {
            outPos = numRead;
            }
        }

    mnBufferedFiles[ inStoreReadHandle ].inPos  = inPos;
    mnBufferedFiles[ inStoreReadHandle ].outPos = outPos;
    

    return i;
    }



char mingin_seekPersistData( int  inStoreReadHandle,
                             int  inAbsoluteBytePosition ) {

    mnBufferedFiles[ inStoreReadHandle ].inPos  = 0;
    mnBufferedFiles[ inStoreReadHandle ].outPos = 0;
    
    
    return mn_linuxFileSeek( mnBufferedFiles[ inStoreReadHandle ].fd,
                             inAbsoluteBytePosition );
    }



int mingin_getPersistDataPosition( int  inStoreReadHandle ) {
    int  pos  =  mn_linuxFileGetPos( mnBufferedFiles[ inStoreReadHandle ].fd );

    if( pos < 0 ) {
        return pos;
        }

    return pos - ( mnBufferedFiles[ inStoreReadHandle ].outPos -
                   mnBufferedFiles[ inStoreReadHandle ].inPos );
    }



void mingin_endWritePersistData( int  inStoreWriteHandle ) {
    close( inStoreWriteHandle );
    }



void mingin_endReadPersistData( int  inStoreReadHandle ) {
    close( mnBufferedFiles[ inStoreReadHandle ].fd );
    }



void mingin_deletePersistData( const char  *inStoreName ) {
    
    char  *path  =  mn_linuxGetFilePath( mn_settingsDirName,
                                         inStoreName );
    
    unlink( path );
    }



char mingin_renamePersistData( const char  *inStoreName,
                               const char  *inStoreNewName ) {

    char  *pathOld  =  mn_linuxGetFilePath( mn_settingsDirName, inStoreName );
    char  *pathNew  =  mn_linuxGetFilePath( mn_settingsDirName, inStoreNewName );

    int    result   =  rename( pathOld, pathNew );

    if( result == 0 ) {
        return 1;
        }
    else {
        return 0;
        }
    }



/* including \0 termination */
#define  MINGIN_BULK_NAME_MAX_LENGTH  128

typedef struct MinginBulkChangeRecord {
        
        char    bulkName[ MINGIN_BULK_NAME_MAX_LENGTH ];
        
        time_t  modTime;
        
    } MinginBulkChangeRecord;



static  MinginBulkChangeRecord  mn_bulkChangeRecords
                                    [ MINGIN_MAX_NUM_BULK_CHANGE_RECORDS ];

static  int                     mn_numBulkChangeRecords      =  0;
static  time_t                  mn_latestBulkChangeModTime   =  0;
static  char                    mn_bulkChangeOverflowLogged  =  0;


/* note that in many circumstances, mn_latestBulkChangeModTime is sufficient
   to track when any bulk data file changes, since a file will become
   newer than the latest file when it is updated.

   If we're only updating one file at a time, and the game client is
   checking modified status fast enough to not miss any of these changes,
   mn_latestBulkChangeModTime will not miss anything.

   However, in cases where multiple files are being updated before
   the game client checks for file modifications, some files might be missed.

   This is why keeping one record per file is ideal, if we can.  However,
   we don't want to waste static memory space with a huge buffer of these
   to cover all cases.
*/



static void mn_logModTime( const char  *inBulkName ) {

    int          i;
    int          foundI     =  -1;
    struct stat  fileStat;
    const char  *path       =  mn_linuxGetFilePath( mn_bulkDataDirName,
                                                    inBulkName );

    if( stat( path,
              & fileStat ) != 0 ) {

        mingin_log( "Failed to get mod time for bulk data file: " );
        mingin_log( inBulkName );
        mingin_log( "\n" );
        
        return;
        }

    
    /* update our global latest mod time */
    
    if( fileStat.st_mtime > mn_latestBulkChangeModTime ) {
        mn_latestBulkChangeModTime = fileStat.st_mtime;
        }

    
    for( i = 0;
         i < mn_numBulkChangeRecords;
         i ++ ) {

        if( mn_stringsEqualLimit(
                inBulkName,
                mn_bulkChangeRecords[ i ].bulkName,
                MINGIN_BULK_NAME_MAX_LENGTH ) ) {

            foundI = i;
            break;
            }
        }

    if( foundI == -1 ) {
        /* no existing record, try to make a new one */
        
        if( mn_numBulkChangeRecords == MINGIN_MAX_NUM_BULK_CHANGE_RECORDS ) {
            /* no room for new record */

            if( ! mn_bulkChangeOverflowLogged ) {
                /* only log once, to avoid flooding log with tons
                   of messages if a game opens lots of bulk data files */
                mingin_log( "Mingin:  Ran out of room in static "
                            "bulkChangeRecord array, "
                            "rapid-fire changes to bulk data files may result "
                            "in some changes being missed.\n" );
                
                mn_bulkChangeOverflowLogged = 1;
                }
            
            return;
            }

        foundI = mn_numBulkChangeRecords;

        mn_bulkChangeRecords[ foundI ].modTime = 0;

        /* copy name into record */
        i = 0;
        while( i < MINGIN_BULK_NAME_MAX_LENGTH - 1
               &&
               inBulkName[i] != '\0' ) {
            
            mn_bulkChangeRecords[ foundI ].bulkName[i] = inBulkName[i];
            i ++;
            }

        /* terminate */
        mn_bulkChangeRecords[ foundI ].bulkName[i] = '\0';
        
        mn_numBulkChangeRecords ++;
        }

    if( foundI != -1 ) {
        /* update found (or new) record with mod time */
        mn_bulkChangeRecords[ foundI ].modTime = fileStat.st_mtime;
        }
    }



int mingin_startReadBulkData( const char  *inBulkName,
                              int         *outTotalBytes ) {
    
    mn_logModTime( inBulkName );
    
    return mn_linuxFileOpenRead( mn_bulkDataDirName,
                                 inBulkName,
                                 outTotalBytes );
    }



typedef struct MinginBulkReadBuffer {
        
        int             bulkDataHandle;

        int             bufferSize;

        unsigned char  *buffer;

        /* spot in the ring buffer where the next byte produced by the
           producer will go */
        int             producerPos;

        /* spot in the ring buffer where the next byte read by the consumer
           will come from */
        int             consumerPos;

        /* where the producer will read the next byte from in the bulk
           data resource the next time it tries to read bytes */
        int             nextProducerResourcePos;

        /* when the consumer consumes the byte at consumerPos,
           where did this byte come from in the bulk data resource? */
        int             nextConsumerResourcePos;

        char            endOfFileReached;
        
    } MinginBulkReadBuffer;



#define  MINGIN_MAX_BULK_READ_BUFFERS  16

static  MinginBulkReadBuffer  mn_bulkReadBuffers[ MINGIN_MAX_BULK_READ_BUFFERS ];

static  int                   mn_numBulkReadBuffers    =  0;
static  char                  mn_bulkReadThreadLive    =  0;
static  char                  mn_bulkReadMutexesLive   =  0;
/* this mutex protects the bulk buffer data structure */
static  pthread_mutex_t       mn_bulkBufferMutex;
/* this mutext protects file operations on the underlying files */
static  pthread_mutex_t       mn_bulkFileOpsMutex;
static  pthread_cond_t        mn_bulkCanWriteCondition;
static  pthread_t             mn_bulkReadThread;



static void mn_lockBulkBuffers( void ) {
    
    int  result;

    if( ! mn_bulkReadMutexesLive ) {
        return;
        }
    
    result = pthread_mutex_lock( &mn_bulkBufferMutex );

    if( result != 0 ) {
        mingin_log( "Failed to lock bulk read mutex\n" );
        }
    }



static void mn_unlockBulkBuffers( void ) {
    
    int  result;

    if( ! mn_bulkReadMutexesLive ) {
        return;
        }

    result = pthread_mutex_unlock( &mn_bulkBufferMutex );

    if( result != 0 ) {
        mingin_log( "Failed to unlock bulk read mutex\n" );
        }
    }



static void mn_lockBulkFileOps( void ) {
    
    int  result;

    if( ! mn_bulkReadMutexesLive ) {
        return;
        }

    result = pthread_mutex_lock( &mn_bulkFileOpsMutex );

    if( result != 0 ) {
        mingin_log( "Failed to lock bulk file operations mutex\n" );
        }
    }



static void mn_unlockBulkFileOps( void ) {
    
    int  result;

    if( ! mn_bulkReadMutexesLive ) {
        return;
        }

    result = pthread_mutex_unlock( &mn_bulkFileOpsMutex );

    if( result != 0 ) {
        mingin_log( "Failed to unlock bulk file operations mutex\n" );
        }
    }



/* returns 0 if no buffer exists for this handle */
static MinginBulkReadBuffer *mn_getBulkReadBuffer( int  inBulkDataHandle ) {

    int  i;
    
    for( i = 0;
         i < mn_numBulkReadBuffers;
         i ++ ) {

        if( mn_bulkReadBuffers[ i ].bulkDataHandle == inBulkDataHandle ) {

            return &( mn_bulkReadBuffers[ i ] );
            }
        }
    
    return 0;
    }


/*
  must call mn_lockBulkBuffers() before calling

  This call will unlock before returning.

  returns
     1  if something read
     0  if the buffer was full OR there was nothing left to read in file */
static char mn_processBulkReadBuffer( MinginBulkReadBuffer *inBuffer ) {
    
    enum{  BUFFER_SIZE             =  512 };
    int    ourDesiredResourcePos;
    int    maxNumReadBytes;
    int    truePos;
    int    numRead;
    int    i;
    int    p;
    int    bulkDataHandle;
    
    static  unsigned char  buffer[ BUFFER_SIZE ];

    
    if( inBuffer->producerPos    ==  inBuffer->consumerPos - 1
        ||
        ( inBuffer->consumerPos  ==  0
          &&
          inBuffer->producerPos  ==  inBuffer->bufferSize - 1 ) ) {

        /* consumer is behind, producer is nipping at consumer's
           heels, no room to read more */
        mn_unlockBulkBuffers();
        
        return 0;
        }

    ourDesiredResourcePos = inBuffer->nextProducerResourcePos;

    if( inBuffer->producerPos < inBuffer->consumerPos ) {
        maxNumReadBytes = inBuffer->consumerPos - inBuffer->producerPos - 1;
        }
    else if( inBuffer->producerPos >= inBuffer->consumerPos ) {
        /* include wrap-around in room left */
        maxNumReadBytes = inBuffer->bufferSize - inBuffer->producerPos
                          + inBuffer->consumerPos
                          - 1;
        }


    if( maxNumReadBytes > BUFFER_SIZE ) {
        maxNumReadBytes = BUFFER_SIZE;
        }


    /* keep this lock while thread is working with bulkDataHandle
       to make sure it isn't seeked or read or closed out from under us */
    mn_lockBulkFileOps();
    
    bulkDataHandle = inBuffer->bulkDataHandle;
    
    mn_unlockBulkBuffers();

    
    
    truePos = mn_linuxFileGetPos( bulkDataHandle );

    if( truePos == -1 ) {
        mingin_log( "Failed to get position from buffered bulk resource.\n" );
        mn_unlockBulkFileOps();
        return 0;
        }

    if( truePos != ourDesiredResourcePos ) {
        /* need to seek */

        if( ! mn_linuxFileSeek( bulkDataHandle,
                                ourDesiredResourcePos ) ) {

            mingin_log( "Failed to seek in buffered bulk resource.\n" );
            mn_unlockBulkFileOps();
            return 0;
            }
        }

    numRead = mn_linuxFileRead( bulkDataHandle,
                                maxNumReadBytes,
                                buffer );

    if( numRead == -1 ) {
        mingin_log( "Failed to read from buffered bulk resource.\n" );
        mn_unlockBulkFileOps();
        return 0;
        }

    
    mn_unlockBulkFileOps();
    

    /* now copy into shared buffer */

    mn_lockBulkBuffers();

    /* re-get our buffer, since we had buffer structure unlocked for a bit */

    inBuffer = mn_getBulkReadBuffer( bulkDataHandle );

    if( inBuffer == 0 ) {
        /* our buffer has been destroyed while we were unlocked */
        mn_unlockBulkBuffers();
        return 0;
        }
    
    
    if( inBuffer->nextProducerResourcePos != ourDesiredResourcePos ) {
        /* file has been seeked out from under us while
           we were reading...
           do NOT put this into the buffer
           just return, and deal with this next iteration */

        mn_unlockBulkBuffers();
        return 1;
        }

    if( numRead < maxNumReadBytes ) {
        inBuffer->endOfFileReached = 1;
        }

    /* p will never catch up to consumer pos,
       because we limited our read size above to deal with this */
    p = inBuffer->producerPos;
    
    for( i = 0;
         i < numRead;
         i ++ ) {

        inBuffer->buffer[ p ] = buffer[ i ];

        p ++;

        /* wrap around */
        if( p >= inBuffer->bufferSize ) {
            p = 0;
            }
        }

    inBuffer->producerPos = p;

    inBuffer->nextProducerResourcePos = ourDesiredResourcePos + numRead;

    mn_unlockBulkBuffers();

    if( numRead > 0 ) {
        return 1;
        }
    else {
        return 0;
        }
    }
    


static void *mn_bulkReadThreadFunction( void *inArg ) {

    int    i;

    /* suppress warning, arg not needed */
    if( inArg == 0 ) {

        }
    
    mn_lockBulkBuffers();

    while( 1 ) {

        char  anyProgress = 0;

        /* we always have the lock when we head into next iteration of
           this while loop */
        
        if( ! mn_bulkReadThreadLive ) {
            
            mn_unlockBulkBuffers();
            
            return 0;
            }

        for( i = 0;
             i < mn_numBulkReadBuffers;
             i ++ ) {

            /* we must hold lock when calling */
            anyProgress =
                mn_processBulkReadBuffer( &( mn_bulkReadBuffers[ i ] ) )
                ||
                anyProgress;
            /* it unlocks when it returns */

            /* re-lock before we check mn_numBulkReadBuffers limit again */
            mn_lockBulkBuffers();
            }

        /* when we come out of the loop, we have the lock */
        
        if( ! anyProgress ) {
            /* all buffers are full, waiting for consumer to read more */

            /* sleep until some consumer signals us */

            if( ! mn_bulkReadThreadLive ) {
                /* but not if our thread has ended */
                mn_unlockBulkBuffers();
            
                return 0;
                }
            
            /* this sleeps until signal happens and then auto
               re-aquires the mutex */
            pthread_cond_wait( &mn_bulkCanWriteCondition,
                               &mn_bulkBufferMutex );

            /* when we wait up from wait, we have the mutex locked again
               keep it locked as we head into next iteration of while loop */
            }
        }
    }


static void mn_setupBulkReadThread( void ) {

    int  result;

    
    if( mn_bulkReadThreadLive ) {
        return;
        }

    mn_bulkReadMutexesLive = 0;

    if( pthread_mutex_init( &mn_bulkBufferMutex, 0 ) != 0 ) {
        /* this should never happen, pthread_mutex_init always returns 0 */

        mingin_log( "Failed to create bulk read mutex \n" );
        return;
        }

    if( pthread_mutex_init( &mn_bulkFileOpsMutex, 0 ) != 0 ) {
        /* this should never happen, pthread_mutex_init always returns 0 */

        mingin_log( "Failed to create bulk file operations mutex \n" );

        pthread_mutex_destroy( &mn_bulkBufferMutex );
        
        return;
        }

    if( pthread_cond_init( &mn_bulkCanWriteCondition, 0 ) != 0 ) {
        mingin_log( "Failed to create bulk can write condition\n" );

        pthread_mutex_destroy( &mn_bulkFileOpsMutex );
        pthread_mutex_destroy( &mn_bulkBufferMutex );
        
        return;
        }

    mn_bulkReadMutexesLive = 1;
    
    mn_bulkReadThreadLive = 1;


    result = pthread_create( & mn_bulkReadThread,
                             0,
                             & mn_bulkReadThreadFunction,
                             0 );

    
    if( result != 0 ) {
        mingin_log( "Failed to start bulk read thread.\n" );
        mn_bulkReadThreadLive = 0;
        mn_bulkReadMutexesLive = 0;

        pthread_cond_destroy( &mn_bulkCanWriteCondition );
        pthread_mutex_destroy( &mn_bulkFileOpsMutex );
        pthread_mutex_destroy( &mn_bulkBufferMutex );
        
        return;
        }

    mingin_log( "Bulk data read thread started.\n" );
    }



static void mn_endBulkReadThread( void ) {
    
    void  *threadReturnVal;
    int    result;
    
    if( ! mn_bulkReadThreadLive ) {
        return;
        }
        
    mn_lockBulkBuffers();
    mn_bulkReadThreadLive = 0;

    /* wake producer thread up if it's waiting */
    pthread_cond_signal( &mn_bulkCanWriteCondition );
    
    mn_unlockBulkBuffers();

    
    result = pthread_join( mn_bulkReadThread, &threadReturnVal );

    if( result != 0 ) {
        mingin_log( "Failed to join bulk read thread at exit\n" );
        }

    mn_bulkReadMutexesLive = 0;
    
    result = pthread_cond_destroy( &mn_bulkCanWriteCondition );

    if( result != 0 ) {
        mingin_log( "Failed to destroy bulk can write condition at exit\n" );
        }

    
    result = pthread_mutex_destroy( &mn_bulkFileOpsMutex );

    if( result != 0 ) {
        mingin_log( "Failed to destroy bulk file operations mutex at exit\n" );
        }
    

    result = pthread_mutex_destroy( &mn_bulkBufferMutex );

    if( result != 0 ) {
        mingin_log( "Failed to destroy bulk read mutex at exit\n" );
        }
        
    mingin_log( "Ended bulk read thread.\n" );
    }



void mingin_setBulkDataReadBuffer( int             inBulkDataHandle,
                                   int             inBufferSize,
                                   unsigned char  *inBuffer ) {

    MinginBulkReadBuffer  *b;
    int                    numRead;

    mn_setupBulkReadThread();

    mn_lockBulkBuffers();

    if( ! mn_bulkReadThreadLive ) {
        /* buffer thread system not up and running */
        mn_unlockBulkBuffers();
        return;
        }

    if( mn_numBulkReadBuffers >= MINGIN_MAX_BULK_READ_BUFFERS ) {
        /* full */
        mn_unlockBulkBuffers();
        return;
        }
    
    if( mn_getBulkReadBuffer( inBulkDataHandle ) != 0 ) {
        /* exists already */
        mn_unlockBulkBuffers();
        return;
        }

    b = &( mn_bulkReadBuffers[ mn_numBulkReadBuffers ] );

    b->bulkDataHandle = inBulkDataHandle;

    b->bufferSize = inBufferSize;

    b->buffer = inBuffer;

    b->producerPos = 0;
    b->consumerPos = 0;

    b->nextConsumerResourcePos = mn_linuxFileGetPos( inBulkDataHandle );

    if( b->nextConsumerResourcePos == -1 ) {
        /* failed to get pos */
        mn_unlockBulkBuffers();
        return;
        }
    
    /* pre-fill buffer */
    numRead = mn_linuxFileRead( inBulkDataHandle,
                                inBufferSize - 1,
                                inBuffer );

    if( numRead == -1 ) {
        mn_unlockBulkBuffers();
        return;
        }

    b->producerPos += numRead;
    
    b->nextProducerResourcePos = mn_linuxFileGetPos( inBulkDataHandle );
    
    if( b->nextProducerResourcePos == -1 ) {
        /* failed to get pos */
        mn_unlockBulkBuffers();
        return;
        }
    
    b->endOfFileReached = 0;

    if( numRead != inBufferSize - 1 ) {
        
        /* got to end of file on first read */
        b->endOfFileReached = 1;
        }
    
    mn_numBulkReadBuffers ++;

    mn_unlockBulkBuffers();
    }



static void mn_removeBulkDataReadBuffer( int  inBulkDataHandle ) {

    int  i;

    mn_lockBulkBuffers();
    
    for( i = 0;
         i < mn_numBulkReadBuffers;
         i ++ ) {

        if( mn_bulkReadBuffers[ i ].bulkDataHandle == inBulkDataHandle ) {

            /* found */

            /* swap last into this spot and shrink */
            
            if( i != mn_numBulkReadBuffers - 1 ) {
                
                mn_bulkReadBuffers[ i ] =
                    mn_bulkReadBuffers[ mn_numBulkReadBuffers - 1 ];
                }

            mn_numBulkReadBuffers --;
            
            mn_unlockBulkBuffers();
            
            return;
            }
        }

    /* not found */
    mn_unlockBulkBuffers();
    }



/* must call mn_lockBulkBuffers before calling
   unlocks before returning */
static int mn_bufferedBulkRead( int             inBulkDataHandle,
                                int             inNumBytesToRead,
                                unsigned char  *inByteBuffer ) {
    
    MinginBulkReadBuffer  *buffer;
    int                    c;
    int                    p;
    int                    b;
    
    buffer = mn_getBulkReadBuffer( inBulkDataHandle );

    if( buffer == 0 ) {
        mn_unlockBulkBuffers();
        return -1;
        }

    p = buffer->producerPos;
    c = buffer->consumerPos;
    b = 0;
    
    while( c != p
           &&
           b < inNumBytesToRead ) {

        inByteBuffer[ b++ ] = buffer->buffer[ c++ ];

        if( c >= buffer->bufferSize ) {
            /* wrap around */
            c = 0;
            }
        }

    buffer->consumerPos = c;
    buffer->nextConsumerResourcePos += b;
    
    if( b < inNumBytesToRead
        &&
        ! buffer->endOfFileReached ) {
        
        /* we read everything in ring buffer, and we still need more
           in this case, read from the actual underlying file
           keep lock while we do this, so that i/o thread doesn't
           try to read while we're in here */

        int  numExtra  = inNumBytesToRead - b;

        int  numRead;
        int  truePos;
        
        mn_lockBulkFileOps();

        truePos = mn_linuxFileGetPos( inBulkDataHandle );

        if( truePos == -1 ) {
            mn_unlockBulkFileOps();
            mn_unlockBulkBuffers();
            return -1;
            }
        if( truePos != buffer->nextConsumerResourcePos ) {
            /* io thread did some file reading that's not in the buffer
               yet, and changed the file position

               seek to where we actually want to be */
            
            if( ! mn_linuxFileSeek( inBulkDataHandle,
                                    buffer->nextConsumerResourcePos ) ) {
                mn_unlockBulkFileOps();
                mn_unlockBulkBuffers();
                return -1;
                }
            }
        
        numRead = mn_linuxFileRead( inBulkDataHandle,
                                    numExtra,
                                    &( inByteBuffer[ b ] ) );
        mn_unlockBulkFileOps();
        
        if( numRead == -1 ) {
            mn_unlockBulkBuffers();

            return -1;
            }
        b += numRead;

        /* keep track of where our consumer is at in the file now */
        buffer->nextConsumerResourcePos += numRead;

        /* tell io thread that it needs to read from a different
           spot in the file next time */
        buffer->nextProducerResourcePos = buffer->nextConsumerResourcePos;
        }

    if( b > 0
        &&
        ! buffer->endOfFileReached ){
        /* tell producer that there's room to write more in the buffer
           we must hold the lock while doing this */

        /* note that we do NOT do this if producer has reached the
           end of the file, since that will wake them up to do
           nothing */
        
        pthread_cond_signal( & mn_bulkCanWriteCondition );
        }

    mn_unlockBulkBuffers();

    return b;
    }


/* must call mn_lockBulkBuffers before calling
   unlocks before returning */
static char mn_bufferedBulkSeek( int  inBulkDataHandle,
                                 int  inAbsoluteBytePosition ) {

    MinginBulkReadBuffer  *buffer;

    buffer = mn_getBulkReadBuffer( inBulkDataHandle );

    if( buffer == 0 ) {
        mn_unlockBulkBuffers();
        return 0;
        }

    if( buffer->nextConsumerResourcePos == inAbsoluteBytePosition ) {
        /* already there */
        mn_unlockBulkBuffers();
        return 1;
        }
    /* an actual seek
       in this case, reset all the positions in the buffer,
       starting over with an empty buffer */

    buffer->producerPos = 0;
    buffer->consumerPos = 0;

    /* producer will seek here before its next read */
    buffer->nextProducerResourcePos = inAbsoluteBytePosition;
    buffer->nextConsumerResourcePos = inAbsoluteBytePosition;
    buffer->endOfFileReached = 0;

    /* tell producer that there's room to write more in the buffer
       since all positions reset
       we must hold the lock while doing this */
    pthread_cond_signal( & mn_bulkCanWriteCondition );

    mn_unlockBulkBuffers();
        
    return 1;
    }



/* must call mn_lockBulkBuffers before calling
   unlocks before returning */
static int mn_bufferedBulkTell( int  inBulkDataHandle ) {

    int                    pos;
    MinginBulkReadBuffer  *buffer;
    
    buffer = mn_getBulkReadBuffer( inBulkDataHandle );

    if( buffer == 0 ) {
        mn_unlockBulkBuffers();
        return -1;
        }

    pos = buffer->nextConsumerResourcePos;

    mn_unlockBulkBuffers();

    return pos;
    }



int mingin_readBulkData( int             inBulkDataHandle,
                         int             inNumBytesToRead,
                         unsigned char  *inByteBuffer ) {
    
    /* call first without locking
       if there are some buffered bulk resources,
       we don't want to slow down ALL reads for non-buffered
       resources with locking on every read */
    
    if( mn_getBulkReadBuffer( inBulkDataHandle ) ) {

        /* we know it existed, but it might not exist still
           lock and try again */

        mn_lockBulkBuffers();

        if( mn_getBulkReadBuffer( inBulkDataHandle ) ) {

            /* this will unlock before returning */
            return mn_bufferedBulkRead( inBulkDataHandle,
                                        inNumBytesToRead,
                                        inByteBuffer );
            }
        else {
            mn_unlockBulkBuffers();
            }
        }

    /* if we fell through without returning, we didn't read a
       buffered resource */
    
    return mn_linuxFileRead( inBulkDataHandle,
                             inNumBytesToRead,
                             inByteBuffer );
    }



char mingin_seekBulkData( int  inBulkDataHandle,
                          int  inAbsoluteBytePosition ) {

    /* see comments inside
           mingin_readBulkData
       for explanation of why we do things in this order */
    
    if( mn_getBulkReadBuffer( inBulkDataHandle ) ) {
        
        mn_lockBulkBuffers();

        if( mn_getBulkReadBuffer( inBulkDataHandle ) ) {
            
            return mn_bufferedBulkSeek( inBulkDataHandle,
                                        inAbsoluteBytePosition );
            }
        else {
            mn_unlockBulkBuffers();
            }
        }

    return mn_linuxFileSeek( inBulkDataHandle,
                             inAbsoluteBytePosition );
    }



int mingin_getBulkDataPosition( int  inBulkDataHandle ) {

    /* see comments inside
           mingin_readBulkData
       for explanation of why we do things in this order */

    if( mn_getBulkReadBuffer( inBulkDataHandle ) ) {
        
        mn_lockBulkBuffers();

        if( mn_getBulkReadBuffer( inBulkDataHandle ) ) {
            
            return mn_bufferedBulkTell( inBulkDataHandle );
            }
        else {
            mn_unlockBulkBuffers();
            }
        }
    
    return mn_linuxFileGetPos( inBulkDataHandle );
    }



void mingin_endReadBulkData( int  inBulkDataHandle ) {

    if( mn_getBulkReadBuffer( inBulkDataHandle ) ) {

        /* this is safe to do without locks around
           checking for existence, since the remove
           code locks and will just not find the buffer if it's
           already been removed */
        
        mn_removeBulkDataReadBuffer( inBulkDataHandle );

        
        /* wait to close until thread is done manipulating inBulkDataHandle */
        mn_lockBulkFileOps();
        
        close( inBulkDataHandle );

        mn_unlockBulkFileOps();
        }
    else {
        close( inBulkDataHandle );
        }
    }



char mingin_getBulkDataChanged( const char  *inBulkName ) {

    int          i;
    struct stat  fileStat;
    const char  *path       =  mn_linuxGetFilePath( mn_bulkDataDirName,
                                                    inBulkName );
    
    if( stat( path,
              & fileStat ) != 0 ) {

        mingin_log( "Failed to get mod time for bulk data file: " );
        mingin_log( inBulkName );
        mingin_log( "\n" );
        
        return 0;
        }

    if( fileStat.st_mtime > mn_latestBulkChangeModTime ) {
        /* file is newer than our most recent global mod time
           it definitely changed */

        /* don't update our mod time until game client calls
               mingin_startReadBulkData
           since we're tracking whether data has changed since it was last
           opened for reading
        */
        return 1;
        }
    
    

    for( i = 0;
         i < mn_numBulkChangeRecords;
         i ++ ) {

        if( mn_stringsEqual(
                inBulkName,
                mn_bulkChangeRecords[ i ].bulkName ) ) {

            /* found a match */
            if( fileStat.st_mtime > mn_bulkChangeRecords[ i ].modTime ) {
                /* newer than our record */
                return 1;
                }
            }
        }

    /* not newer than our record, or no record found.
       if no record found, that means either file hasn't been openend
       for reading before, or we have a mn_bulkChangeRecords overflow
       and can't track this file.
       In that case, we count the file as changed only if it's mod
       time is greater than our mn_latestBulkChangeModTime global mod tim.
    */
    return 0;
    }




#define  MN_SOUND_NUM_CHANNELS                2
#define  MN_SOUND_BUFFER_NUM_SAMPLE_FRAMES  512

static  char                mn_soundOpen                =      0;
static  snd_pcm_t          *mn_alsaPCMHandle            =      0;
static  unsigned int        mn_sampleRate               =  44100;
static  unsigned int        mn_startupSilentFrames      =   1536;
static  unsigned int        mn_startupSilentFramesLeft  =      0;
static  snd_pcm_uframes_t   mn_sampleFramesInPeriod     =
                                             MN_SOUND_BUFFER_NUM_SAMPLE_FRAMES;
static  pthread_t           mn_audioThread;
static  pthread_mutex_t     mn_audioMutex;
static  char                mn_audioMutexLive           =      0;

/* 2 bytes per sample (S16 LE) */
static  unsigned char  mn_sampleBuffer[ MN_SOUND_BUFFER_NUM_SAMPLE_FRAMES
                                        * 2
                                        * MN_SOUND_NUM_CHANNELS ];


static void mn_soundCleanup( void ) {
    if( mn_alsaPCMHandle != 0 ) {
        snd_pcm_drain( mn_alsaPCMHandle );
        snd_pcm_close( mn_alsaPCMHandle );

        snd_config_update_free_global();
        
        mn_alsaPCMHandle = 0;
        }
    mn_soundOpen = 0;
    }



static void mn_openSound( void ) {

    int                    result;
    unsigned int           alsaPeriods      =  2;
    int                    dir;
    snd_pcm_hw_params_t   *hwParams;
    snd_pcm_sw_params_t   *swParams;
    enum{                  MAX_PARAMS_SIZE  =  2048 };
    
    static  unsigned char  alsaParamsBuffer[ MAX_PARAMS_SIZE ];

    
    mn_startupSilentFramesLeft = mn_startupSilentFrames;
    
    if( snd_pcm_hw_params_sizeof() > MAX_PARAMS_SIZE ) {
        mingin_log( "ALSA hardware parameters structure bigger than expected, "
                    "opening audio device failed.\n" );
        return;
        }

    if( snd_pcm_sw_params_sizeof() > MAX_PARAMS_SIZE ) {
        mingin_log( "ALSA software parameters structure bigger than expected, "
                    "opening audio device failed.\n" );
        return;
        }

    /* use same static buffer for both hardware and software params
       since we set up hardware first, and then can re-init the buffer
       as software params later */
    hwParams = (snd_pcm_hw_params_t*) alsaParamsBuffer;
    swParams = (snd_pcm_sw_params_t*) alsaParamsBuffer;
    
    
    result = snd_pcm_open( &mn_alsaPCMHandle,
                           "default",
                           SND_PCM_STREAM_PLAYBACK,
                           SND_PCM_NONBLOCK );
    if( result < 0 ) {
        mingin_log( "Failed to open default ALSA sound device\n" );
        mn_soundCleanup();
        return;
        }

    /* setup params and fill with default values */  
    snd_pcm_hw_params_any( mn_alsaPCMHandle,
                           hwParams );

    if( snd_pcm_hw_params_set_access( mn_alsaPCMHandle,
                                      hwParams,
                                      SND_PCM_ACCESS_RW_INTERLEAVED) < 0 ) {
        mingin_log( "Failed to set ALSA parameter access "
                    "mode to RW Interleaved\n" );
        mn_soundCleanup();
        return;
        }

    if( snd_pcm_hw_params_set_format( mn_alsaPCMHandle,
                                      hwParams,
                                      SND_PCM_FORMAT_S16_LE ) < 0 ) {
        mingin_log( "Failed to set ALSA format to PCM S16 LE\n" );
        mn_soundCleanup();
        return;
        }
    
    if( snd_pcm_hw_params_set_channels( mn_alsaPCMHandle,
                                        hwParams,
                                        MN_SOUND_NUM_CHANNELS ) < 0 ) {
        mingin_log( "Failed to set ALSA format to 2 channels\n" );
        mn_soundCleanup();
        return;
        }

    dir = 0;
    if( snd_pcm_hw_params_set_rate_near( mn_alsaPCMHandle,
                                         hwParams,
                                         &mn_sampleRate,
                                         &dir ) < 0 ) {
        mingin_log( "Failed to set ALSA sample rate near 44100\n" );
        mn_soundCleanup();
        return;
        }

    dir = 0;
    if( snd_pcm_hw_params_set_period_size_near( mn_alsaPCMHandle,
                                                hwParams,
                                                &mn_sampleFramesInPeriod,
                                                &dir ) < 0 ) {
        mingin_log( "Failed to set ALSA sample buffer size near 512\n" );
        mn_soundCleanup();
        return;
        }

    if( snd_pcm_hw_params_set_periods_near( mn_alsaPCMHandle,
                                            hwParams,
                                            &alsaPeriods,
                                            &dir ) < 0 ) {
        mingin_log( "Failed to set ALSA to >= 1 period per buffer\n" );
        mn_soundCleanup();
        return;
        }
    
                                            
    
    /* write parameters */
    if( snd_pcm_hw_params( mn_alsaPCMHandle,
                           hwParams ) < 0 ) {
        mingin_log( "Failed to write ALSA hardware parameters\n" );
        mn_soundCleanup();
        return;
        }
    

    if( snd_pcm_sw_params_current( mn_alsaPCMHandle,
                                   swParams ) < 0 ) {
        mingin_log( "Failed to get ALSA software parameters\n" );
        mn_soundCleanup();
        return;
        }
    

    /* Start only when the first buffer is full, to prevent underruns at
       startup */
    if( snd_pcm_sw_params_set_start_threshold(
            mn_alsaPCMHandle,
            swParams,
            alsaPeriods * mn_sampleFramesInPeriod ) < 0 ) {
        
        mingin_log( "Failed to set ALSA start threshold\n" );
        mn_soundCleanup();
        return;
        }

    
    if( snd_pcm_sw_params( mn_alsaPCMHandle,
                           swParams ) < 0 ) {
        mingin_log( "Failed to set ALSA software parameters\n" );
        mn_soundCleanup();
        return;
        }


    if( pthread_mutex_init( &mn_audioMutex, 0 ) != 0 ) {
        /* this should never happen, pthread_mutex_init always returns 0 */

        mingin_log( "Failed to create mutex for ALSA audio lock\n" );
        mn_soundCleanup();
        return;
        }

    mn_audioMutexLive = 1;
    
    mn_soundOpen = 1;


    result = pthread_create( & mn_audioThread,
                             0,
                             & mn_audioThreadFunction,
                             0 );

    if( result != 0 ) {
        mingin_log( "Failed to start audio thread.\n" );
        mn_soundCleanup();
        return;
        }
    
    
    mingin_log( "Opened ALSA sound output\n" );
    }



static void *mn_audioThreadFunction( void *inArg ) {

    /* suppress warning, arg not needed */
    if( inArg == 0 ) {

        }
    
    while( 1 ) {
        
        mingin_lockAudio();
        
        if( ! mn_soundOpen ) {
            
            mingin_unlockAudio();
            
            return 0;
            }

        mingin_unlockAudio();

        mn_stepSound();    
        }
    }



void mingin_lockAudio( void ) {
    if( mn_audioMutexLive ) {
            
        int  result  =  pthread_mutex_lock( &mn_audioMutex );

        if( result != 0 ) {
            mingin_log( "Failed to lock audio mutex\n" );
            }
        }
    }



void mingin_unlockAudio( void ) {
    if( mn_audioMutexLive ) {
         
        int  result  =  pthread_mutex_unlock( &mn_audioMutex );
        
        if( result != 0 ) {
            mingin_log( "Failed to unlock audio mutex\n" );
            }
        }
    }

    

char mingin_isSoundPlaying( void ) {

    char  playing;
    
    mingin_lockAudio();

    playing = mn_soundOpen;

    mingin_unlockAudio();

    return playing;
    }



static void mn_stepSound( void ) {
    
    snd_pcm_sframes_t  framesNeededResult;
    int                waitResult;
    
    if( !mn_soundOpen ) {
        return;
        }
    
    waitResult = snd_pcm_wait( mn_alsaPCMHandle,
                               100 );

    if( waitResult == 0 ) {
        /* timeout */
        return;
        }

    if( waitResult < 0 ) {
        /* error */
        if( waitResult == -EPIPE
            ||
            waitResult == -ESTRPIPE ) {
            
            snd_pcm_recover( mn_alsaPCMHandle,
                             waitResult,
                             1 );
            return;
            }
        else {
            mingin_log( "Unrecoverable error from ALSA when waiting for "
                        "sound stream to be ready for more samples.  "
                        "Closing audio.\n" );
            mn_soundCleanup();
            return;
            }
        }
        
    
    framesNeededResult = snd_pcm_avail_update( mn_alsaPCMHandle );

    if( framesNeededResult == 0 ) {
        /* no frames needed */
        return;
        }

    /* We handle errors below with snd_pcm_recover and then return
       from our step.
       We'll try again on the next step (to keep things simple). */

    if( framesNeededResult < 0 ) {

        if( framesNeededResult == -EPIPE
            ||
            framesNeededResult == -ESTRPIPE ) {
            
            snd_pcm_recover( mn_alsaPCMHandle,
                             (int)framesNeededResult,
                             1 );
            }
        else {
            mingin_log( "Unrecoverable error from ALSA when getting number "
                        "of sound frames needed.  Closing audio.\n" );
            mn_soundCleanup();
            return;
            }
        }

    /* keep going until we completely satisfy alsa's need for more samples */
    while( framesNeededResult > 0 ) {
    
        snd_pcm_uframes_t  framesNeeded;
        snd_pcm_sframes_t  result;
        snd_pcm_uframes_t  framesWritten;
        
        framesNeeded = (snd_pcm_uframes_t)framesNeededResult;

        
        while( framesNeeded > 0 ) {

            snd_pcm_uframes_t  framesThisLoop  =  framesNeeded;
            
            if( framesThisLoop > MN_SOUND_BUFFER_NUM_SAMPLE_FRAMES ) {
                framesThisLoop = MN_SOUND_BUFFER_NUM_SAMPLE_FRAMES;
                }

            if( mn_startupSilentFramesLeft > 0 ) {

                unsigned int  f;
                int           b;
                int           c;
                
                if( framesThisLoop > mn_startupSilentFramesLeft ) {
                    framesThisLoop = mn_startupSilentFramesLeft;
                    }

                /* fill with silence */
                b = 0;
                for( f = 0;
                     f < framesThisLoop;
                     f ++ ) {
                    for( c = 0;
                         c < MN_SOUND_NUM_CHANNELS;
                         c ++ ) {

                        mn_sampleBuffer[ b ] = 0;
                        b++;
                        mn_sampleBuffer[ b ] = 0;
                        b++;
                        }
                    }
                mn_startupSilentFramesLeft -= (unsigned int)framesThisLoop;
                }
            else {
                /* done writing silence at startup
                   get samples from game */

                mingin_lockAudio();
                
                minginGame_getAudioSamples( (int)framesThisLoop,
                                            (int)mn_sampleRate,
                                            mn_sampleBuffer );
                mingin_unlockAudio();
                }
    
            result = snd_pcm_writei( mn_alsaPCMHandle,
                                     mn_sampleBuffer,
                                     framesThisLoop );
            
            if( result == -EBADFD ) {
                /* ALSA not in the right state to accept sound samples?
                   try again later */

                snd_pcm_prepare( mn_alsaPCMHandle );
                return;
                }
            else if( result == -EPIPE ) {
                mingin_log( "ALSA sound buffer underun!\n" );
                snd_pcm_recover( mn_alsaPCMHandle,
                                 (int)result,
                                 1 );
                return;
                }
            else if( result == -ESTRPIPE ) {
                mingin_log( "ALSA reporting that audio suspended\n" );

                snd_pcm_recover( mn_alsaPCMHandle,
                                 (int)result,
                                 1 );
                return;
                }
            else if( result < 0 ) {
                /* we should never get -EAGAIN here, because
                   we ask ALSA how many frames it can handle, and
                   never write more */
                
                mingin_log( "Unknown ALSA error code when trying "
                            "to write samples.  Closing sound.\n" );
                mn_soundCleanup();
                return;
                }

            framesWritten = (snd_pcm_uframes_t)result;

            if( framesWritten < framesThisLoop ) {
                mingin_log(
                    "ALSA accepted fewer sound frames than it said it "
                    "was ready for.  Weird situation.  "
                    "Closing sound playback.\n" );
                mn_soundCleanup();
                return;
                }
            
            framesNeeded -= framesWritten;
            }

        framesNeededResult = snd_pcm_avail_update( mn_alsaPCMHandle );

        if( framesNeededResult == -EPIPE ) {

            /* -EPIPE can happen when alsa needs 0 frames, since
               it is completely satisfied
               snd_pcm_avail_update returns a POSITIVE number of frames
               OR a NEGATIVE error code.  It can never return 0
            */

            /* don't need to do snd_pcm_recover in this case,
               since it's part of normal operations */
            return;
            }
        else if( framesNeededResult == -ESTRPIPE ) {
            mingin_log( "ALSA reporting that audio suspended\n" );

            snd_pcm_recover( mn_alsaPCMHandle,
                             (int)framesNeededResult,
                             1 );
            return;
            }
        }
    }


static void mn_closeSound( void ) {
    if( mn_soundOpen ) {

        void  *threadReturnVal;
        int    result;
        
        mingin_lockAudio();
        mn_soundOpen = 0;
        mingin_unlockAudio();

        result = pthread_join( mn_audioThread, &threadReturnVal );

        if( result != 0 ) {
            mingin_log( "Failed to join audio thread at exit\n" );
            }

        mn_audioMutexLive = 0;
        
        result = pthread_mutex_destroy( &mn_audioMutex );

        if( result != 0 ) {
            mingin_log( "Failed to destroy audio mutex at exit\n" );
            }
        
        mn_soundCleanup();
        
        mingin_log( "Closed ALSA sound output.\n" );
        }
    }





extern char **environ;

/* checks if inVarName is an env variable set to 1 */
static char mn_checkEnv( const char  *inVarName ) {

    int  i = 0;

    char  *env  =  environ[i];

    while( env != 0 ) {

        int   c      =  0;

        while( inVarName[c] == env[c]
               &&
               inVarName[c] != '\0'
               &&
               env[c]       != '\0' ) {
            c++;
            }

        
        if( env[c] == '='
            &&
            inVarName[c] == '\0' ) {
            
            /* our name matched! */
            
            if( env[ c + 1 ] == '1' ) {
                return 1;
                }
            return 0;
            } 

        /* no match yet, go on to next env variable */
        i++;
        env  =  environ[i];
        }

    /* got to end of env list with no match */
    
    return 0;
    }



static const char  *mn_readShortSysFile( const char  *inFullPath ) {

    int    fd;
    int    numRead;
    enum{  buffLen   =  64 };
    int    i;
    
    static  char  buffer[ buffLen ];

    fd = open( inFullPath,
               O_RDONLY );

    if( fd == -1 ) {
        return 0;
        }
    
    numRead = mn_linuxFileRead( fd,
                                buffLen,
                                (unsigned char*)buffer );
    close( fd );

    if( numRead == -1 ) {
        return 0;
        }

    if( numRead == buffLen ) {
        /* too long */
        return 0;
        }
    buffer[numRead] = '\0';

    /* terminate string at any newlines */
    for( i = 0;
         i < numRead;
         i ++ ) {
        if( buffer[i] == '\n' ) {
            buffer[i] = '\0';
            }
        }

    return buffer;
    }



static char mn_isRunningOnSteamDeck( void ) {

    const char  *buffer;

    
    /* try multiple ways */

    if( mn_checkEnv( "SteamDeck" ) ) {
        mingin_log( "Found 'SteamDeck' env variable, running on Steam Deck\n" );
        return 1;
        }
    if( mn_checkEnv( "SteamGamepadUI" ) ) {
        mingin_log( "Found 'SteamGamepadUI' env variable, "
                    "running on Steam Deck\n" );
        return 1;
        }

    
    buffer = mn_readShortSysFile( "/sys/devices/virtual/dmi/id/board_vendor" );

    if( buffer == 0 ) {
        return 0;
        }

    if( ! mn_stringsEqual( buffer,
                           "Valve" ) ) {

        mingin_log( "Board vendor NOT 'Valve', not running on Steam Deck: '" );
        mingin_log( buffer );
        mingin_log( "'\n" );
        
        return 0;
        }

    
    buffer = mn_readShortSysFile( "/sys/devices/virtual/dmi/id/board_name" );

    if( buffer == 0 ) {
        return 0;
        }

    
    if( mn_stringsEqual( buffer,
                         "Jupiter" ) ) {
        mingin_log( "Found 'Jupiter' board_name, running on Steam Deck\n" );
        return 1;
        }

    if( mn_stringsEqual( buffer,
                         "Galileo" ) ) {
        mingin_log( "Found 'Galileo' board_name, running on Steam Deck\n" );
        return 1;
        }

    /* unexpected case */

    mingin_log( "See 'Valve' board_vendor but unexpected board_name: " );
    mingin_log( buffer );
    mingin_log( "\n" );
    
    return 0;
    }






/* end #ifdef __linux__ */
#elif defined(_WIN32)

/*
  ==================================================
  Windows implementation               [jumpWindows]
  ==================================================

  Uses Direct3D 11 to swap pixels to window as a textured quad.
*/


/* the size of the file handle table for windows, which
   limits how many files can be open at the same time */
#define  MINGIN_WINDOWS_MAX_OPEN_FILES  512



/*
  This tutorial was very useful:

  http://www.directxtutorial.com/LessonList.aspx?listid=11
*/

#ifndef UNICODE
#define UNICODE
#endif

#ifndef _UNICODE
#define _UNICODE
#endif


#define CINTERFACE
#define COBJMACROS
#include <windows.h>
#include <initguid.h>
#include <d3d11.h>
#include <mmsystem.h>
#include <xinput.h>

static  HINSTANCE                mn_hInstance;

static  IDXGISwapChain          *mn_dxSwapChain;
static  ID3D11Device            *mn_d3dDevice;
static  ID3D11DeviceContext     *mn_d3dDeviceContext;
static  ID3D11RenderTargetView  *mn_d3dBackBuffer;
static  ID3D11Texture2D         *mn_d3dGameImageTexture   =  NULL;

/* d3d textures are RGBA */
static  unsigned char            mn_d3dGameImageTextureBytes
                                     [ MINGIN_MAX_SCREEN_W *
                                       MINGIN_MAX_SCREEN_H * 4 ];

static  unsigned char  mn_gameScreenBuffer[ MINGIN_MAX_SCREEN_W *
                                            MINGIN_MAX_SCREEN_H * 3 ];

/* windows D3D textures must be 32-bit */
static  unsigned char  mn_windowsScreenTextureBuffer[ MINGIN_MAX_SCREEN_W *
                                                      MINGIN_MAX_SCREEN_H * 4 ];


static  int            mn_gotQuit                  =  0;

/* these are w/h we are actually using, constrained by our static buffer
   size */
static  int            mn_windowW                  =  0;
static  int            mn_windowH                  =  0;

/* these are the true w/h we'd want to have if buffer size wasn't an issue
   this is the size of the actual window on the screen */
static  int            mn_realWindowW              =  0;
static  int            mn_realWindowH              =  0;

static  char           mn_areWeInStepFunction      =  0;
static  char           mn_fullscreen               =  0;
static  int            mn_screenRefreshRate        =  0;
static  char           mn_ignoreWindowDestroy      =  0;

static  char           mn_vsyncOn                  =  0;

static  LARGE_INTEGER  mn_performanceCounterFreq;
static  LARGE_INTEGER  mn_ticksPerFrame;

static  const char    *mn_settingsDirName          =  "settings";
static  const char    *mn_bulkDataDirName          =  "data";

static  char           mn_firstStepRun             =  0;
static  char           mn_actualFPSMeasured        =  0;
static  int            mn_measuredRefreshRate      =  0;



typedef struct MinginFileHandle {

        char    live;
        HANDLE  h;
        
    } MinginFileHandle;

static  MinginFileHandle  mn_fileHandles[ MINGIN_WINDOWS_MAX_OPEN_FILES ];



static void mn_d3dInit( HWND  hWnd ) {

    DXGI_SWAP_CHAIN_DESC    swapChainDesc;
    ID3D11Texture2D        *backBuffer;
    D3D11_VIEWPORT          viewport;
    D3D11_TEXTURE2D_DESC    gameTextureDesc;
    D3D11_SUBRESOURCE_DATA  gameTextureData;
    HRESULT                 result;
    
    ZeroMemory( &swapChainDesc,
                sizeof( DXGI_SWAP_CHAIN_DESC ) );
    
    swapChainDesc.BufferCount        = 1;
    swapChainDesc.BufferDesc.Width   = mn_windowW;
    swapChainDesc.BufferDesc.Height  = mn_windowH;
    swapChainDesc.BufferDesc.Format  = DXGI_FORMAT_R8G8B8A8_UNORM;
    swapChainDesc.BufferUsage        = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    swapChainDesc.OutputWindow       = hWnd;
    /* multi-sampling off */
    swapChainDesc.SampleDesc.Count   = 1;
    swapChainDesc.SampleDesc.Quality = 0;
    swapChainDesc.Windowed = TRUE;

    D3D11CreateDeviceAndSwapChain( NULL,
                                   D3D_DRIVER_TYPE_HARDWARE,
                                   NULL,
                                   0,
                                   NULL,
                                   0,
                                   D3D11_SDK_VERSION,
                                   &swapChainDesc,
                                   &mn_dxSwapChain,
                                   &mn_d3dDevice,
                                   NULL,
                                   &mn_d3dDeviceContext );

    /* setup back-buffer stuff */
    IDXGISwapChain_GetBuffer( mn_dxSwapChain,
                              0,
                              &IID_ID3D11Texture2D,
                              (LPVOID*)&backBuffer );

    ID3D11Device_CreateRenderTargetView( mn_d3dDevice,
                                         (ID3D11Resource *)backBuffer,
                                         NULL,
                                         &mn_d3dBackBuffer );
    ID3D11Texture2D_Release( backBuffer );

    ID3D11DeviceContext_OMSetRenderTargets( mn_d3dDeviceContext,
                                            1,
                                            &mn_d3dBackBuffer,
                                            NULL );


    /* Set the viewport */
    ZeroMemory( &viewport,
                sizeof( D3D11_VIEWPORT ) );

    viewport.TopLeftX = 0;
    viewport.TopLeftY = 0;
    viewport.Width    = (FLOAT)mn_windowW;
    viewport.Height   = (FLOAT)mn_windowH;

    ID3D11DeviceContext_RSSetViewports( mn_d3dDeviceContext,
                                        1,
                                        &viewport );


    /* now create a texture for our game image */
    ZeroMemory( &gameTextureDesc,
                sizeof( gameTextureDesc ) );
    
    gameTextureDesc.Width            = mn_windowW;
    gameTextureDesc.Height           = mn_windowH;
    gameTextureDesc.MipLevels        = 1;
    gameTextureDesc.ArraySize        = 1;
    gameTextureDesc.Format           = DXGI_FORMAT_R8G8B8A8_UNORM;
    gameTextureDesc.SampleDesc.Count = 1;
    gameTextureDesc.Usage            = D3D11_USAGE_DEFAULT;
    gameTextureDesc.BindFlags        = 0;
    gameTextureDesc.CPUAccessFlags   = 0;
    gameTextureDesc.MiscFlags        = 0;

    ZeroMemory( &gameTextureData,
                sizeof( gameTextureData ) );

    gameTextureData.pSysMem          = mn_d3dGameImageTextureBytes;
    gameTextureData.SysMemPitch      = mn_windowW * 4;
    gameTextureData.SysMemSlicePitch = 0;
    

    result = ID3D11Device_CreateTexture2D( mn_d3dDevice,
                                           &gameTextureDesc,
                                           &gameTextureData,
                                           &mn_d3dGameImageTexture );
    }



static void mn_d3dCleanup( void ) {
    IDXGISwapChain_Release( mn_dxSwapChain );
    ID3D11RenderTargetView_Release( mn_d3dBackBuffer );
    ID3D11Device_Release( mn_d3dDevice );
    ID3D11DeviceContext_Release( mn_d3dDeviceContext );

    if( mn_d3dGameImageTexture != NULL ) {
        ID3D11Texture2D_Release( mn_d3dGameImageTexture );
        mn_d3dGameImageTexture = NULL;
        }
    }


// this is the main message handler for the program
static LRESULT CALLBACK mn_windowProc( HWND hWnd,
                                       UINT message,
                                       WPARAM wParam,
                                       LPARAM lParam ) {
    switch( message ){
        
        case WM_DESTROY:
            if( ! mn_ignoreWindowDestroy ) {    
                PostQuitMessage(0);
                return 0;
                }
            break;
        }

    return DefWindowProcA( hWnd,
                           message,
                           wParam, lParam );
    }



static void mn_getMonitorSpecs( int  *outW,
                                int  *outH,
                                int  *outHz ) {

    DEVMODE devMode;

    ZeroMemory( &devMode,
                sizeof( devMode ) );
    devMode.dmSize = sizeof( devMode );

    if( EnumDisplaySettings( NULL,
                             ENUM_CURRENT_SETTINGS,
                             &devMode ) ) {
        *outW  = devMode.dmPelsWidth;
        *outH  = devMode.dmPelsHeight;
        *outHz = devMode.dmDisplayFrequency;

        mingin_log( "Found Windows monitor refresh rate from EnumDisplaySettings ");
        mingin_log( mn_intToString( *outHz ) );
        mingin_log( "\n" );
        }
    else {
        *outW  = -1;
        *outH  = -1;
        *outHz = -1;
        }
    }



static void mn_setupWindowSize( void ) {

    mn_realWindowW = 0;
    mn_realWindowH = 0;
    
    if( mn_fullscreen ) {
        mn_getMonitorSpecs( &mn_realWindowW,
                            &mn_realWindowH,
                            &mn_screenRefreshRate );

        if( mn_realWindowW == -1 ) {
            mn_windowW = -1;
            mn_windowH = -1;
            return;
            }

        if( mn_screenRefreshRate <= 0 ) {
            mn_screenRefreshRate = 60;
            }
            
        mn_windowW = mn_realWindowW;
        mn_windowH = mn_realWindowH;
        }
    else {
        
        int  monW;
        int  monH;
        int  gameW;
        int  gameH;
        int  smallestMult;
        
        mn_getMonitorSpecs( &monW,
                            &monH,
                            &mn_screenRefreshRate );

        if( monW == -1 ) {
            mn_windowW = -1;
            mn_windowH = -1;
            return;
            }

        if( mn_screenRefreshRate <= 0 ) {
            mn_screenRefreshRate = 60;
            }
        
        minginGame_getMinimumViableScreenSize( &gameW,
                                               &gameH );

        if( monW < gameW
            ||
            monH < gameH ) {
            /* physical monitor too small for game
               have window fill monitor */
            mn_windowW = monW;
            mn_windowH = monH;
            }
        else {
            /* monitor big enough for game */
            int  wMult  =  monW / gameW;
            int  hMult  =  monH / gameH;

            smallestMult = wMult;
            
            if( hMult < smallestMult ) {
                smallestMult = hMult;
                }
            
            mn_windowW = smallestMult * gameW;
            mn_windowH = smallestMult * gameH;

            while( smallestMult > 1
                   &&
                   ( mn_windowW > ( 9 * monW ) / 10
                     ||
                     mn_windowH > ( 9 * monH ) / 10 ) ) {

                /* window filling more than 90% of monitor, too big */
                smallestMult --;
                
                mn_windowW = smallestMult * gameW;
                mn_windowH = smallestMult * gameH;
                }
            }
        }
    
    /* make sure we're never bigger than our statically allocated
       framebuffer */
    if( mn_windowW > MINGIN_MAX_SCREEN_W ) {

        mingin_log( "Desired window width " );
        mingin_log( mn_intToString( mn_windowW ) );
        mingin_log( " larger that static max (" );
        mingin_log( mn_intToString( MINGIN_MAX_SCREEN_W ) );
        mingin_log( "), reducing to " );
        mingin_log( mn_intToString( MINGIN_MAX_SCREEN_W ) );
        mingin_log( "\n" );
        
        mn_windowW = MINGIN_MAX_SCREEN_W;
        }
    if( mn_windowH > MINGIN_MAX_SCREEN_H ) {

        mingin_log( "Desired window height " );
        mingin_log( mn_intToString( mn_windowH ) );
        mingin_log( " larger that static max (" );
        mingin_log( mn_intToString( MINGIN_MAX_SCREEN_H ) );
        mingin_log( "), reducing to " );
        mingin_log( mn_intToString( MINGIN_MAX_SCREEN_H ) );
        mingin_log( "\n" );
        
        mn_windowH = MINGIN_MAX_SCREEN_H;
        }

    if( mn_realWindowW == 0 ) {
        /* real only set above if we're in fullscreen mode
           if we're in windowed mode, our "real" size matches our
           actual window size */
        mn_realWindowW = mn_windowW;
        mn_realWindowH = mn_windowH;
        }

    if( mn_realWindowW != mn_windowW
        ||
        mn_realWindowH != mn_windowH ) {

        /* windows is going to auto-scale our full-screen window up to fill
           the screen.
           So make sure it's an integer multiple size.
           This will also keep the same aspect raito, to avoid distorion
           when Windows stretches it.*/
        int scaleFactor = 1;

        mn_windowW = mn_realWindowW / scaleFactor;
        mn_windowH = mn_realWindowH / scaleFactor;

        while( mn_windowW > MINGIN_MAX_SCREEN_W
               ||
               mn_windowH > MINGIN_MAX_SCREEN_H) {
            
            scaleFactor ++;
            mn_windowW = mn_realWindowW / scaleFactor;
            mn_windowH = mn_realWindowH / scaleFactor;
            }

        mingin_log( "Forcing aspect ratio match and integer multiple of: " );
        mingin_log( mn_intToString( scaleFactor ) );
        mingin_log("\n");
        }
    
    mingin_log( "Settling on Windows window size = " );
    mingin_log( mn_intToString( mn_windowW ) );
    mingin_log( "," );
    mingin_log( mn_intToString( mn_windowH ) );
    mingin_log( "\n" );

    mingin_log( "Settling on Windows real window size = " );
    mingin_log( mn_intToString( mn_realWindowW ) );
    mingin_log( "," );
    mingin_log( mn_intToString( mn_realWindowH ) );
    mingin_log( "\n" );
    }


    

static  char    mn_windowSetup      =  0;
static  HWND    mn_windowHandle;
static  LPCSTR  mn_windowClassName  =  "MinginWindowClass";



static void mn_getRefreshRate( void ) {

    HMONITOR         monitor;
    MONITORINFOEXA   monitorInfo;
    DEVMODEA         devMode;
    
    mn_screenRefreshRate = 0;
    
    monitor = MonitorFromWindow( mn_windowHandle,
                                 MONITOR_DEFAULTTONEAREST );

    monitorInfo.cbSize = sizeof( monitorInfo );

    if( GetMonitorInfoA( monitor,
                         (MONITORINFO*)( &monitorInfo ) ) ) {
        
        ZeroMemory( &devMode,
                    sizeof( devMode ) );

        devMode.dmSize = sizeof( devMode );

        if( EnumDisplaySettingsA( monitorInfo.szDevice,
                                  ENUM_CURRENT_SETTINGS,
                                  &devMode ) ) {
            if( devMode.dmDisplayFrequency > 1 ) {
                mn_screenRefreshRate = (int)( devMode.dmDisplayFrequency );

                mingin_log( "Found Windows monitor refresh rate from GetMonitorInfoA " );
                mingin_log( mn_intToString( mn_screenRefreshRate ) );
                mingin_log( "\n" );
                }
            }
        }

    if( mn_screenRefreshRate == 0 ) {
        mingin_log( "Failed to get Windows refresh rate from EnumDisplaySettings or "
                    "GetMonitorInfoA, falling "
                    "back to 60 Hz default." );
        mn_screenRefreshRate = 60;
        }
    }



static void mn_swapScreen( void ) {
    IDXGISwapChain_Present( mn_dxSwapChain,
                            1,
                            0 );
    }



static char mn_detectVsync( void ) {

    int  numPixelBytes  =  mn_windowW * mn_windowH * 3;
    int  i;
    int  msPassed;
    
    LARGE_INTEGER  timeA;
    LARGE_INTEGER  timeB;    
    LARGE_INTEGER  freq;
    
    /* swap 5x to warm up */

    for( i = 0;
         i < 5;
         i++ ) {
        mn_swapScreen();
        }
    
    /* now start timing before next swap */

    QueryPerformanceFrequency( &freq );
    QueryPerformanceCounter( &timeA );
    
    mn_swapScreen();

    QueryPerformanceCounter( &timeB );
    
    msPassed =
        (int)(
            1000 * ( timeB.QuadPart - timeA.QuadPart )
            / freq.QuadPart );
    
    mingin_log( "MS measured between frames = " );
    mingin_log( mn_intToString( msPassed ) );
    mingin_log( "\n" );
    

    if( msPassed <
        1000 / mn_screenRefreshRate - 2 ) {
        /* time between swaps substantially quicker than our swap interval */

        mingin_log( "VSync is OFF\n" );
        return 0;
        }
    else {
        mingin_log( "VSync is ON\n" );
        return 1;
        }    
    }


static char mn_createWindow( HINSTANCE  hInstance,
                             int        cmdshow ) {
    
    WNDCLASSEXA   wc;
    RECT          windRect     =  { 0, 0, 0, 0 };
    DWORD         windStyle    =  WS_OVERLAPPED |
                                  WS_CAPTION    |
                                  WS_SYSMENU    |
                                  WS_MINIMIZEBOX;
    const char   *windowTitle  =  mn_getWindowTitle();
    RECT          actualRect   =  { 0, 0, 0, 0 };
    
    if( mn_fullscreen ) {
        windStyle = WS_POPUP;
        }
    
    mn_setupWindowSize();

    if( mn_windowW == -1 ) {
        MessageBox( NULL,
                    L"Failed to get monitor size.",
                    L"Error",
                    MB_ICONERROR | MB_OK );
        return 0;
        }

    windRect.right  = mn_realWindowW;
    windRect.bottom = mn_realWindowH;
    
    ZeroMemory( &wc,
                sizeof( WNDCLASSEXA ) );

    wc.cbSize        = sizeof( WNDCLASSEX );
    wc.style         = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc   = mn_windowProc;
    wc.hInstance     = hInstance;
    wc.hCursor       = LoadCursor( NULL,
                                   IDC_ARROW );
    wc.hbrBackground = (HBRUSH)GetStockObject( BLACK_BRUSH );
    wc.lpszClassName = mn_windowClassName;

    RegisterClassExA( &wc );

    AdjustWindowRect( &windRect,
                      windStyle,
                      FALSE );

    mn_windowHandle = CreateWindowExA( WS_EX_APPWINDOW,
                                       mn_windowClassName,
                                       windowTitle,
                                       windStyle,
                                       CW_USEDEFAULT,
                                       CW_USEDEFAULT,
                                       windRect.right - windRect.left,
                                       windRect.bottom - windRect.top,
                                       NULL,
                                       NULL,
                                       hInstance,
                                       NULL );
    
    ShowWindow( mn_windowHandle,
                cmdshow );

    /* now get actual client window size and log it */
    GetClientRect( mn_windowHandle,
                   &actualRect );

    mingin_log( "Actual window size provided by Windows: " );
    mingin_log( mn_intToString( actualRect.right - actualRect.left ) );
    mingin_log( "x" );
    mingin_log( mn_intToString( actualRect.bottom - actualRect.top ) );
    mingin_log( "\n" );
    
    mn_windowSetup = 1;
    
    mn_d3dInit( mn_windowHandle );


    mn_getRefreshRate();

    mn_vsyncOn = mn_detectVsync();
    
    return 1;
    }



static void mn_destroyWindow( HINSTANCE  hInstance ) {

    mn_d3dCleanup();
    
    DestroyWindow( mn_windowHandle );

    UnregisterClassA( mn_windowClassName,
                      hInstance );
    }



#define  MN_SOUND_NUM_CHANNELS                2
#define  MN_SOUND_BUFFER_NUM_SAMPLE_FRAMES  512
#define  MN_SOUND_NUM_BUFFERS                 6

static  unsigned int        mn_sampleRate               =  44100;
static  unsigned int        mn_startupSilentFrames      =   1536;
static  unsigned int        mn_startupSilentFramesLeft  =      0;

/* 2 bytes per sample (S16 LE) */
static  unsigned char  mn_audioBuffers[ MN_SOUND_NUM_BUFFERS]
                                      [ MN_SOUND_BUFFER_NUM_SAMPLE_FRAMES
                                        * 2
                                        * MN_SOUND_NUM_CHANNELS ];


static  char                mn_soundOpen                 =  0;
static  CRITICAL_SECTION    mn_audioCriticalSection;
static  char                mn_audioCriticalSectionLive  =  0;
static  HANDLE              mn_audioThread               =  NULL;
static  HANDLE              mn_audioEvent                =  NULL;
static  HWAVEOUT            mn_waveOut                   =  NULL;
static  char                mn_audioThreadStop           =  0;

static  WAVEHDR             mn_audioBufferHeaders[ MN_SOUND_NUM_BUFFERS ];

static  int                 mn_logFileHandle    =  -1;


/* memory for getLastButtonPressed call */
static  MinginButton        mn_lastButtonPressed  =  MGN_BUTTON_NONE;

/* status tracking pressed/released state */
static  char                mn_buttonDown[ MGN_NUM_BUTTONS ];

/* tracking whether button was pressed down since last call
   to minginGame_step
   If so, we should report button as down for at least one potential call
   to isButtonDown (during next minginGame_step call)
*/
static  char                mn_buttonWasDownSinceLastStep[ MGN_NUM_BUTTONS ];

/* maps each Mingin key to an X11 VK_ keysym (or a raw char for A-Z, 0-9, etc. */
static  int                 mn_buttonToWindowsKeyMap[ MGN_NUM_BUTTONS ];


static  char                mn_gamepadActive          =  0;
static  char                mn_gamepadTouched         =  0;

static  int                 mn_triggerMin             =  0;
static  int                 mn_triggerMax             =  255;
static  int                 mn_triggerPressThreshold  =  10;
static  int                 mn_stickMin               =  -32767;
static  int                 mn_stickMax               =  32767;

/* these are indexed as 0 => left, 1 => right */
static  int                 mn_triggerValues[2]       =  { 0, 0 };
static  int                 mn_stickXValues[2]        =  { 0, 0 };
static  int                 mn_stickYValues[2]        =  { 0, 0 };

static  int                 mn_stickXMinSeen[2]       =  { 0, 0 };
static  int                 mn_stickXMaxSeen[2]       =  { 0, 0 };
static  int                 mn_stickYMinSeen[2]       =  { 0, 0 };
static  int                 mn_stickYMaxSeen[2]       =  { 0, 0 };



/* returns 0 on failure */
static int mn_stepSound( void ) {
    
    DWORD              waitResult;
    int                i;
    MMRESULT           result;
    
    if( !mn_soundOpen ) {
        return 0;
        }
    
    waitResult = WaitForSingleObject( mn_audioEvent,
                                      INFINITE );
    
    if( waitResult != WAIT_OBJECT_0 ) {
        /* failed to wait on event */
        mingin_log( "Unrecoverable error when waiting for "
                    "sound stream to be ready for more samples.  "
                    "Stopping audio.\n" );
        return 0;
        }


    for( i = 0;
         i < MN_SOUND_NUM_BUFFERS;
         i ++ ) {

        if( mn_audioBufferHeaders[i].dwFlags & WHDR_DONE ) {

            if( mn_startupSilentFramesLeft > 0 ) {
                /* just pass out 0 samples still */
                
                ZeroMemory( &( mn_audioBuffers[i] ),
                            sizeof( mn_audioBuffers[i] ) );

                mn_startupSilentFramesLeft -= MN_SOUND_BUFFER_NUM_SAMPLE_FRAMES;
                }
            else {
                mingin_lockAudio();
            
                minginGame_getAudioSamples( MN_SOUND_BUFFER_NUM_SAMPLE_FRAMES,
                                            (int)mn_sampleRate,
                                            mn_audioBuffers[i] );
                mingin_unlockAudio();
                }

            result = waveOutWrite( mn_waveOut,
                                   &( mn_audioBufferHeaders[i] ),
                                   sizeof( WAVEHDR ) );
            if( result != MMSYSERR_NOERROR ) {
                mingin_log( "waveOutWrite failed for Windows audio\n" );
                return 0;
                }
            }
        }

    ResetEvent( mn_audioEvent );
    
    return 1;
    }



static DWORD WINAPI mn_audioThreadFunction( LPVOID inArg ) {

    /* suppress warning */
    if( inArg == 0 ) {
        }
    
    while( 1 ) {

        int  stepResult;
        
        mingin_lockAudio();
        
        if( mn_audioThreadStop ) {
            
            mingin_unlockAudio();
            
            return 0;
            }

        mingin_unlockAudio();

        stepResult = mn_stepSound();
        
        if( stepResult == 0 ) {
            return 0;
            }
        }
    }



static void mn_openSound( void ) {

    WAVEFORMATEX  soundFormat;
    MMRESULT      result;
    int           i;

    mn_startupSilentFramesLeft = mn_startupSilentFrames;
    
    mn_audioEvent = CreateEvent( NULL,
                                 TRUE,
                                 FALSE,
                                 NULL );

    if( mn_audioEvent == NULL ) {
        mingin_log( "Failed to CreateEvent for Windows audio\n" );
        return;
        }

    ZeroMemory( &soundFormat,
                sizeof( soundFormat ) );

    
    soundFormat.wFormatTag      = WAVE_FORMAT_PCM;
    soundFormat.nChannels       = MN_SOUND_NUM_CHANNELS;
    soundFormat.nSamplesPerSec  = mn_sampleRate;
    soundFormat.wBitsPerSample  = 16;
    soundFormat.nBlockAlign     =
        (WORD)( ( soundFormat.nChannels * soundFormat.wBitsPerSample ) / 8 );

    soundFormat.nAvgBytesPerSec =
        soundFormat.nSamplesPerSec * soundFormat.nBlockAlign;
    soundFormat.cbSize          = 0;

    result = waveOutOpen( &( mn_waveOut ),
                          WAVE_MAPPER,
                          &soundFormat,
                          (DWORD_PTR)mn_audioEvent,
                          0,
                          CALLBACK_EVENT );

    if( result != MMSYSERR_NOERROR ) {
        mingin_log( "waveOutOpen failed for Windows audio\n" );
        
        CloseHandle( mn_audioEvent );
        mn_audioEvent = NULL;

        return;
        }

    for( i = 0;
         i < MN_SOUND_NUM_BUFFERS;
         i ++ ) {
        
        ZeroMemory( &( mn_audioBufferHeaders[i] ),
                    sizeof( WAVEHDR ) );

        mn_audioBufferHeaders[i].lpData =
            (LPSTR)( mn_audioBuffers[i] );
        
        mn_audioBufferHeaders[i].dwBufferLength =
            sizeof( mn_audioBuffers[i] );

        result = waveOutPrepareHeader( mn_waveOut,
                                       &( mn_audioBufferHeaders[i] ),
                                       sizeof( WAVEHDR ) );
        if( result != MMSYSERR_NOERROR ) {
            mingin_log( "waveOutPrepareHeader failed for Windows audio\n" );

            waveOutClose( mn_waveOut );
            CloseHandle( mn_audioEvent );

            return;
            }
        
        /* first two buffers are silence */
        ZeroMemory( &( mn_audioBuffers[i] ),
                    sizeof( mn_audioBuffers[i] ) );

        result = waveOutWrite( mn_waveOut,
                               &( mn_audioBufferHeaders[i] ),
                               sizeof( WAVEHDR ) );

        if( result != MMSYSERR_NOERROR ) {
            mingin_log( "Initial waveOutWrite failed for Windows audio\n" );

            waveOutClose( mn_waveOut );
            CloseHandle( mn_audioEvent );

            return;
            }
        }

    ResetEvent( mn_audioEvent );

    InitializeCriticalSection( &mn_audioCriticalSection );
    
    mn_audioCriticalSectionLive = 1;
    
    mn_soundOpen = 1;


    mn_audioThread = CreateThread( NULL,
                                   0,
                                   mn_audioThreadFunction,
                                   NULL,
                                   0,
                                   NULL );

    if( mn_audioThread == NULL ) {
        mingin_log( "Failed to start audio thread.\n" );

        mn_soundOpen = 0;

        waveOutClose( mn_waveOut );
        CloseHandle( mn_audioEvent );

        mn_audioCriticalSectionLive = 0;

        DeleteCriticalSection( &mn_audioCriticalSection );
        
        return;
        }
    
    
    mingin_log( "Opened Windows sound output\n" );
    }



void mingin_lockAudio( void ) {
    if( mn_audioCriticalSectionLive ) {

        EnterCriticalSection( &mn_audioCriticalSection );
        }
    }



void mingin_unlockAudio( void ) {
    if( mn_audioCriticalSectionLive ) {

        LeaveCriticalSection( &mn_audioCriticalSection );
        }
    }

    

char mingin_isSoundPlaying( void ) {

    char  playing;
    
    mingin_lockAudio();

    playing = mn_soundOpen;

    mingin_unlockAudio();

    return playing;
    }





static void mn_closeSound( void ) {
    if( mn_soundOpen ) {

        int    result;
        int    i;
        
        waveOutReset( mn_waveOut );
        
        mingin_lockAudio();
        mn_audioThreadStop = 1;
        mingin_unlockAudio();

        /* wake thread up if it's waiting for audio event */
        SetEvent( mn_audioEvent );
        
        if( WaitForSingleObject( mn_audioThread,
                                 INFINITE )       != WAIT_OBJECT_0 ) {

            mingin_log( "Failed to join audio thread at exit\n" );
            }

        result = CloseHandle( mn_audioThread );

        if( result == 0 ) {
            mingin_log( "Failed to close audio thread at exit\n" );
            }

        mn_audioCriticalSectionLive = 0;

        DeleteCriticalSection( &mn_audioCriticalSection );
        
        for( i = 0;
             i < MN_SOUND_NUM_BUFFERS;
             i ++ ) {
            waveOutUnprepareHeader( mn_waveOut,
                                    &( mn_audioBufferHeaders[i] ),
                                    sizeof( WAVEHDR ) );
            }

        waveOutClose( mn_waveOut );
        mn_waveOut = NULL;
        
        mingin_log( "Closed Windows sound output.\n" );
        }
    }



static void mn_endBulkReadThread( void );



static void mn_setButtonState( MinginButton  inButton,
                               char          inDown ) {

    mn_buttonDown[ inButton ] = inDown;

    if( inDown ) {
        mn_buttonWasDownSinceLastStep[ inButton ] = 1;
        mn_lastButtonPressed = inButton;
        }
    }



static void mn_releaseAllButtons( void ) {

    int  b;
    
    for( b = 0;
         b < MGN_NUM_BUTTONS;
         b ++ ) {
        
        mn_buttonDown[b] = 0;
        mn_buttonWasDownSinceLastStep[b] = 0;
        }
    }



#define  MN_NO_WIN_KEY  0

static void mn_setupWindowsKeyMap( void ) {
    mn_buttonToWindowsKeyMap[ MGN_KEY_BACKSPACE ]     =  VK_BACK;
    mn_buttonToWindowsKeyMap[ MGN_KEY_TAB ]           =  VK_TAB;
    mn_buttonToWindowsKeyMap[ MGN_KEY_RETURN ]        =  VK_RETURN;
    mn_buttonToWindowsKeyMap[ MGN_KEY_ESCAPE ]        =  VK_ESCAPE;
    mn_buttonToWindowsKeyMap[ MGN_KEY_DELETE ]        =  VK_DELETE;
    mn_buttonToWindowsKeyMap[ MGN_KEY_HOME ]          =  VK_HOME;
    mn_buttonToWindowsKeyMap[ MGN_KEY_LEFT ]          =  VK_LEFT;
    mn_buttonToWindowsKeyMap[ MGN_KEY_UP ]            =  VK_UP;
    mn_buttonToWindowsKeyMap[ MGN_KEY_RIGHT ]         =  VK_RIGHT;
    mn_buttonToWindowsKeyMap[ MGN_KEY_DOWN ]          =  VK_DOWN;
    mn_buttonToWindowsKeyMap[ MGN_KEY_PAGE_UP ]       =  VK_PRIOR;
    mn_buttonToWindowsKeyMap[ MGN_KEY_PAGE_DOWN ]     =  VK_NEXT;
    mn_buttonToWindowsKeyMap[ MGN_KEY_END ]           =  VK_END;
    mn_buttonToWindowsKeyMap[ MGN_KEY_NUM_LOCK ]      =  VK_NUMLOCK;
    
    mn_buttonToWindowsKeyMap[ MGN_KEY_F1 ]            =  VK_F1;
    mn_buttonToWindowsKeyMap[ MGN_KEY_F2 ]            =  VK_F2;
    mn_buttonToWindowsKeyMap[ MGN_KEY_F3 ]            =  VK_F3;
    mn_buttonToWindowsKeyMap[ MGN_KEY_F4 ]            =  VK_F4;
    mn_buttonToWindowsKeyMap[ MGN_KEY_F5 ]            =  VK_F5;
    mn_buttonToWindowsKeyMap[ MGN_KEY_F6 ]            =  VK_F6;
    mn_buttonToWindowsKeyMap[ MGN_KEY_F7 ]            =  VK_F7;
    mn_buttonToWindowsKeyMap[ MGN_KEY_F8 ]            =  VK_F8;
    mn_buttonToWindowsKeyMap[ MGN_KEY_F9 ]            =  VK_F9;
    mn_buttonToWindowsKeyMap[ MGN_KEY_F10 ]           =  VK_F10;
    mn_buttonToWindowsKeyMap[ MGN_KEY_F11 ]           =  VK_F11;
    mn_buttonToWindowsKeyMap[ MGN_KEY_F12 ]           =  VK_F12;
    mn_buttonToWindowsKeyMap[ MGN_KEY_F13 ]           =  VK_F13;
    mn_buttonToWindowsKeyMap[ MGN_KEY_F14 ]           =  VK_F14;
    mn_buttonToWindowsKeyMap[ MGN_KEY_F15 ]           =  VK_F15;
    mn_buttonToWindowsKeyMap[ MGN_KEY_F16 ]           =  VK_F16;
    mn_buttonToWindowsKeyMap[ MGN_KEY_F17 ]           =  VK_F17;
    mn_buttonToWindowsKeyMap[ MGN_KEY_F18 ]           =  VK_F18;
    mn_buttonToWindowsKeyMap[ MGN_KEY_F19 ]           =  VK_F19;
    mn_buttonToWindowsKeyMap[ MGN_KEY_F20 ]           =  VK_F20;
    mn_buttonToWindowsKeyMap[ MGN_KEY_F21 ]           =  VK_F21;
    mn_buttonToWindowsKeyMap[ MGN_KEY_F22 ]           =  VK_F22;
    mn_buttonToWindowsKeyMap[ MGN_KEY_F23 ]           =  VK_F23;
    mn_buttonToWindowsKeyMap[ MGN_KEY_F24 ]           =  VK_F24;

    /* F25 to F35 don't exist on Windows */
    mn_buttonToWindowsKeyMap[ MGN_KEY_F25 ]           =  MN_NO_WIN_KEY;
    mn_buttonToWindowsKeyMap[ MGN_KEY_F26 ]           =  MN_NO_WIN_KEY;
    mn_buttonToWindowsKeyMap[ MGN_KEY_F27 ]           =  MN_NO_WIN_KEY;
    mn_buttonToWindowsKeyMap[ MGN_KEY_F28 ]           =  MN_NO_WIN_KEY;
    mn_buttonToWindowsKeyMap[ MGN_KEY_F29 ]           =  MN_NO_WIN_KEY;
    mn_buttonToWindowsKeyMap[ MGN_KEY_F31 ]           =  MN_NO_WIN_KEY;
    mn_buttonToWindowsKeyMap[ MGN_KEY_F32 ]           =  MN_NO_WIN_KEY;
    mn_buttonToWindowsKeyMap[ MGN_KEY_F33 ]           =  MN_NO_WIN_KEY;
    mn_buttonToWindowsKeyMap[ MGN_KEY_F34 ]           =  MN_NO_WIN_KEY;
    mn_buttonToWindowsKeyMap[ MGN_KEY_F35 ]           =  MN_NO_WIN_KEY;

    /* no difference between codes produced by left and right shift, ctrl,
       etc. on Windows */
    mn_buttonToWindowsKeyMap[ MGN_KEY_SHIFT_L ]       =  VK_SHIFT;
    mn_buttonToWindowsKeyMap[ MGN_KEY_SHIFT_R ]       =  VK_SHIFT;
    mn_buttonToWindowsKeyMap[ MGN_KEY_CONTROL_L ]     =  VK_CONTROL;
    mn_buttonToWindowsKeyMap[ MGN_KEY_CONTROL_R ]     =  VK_CONTROL;
    mn_buttonToWindowsKeyMap[ MGN_KEY_CAPS_LOCK ]     =  VK_CAPITAL;
    mn_buttonToWindowsKeyMap[ MGN_KEY_META_L ]        =  MN_NO_WIN_KEY;
    mn_buttonToWindowsKeyMap[ MGN_KEY_META_R ]        =  MN_NO_WIN_KEY;
    mn_buttonToWindowsKeyMap[ MGN_KEY_ALT_L ]         =  VK_MENU;
    mn_buttonToWindowsKeyMap[ MGN_KEY_ALT_R ]         =  VK_MENU;
    mn_buttonToWindowsKeyMap[ MGN_KEY_SUPER_L ]       =  VK_LWIN;
    mn_buttonToWindowsKeyMap[ MGN_KEY_SUPER_R ]       =  VK_RWIN;

    mn_buttonToWindowsKeyMap[ MGN_KEY_SPACE ]         =  VK_SPACE;

    mn_buttonToWindowsKeyMap[ MGN_KEY_EXCLAMATION ]   =  MN_NO_WIN_KEY;
    mn_buttonToWindowsKeyMap[ MGN_KEY_NUMBER_SIGN ]   =  MN_NO_WIN_KEY;
    mn_buttonToWindowsKeyMap[ MGN_KEY_DOLLAR ]        =  MN_NO_WIN_KEY;
    mn_buttonToWindowsKeyMap[ MGN_KEY_PERCENT ]       =  MN_NO_WIN_KEY;
    mn_buttonToWindowsKeyMap[ MGN_KEY_AMPERSAND ]     =  MN_NO_WIN_KEY;
    mn_buttonToWindowsKeyMap[ MGN_KEY_APOSTROPHE ]    =  VK_OEM_7;
    mn_buttonToWindowsKeyMap[ MGN_KEY_PAREN_L ]       =  MN_NO_WIN_KEY;
    mn_buttonToWindowsKeyMap[ MGN_KEY_PAREN_R ]       =  MN_NO_WIN_KEY;
    mn_buttonToWindowsKeyMap[ MGN_KEY_ASTERISK ]      =  MN_NO_WIN_KEY;
    mn_buttonToWindowsKeyMap[ MGN_KEY_PLUS ]          =  MN_NO_WIN_KEY;
    mn_buttonToWindowsKeyMap[ MGN_KEY_COMMA ]         =  VK_OEM_COMMA;
    mn_buttonToWindowsKeyMap[ MGN_KEY_MINUS ]         =  VK_OEM_MINUS;
    mn_buttonToWindowsKeyMap[ MGN_KEY_PERIOD ]        =  VK_OEM_PERIOD;
    mn_buttonToWindowsKeyMap[ MGN_KEY_SLASH ]         =  VK_OEM_2;

    mn_buttonToWindowsKeyMap[ MGN_KEY_0 ]             =  '0';
    mn_buttonToWindowsKeyMap[ MGN_KEY_1 ]             =  '1';
    mn_buttonToWindowsKeyMap[ MGN_KEY_2 ]             =  '2';
    mn_buttonToWindowsKeyMap[ MGN_KEY_3 ]             =  '3';
    mn_buttonToWindowsKeyMap[ MGN_KEY_4 ]             =  '4';
    mn_buttonToWindowsKeyMap[ MGN_KEY_5 ]             =  '5';
    mn_buttonToWindowsKeyMap[ MGN_KEY_6 ]             =  '6';
    mn_buttonToWindowsKeyMap[ MGN_KEY_7 ]             =  '7';
    mn_buttonToWindowsKeyMap[ MGN_KEY_8 ]             =  '8';
    mn_buttonToWindowsKeyMap[ MGN_KEY_9 ]             =  '9';

    mn_buttonToWindowsKeyMap[ MGN_KEY_SEMICOLON ]     =  VK_OEM_1;
    mn_buttonToWindowsKeyMap[ MGN_KEY_LESS ]          =  MN_NO_WIN_KEY;
    mn_buttonToWindowsKeyMap[ MGN_KEY_EQUAL ]         =  VK_OEM_PLUS;
    mn_buttonToWindowsKeyMap[ MGN_KEY_GREATER ]       =  MN_NO_WIN_KEY;
    mn_buttonToWindowsKeyMap[ MGN_KEY_QUESTION ]      =  MN_NO_WIN_KEY;
    mn_buttonToWindowsKeyMap[ MGN_KEY_AT_SIGN ]       =  MN_NO_WIN_KEY;
    mn_buttonToWindowsKeyMap[ MGN_KEY_BRACKET_L ]     =  VK_OEM_4;
    mn_buttonToWindowsKeyMap[ MGN_KEY_BACKSLASH ]     =  VK_OEM_5;
    mn_buttonToWindowsKeyMap[ MGN_KEY_BRACKET_R ]     =  VK_OEM_6;
    mn_buttonToWindowsKeyMap[ MGN_KEY_CIRCUMFLEX ]    =  MN_NO_WIN_KEY;
    mn_buttonToWindowsKeyMap[ MGN_KEY_UNDERSCORE ]    =  MN_NO_WIN_KEY;
    mn_buttonToWindowsKeyMap[ MGN_KEY_BACK_TICK ]     =  VK_OEM_3;

    mn_buttonToWindowsKeyMap[ MGN_KEY_A ]             =  'A';
    mn_buttonToWindowsKeyMap[ MGN_KEY_B ]             =  'B';
    mn_buttonToWindowsKeyMap[ MGN_KEY_C ]             =  'C';
    mn_buttonToWindowsKeyMap[ MGN_KEY_D ]             =  'D';
    mn_buttonToWindowsKeyMap[ MGN_KEY_E ]             =  'E';
    mn_buttonToWindowsKeyMap[ MGN_KEY_F ]             =  'F';
    mn_buttonToWindowsKeyMap[ MGN_KEY_G ]             =  'G';
    mn_buttonToWindowsKeyMap[ MGN_KEY_H ]             =  'H';
    mn_buttonToWindowsKeyMap[ MGN_KEY_I ]             =  'I';
    mn_buttonToWindowsKeyMap[ MGN_KEY_J ]             =  'J';
    mn_buttonToWindowsKeyMap[ MGN_KEY_K ]             =  'K';
    mn_buttonToWindowsKeyMap[ MGN_KEY_L ]             =  'L';
    mn_buttonToWindowsKeyMap[ MGN_KEY_M ]             =  'M';
    mn_buttonToWindowsKeyMap[ MGN_KEY_N ]             =  'N';
    mn_buttonToWindowsKeyMap[ MGN_KEY_O ]             =  'O';
    mn_buttonToWindowsKeyMap[ MGN_KEY_P ]             =  'P';
    mn_buttonToWindowsKeyMap[ MGN_KEY_Q ]             =  'Q';
    mn_buttonToWindowsKeyMap[ MGN_KEY_R ]             =  'R';
    mn_buttonToWindowsKeyMap[ MGN_KEY_S ]             =  'S';
    mn_buttonToWindowsKeyMap[ MGN_KEY_T ]             =  'T';
    mn_buttonToWindowsKeyMap[ MGN_KEY_U ]             =  'U';
    mn_buttonToWindowsKeyMap[ MGN_KEY_V ]             =  'V';
    mn_buttonToWindowsKeyMap[ MGN_KEY_W ]             =  'W';
    mn_buttonToWindowsKeyMap[ MGN_KEY_X ]             =  'X';
    mn_buttonToWindowsKeyMap[ MGN_KEY_Y ]             =  'Y';
    mn_buttonToWindowsKeyMap[ MGN_KEY_Z ]             =  'Z';

    mn_buttonToWindowsKeyMap[ MGN_KEY_BRACE_L ]       =  MN_NO_WIN_KEY;
    mn_buttonToWindowsKeyMap[ MGN_KEY_VERTICAL_BAR ]  =  MN_NO_WIN_KEY;
    mn_buttonToWindowsKeyMap[ MGN_KEY_BRACE_R ]       =  MN_NO_WIN_KEY;
    mn_buttonToWindowsKeyMap[ MGN_KEY_TILDE ]         =  MN_NO_WIN_KEY;
    }



static MinginButton mn_mapWindowsKeyToButton( int  inVK ) {

    int i;

    for( i = 0;
         i < MGN_NUM_BUTTONS;
         i ++ ) {
        
        if( mn_buttonToWindowsKeyMap[ i ] == inVK ) {
            return i;
            }
        }
    
    return MGN_BUTTON_NONE;
    }



static void mn_setButtonDown( MinginButton  inButton,
                              WORD          inDown ) {

    if( inDown ) {
        mn_gamepadTouched = 1;
        
        if( ! mn_buttonDown[ inButton ] ) {
            mn_lastButtonPressed = inButton;
            }
        
        mn_buttonDown                [ inButton ] = 1;
        mn_buttonWasDownSinceLastStep[ inButton ] = 1;
        }
    else {
        mn_buttonDown                [ inButton ] = 0;
        }
    }



static void mn_pollControllers( void ) {

    int   i;
    char  wasActiveBefore  =  mn_gamepadActive;
    

    mn_gamepadActive = 0;
    
    for( i = 0;
         i < 4;
         i ++ ) {

        XINPUT_STATE  controllerState;
        DWORD         result;

        ZeroMemory( &controllerState,
                    sizeof( XINPUT_STATE ) );

        result = XInputGetState( i,
                                 &controllerState );

        if( result == ERROR_SUCCESS ) {
            /* a connected controller */

            mn_gamepadActive = 1;


            if( controllerState.Gamepad.wButtons ) {

                mn_gamepadActive = 1;
                }
            
            
            mn_setButtonDown( MGN_BUTTON_DPAD_UP,
                              controllerState.Gamepad.wButtons
                              &
                              XINPUT_GAMEPAD_DPAD_UP );
            
            mn_setButtonDown( MGN_BUTTON_DPAD_DOWN,
                              controllerState.Gamepad.wButtons
                              &
                              XINPUT_GAMEPAD_DPAD_DOWN );

            mn_setButtonDown( MGN_BUTTON_DPAD_LEFT,
                              controllerState.Gamepad.wButtons
                              &
                              XINPUT_GAMEPAD_DPAD_LEFT );

            mn_setButtonDown( MGN_BUTTON_DPAD_RIGHT,
                              controllerState.Gamepad.wButtons
                              &
                              XINPUT_GAMEPAD_DPAD_RIGHT );

            
            mn_setButtonDown( MGN_BUTTON_XBOX_START,
                              controllerState.Gamepad.wButtons
                              &
                              XINPUT_GAMEPAD_START );

            mn_setButtonDown( MGN_BUTTON_XBOX_BACK,
                              controllerState.Gamepad.wButtons
                              &
                              XINPUT_GAMEPAD_BACK );


            mn_setButtonDown( MGN_BUTTON_STICK_LEFT_PRESS,
                              controllerState.Gamepad.wButtons
                              &
                              XINPUT_GAMEPAD_LEFT_THUMB );
            
            mn_setButtonDown( MGN_BUTTON_STICK_RIGHT_PRESS,
                              controllerState.Gamepad.wButtons
                              &
                              XINPUT_GAMEPAD_RIGHT_THUMB );


            mn_setButtonDown( MGN_BUTTON_L1,
                              controllerState.Gamepad.wButtons
                              &
                              XINPUT_GAMEPAD_LEFT_SHOULDER );
            
            mn_setButtonDown( MGN_BUTTON_R1,
                              controllerState.Gamepad.wButtons
                              &
                              XINPUT_GAMEPAD_RIGHT_SHOULDER );


            mn_setButtonDown( MGN_BUTTON_XBOX_A,
                              controllerState.Gamepad.wButtons
                              &
                              XINPUT_GAMEPAD_A );

            mn_setButtonDown( MGN_BUTTON_XBOX_B,
                              controllerState.Gamepad.wButtons
                              &
                              XINPUT_GAMEPAD_B );

            mn_setButtonDown( MGN_BUTTON_XBOX_X,
                              controllerState.Gamepad.wButtons
                              &
                              XINPUT_GAMEPAD_X );

            mn_setButtonDown( MGN_BUTTON_XBOX_Y,
                              controllerState.Gamepad.wButtons
                              &
                              XINPUT_GAMEPAD_Y );

            mn_triggerValues[0] = controllerState.Gamepad.bLeftTrigger;
            mn_triggerValues[1] = controllerState.Gamepad.bRightTrigger;

            /* map triggers to button presses when they are beyond threshold */
            mn_setButtonDown( MGN_BUTTON_L2,
                              mn_triggerValues[0]
                              >=
                              mn_triggerPressThreshold );
            
            mn_setButtonDown( MGN_BUTTON_R2,
                              mn_triggerValues[1]
                              >=
                              mn_triggerPressThreshold );

            mn_stickXValues[0] = controllerState.Gamepad.sThumbLX;
            mn_stickXValues[1] = controllerState.Gamepad.sThumbRX;


            /* Windows y values are inverted compared to similar values
               on Linux.... not sure why.  But invert them to match Linux
               values */
            mn_stickYValues[0] =  - controllerState.Gamepad.sThumbLY;
            mn_stickYValues[1] =  - controllerState.Gamepad.sThumbRY;

            /* because we're inverting these, they can end up outside
               of our stated min/max range of -32768 to +32767
               but only on the positive end, so cap them there */
            if( mn_stickYValues[0] > mn_stickMax ) {
                mn_stickYValues[0] = mn_stickMax;
                }
            if( mn_stickYValues[1] > mn_stickMax ) {
                mn_stickYValues[1] = mn_stickMax;
                }

            /* track min and max values seen */
            
            if( mn_stickXValues [ 0 ] < mn_stickXMinSeen[ 0 ] ) {
                mn_stickXMinSeen[ 0 ] = mn_stickXValues [ 0 ];
                }
            if( mn_stickXValues [ 1 ] < mn_stickXMinSeen[ 1 ] ) {
                mn_stickXMinSeen[ 1 ] = mn_stickXValues [ 1 ];
                }
            if( mn_stickXValues [ 0 ] > mn_stickXMaxSeen[ 0 ] ) {
                mn_stickXMaxSeen[ 0 ] = mn_stickXValues [ 0 ];
                }
            if( mn_stickXValues [ 1 ] > mn_stickXMaxSeen[ 1 ] ) {
                mn_stickXMaxSeen[ 1 ] = mn_stickXValues [ 1 ];
                }

            if( mn_stickYValues [ 0 ] < mn_stickYMinSeen[ 0 ] ) {
                mn_stickYMinSeen[ 0 ] = mn_stickYValues [ 0 ];
                }
            if( mn_stickYValues [ 1 ] < mn_stickYMinSeen[ 1 ] ) {
                mn_stickYMinSeen[ 1 ] = mn_stickYValues [ 1 ];
                }
            if( mn_stickYValues [ 0 ] > mn_stickYMaxSeen[ 0 ] ) {
                mn_stickYMaxSeen[ 0 ] = mn_stickYValues [ 0 ];
                }
            if( mn_stickYValues [ 1 ] > mn_stickYMaxSeen[ 1 ] ) {
                mn_stickYMaxSeen[ 1 ] = mn_stickYValues [ 1 ];
                }

            if( ! mn_gamepadTouched ) {
                
                int  s;

                int  range  =  mn_stickMax - mn_stickMin;
                
                for( s = 0;
                     s < 2;
                     s ++ ) {

                    /* has stick moved through more than a quarter of
                       its range? */
                    int  moveRange;

                    moveRange = mn_stickXMaxSeen[ s ] - mn_stickXMinSeen[ s ];
                    
                    if( moveRange > range / 4 ) {

                        mn_gamepadTouched = 1;
                        break;
                        }

                    moveRange = mn_stickYMaxSeen[ s ] - mn_stickYMinSeen[ s ];
                    
                    if( moveRange > range /  4 ) {

                        mn_gamepadTouched = 1;
                        break;
                        }
                    }
                }
            

            /* bail after getting info from first connected controller.
               Thus, if user plugs/unplugs controllers, we always take input
               from the lowest-index live controller */
               
            return;
            }
        }

    /* if all have been unplugged, revert back to gamepad being untouched
       even if it was touched before */
    mingin_clearGamepadTouchedStatus();

    if( ! mn_gamepadActive
        &&
        wasActiveBefore ) {
        
        mn_releaseAllButtons();
        }
    }



static  LARGE_INTEGER  mn_frameEndTarget;
static  LARGE_INTEGER  mn_programStartCount;


static  const char  *fullscreenSetting  =  "mingin_fullscreen.ini";



int APIENTRY WinMain( HINSTANCE  hInstance,
                      HINSTANCE  hInstancePrev,
                      PSTR       cmdline,
                      int        cmdshow ) {

    MSG            msg;
    char           success;
    
    HANDLE         frameTimer;
    int            i;
    int            b;
    char           currentlyFullscreen;
    char           firstStepDone         =  0;
    long           loopStartMS;
    long           stepCount             =  0;
    
    QueryPerformanceCounter( &mn_programStartCount );

    /* tell windows NOT to scale our application according to DPI settings
       let us specify raw window pixel sizes directly */
    SetProcessDPIAware();
    
    for( i = 0;
         i < MINGIN_WINDOWS_MAX_OPEN_FILES;
         i ++ ) {
        
        mn_fileHandles[i].live = 0;
        }

    mn_logFileHandle = mingin_startWritePersistData( "mingin_log.txt" );

    mingin_log( "Mingin starting up\n" );


    
    currentlyFullscreen = mn_getFlagSetting( fullscreenSetting,
                                             -1 );

    if( currentlyFullscreen != -1 ) {
        mn_fullscreen = currentlyFullscreen;
        }
    else {
        /* default to fullscreen on windows platform */
        currentlyFullscreen = 1;
        mn_fullscreen       = currentlyFullscreen;
        }
    
    mn_hInstance = hInstance;

    QueryPerformanceFrequency( &mn_performanceCounterFreq );

    frameTimer = CreateWaitableTimer( NULL, FALSE, NULL );

    
    
    success = mn_createWindow( hInstance,
                               cmdshow );

    if( ! success ) {
        CloseHandle( frameTimer );
        return 1;
        }

    
    minginInternal_init();

    
    for( b = 0;
         b < MGN_NUM_BUTTONS;
         b ++ ) {
        
        mn_buttonDown[b] = 0;
        mn_buttonWasDownSinceLastStep[b] = 0;
        }

    mn_setupWindowsKeyMap();
    

    mn_ticksPerFrame.QuadPart =
        mn_performanceCounterFreq.QuadPart / mn_screenRefreshRate;

    QueryPerformanceCounter( &mn_frameEndTarget );

    mn_frameEndTarget.QuadPart += mn_ticksPerFrame.QuadPart;
    
    
    while( 1 ) {
        if( PeekMessage( &msg,
                         NULL,
                         0,
                         0,
                         PM_REMOVE ) ) {

            TranslateMessage( &msg );
            DispatchMessage ( &msg );

            if( msg.message == WM_QUIT ) {
                break;
                }
            switch( msg.message ) {
                case WM_KEYDOWN:
                case WM_SYSKEYDOWN: {
                    int           vkCode  =  (int)( msg.wParam );
                    MinginButton  button  =  mn_mapWindowsKeyToButton( vkCode );


                    if( button != MGN_BUTTON_NONE ) {

                        mn_setButtonState( button,
                                           1 );
                        }
                    break;
                    }
                case WM_KEYUP:
                case WM_SYSKEYUP: {
                    int           vkCode  =  (int)( msg.wParam );
                    MinginButton  button  =  mn_mapWindowsKeyToButton( vkCode );


                    if( button != MGN_BUTTON_NONE ) {

                        mn_setButtonState( button,
                                           0 );
                        }
                    break;
                    }
                case WM_LBUTTONDOWN:
                    mn_setButtonState( MGN_BUTTON_MOUSE_LEFT,
                                       1 );
                    break;
                case WM_RBUTTONDOWN:
                    mn_setButtonState( MGN_BUTTON_MOUSE_RIGHT,
                                       1 );
                    break;
                case WM_MBUTTONDOWN:
                    mn_setButtonState( MGN_BUTTON_MOUSE_MIDDLE,
                                       1 );
                    break;
                case WM_LBUTTONUP:
                    mn_setButtonState( MGN_BUTTON_MOUSE_LEFT,
                                       0 );
                    break;
                case WM_RBUTTONUP:
                    mn_setButtonState( MGN_BUTTON_MOUSE_RIGHT,
                                       0 );
                    break;
                case WM_MBUTTONUP:
                    mn_setButtonState( MGN_BUTTON_MOUSE_MIDDLE,
                                       0 );
                    break;
                }
            }
        else {

            int               numPixels;
            int               p;
            int               gameImageI;
            int               d3dTextureI;
            ID3D11Texture2D  *backBufferTexture;
            HRESULT           result;
            LARGE_INTEGER     frameEndTime;
            
            /* game code ? */
            
            if( mn_gotQuit ) {
                break;
                }

            mn_pollControllers();
            
            minginGame_step( 0 );

            
            /* any "was pressed at all" flags have been consumed by step
               clear them */
            for( b = 0;
                 b < MGN_NUM_BUTTONS;
                 b ++ ) {
                mn_buttonWasDownSinceLastStep[b] = 0;
                }
            

            if( ! mn_firstStepRun ) {
                /* first step has been run now, can start sound thread */
                mn_openSound();
                
                mn_firstStepRun = 1;
                }
            
            
            minginGame_getScreenPixels( mn_windowW,
                                        mn_windowH,
                                        mn_gameScreenBuffer );

            /* now copy them into RGBA texture data */
            numPixels   =  mn_windowW * mn_windowH;
            gameImageI  = 0;
            d3dTextureI = 0;
            
            for( p = 0;
                 p < numPixels;
                 p ++ ) {

                /* copy rgb */
                mn_d3dGameImageTextureBytes[ d3dTextureI ++ ] =
                    mn_gameScreenBuffer[ gameImageI ++ ];

                mn_d3dGameImageTextureBytes[ d3dTextureI ++ ] =
                    mn_gameScreenBuffer[ gameImageI ++ ];

                mn_d3dGameImageTextureBytes[ d3dTextureI ++ ] =
                    mn_gameScreenBuffer[ gameImageI ++ ];

                /* fixed opaque alpha */
                mn_d3dGameImageTextureBytes[ d3dTextureI ++ ] = 255;
                }

            ID3D11DeviceContext_UpdateSubresource(
                mn_d3dDeviceContext,
                (ID3D11Resource*)mn_d3dGameImageTexture,
                0,
                NULL,
                mn_d3dGameImageTextureBytes,
                mn_windowW * 4,
                0 );

            result = IDXGISwapChain_GetBuffer( mn_dxSwapChain,
                                               0,
                                               &IID_ID3D11Texture2D,
                                               (LPVOID*)&backBufferTexture );

            if( SUCCEEDED( result ) ) {
                ID3D11DeviceContext_CopyResource(
                    mn_d3dDeviceContext,
                    (ID3D11Resource*) backBufferTexture,
                    (ID3D11Resource*) mn_d3dGameImageTexture );

                ID3D11Texture2D_Release( backBufferTexture );
                }
            
                    
            mn_swapScreen();
            
            if( ! mn_vsyncOn ) {
                /* sleep to contol frame time */
                
                LARGE_INTEGER  countDiff;
                
                QueryPerformanceCounter( &frameEndTime );

                countDiff.QuadPart =
                    mn_frameEndTarget.QuadPart - frameEndTime.QuadPart;
                
                if( countDiff.QuadPart > 0 ) {
                    /* we ended too soon */
                    LARGE_INTEGER  dueTime;

                    /* convert to 100ns chunks */
                    dueTime.QuadPart =
                        - ( ( countDiff.QuadPart * 10000000LL )
                            / mn_performanceCounterFreq.QuadPart );
                    
                    SetWaitableTimer( frameTimer,
                                      &dueTime,
                                      0,
                                      NULL,
                                      NULL,
                                      FALSE );
                    WaitForSingleObject( frameTimer,
                                         INFINITE );
                    }
                }
            
            QueryPerformanceCounter( &frameEndTime );
            
            mn_frameEndTarget.QuadPart =
                frameEndTime.QuadPart + mn_ticksPerFrame.QuadPart;

            
            if( ! firstStepDone ) {

                /* first step may contain a bunch of slow init code
                   don't include this in measurment of actual refresh rate */

                loopStartMS = mingin_getRunningTimeMilliseconds();
            
                firstStepDone = 1;
                }
            else {

                stepCount ++;
        
                if( ! mn_actualFPSMeasured
                    &&
                    loopStartMS != -1 ) {

                    long  loopRunMS  =
                        mingin_getRunningTimeMilliseconds() - loopStartMS;

                    if( loopRunMS > 3000 ) {
                        /* ran for at least 3 seconds */

                        mn_measuredRefreshRate =
                            (int)( ( stepCount * 1000 ) / loopRunMS );

                        mingin_log(
                            "Mingin measured actual steps per second: " );
                        
                        mingin_log( mn_intToString( mn_measuredRefreshRate ) );
                        mingin_log( "\n" );

                        mn_actualFPSMeasured = 1;
                        }
                    }
                }
            }
        }

    
    if( ! mn_gotQuit ) {

        /* if quit not set, that means user clicked the close box
           on the window or the OS forced us to quit */
        
        /* final step */
        minginGame_step( 1 );
        }
    

    mn_closeSound();

    mn_endBulkReadThread();

    mn_windowSetup = 0;
    
    mn_destroyWindow( hInstance );

    CloseHandle( frameTimer );

    if( mn_logFileHandle != -1 ) {
        mingin_endWritePersistData( mn_logFileHandle );
        }

    if( mn_gotQuit ) {
        /* game asked for the quit */
        return 0;
        }
    else {
        /* window or OS asked for the quit */
        return (int)( msg.wParam );
        }
    }



int mingin_getStepsPerSecond( void ) {
    if( mn_actualFPSMeasured ) {
        return mn_measuredRefreshRate;
        }
    
    return mn_screenRefreshRate;
    }



int mingin_getMillisecondsLeftInStep( void ) {

    LARGE_INTEGER  currCount;
    LARGE_INTEGER  countDiff;
    
    QueryPerformanceCounter( &currCount );

    countDiff.QuadPart =
        mn_frameEndTarget.QuadPart - currCount.QuadPart;

    if( countDiff.QuadPart <= 0 ) {
        return 0;
        }

    return (int)( ( countDiff.QuadPart * 1000 ) /
                  mn_performanceCounterFreq.QuadPart );
    }



void mingin_getRunningTime( long  *outSeconds,
                            long  *outMilliseconds ) {

    LARGE_INTEGER  currCount;
    LARGE_INTEGER  countDiff;
    long           sec;
    long           msec;
    
    QueryPerformanceCounter( &currCount );

    countDiff.QuadPart =
        currCount.QuadPart - mn_programStartCount.QuadPart;

    /* frequency is in ticks per second */
    sec  = (long)( countDiff.QuadPart / mn_performanceCounterFreq.QuadPart );

    msec = (long)( ( countDiff.QuadPart * 1000 )
                   / mn_performanceCounterFreq.QuadPart );

    msec -= sec * 1000;

    *outSeconds      = sec;
    *outMilliseconds = msec;
    }



unsigned long mingin_getEntropySeed( void ) {
    
    LARGE_INTEGER  currCount;
    unsigned long  v;
    
    QueryPerformanceCounter( &currCount );

    v  = 0x9E3779B9UL;
    v ^= (unsigned long)currCount.HighPart;
    v ^= (unsigned long)currCount.LowPart;
    
    return v;
    }



void mingin_quit( void ) {
    mn_gotQuit = 1;
    }







static char minginPlatform_isButtonDown( MinginButton  inButton ) {
        
    if( inButton <= MGN_BUTTON_NONE
        ||
        inButton >= MGN_DUMMY_LAST_BUTTON ) {
        return 0;
        }
    
    if( mn_buttonDown[ inButton ]
        ||
        mn_buttonWasDownSinceLastStep[ inButton ] ) {
        
        return 1;
        }

    if( inButton == MGN_ANY_KEY_OR_BUTTON ) {
        /* loop through entire list and see if anything is currently down */

        int i;

        for( i = 0;
             i < MGN_NUM_BUTTONS;
             i ++ ) {
            
            if( mn_buttonDown[i]
                ||
                mn_buttonWasDownSinceLastStep[i] ) {
                
                return 1;
                }
            }
        }
    if( inButton == MGN_ANY_KEY ) {
        /* loop through entire list of keys
           and see if anything is currently down */

        int i;

        for( i = MGN_FIRST_KEYBOARD_KEY;
             i <= MGN_LAST_KEYBOARD_KEY;
             i ++ ) {
            
            if( mn_buttonDown[i]
                ||
                mn_buttonWasDownSinceLastStep[i] ) {
                
                return 1;
                }
            }
        }
    
    return 0;
    }



MinginButton mingin_getPlatformPrimaryButton( int inButtonHandle ) {

    int  i;

    if( inButtonHandle < 0
        ||
        inButtonHandle >= MINGIN_NUM_BUTTON_MAPPINGS ) {
        
        return MGN_BUTTON_NONE;
        }

    if( mn_gamepadActive ) {

        i = 0;
        
        while( minginButtonMappings[ inButtonHandle ][ i ]
               !=
               MGN_MAP_END ) {
            
            MinginButton  b  =  minginButtonMappings[ inButtonHandle ][ i ];

            switch( b ) {
                case MGN_BUTTON_L1:
                case MGN_BUTTON_R1:
                case MGN_BUTTON_L2:
                case MGN_BUTTON_R2:
                case MGN_BUTTON_STICK_LEFT_PRESS:
                case MGN_BUTTON_STICK_RIGHT_PRESS:
                case MGN_BUTTON_DPAD_LEFT:
                case MGN_BUTTON_DPAD_RIGHT:
                case MGN_BUTTON_DPAD_UP:
                case MGN_BUTTON_DPAD_DOWN:
                case MGN_BUTTON_XBOX_A:
                case MGN_BUTTON_XBOX_B:
                case MGN_BUTTON_XBOX_X:
                case MGN_BUTTON_XBOX_Y:
                case MGN_BUTTON_XBOX_BACK:
                case MGN_BUTTON_XBOX_START:
                case MGN_BUTTON_XBOX_GUIDE:
                    return b;
                    break;
                }
            i++;
            }
        }
    

    /* didn't find gamepad button,
       consider mouse and keyboard */
    
    i = 0;

    while( minginButtonMappings[ inButtonHandle ][ i ]
           !=
           MGN_MAP_END ) {
        
        MinginButton  b  =  minginButtonMappings[ inButtonHandle ][ i ];

        /* all keys are possible on windows keyboard, along with
           all mouse buttons.
           
           return first mapped key or mouse button found */
        
        /* however, skip any keys that are unmapped on Windows */

        if( ( b >= MGN_FIRST_KEYBOARD_KEY
              &&
              b <= MGN_LAST_KEYBOARD_KEY ) ) {
            
            if( mn_buttonToWindowsKeyMap[ b ] != MN_NO_WIN_KEY ) {
                return b;
                }
            }
        else if( ( b >= MGN_FIRST_MOUSE_BUTTON
                   &&
                   b <= MGN_LAST_MOUSE_BUTTON ) ) {

            return b;
            }
        i++;
        }

    return MGN_BUTTON_NONE;
    }



char mingin_getPointerLocation( int  *outX,
                                int  *outY,
                                int  *outMaxX,
                                int  *outMaxY ) {
    if( mn_windowSetup ) {
        POINT p;
        
        if( GetCursorPos( &p ) ) {
            ScreenToClient( mn_windowHandle, &p );

            if( p.x < 0
                ||
                p.x > mn_realWindowW
                ||
                p.y < 0
                ||
                p.y > mn_realWindowH ) {

                return 0;
                }

            if( mn_realWindowW != mn_windowW
                ||
                mn_realWindowH != mn_windowH ) {

                int scaleFactorW;
                int scaleFactorH;
                int scaleFactor;
                int offsetX;
                int offsetY;
            
                scaleFactorW = mn_realWindowW / mn_windowW;
                scaleFactorH = mn_realWindowH / mn_windowH;

                scaleFactor = scaleFactorW;

                if( scaleFactorH < scaleFactor ) {
                    scaleFactor = scaleFactorH;
                    }

                offsetX = ( mn_realWindowW - mn_windowW * scaleFactor ) / 2;
                offsetY = ( mn_realWindowH - mn_windowH * scaleFactor ) / 2;

                p.x -= offsetX;
                    
                p.y -= offsetY;
                
                if( scaleFactor > 1 ) {
                    p.x /= scaleFactor;
                    p.y /= scaleFactor;
                    }
                }

            
            *outX = p.x;
            *outY = p.y;
            
            *outMaxX = mn_windowW;
            *outMaxY = mn_windowH;
    
            return 1;
            }
        }
    return 0;
    }



char minginPlatform_getStickPosition( MinginStick   inStick,
                                      int          *outPosition,
                                      int          *outLowerLimit,
                                      int          *outUpperLimit ) {

    if( ! mn_gamepadActive ) {
        return 0;
        }

    switch( inStick ) {
        case MGN_STICK_LEFT_TRIGGER:
            *outPosition   = mn_triggerValues[0];
            *outLowerLimit = mn_triggerMin;
            *outUpperLimit = mn_triggerMax;
            return 1;
            break;
        case MGN_STICK_RIGHT_TRIGGER:
            *outPosition   = mn_triggerValues[1];
            *outLowerLimit = mn_triggerMin;
            *outUpperLimit = mn_triggerMax;
            return 1;
            break;
        case MGN_STICK_LEFT_X:
            *outPosition   = mn_stickXValues[0];
            *outLowerLimit = mn_stickMin;
            *outUpperLimit = mn_stickMax;
            return 1;
            break;
        case MGN_STICK_RIGHT_X:
            *outPosition   = mn_stickXValues[1];
            *outLowerLimit = mn_stickMin;
            *outUpperLimit = mn_stickMax;
            return 1;
            break;
        case MGN_STICK_LEFT_Y:
            *outPosition   = mn_stickYValues[0];
            *outLowerLimit = mn_stickMin;
            *outUpperLimit = mn_stickMax;
            return 1;
            break;
        case MGN_STICK_RIGHT_Y:
            *outPosition   = mn_stickYValues[1];
            *outLowerLimit = mn_stickMin;
            *outUpperLimit = mn_stickMax;
            return 1;
            break;
        }

    return 0;
    }



char mingin_hasAnyGamepadBeenTouched( void ) {
    return mn_gamepadTouched;
    }



void mingin_clearGamepadTouchedStatus( void ) {

    int  i;

    for( i = 0;
         i < 2;
         i   ++ ) {
        mn_stickXMinSeen[ i ] = 0;
        mn_stickXMaxSeen[ i ] = 0;
        mn_stickYMinSeen[ i ] = 0;
        mn_stickYMaxSeen[ i ] = 0;
        }
    
    mn_gamepadTouched = 0;
    }



/* two internal buffers, one for regular mingin_log calls
   and the other for calls from the bulk reading thread */
void mingin_logWithBufferNumber( const char  *inString,
                                 int          inBufferNumber ) {
    
    if( mn_logFileHandle != -1 ) {

        /* on windows, we do \n -> \r\n conversion */
        
        /* leave room in buffer for double-char \r\n
           do not need terminating \0 */

        /* Note that this will truncate any log entries longer than 255 */
        
        enum{  bufferLength  =  255  };

        static  char  buffer[2][ bufferLength + 1 ];

        int  origLen  =  mn_stringLength( inString );
        int  i;
        int  newI  =  0;
        
        for( i = 0;
             i < origLen
             &&
             newI < bufferLength;
             i ++ ) {

            char  c  =  inString[i];
            
            if( c == '\n' ) {
                buffer[ inBufferNumber ][ newI++ ] = '\r';
                buffer[ inBufferNumber ][ newI++ ] = '\n';
                }
            else {
                buffer[ inBufferNumber ][ newI++ ] = c;
                }
            }
        
        mingin_writePersistData( mn_logFileHandle,
                                 newI,
                                 (unsigned char *)( buffer[ inBufferNumber ] ) );
        }
    return;
    }



void mingin_log( const char  *inString ) {
    mingin_logWithBufferNumber( inString,
                                0 );
    }



void mingin_logBulkThread( const char  *inString ) {
    mingin_logWithBufferNumber( inString,
                                1 );
    }




char mingin_toggleFullscreen( char  inFullscreen ) {

    if( inFullscreen == mn_fullscreen ) {
        return 1;
        }

    mn_releaseAllButtons();
    
    mn_ignoreWindowDestroy = 1;
                    
    mn_destroyWindow( mn_hInstance );
    
    mn_fullscreen = inFullscreen;

    /* here we pass in our own cmdshow parameter, and we don't reuse
       the one originally passed into WinMain, because it might
       a SW_SHOWMAXIMIZED, which causes our windowed mode to stretch
       to fill the screen */
    mn_createWindow( mn_hInstance,
                     SW_SHOW );
    
    /* recompute in case screen refresh rate has changed */
    mn_ticksPerFrame.QuadPart =
        mn_performanceCounterFreq.QuadPart /
        mn_screenRefreshRate;
    
    mn_ignoreWindowDestroy = 0;

    mn_saveFlagSetting( fullscreenSetting,
                        inFullscreen );

    return 1;
    }



char mingin_isFullscreen( void ) {
    return mn_fullscreen;
    }



MinginButton mingin_getLastButtonPressed( void ) {
        
    MinginButton last = mn_lastButtonPressed;
    
    mn_lastButtonPressed = MGN_BUTTON_NONE;
    return last;
    }



static char *mn_windowsGetFilePath( const char  *inFolderName,
                                    const char  *inFileName ) {
    
    enum{  MAX_PATH_LEN  =  255,
           NUM_BUFFERS   =    2   };

    static  int   curBuffer  = 0;
    
    static  char  buffer[ NUM_BUFFERS ][ MAX_PATH_LEN + 1 ];

    
    int  i  =  0;
    int  j  =  0;

    
    curBuffer ++;

    if( curBuffer >= NUM_BUFFERS ) {
        curBuffer = 0;
        }
    
    while( i < MAX_PATH_LEN
           &&
           inFolderName[i] != '\0' ) {
        
        buffer[curBuffer][i] = inFolderName[i];
        i++;
        }
    
    /* now separator */
    if( i < MAX_PATH_LEN ) {
        buffer[curBuffer][i] = '\\';
        i++;
        }
    
    while( i < MAX_PATH_LEN
           &&
           inFileName[j] != '\0' ) {
        
        buffer[curBuffer][i] = inFileName[j];
        i++;
        j++;
        }

    /* now terminate */
    if( i < MAX_PATH_LEN ) {
        buffer[curBuffer][i] = '\0';
        }
    
    return buffer[curBuffer];
    }


/* returns 0 if none found (full) */
static MinginFileHandle *mn_findEmptyFileHandle( int  *outIndex ) {

    int  i;

    for( i = 0;
         i < MINGIN_WINDOWS_MAX_OPEN_FILES;
         i ++ ) {

        if( mn_fileHandles[i].live == 0 ) {
            *outIndex = i;
            return &( mn_fileHandles[i] );
            }
        }

    *outIndex = -1;
    return 0;
    }




static int mn_windowsFileOpenRead( const char  *inFolderName,
                                   const char  *inFileName,
                                   int         *outTotalBytes ) {
    
    char              *path         =  mn_windowsGetFilePath( inFolderName,
                                                              inFileName );
    MinginFileHandle  *fileHandle;
    int                fileIndex;
    DWORD              fileSize;
    
    *outTotalBytes = 0;

    fileHandle = mn_findEmptyFileHandle( &fileIndex );

    if( fileHandle == 0 ) {
        mingin_log( "Failed to open file for reading, "
                    "too many open file handles on Windows.\n" );
        return -1;
        }

    fileHandle->h = CreateFileA( path,
                                 GENERIC_READ,
                                 FILE_SHARE_READ,
                                 NULL,
                                 OPEN_EXISTING,
                                 FILE_ATTRIBUTE_NORMAL,
                                 NULL );

    if( fileHandle->h == INVALID_HANDLE_VALUE ) {
        return -1;
        }

    fileSize = GetFileSize( fileHandle->h,
                            NULL );

    if( fileSize == INVALID_FILE_SIZE ) {
        /* failed to get size, OR file is bigger than 4 GB,
           which is not supported */

        CloseHandle( fileHandle->h );
        
        return -1;
        }

    *outTotalBytes = (int)( fileSize );

    fileHandle->live = 1;
    
    
    return fileIndex;
    }



static int mn_windowsFileOpenWrite( const char  *inFolderName,
                                    const char  *inFileName,
                                    char         inAppend ) {

    /* make sure folder exists */
    char  folderExists       =  0;
    DWORD attributes         =  GetFileAttributesA( inFolderName );

    DWORD desiredAccess      =  GENERIC_WRITE;
    DWORD createDisposition  =  CREATE_ALWAYS;

    if( inAppend ) {
        desiredAccess     = FILE_APPEND_DATA;
        createDisposition = OPEN_ALWAYS;
        }

    
    if( attributes != INVALID_FILE_ATTRIBUTES ) {
        if( attributes & FILE_ATTRIBUTE_DIRECTORY ) {
            folderExists = 1;
            }
        }
    
    if( ! folderExists ) {
        if( CreateDirectoryA( inFolderName,
                              NULL ) ) {
            folderExists = 1;
            }
        }
    
    if( folderExists ) {

        char              *path         =  mn_windowsGetFilePath( inFolderName,
                                                                  inFileName );
        MinginFileHandle  *fileHandle;
        int                fileIndex;

        fileHandle = mn_findEmptyFileHandle( &fileIndex );

        if( fileHandle == 0 ) {
            mingin_log( "Failed to open file for writing, "
                        "too many open file handles on Windows.\n" );
            return -1;
            }

        fileHandle->h = CreateFileA( path,
                                     desiredAccess,
                                     0,
                                     NULL,
                                     createDisposition,
                                     FILE_ATTRIBUTE_NORMAL,
                                     NULL );

        if( fileHandle->h == INVALID_HANDLE_VALUE ) {
            return -1;
            }

        if( ! inAppend ) {
            /* for non-appended files,
               force allocation so that they
               are pushed out of the MFT space
               used for very tiny files.  The
               problem with non-allocated MFT files
               is that as the file size grows,
               the system needs to transfers the
               file out of the MFT block, which
               results in lots of extra time when
               writing many files.

               Even allocating a single byte here
               forces the file to be allocated
               outside of the MFT block.

               The down-side to doing this is
               additional space overhead
               for very tiny files.  But let's
               assume that the average game application
               doesn't write loads of very tiny files.

               This was motivated by Chessamphetamine
               generating hundreds of glow cache files
               on first start-up.  These files
               were all too big to fit in the MFT
               block, but each one started small
               (as the first headers were written),
               so they each started out in the MFT
               block and had to be transfered
               as additional bytes were written,
               causing a 10 slowdown over the same
               operation on Linux.
            */
            FILE_ALLOCATION_INFO  allocInfo;

            allocInfo.AllocationSize.QuadPart = 1;
            
            SetFileInformationByHandle(
                fileHandle->h,
                FileAllocationInfo,
                &allocInfo,
                sizeof( allocInfo ) );
            
            }
        
        
        fileHandle->live = 1;
    
    
        return fileIndex;
        }
    else {
        return -1;
        }
    }



static char mn_windowsFileWrite( int                   inFD,
                                 int                   inNumBytesToWrite,
                                 const unsigned char  *inByteBuffer ) {
    
    int                numWritten  =  0;
    MinginFileHandle  *fileHandle;

    if( inFD < 0 ) {
        return 0;
        }

    fileHandle = &( mn_fileHandles[ inFD ] );

    if( ! fileHandle->live ) {
        return 0;
        }
    
    while( numWritten < inNumBytesToWrite ) {
        DWORD  numLeftToWrite      =  (DWORD)( inNumBytesToWrite -
                                               numWritten );
        DWORD  numWrittenThisTime;

        if( ! WriteFile( fileHandle->h,
                         &( inByteBuffer[ numWritten ] ),
                         numLeftToWrite,
                         &numWrittenThisTime,
                         NULL ) ) {
            return 0;
            }

        if( numWrittenThisTime == 0 ) {
            /* WriteFile didn't return an error, but 0 bytes were written.
               treat this as an error (so we don't loop forever if we're
               stuck not making progress)  */
            return 0;
            }
        
        numWritten += (int)numWrittenThisTime;
        }

    return 1;
    }



static int mn_windowsFileRead( int             inFD,
                               int             inNumBytesToRead,
                               unsigned char  *inByteBuffer ) {
    
    int                numRead     =  0;
    MinginFileHandle  *fileHandle;

    if( inFD < 0 ) {
        return -1;
        }

    fileHandle = &( mn_fileHandles[ inFD ] );
    
    if( ! fileHandle->live ) {
        return -1;
        }
    
    while( numRead < inNumBytesToRead ) {
        
        DWORD  numLeftToRead     =  (DWORD)( inNumBytesToRead - numRead );
        DWORD  numReadThisTime;

        if( ! ReadFile( fileHandle->h,
                        &( inByteBuffer[ numRead ] ),
                        numLeftToRead,
                        &numReadThisTime,
                        NULL ) ) {

            /* read failed */
            return -1;
            }

        if( numReadThisTime == 0 ) {
            /* end of file condition */
            return numRead;
            }
        
        numRead += (int)numReadThisTime;
        }

    return numRead;
    }



static char mn_windowsFileSeek( int  inFD,
                                int  inAbsoluteBytePosition ) {

    MinginFileHandle  *fileHandle;
    DWORD              result;

    if( inFD < 0 ) {
        return 0;
        }

    fileHandle = &( mn_fileHandles[ inFD ] );
    
    if( ! fileHandle->live ) {
        return 0;
        }

    result = SetFilePointer( fileHandle->h,
                             inAbsoluteBytePosition,
                             NULL,
                             FILE_BEGIN );

    if( result == INVALID_SET_FILE_POINTER ){
        return 0;
        }
    return 1;
    }



static int mn_windowsFileGetPos( int  inFD ) {

    MinginFileHandle  *fileHandle;
    DWORD              result;

    if( inFD < 0 ) {
        return -1;
        }

    fileHandle = &( mn_fileHandles[ inFD ] );
    
    if( ! fileHandle->live ) {
        return -1;
        }

    result = SetFilePointer( fileHandle->h,
                             0,
                             NULL,
                             FILE_CURRENT );

    if( result == INVALID_SET_FILE_POINTER ){
        return -1;
        }
    
    return (int)result;
    }



int mingin_startWritePersistData( const char  *inStoreName ) {
    
    return mn_windowsFileOpenWrite( mn_settingsDirName,
                                    inStoreName,
                                    0 );
    }



int mingin_startAppendPersistData( const char  *inStoreName ) {
    
    return mn_windowsFileOpenWrite( mn_settingsDirName,
                                    inStoreName,
                                    1 );
    }



int mingin_startReadPersistData( const char  *inStoreName,
                                 int         *outTotalBytes ) {
    
    return mn_windowsFileOpenRead( mn_settingsDirName,
                                   inStoreName,
                                   outTotalBytes );
    }



char mingin_writePersistData( int                   inStoreWriteHandle,
                              int                   inNumBytesToWrite,
                              const unsigned char  *inByteBuffer ) {
    
    return mn_windowsFileWrite( inStoreWriteHandle,
                                inNumBytesToWrite,
                                inByteBuffer );
    }



int mingin_readPersistData( int             inStoreReadHandle,
                            int             inNumBytesToRead,
                            unsigned char  *inByteBuffer ) {

    return mn_windowsFileRead( inStoreReadHandle,
                               inNumBytesToRead,
                               inByteBuffer );
    }



char mingin_seekPersistData( int  inStoreReadHandle,
                             int  inAbsoluteBytePosition ) {
    
    return mn_windowsFileSeek( inStoreReadHandle,
                               inAbsoluteBytePosition );
    }



int mingin_getPersistDataPosition( int  inStoreReadHandle ) { 
    return mn_windowsFileGetPos( inStoreReadHandle );
   }


static void mn_windowsCloseFile( int  inFD ) {
    
    MinginFileHandle  *fileHandle  =  &( mn_fileHandles[ inFD ] );

    if( ! fileHandle->live ) {
        return;
        }
    CloseHandle( fileHandle->h );
    fileHandle->live = 0;
    }



void mingin_endWritePersistData( int  inStoreWriteHandle ) {
    mn_windowsCloseFile( inStoreWriteHandle );
    }



void mingin_endReadPersistData( int  inStoreReadHandle ) {
    mn_windowsCloseFile( inStoreReadHandle );
    }



void mingin_deletePersistData( const char  *inStoreName ) {
    
    char  *path  =  mn_windowsGetFilePath( mn_settingsDirName,
                                           inStoreName );
    
    DeleteFileA( path );
    }



char mingin_renamePersistData( const char  *inStoreName,
                               const char  *inStoreNewName ) {

    char  *pathOld  =  mn_windowsGetFilePath( mn_settingsDirName,
                                              inStoreName );
    char  *pathNew  =  mn_windowsGetFilePath( mn_settingsDirName,
                                              inStoreNewName );

    int    result   =  MoveFileExA( pathOld,
                                    pathNew,
                                    MOVEFILE_REPLACE_EXISTING );

    if( result == 0 ) {
        return 0;
        }
    else {
        return 1;
        }
    }



#define  MINGIN_MAX_NUM_BULK_CHANGE_RECORDS   128


/* including \0 termination */
#define  MINGIN_BULK_NAME_MAX_LENGTH  128

typedef struct MinginBulkChangeRecord {
        
        char            bulkName[ MINGIN_BULK_NAME_MAX_LENGTH ];
        
        ULARGE_INTEGER  modTime;
        
    } MinginBulkChangeRecord;



static  MinginBulkChangeRecord  mn_bulkChangeRecords
                                    [ MINGIN_MAX_NUM_BULK_CHANGE_RECORDS ];

static  int                     mn_numBulkChangeRecords      =  0;
static  ULARGE_INTEGER          mn_latestBulkChangeModTime   =  { { 0, 0 } };
static  char                    mn_bulkChangeOverflowLogged  =  0;


/* note that in many circumstances, mn_latestBulkChangeModTime is sufficient
   to track when any bulk data file changes, since a file will become
   newer than the latest file when it is updated.

   If we're only updating one file at a time, and the game client is
   checking modified status fast enough to not miss any of these changes,
   mn_latestBulkChangeModTime will not miss anything.

   However, in cases where multiple files are being updated before
   the game client checks for file modifications, some files might be missed.

   This is why keeping one record per file is ideal, if we can.  However,
   we don't want to waste static memory space with a huge buffer of these
   to cover all cases.
*/


static ULARGE_INTEGER mn_windowsGetModTime( const char  *inBulkName ) {
    
    const char  *path         =  mn_windowsGetFilePath( mn_bulkDataDirName,
                                                        inBulkName );
    HANDLE           fileHandle;
    FILETIME         fileTime;
    ULARGE_INTEGER   returnVal;

    returnVal.QuadPart = 0;

    fileHandle = CreateFileA( path,
                              GENERIC_READ,
                              FILE_SHARE_READ,
                              NULL,
                              OPEN_EXISTING,
                              FILE_ATTRIBUTE_NORMAL,
                              NULL );

    if( fileHandle == INVALID_HANDLE_VALUE ) {
        return returnVal;
        }

    
    if( ! GetFileTime( fileHandle,
                       NULL,
                       NULL,
                       &fileTime ) ) {

        CloseHandle( fileHandle );
        
        return returnVal;
        }

    CloseHandle( fileHandle );

    returnVal.u.LowPart = fileTime.dwLowDateTime;
    returnVal.u.HighPart = fileTime.dwHighDateTime;
    
    return returnVal;
    }



static void mn_logModTime( const char  *inBulkName ) {

    int              i;
    int              foundI     =  -1;
    ULARGE_INTEGER   modTime;

    modTime = mn_windowsGetModTime( inBulkName );
    
    if( modTime.QuadPart == 0 ) {

        mingin_log( "Failed to get mod time for bulk data file: " );
        mingin_log( inBulkName );
        mingin_log( "\n" );
        
        return;
        }

    
    /* update our global latest mod time */
    
    if( modTime.QuadPart > mn_latestBulkChangeModTime.QuadPart ) {
        mn_latestBulkChangeModTime.QuadPart = modTime.QuadPart;
        }
    
    
    for( i = 0;
         i < mn_numBulkChangeRecords;
         i ++ ) {

        if( mn_stringsEqualLimit(
                inBulkName,
                mn_bulkChangeRecords[ i ].bulkName,
                MINGIN_BULK_NAME_MAX_LENGTH ) ) {

            foundI = i;
            break;
            }
        }

    if( foundI == -1 ) {
        /* no existing record, try to make a new one */
        
        if( mn_numBulkChangeRecords == MINGIN_MAX_NUM_BULK_CHANGE_RECORDS ) {
            /* no room for new record */

            if( ! mn_bulkChangeOverflowLogged ) {
                /* only log once, to avoid flooding log with tons
                   of messages if a game opens lots of bulk data files */
                mingin_log( "Mingin:  Ran out of room in static "
                            "bulkChangeRecord array, "
                            "rapid-fire changes to bulk data files may result "
                            "in some changes being missed.\n" );
                
                mn_bulkChangeOverflowLogged = 1;
                }
            
            return;
            }

        foundI = mn_numBulkChangeRecords;

        mn_bulkChangeRecords[ foundI ].modTime.QuadPart = 0;

        /* copy name into record */
        i = 0;
        while( i < MINGIN_BULK_NAME_MAX_LENGTH - 1
               &&
               inBulkName[i] != '\0' ) {
            
            mn_bulkChangeRecords[ foundI ].bulkName[i] = inBulkName[i];
            i ++;
            }

        /* terminate */
        mn_bulkChangeRecords[ foundI ].bulkName[i] = '\0';
        
        mn_numBulkChangeRecords ++;
        }

    if( foundI != -1 ) {
        /* update found (or new) record with mod time */
        mn_bulkChangeRecords[ foundI ].modTime.QuadPart = modTime.QuadPart;
        }
    }



int mingin_startReadBulkData( const char  *inBulkName,
                              int         *outTotalBytes ) {
    
    mn_logModTime( inBulkName );
    
    return mn_windowsFileOpenRead( mn_bulkDataDirName,
                                   inBulkName,
                                   outTotalBytes );
    }



typedef struct MinginBulkReadBuffer {
        
        int             bulkDataHandle;

        int             bufferSize;

        unsigned char  *buffer;

        /* spot in the ring buffer where the next byte produced by the
           producer will go */
        int             producerPos;

        /* spot in the ring buffer where the next byte read by the consumer
           will come from */
        int             consumerPos;

        /* where the producer will read the next byte from in the bulk
           data resource the next time it tries to read bytes */
        int             nextProducerResourcePos;

        /* when the consumer consumes the byte at consumerPos,
           where did this byte come from in the bulk data resource? */
        int             nextConsumerResourcePos;

        char            endOfFileReached;
        
    } MinginBulkReadBuffer;



#define  MINGIN_MAX_BULK_READ_BUFFERS  16

static  MinginBulkReadBuffer  mn_bulkReadBuffers[ MINGIN_MAX_BULK_READ_BUFFERS ];

static  int                   mn_numBulkReadBuffers    =  0;
static  char                  mn_bulkReadThreadLive    =  0;
static  char                  mn_bulkReadLocksLive     =  0;
/* this critical section protects file operations on the underlying files */
static  CRITICAL_SECTION      mn_bulkFileOpsCriticalSection;
/* this critical section protects the bulk buffer data structure */
static  CRITICAL_SECTION      mn_bulkBufferCriticalSection;
static  CONDITION_VARIABLE    mn_bulkCanWriteCondition;
static  HANDLE                mn_bulkReadThread;



static void mn_lockBulkBuffers( void ) {
    if( ! mn_bulkReadLocksLive ) {
        return;
        }
    
    EnterCriticalSection( &mn_bulkBufferCriticalSection );
    }



static void mn_unlockBulkBuffers( void ) {
    if( ! mn_bulkReadLocksLive ) {
        return;
        }

    LeaveCriticalSection( &mn_bulkBufferCriticalSection );
    }



static void mn_lockBulkFileOps( void ) {
    if( ! mn_bulkReadLocksLive ) {
        return;
        }

    EnterCriticalSection( &mn_bulkFileOpsCriticalSection );
    }



static void mn_unlockBulkFileOps( void ) {
    if( ! mn_bulkReadLocksLive ) {
        return;
        }

    LeaveCriticalSection( &mn_bulkFileOpsCriticalSection );
    }



/* returns 0 if no buffer exists for this handle */
static MinginBulkReadBuffer *mn_getBulkReadBuffer( int  inBulkDataHandle ) {

    int  i;
    
    for( i = 0;
         i < mn_numBulkReadBuffers;
         i ++ ) {

        if( mn_bulkReadBuffers[ i ].bulkDataHandle == inBulkDataHandle ) {

            return &( mn_bulkReadBuffers[ i ] );
            }
        }
    
    return 0;
    }



/*
  must call mn_lockBulkBuffers() before calling

  This call will unlock before returning.

  returns
     1  if something read
     0  if the buffer was full OR there was nothing left to read in file */
static char mn_processBulkReadBuffer( MinginBulkReadBuffer *inBuffer ) {
    
    enum{  BUFFER_SIZE             =  512 };
    int    ourDesiredResourcePos;
    int    maxNumReadBytes;
    int    truePos;
    int    numRead;
    int    i;
    int    p;
    int    bulkDataHandle;
    
    static  unsigned char  buffer[ BUFFER_SIZE ];

    
    if( inBuffer->producerPos    ==  inBuffer->consumerPos - 1
        ||
        ( inBuffer->consumerPos  ==  0
          &&
          inBuffer->producerPos  ==  inBuffer->bufferSize - 1 ) ) {

        /* consumer is behind, producer is nipping at consumer's
           heels, no room to read more */
        mn_unlockBulkBuffers();
        
        return 0;
        }

    ourDesiredResourcePos = inBuffer->nextProducerResourcePos;

    if( inBuffer->producerPos < inBuffer->consumerPos ) {
        maxNumReadBytes = inBuffer->consumerPos - inBuffer->producerPos - 1;
        }
    else if( inBuffer->producerPos >= inBuffer->consumerPos ) {
        /* include wrap-around in room left */
        maxNumReadBytes = inBuffer->bufferSize - inBuffer->producerPos
                          + inBuffer->consumerPos
                          - 1;
        }


    if( maxNumReadBytes > BUFFER_SIZE ) {
        maxNumReadBytes = BUFFER_SIZE;
        }


    /* keep this lock while thread is working with bulkDataHandle
       to make sure it isn't seeked or read or closed out from under us */
    mn_lockBulkFileOps();
    
    bulkDataHandle = inBuffer->bulkDataHandle;
    
    mn_unlockBulkBuffers();
    
    
    
    truePos = mn_windowsFileGetPos( bulkDataHandle );

    if( truePos == -1 ) {
        mingin_logBulkThread(
            "Failed to get position from buffered bulk resource.\n" );
        mn_unlockBulkFileOps();
        return 0;
        }

    if( truePos != ourDesiredResourcePos ) {
        /* need to seek */

        if( ! mn_windowsFileSeek( bulkDataHandle,
                                  ourDesiredResourcePos ) ) {

            mingin_logBulkThread(
                "Failed to seek in buffered bulk resource.\n" );
            mn_unlockBulkFileOps();
            return 0;
            }
        }

    numRead = mn_windowsFileRead( bulkDataHandle,
                                  maxNumReadBytes,
                                  buffer );

    if( numRead == -1 ) {
        mingin_logBulkThread(
            "Failed to read from buffered bulk resource.\n" );
        mn_unlockBulkFileOps();
        return 0;
        }

    
    mn_unlockBulkFileOps();
    

    /* now copy into shared buffer */

    mn_lockBulkBuffers();

    /* re-get our buffer, since we had buffer structure unlocked for a bit */

    inBuffer = mn_getBulkReadBuffer( bulkDataHandle );

    if( inBuffer == 0 ) {
        /* our buffer has been destroyed while we were unlocked */
        mn_unlockBulkBuffers();
        return 0;
        }
    
    
    if( inBuffer->nextProducerResourcePos != ourDesiredResourcePos ) {
        /* file has been seeked out from under us while
           we were reading...
           do NOT put this into the buffer
           just return, and deal with this next iteration */

        mn_unlockBulkBuffers();
        return 1;
        }

    if( numRead < maxNumReadBytes ) {
        inBuffer->endOfFileReached = 1;
        }

    /* p will never catch up to consumer pos,
       because we limited our read size above to deal with this */
    p = inBuffer->producerPos;
    
    for( i = 0;
         i < numRead;
         i ++ ) {

        inBuffer->buffer[ p ] = buffer[ i ];

        p ++;

        /* wrap around */
        if( p >= inBuffer->bufferSize ) {
            p = 0;
            }
        }

    inBuffer->producerPos = p;

    inBuffer->nextProducerResourcePos = ourDesiredResourcePos + numRead;

    mn_unlockBulkBuffers();

    if( numRead > 0 ) {
        return 1;
        }
    else {
        return 0;
        }
    }
    


static DWORD WINAPI mn_bulkReadThreadFunction( LPVOID inArg ) {

    int    i;

    /* suppress warning, arg not needed */
    if( inArg == 0 ) {

        }
    
    mn_lockBulkBuffers();

    while( 1 ) {

        char  anyProgress = 0;

        /* we always have the lock when we head into next iteration of
           this while loop */
        
        if( ! mn_bulkReadThreadLive ) {
            
            mn_unlockBulkBuffers();
            
            return 0;
            }

        for( i = 0;
             i < mn_numBulkReadBuffers;
             i ++ ) {

            /* we must hold lock when calling */
            anyProgress =
                mn_processBulkReadBuffer( &( mn_bulkReadBuffers[ i ] ) )
                ||
                anyProgress;
            /* it unlocks when it returns */

            /* re-lock before we check mn_numBulkReadBuffers limit again */
            mn_lockBulkBuffers();
            }

        /* when we come out of the loop, we have the lock */
        
        if( ! anyProgress ) {
            /* all buffers are full, waiting for consumer to read more */

            /* sleep until some consumer signals us */

            if( ! mn_bulkReadThreadLive ) {
                /* but not if our thread has ended */
                mn_unlockBulkBuffers();
            
                return 0;
                }
            
            /* this sleeps until signal happens and then auto
               re-aquires the mutex */
            SleepConditionVariableCS( &mn_bulkCanWriteCondition,
                                      &mn_bulkBufferCriticalSection,
                                      INFINITE );

            /* when we wait up from wait, we have the critical section
               locked again
               keep it locked as we head into next iteration of while loop */
            }
        }
    }


static void mn_setupBulkReadThread( void ) {
    
    if( mn_bulkReadThreadLive ) {
        return;
        }

    mn_bulkReadLocksLive = 0;

    InitializeCriticalSection( &mn_bulkBufferCriticalSection );
    InitializeCriticalSection( &mn_bulkFileOpsCriticalSection );
    InitializeConditionVariable( &mn_bulkCanWriteCondition );
    
    mn_bulkReadLocksLive = 1;
    
    mn_bulkReadThreadLive = 1;



    mn_bulkReadThread = CreateThread( NULL,
                                      0,
                                      mn_bulkReadThreadFunction,
                                      NULL,
                                      0,
                                          NULL );

    if( mn_bulkReadThread == NULL ) {
        mingin_log( "Failed to start bulk read thread.\n" );
        mn_bulkReadThreadLive = 0;
        mn_bulkReadLocksLive = 0;

        DeleteCriticalSection( &mn_bulkBufferCriticalSection );
        DeleteCriticalSection( &mn_bulkFileOpsCriticalSection );
        
        return;
        }

    mingin_log( "Bulk data read thread started.\n" );
    }



static void mn_endBulkReadThread( void ) {
    
    if( ! mn_bulkReadThreadLive ) {
        return;
        }
        
    mn_lockBulkBuffers();
    mn_bulkReadThreadLive = 0;

    /* wake producer thread up if it's waiting */
    WakeConditionVariable( &mn_bulkCanWriteCondition );
    
    mn_unlockBulkBuffers();


    if( WaitForSingleObject( mn_bulkReadThread,
                             INFINITE )       != WAIT_OBJECT_0 ) {
        
        mingin_log( "Failed to join bulk read thread at exit\n" );
        }

    mn_bulkReadLocksLive = 0;

    DeleteCriticalSection( &mn_bulkBufferCriticalSection );
    DeleteCriticalSection( &mn_bulkFileOpsCriticalSection );
    
    
    mingin_log( "Ended bulk read thread.\n" );
    }



void mingin_setBulkDataReadBuffer( int             inBulkDataHandle,
                                   int             inBufferSize,
                                   unsigned char  *inBuffer ) {

    MinginBulkReadBuffer  *b;
    int                    numRead;

    mn_setupBulkReadThread();

    mn_lockBulkBuffers();

    if( ! mn_bulkReadThreadLive ) {
        /* buffer thread system not up and running */
        mn_unlockBulkBuffers();
        return;
        }

    if( mn_numBulkReadBuffers >= MINGIN_MAX_BULK_READ_BUFFERS ) {
        /* full */
        mn_unlockBulkBuffers();
        return;
        }
    
    if( mn_getBulkReadBuffer( inBulkDataHandle ) != 0 ) {
        /* exists already */
        mn_unlockBulkBuffers();
        return;
        }

    b = &( mn_bulkReadBuffers[ mn_numBulkReadBuffers ] );

    b->bulkDataHandle = inBulkDataHandle;

    b->bufferSize = inBufferSize;

    b->buffer = inBuffer;

    b->producerPos = 0;
    b->consumerPos = 0;

    b->nextConsumerResourcePos = mn_windowsFileGetPos( inBulkDataHandle );

    if( b->nextConsumerResourcePos == -1 ) {
        /* failed to get pos */
        mn_unlockBulkBuffers();
        return;
        }
    
    /* pre-fill buffer */
    numRead = mn_windowsFileRead( inBulkDataHandle,
                                  inBufferSize - 1,
                                  inBuffer );

    if( numRead == -1 ) {
        mn_unlockBulkBuffers();
        return;
        }

    b->producerPos += numRead;
    
    b->nextProducerResourcePos = mn_windowsFileGetPos( inBulkDataHandle );
    
    if( b->nextProducerResourcePos == -1 ) {
        /* failed to get pos */
        mn_unlockBulkBuffers();
        return;
        }
    
    b->endOfFileReached = 0;

    if( numRead != inBufferSize - 1 ) {
        
        /* got to end of file on first read */
        b->endOfFileReached = 1;
        }
    
    mn_numBulkReadBuffers ++;

    mn_unlockBulkBuffers();
    }



static void mn_removeBulkDataReadBuffer( int  inBulkDataHandle ) {

    int  i;

    mn_lockBulkBuffers();
    
    for( i = 0;
         i < mn_numBulkReadBuffers;
         i ++ ) {

        if( mn_bulkReadBuffers[ i ].bulkDataHandle == inBulkDataHandle ) {

            /* found */

            /* swap last into this spot and shrink */
            
            if( i != mn_numBulkReadBuffers - 1 ) {
                
                mn_bulkReadBuffers[ i ] =
                    mn_bulkReadBuffers[ mn_numBulkReadBuffers - 1 ];
                }

            mn_numBulkReadBuffers --;

            mn_unlockBulkBuffers();
            
            return;
            }
        }

    /* not found */
    mn_unlockBulkBuffers();
    }



/* must call mn_lockBulkBuffers before calling
   unlocks before returning */
static int mn_bufferedBulkRead( int             inBulkDataHandle,
                                int             inNumBytesToRead,
                                unsigned char  *inByteBuffer ) {
    
    MinginBulkReadBuffer  *buffer;
    int                    c;
    int                    p;
    int                    b;
    
    buffer = mn_getBulkReadBuffer( inBulkDataHandle );

    if( buffer == 0 ) {
        mn_unlockBulkBuffers();
        return -1;
        }

    p = buffer->producerPos;
    c = buffer->consumerPos;
    b = 0;
    
    while( c != p
           &&
           b < inNumBytesToRead ) {

        inByteBuffer[ b++ ] = buffer->buffer[ c++ ];

        if( c >= buffer->bufferSize ) {
            /* wrap around */
            c = 0;
            }
        }

    buffer->consumerPos = c;
    buffer->nextConsumerResourcePos += b;
    
    if( b < inNumBytesToRead
        &&
        ! buffer->endOfFileReached ) {
        
        /* we read everything in ring buffer, and we still need more
           in this case, read from the actual underlying file
           keep lock while we do this, so that i/o thread doesn't
           try to read while we're in here */

        int  numExtra  = inNumBytesToRead - b;

        int  numRead;
        int  truePos;
        
        mn_lockBulkFileOps();

        truePos = mn_windowsFileGetPos( inBulkDataHandle );

        if( truePos == -1 ) {
            mn_unlockBulkFileOps();
            mn_unlockBulkBuffers();
            return -1;
            }
        if( truePos != buffer->nextConsumerResourcePos ) {
            /* io thread did some file reading that's not in the buffer
               yet, and changed the file position

               seek to where we actually want to be */
            
            if( ! mn_windowsFileSeek( inBulkDataHandle,
                                      buffer->nextConsumerResourcePos ) ) {
                mn_unlockBulkFileOps();
                mn_unlockBulkBuffers();
                return -1;
                }
            }
        
        numRead = mn_windowsFileRead( inBulkDataHandle,
                                      numExtra,
                                      &( inByteBuffer[ b ] ) );
        mn_unlockBulkFileOps();
        
        if( numRead == -1 ) {
            mn_unlockBulkBuffers();

            return -1;
            }
        b += numRead;

        /* keep track of where our consumer is at in the file now */
        buffer->nextConsumerResourcePos += numRead;

        /* tell io thread that it needs to read from a different
           spot in the file next time */
        buffer->nextProducerResourcePos = buffer->nextConsumerResourcePos;
        }

    if( b > 0
        &&
        ! buffer->endOfFileReached ){
        /* tell producer that there's room to write more in the buffer
           we must hold the lock while doing this */

        /* note that we do NOT do this if producer has reached the
           end of the file, since that will wake them up to do
           nothing */
        
        WakeConditionVariable( & mn_bulkCanWriteCondition );
        }

    mn_unlockBulkBuffers();

    return b;
    }


/* must call mn_lockBulkBuffers before calling
   unlocks before returning */
static char mn_bufferedBulkSeek( int  inBulkDataHandle,
                                 int  inAbsoluteBytePosition ) {

    MinginBulkReadBuffer  *buffer;

    buffer = mn_getBulkReadBuffer( inBulkDataHandle );

    if( buffer == 0 ) {
        mn_unlockBulkBuffers();
        return 0;
        }

    if( buffer->nextConsumerResourcePos == inAbsoluteBytePosition ) {
        /* already there */
        mn_unlockBulkBuffers();
        return 1;
        }
    /* an actual seek
       in this case, reset all the positions in the buffer,
       starting over with an empty buffer */

    buffer->producerPos = 0;
    buffer->consumerPos = 0;

    /* producer will seek here before its next read */
    buffer->nextProducerResourcePos = inAbsoluteBytePosition;
    buffer->nextConsumerResourcePos = inAbsoluteBytePosition;
    buffer->endOfFileReached = 0;

    /* tell producer that there's room to write more in the buffer
       since all positions reset
       we must hold the lock while doing this */
    WakeConditionVariable( & mn_bulkCanWriteCondition );

    mn_unlockBulkBuffers();
        
    return 1;
    }



/* must call mn_lockBulkBuffers before calling
   unlocks before returning */
static int mn_bufferedBulkTell( int  inBulkDataHandle ) {

    int                    pos;
    MinginBulkReadBuffer  *buffer;
    
    buffer = mn_getBulkReadBuffer( inBulkDataHandle );

    if( buffer == 0 ) {
        mn_unlockBulkBuffers();
        return -1;
        }

    pos = buffer->nextConsumerResourcePos;

    mn_unlockBulkBuffers();

    return pos;
    }



int mingin_readBulkData( int             inBulkDataHandle,
                         int             inNumBytesToRead,
                         unsigned char  *inByteBuffer ) {
    
    /* call first without locking
       if there are some buffered bulk resources,
       we don't want to slow down ALL reads for non-buffered
       resources with locking on every read */
    
    if( mn_getBulkReadBuffer( inBulkDataHandle ) ) {

        /* we know it existed, but it might not exist still
           lock and try again */

        mn_lockBulkBuffers();

        if( mn_getBulkReadBuffer( inBulkDataHandle ) ) {

            /* this will unlock before returning */
            return mn_bufferedBulkRead( inBulkDataHandle,
                                        inNumBytesToRead,
                                        inByteBuffer );
            }
        else {
            mn_unlockBulkBuffers();
            }
        }

    /* if we fell through without returning, we didn't read a
       buffered resource */
    
    return mn_windowsFileRead( inBulkDataHandle,
                               inNumBytesToRead,
                               inByteBuffer );
    }



char mingin_seekBulkData( int  inBulkDataHandle,
                          int  inAbsoluteBytePosition ) {

    /* see comments inside
           mingin_readBulkData
       for explanation of why we do things in this order */
    
    if( mn_getBulkReadBuffer( inBulkDataHandle ) ) {
        
        mn_lockBulkBuffers();

        if( mn_getBulkReadBuffer( inBulkDataHandle ) ) {
            
            return mn_bufferedBulkSeek( inBulkDataHandle,
                                        inAbsoluteBytePosition );
            }
        else {
            mn_unlockBulkBuffers();
            }
        }

    return mn_windowsFileSeek( inBulkDataHandle,
                               inAbsoluteBytePosition );
    }



int mingin_getBulkDataPosition( int  inBulkDataHandle ) {

    /* see comments inside
           mingin_readBulkData
       for explanation of why we do things in this order */

    if( mn_getBulkReadBuffer( inBulkDataHandle ) ) {
        
        mn_lockBulkBuffers();

        if( mn_getBulkReadBuffer( inBulkDataHandle ) ) {
            
            return mn_bufferedBulkTell( inBulkDataHandle );
            }
        else {
            mn_unlockBulkBuffers();
            }
        }
    
    return mn_windowsFileGetPos( inBulkDataHandle );
    }



void mingin_endReadBulkData( int  inBulkDataHandle ) {

    if( mn_getBulkReadBuffer( inBulkDataHandle ) ) {

        /* this is safe to do without locks around
           checking for existence, since the remove
           code locks and will just not find the buffer if it's
           already been removed */
        
        mn_removeBulkDataReadBuffer( inBulkDataHandle );

        /* wait to close until thread is done manipulating inBulkDataHandle */
        mn_lockBulkFileOps();
        
        mn_windowsCloseFile( inBulkDataHandle );

        mn_unlockBulkFileOps();
        }
    else {
        mn_windowsCloseFile( inBulkDataHandle );
        }
    }



char mingin_getBulkDataChanged( const char  *inBulkName ) {

    int              i;
    ULARGE_INTEGER   modTime;

    modTime = mn_windowsGetModTime( inBulkName );
    
    if( modTime.QuadPart == 0 ) {

        mingin_log( "Failed to get mod time for bulk data file: " );
        mingin_log( inBulkName );
        mingin_log( "\n" );
        
        return 0;
        }

    if( modTime.QuadPart > mn_latestBulkChangeModTime.QuadPart ) {
        /* file is newer than our most recent global mod time
           it definitely changed */

        /* don't update our mod time until game client calls
               mingin_startReadBulkData
           since we're tracking whether data has changed since it was last
           opened for reading
        */
        return 1;
        }
    
    

    for( i = 0;
         i < mn_numBulkChangeRecords;
         i ++ ) {

        if( mn_stringsEqual(
                inBulkName,
                mn_bulkChangeRecords[ i ].bulkName ) ) {

            /* found a match */
            if( modTime.QuadPart > mn_bulkChangeRecords[ i ].modTime.QuadPart ) {
                /* newer than our record */
                return 1;
                }
            }
        }

    /* not newer than our record, or no record found.
       if no record found, that means either file hasn't been openend
       for reading before, or we have a mn_bulkChangeRecords overflow
       and can't track this file.
       In that case, we count the file as changed only if it's mod
       time is greater than our mn_latestBulkChangeModTime global mod tim.
    */
    return 0;
    }




/* end of _WIN32 case */
#else



/*
  ==================================================
  Dummy example implementation         [jumpExample]
  ==================================================

  If we fall through the above platform-detecting #ifdefs and match
  nothing, this platform-independent implementation will compile instead.

  This code only works on platforms that support int main( void ) as an
  entrypoint.

  You can use this as a skeleton when making a Mingin implementation for
  a new platform.
*/

#define  MINGIN_DUMMY_SCREEN_W  640
#define  MINGIN_DUMMY_SCREEN_H  480

static  unsigned char  mn_dummyScreenBuffer[ MINGIN_DUMMY_SCREEN_W *
                                             MINGIN_DUMMY_SCREEN_H * 3 ];

static  int            mn_gotQuit  =  0;



int main( void ) {

    minginInternal_init();
    
    while( ! mn_gotQuit ) {
        
        /* don't ask about the minimum screen size */
        
        minginGame_step( 0 );
        
        /* ask for screen pixels and do nothing with them */
        minginGame_getScreenPixels( MINGIN_DUMMY_SCREEN_W,
                                    MINGIN_DUMMY_SCREEN_H,
                                    mn_dummyScreenBuffer );

        /* don't even bother asking for game audio samples */
        }

    /* we don't ever call these static mingin all-platform internal functions
       suppress warnings */
    (void)mn_getWindowTitle;
    (void)mn_getFlagSetting;
    (void)mn_saveFlagSetting;
    (void)mn_stringStartsWith;
    (void)mn_stringsEqual;
    (void)mn_stringLength;
    (void)mn_intToString;
    (void)mn_stringsEqualLimit;
    
    /* game asked to quit ! */
    return 0;
    }



int mingin_getStepsPerSecond( void ) {
    /* dummy value */
    return 1;
    }



int mingin_getMillisecondsLeftInStep( void ) {
    return -1;
    }



void mingin_getRunningTime( long  *outSeconds,
                            long  *outMilliseconds ) {
    *outSeconds      = -1;
    *outMilliseconds = -1;
    }



unsigned long mingin_getEntropySeed( void ) {
    return 0x9E3779B9UL;
    }



void mingin_lockAudio( void ) {
    }



void mingin_unlockAudio( void ) {
    }



char mingin_isSoundPlaying( void ) {
    return 0;
    }



void mingin_quit( void ) {
    mn_gotQuit = 1;
    }




static char minginPlatform_isButtonDown( MinginButton  inButton ) {
    /* suppress warning */
    if( inButton == MGN_BUTTON_NONE ) {
        }
    return 0;
    }


MinginButton mingin_getPlatformPrimaryButton( int inButtonHandle ) {
    /* suppress warning */
    if( inButtonHandle ) {
        }
    return MGN_BUTTON_NONE;
    }



char mingin_getPointerLocation( int  *outX,
                                int  *outY,
                                int  *outMaxX,
                                int  *outMaxY ) {
    /* suppress warning */
    *outX = 0;
    *outY = 0;
    *outMaxX = 0;
    *outMaxY = 0;
    
    return 0;
    }



char minginPlatform_getStickPosition( MinginStick   inStick,
                                      int          *outPosition,
                                      int          *outLowerLimit,
                                      int          *outUpperLimit ) {
    /* suppress warning */
    (void)inStick;
    (void)outPosition;
    (void)outUpperLimit;
    (void)outLowerLimit;

    return 0;
    }



char mingin_hasAnyGamepadBeenTouched( void ) {
    return 0;
    }



void mingin_clearGamepadTouchedStatus( void ) {

    }


void mingin_log( const char  *inString ) {
    /* suppress compiler warning */
    if( inString[0] == '\0' ) {
        }
    return;
    }




char mingin_toggleFullscreen( char  inFullscreen ) {
    /* suppress warning */
    if( inFullscreen ) {
        }
    return 0;
    }



char mingin_isFullscreen( void ) {
    return 0;
    }



MinginButton mingin_getLastButtonPressed( void ) {
    return MGN_BUTTON_NONE;
    }



int mingin_startWritePersistData( const char  *inStoreName ) {
    (void) inStoreName;
    return -1;
    }



int mingin_startAppendPersistData( const char  *inStoreName ) {
    (void) inStoreName;
    return -1;
    }



int mingin_startReadPersistData( const char  *inStoreName,
                                 int         *outTotalBytes ) {
    /* suppress  warning */
    if( inStoreName[0] == '\0' ) {
        }
    *outTotalBytes = 0;
    
    return -1;
    }



char mingin_writePersistData( int                   inStoreWriteHandle,
                              int                   inNumBytesToWrite,
                              const unsigned char  *inByteBuffer ) {
    /* suppress warning */
    if( inStoreWriteHandle > 0
        ||
        inNumBytesToWrite > 0
        ||
        inByteBuffer != 0 ) {
        }
    return 0;
    }



int mingin_readPersistData( int             inStoreReadHandle,
                            int             inNumBytesToRead,
                            unsigned char  *inByteBuffer ) {
    /* suppress warning */
    if( inStoreReadHandle > 0
        ||
        inNumBytesToRead > 0
        ||
        inByteBuffer != 0 ) {
        }
    return -1;
    }



char mingin_seekPersistData( int  inStoreReadHandle,
                             int  inAbsoluteBytePosition ) {
    /* suppress warning */
    if( inStoreReadHandle > 0
        ||
        inAbsoluteBytePosition > 0 ) {
        }
    return 0;
    }


int mingin_getPersistDataPosition( int  inStoreReadHandle ) {
    /* suppress warning */
    if( inStoreReadHandle > 0 ) {
        }
    return 0;
    }




void mingin_endWritePersistData( int  inStoreWriteHandle ) {
    /* suppress warning */
    if( inStoreWriteHandle > 0 ) {
        }
    }



void mingin_endReadPersistData( int  inStoreReadHandle ) {
    /* suppress warning */
    if( inStoreReadHandle > 0 ) {
        }
    }



int mingin_startReadBulkData( const char  *inBulkName,
                              int         *outTotalBytes ) {
    /* suppress warning */
    if( inBulkName[0] != '\0' ) {
        }
    *outTotalBytes = 0;
    return -1;
    }



void mingin_setBulkDataReadBuffer( int             inBulkDataHandle,
                                   int             inBufferSize,
                                   unsigned char  *inBuffer ) {
    /* suppress warning */
    if( inBulkDataHandle > 0
        ||
        inBufferSize > 0
        ||
        inBuffer != 0 ) {
        }
    }



int mingin_readBulkData( int             inBulkDataHandle,
                         int             inNumBytesToRead,
                         unsigned char  *inByteBuffer ) {
    /* suppress warning */
    if( inBulkDataHandle > 0
        ||
        inNumBytesToRead > 0
        ||
        inByteBuffer != 0 ) {
        }
    return -1;
    }




char mingin_seekBulkData( int  inBulkDataHandle,
                          int  inAbsoluteBytePosition ) {
    /* suppress warning */
    if( inBulkDataHandle > 0
        ||
        inAbsoluteBytePosition > 0 ) {
        }
    return 0;
    }



int mingin_getBulkDataPosition( int  inBulkDataHandle ) {
    /* suppress warning */
    if( inBulkDataHandle > 0 ) {
        }
    return -1;
    }



void mingin_endReadBulkData( int  inBulkDataHandle ) {
    /* suppress warning */
    if( inBulkDataHandle > 0 ) {
        }
    }



char mingin_getBulkDataChanged( const char  *inBulkName ) {
    /* suppress warning */
    if( inBulkName[0] != '\0' ) {
        }
    return 0;
    }



void mingin_deletePersistData( const char  *inStoreName ) {
    /* suppress warning */
    if( inStoreName[0] != '\0' ) {
        }
    }



char mingin_renamePersistData( const char  *inStoreName,
                               const char  *inStoreNewName ) {
    /* suppress warning */
    if( inStoreName[0] != '\0'
        ||
        inStoreNewName[0] != '\0' ) {
        }

    return 0;
    }






/* end of platform-specific #ifdef  */
#endif




/* end #ifdef MINGIN_IMPLEMENTATION */
#endif



/* end of #ifndef MINGIN_H_INCLUDED */
#endif
