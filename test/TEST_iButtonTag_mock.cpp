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

unittest( iButtonTag_detectWritableType_mock ) {

  iButtonTag ibutton( 2 );

  // Detect RW1990 V1
  uint8_t rw1990v1Response[] = { 0xFE };

  OneWire::clear();
  OneWire::setResetResult( 1 );
  OneWire::setReadData( rw1990v1Response, 1 );

  assertEqual( IBUTTON_RW1990V1, ibutton.detectWritableType() );

  // Detect RW1990 V2
  // The first response rejects V1; the second identifies V2.
  uint8_t rw1990v2Response[] = { 0x00, 0xFE };

  OneWire::clear();
  OneWire::setResetResult( 1 );
  OneWire::setReadData( rw1990v2Response, 2 );

  assertEqual( IBUTTON_RW1990V2, ibutton.detectWritableType() );

  // Detect RW2004
  uint8_t rw2004Command[] = { 0xAA, 0x00, 0x00 };
  uint8_t rw2004Response[] = {
    0x00,
    0x00,
    OneWire::crc8( rw2004Command, 3 ),
    0x00
  };

  OneWire::clear();
  OneWire::setResetResult( 1 );
  OneWire::setReadData( rw2004Response, 4 );

  assertEqual( IBUTTON_RW2004, ibutton.detectWritableType() );

  // No supported writable type detected
  rw2004Response[2] ^= 0x01;

  OneWire::clear();
  OneWire::setResetResult( 1 );
  OneWire::setReadData( rw2004Response, 4 );

  assertEqual( IBUTTON_UNKNOWN, ibutton.detectWritableType() );

  // No iButton present
  OneWire::clear();
  OneWire::setResetResult( 0 );

  assertEqual( -1, ibutton.detectWritableType() );
}

unittest( iButtonTag_writeCode_mock ) {

  iButtonCode code;
  for ( uint8_t i = 0; i < 7; i++ )
    code[i] = i + 1;
  iButtonTag::updateChecksum( code );

  iButtonTag ibutton( 2 );

  // Invalid CRC
  code[7] ^= 0x01;
  assertEqual( -1, ibutton.writeCode( code ) );
  code[7] ^= 0x01;

  // All-zero code
  iButtonCode zeroCode;
  for ( uint8_t i = 0; i < 8; i++ )
    zeroCode[i] = 0;
  assertEqual( -2, ibutton.writeCode( zeroCode ) );

  // Type argument outside supported range
  assertEqual( -11, ibutton.writeCode( code, -1, false ) );
  assertEqual( -11, ibutton.writeCode( code, IBUTTON_MAXWRITABLE + 1, false ) );

  // No tag present during automatic detection
  OneWire::clear();
  assertEqual( 0, ibutton.writeCode( code ) );

  // Tag present, but automatic detection finds no supported type
  OneWire::clear();
  OneWire::setResetResult( 1 );
  assertEqual( -12, ibutton.writeCode( code ) );

  // Explicit type does not match the detected tag
  uint8_t noMatch[] = { 0x00 };
  OneWire::clear();
  OneWire::setResetResult( 1 );
  OneWire::setReadData( noMatch, 1 );
  assertEqual( -13, ibutton.writeCode( code, IBUTTON_RW1990V1 ) );

  // Explicit type, but no tag present
  OneWire::clear();
  assertEqual( 0, ibutton.writeCode( code, IBUTTON_RW1990V1 ) );

  // Successful RW1990 V1 write, including read-back verification
  uint8_t rw1990v1Reads[9];
  rw1990v1Reads[0] = 0xFE;  // Type detection response
  for ( uint8_t i = 0; i < 8; i++ )
    rw1990v1Reads[i + 1] = code[i];

  OneWire::clear();
  OneWire::setResetResult( 1 );
  OneWire::setReadData( rw1990v1Reads, 9 );
  assertEqual( 1, ibutton.writeCode( code, IBUTTON_RW1990V1 ) );

  // Successful RW1990 V2 write, including read-back verification
  uint8_t rw1990v2Reads[9];
  rw1990v2Reads[0] = 0xFE;  // Type detection response
  for ( uint8_t i = 0; i < 8; i++ )
    rw1990v2Reads[i + 1] = code[i];

  OneWire::clear();
  OneWire::setResetResult( 1 );
  OneWire::setReadData( rw1990v2Reads, 9 );
  assertEqual( 1, ibutton.writeCode( code, IBUTTON_RW1990V2 ) );

  // RW1990 V2 write path, without detection or read-back verification
  OneWire::clear();
  OneWire::setResetResult( 1 );
  assertEqual( 1, ibutton.writeCode( code, IBUTTON_RW1990V2, false ) );

  // Successful TM01 write, including read-back verification.
  // TM01 is non-detectable, so no type-detection response is needed.
  OneWire::clear();
  OneWire::setResetResult( 1 );
  OneWire::setReadData( code, 8 );
  assertEqual( 1, ibutton.writeCode( code, IBUTTON_TM01 ) );

  // Write completes, but read-back returns a different valid code
  iButtonCode differentCode;
  for ( uint8_t i = 0; i < 7; i++ )
    differentCode[i] = code[i] + 1;
  iButtonTag::updateChecksum( differentCode );

  uint8_t verifyReads[9];
  verifyReads[0] = 0xFE;  // Type detection response
  for ( uint8_t i = 0; i < 8; i++ )
    verifyReads[i + 1] = differentCode[i];

  OneWire::clear();
  OneWire::setResetResult( 1 );
  OneWire::setReadData( verifyReads, 9 );
  assertEqual( -21, ibutton.writeCode( code, IBUTTON_RW1990V1 ) );

  // Successful RW2004 write with byte confirmations.
  // The first read for each byte is discarded; the second confirms it.
  uint8_t rw2004Reads[16];
  for ( uint8_t i = 0; i < 8; i++ ) {
    rw2004Reads[2 * i] = 0x00;
    rw2004Reads[2 * i + 1] = code[i];
  }

  OneWire::clear();
  OneWire::setResetResult( 1 );
  OneWire::setReadData( rw2004Reads, 16 );
  assertEqual( 1, ibutton.writeCode( code, IBUTTON_RW2004, false ) );

  // RW2004 byte confirmation fails
  rw2004Reads[1] ^= 0x01;

  OneWire::clear();
  OneWire::setResetResult( 1 );
  OneWire::setReadData( rw2004Reads, 16 );
  assertEqual( -22, ibutton.writeCode( code, IBUTTON_RW2004, false ) );
}

unittest_main()
