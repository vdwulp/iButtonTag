// SA van der Wulp         | December 13, 2026
// Copyright (c) 2025-2026 | MIT License
// https://vdwulp.github.io/iButtonTag

#include <ArduinoUnitTests.h>

#ifdef IBUTTONTAG_MOCK_WIRE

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

  assertEqual( 1, OneWire::getWriteCount() );
  assertEqual( 0x33, OneWire::getWrite( 0 ) );

  // Successful read using old DS1990 command
  OneWire::clear();
  OneWire::setResetResult( 1 );
  OneWire::setReadData( expected, 8 );

  assertEqual( 1, ibutton.readCode( code, true ) );
  assertTrue( ibutton.equalCode( code, expected ) );

  assertEqual( 1, OneWire::getWriteCount() );
  assertEqual( 0x0F, OneWire::getWrite( 0 ) );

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
  assertEqual( 0, OneWire::getWriteCount() );

}

#endif // IBUTTONTAG_MOCK_WIRE

unittest_main()
