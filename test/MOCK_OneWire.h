// SA van der Wulp         | December 13, 2026
// Copyright (c) 2025-2026 | MIT License
// https://vdwulp.github.io/iButtonTag


#ifndef MOCK_OneWire_h
#define MOCK_OneWire_h

#include <inttypes.h>

class OneWire {

public:
  OneWire( uint8_t ) {}

  // OneWire interface

  uint8_t reset() {
    return state().resetResult;
  }

  void write( uint8_t value ) {
    State& s = state();
    if ( s.writeCount < sizeof( s.writes ) )
      s.writes[s.writeCount++] = value;
  }

  uint8_t read() {
    State& s = state();
    if ( s.readIndex >= s.readCount ) return 0xFF;
    return s.reads[s.readIndex++];
  }

  void write_bit( uint8_t value ) {
    State& s = state();
    if ( s.bitCount < sizeof( s.bits ) )
      s.bits[s.bitCount++] = value;
  }

  void reset_search() {}

  uint8_t search( uint8_t* ) {
    return 0;
  }

  void depower() {}

  static uint8_t crc8( const uint8_t* data, uint8_t len ) {
    uint8_t crc = 0;

    while ( len-- ) {
      uint8_t inbyte = *data++;

      for ( uint8_t i = 8; i; i-- ) {
        uint8_t mix = ( crc ^ inbyte ) & 0x01;
        crc >>= 1;
        if ( mix ) crc ^= 0x8C;
        inbyte >>= 1;
      }
    }

    return crc;
  }

  // Test configuration

  static void clear() {
    State& s = state();

    s.resetResult = 0;
    s.readCount = 0;
    s.readIndex = 0;
    s.writeCount = 0;
    s.bitCount = 0;
  }

  static void setResetResult( uint8_t result ) {
    state().resetResult = result;
  }

  static void setReadData( const uint8_t* data, uint8_t len ) {
    State& s = state();

    if ( len > sizeof( s.reads ) )
      len = sizeof( s.reads );

    s.readCount = len;
    s.readIndex = 0;

    for ( uint8_t i = 0; i < len; i++ )
      s.reads[i] = data[i];
  }

  static uint8_t getWriteCount() {
    return state().writeCount;
  }

  static uint8_t getWrite( uint8_t index ) {
    return state().writes[index];
  }

  static uint8_t getBitCount() {
    return state().bitCount;
  }

  static uint8_t getBit( uint8_t index ) {
    return state().bits[index];
  }

private:
  struct State {
    uint8_t resetResult;
    uint8_t reads[64];
    uint8_t readCount;
    uint8_t readIndex;
    uint8_t writes[64];
    uint8_t writeCount;
    uint8_t bits[128];
    uint8_t bitCount;
  };

  static State& state() {
    static State s = {};
    return s;
  }

};

#endif // MOCK_OneWire_h
