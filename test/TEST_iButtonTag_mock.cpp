// SA van der Wulp         | December 13, 2026
// Copyright (c) 2025-2026 | MIT License
// https://vdwulp.github.io/iButtonTag


#include <ArduinoUnitTests.h>
#include <iButtonTag.h>

unittest( iButtonTag_readCode_mock ) {

  // Variables
  iButtonCode code, expected;

  // Prepare a valid iButton code
  for( uint8_t i = 0; i < 7; i++ )
    expected[i] = 10 * i + 1;

  expected[7] = OneWire::crc8( expected, 7 );

  // Simulate iButtonTag on PIN 2
  iButtonTag ibutton( 2 );

  // Successful read using standard READ ROM command
  OneWire::clear();
  OneWire::setResetResult( 1 );
  OneWire::setReadData( expected, 8 );

  assertEqual( 1, ibutton.readCode( code ) );
  assertTrue( ibutton.equalCode( code, expected ) );

  // Successful read using old DS1990 command
  OneWire::clear();
  OneWire::setResetResult( 1 );
  OneWire::setReadData( expected, 8 );

  assertEqual( 1, ibutton.readCode( code, true ) );
  assertTrue( ibutton.equalCode( code, expected ) );

  // Invalid CRC
  OneWire::clear();
  OneWire::setResetResult( 1 );

  code[0] = expected[0];
  for( uint8_t i = 1; i < 8; i++ )
    code[i] = expected[i];

  code[7] ^= 0x01;

  OneWire::setReadData( code, 8 );

  assertEqual( -1, ibutton.readCode( code ) );

  // All zero bytes
  OneWire::clear();
  OneWire::setResetResult( 1 );

  for( uint8_t i = 0; i < 8; i++ )
    code[i] = 0;

  OneWire::setReadData( code, 8 );

  assertEqual( -2, ibutton.readCode( code ) );

  // No presence pulse
  OneWire::clear();

  assertEqual( 0, ibutton.readCode( code ) );

}

unittest( iButtonTag_readCodes_mock ) {

  iButtonCode first, second, code;
  uint8_t searchCodes[16];

  for ( uint8_t i = 0; i < 7; i++ ) {
    first[i] = i + 1;
    second[i] = i + 11;
  }

  iButtonTag::updateChecksum( first );
  iButtonTag::updateChecksum( second );

  for ( uint8_t i = 0; i < 8; i++ ) {
    searchCodes[i] = first[i];
    searchCodes[i + 8] = second[i];
  }

  iButtonTag ibutton( 2 );

  OneWire::clear();
  OneWire::setResetResult( 1 );
  OneWire::setSearchData( searchCodes, 2 );

  assertEqual( 1, ibutton.readCodes() );

  assertEqual( 1, ibutton.nextCode( code ) );
  assertTrue( iButtonTag::equalCode( code, first ) );

  assertEqual( 1, ibutton.nextCode( code ) );
  assertTrue( iButtonTag::equalCode( code, second ) );

  // No more devices; output remains unchanged
  assertEqual( 0, ibutton.nextCode( code ) );
  assertTrue( iButtonTag::equalCode( code, second ) );
}

unittest( iButtonTag_nextCode_invalid_mock ) {

  iButtonCode code;
  uint8_t searchCodes[8];

  for ( uint8_t i = 0; i < 7; i++ )
    code[i] = i + 1;

  iButtonTag::updateChecksum( code );
  code[7] ^= 0x01;

  for ( uint8_t i = 0; i < 8; i++ )
    searchCodes[i] = code[i];

  iButtonTag ibutton( 2 );

  OneWire::clear();
  OneWire::setResetResult( 1 );
  OneWire::setSearchData( searchCodes, 1 );

  assertEqual( 1, ibutton.readCodes() );
  assertEqual( -1, ibutton.nextCode( code ) );

  // All-zero search result
  for ( uint8_t i = 0; i < 8; i++ )
    searchCodes[i] = 0;

  OneWire::setSearchData( searchCodes, 1 );
  assertEqual( 1, ibutton.readCodes() );
  assertEqual( -2, ibutton.nextCode( code ) );
}

unittest_main()
