// SA van der Wulp         | December 12, 2026
// Copyright (c) 2025-2026 | MIT License
// https://vdwulp.github.io/iButtonTag


#include <iButtonTag.h>                     // Include the library

#define PIN_PROBE 2                         // Data line connected to pin 2

iButtonTag ibutton( PIN_PROBE );            // Setup iButtonTag on the pin

void setup() {

  Serial.begin( 9600 );
  Serial.println( "iButtonTag Library Demo" );

}

void loop() {

  iButtonCode code;                         // Variable to store ID-code

  Serial.println( "Reading... " );
  int8_t status = ibutton.readCode( code ); // Try to read ID-code

  if ( status > 0 ) {                       // Code read successfully
    Serial.print( "iButton code read: " );
    ibutton.printCode( code );              // ID-code is in variable _code_
    Serial.println();
  }

  delay( 250 );                             // Wait before next reading

}
