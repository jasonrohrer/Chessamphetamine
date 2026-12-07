
#ifndef LIVE_VALUE_H_INCLUDED
#define LIVE_VALUE_H_INCLUDED


/* call like this:

   live( clipStartX, 5 )

   i.e., no need to put quotes around "clipStartX"
*/

#define live( rawName, defaultValue )  \
    maxigin_liveValue( #rawName, defaultValue )


#endif

