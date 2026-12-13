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

  void write( uint8_t ) {}
  void write( uint8_t value ) {
    state().writeSink = value;
  }

  uint8_t read() {
    State& s = state();
    if ( s.readIndex >= s.readCount ) return 0xFF;
    return s.reads[s.readIndex++];
  }

  void write_bit( uint8_t ) {}

  void reset_search() {
    state().searchIndex = 0;
  }

  uint8_t search( uint8_t* code ) {
    State& s = state();
    if ( s.searchIndex >= s.searchCount ) return 0;

    for ( uint8_t i = 0; i < 8; i++ )
      code[i] = s.searchCodes[s.searchIndex * 8 + i];

    s.searchIndex++;
    return 1;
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
    s.searchCount = 0;
    s.searchIndex = 0;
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

  static void setSearchData( const uint8_t* data, uint8_t count ) {
    State& s = state();
    if ( count > 8 ) count = 8;

    s.searchCount = count;
    s.searchIndex = 0;

    for ( uint8_t i = 0; i < count * 8; i++ )
      s.searchCodes[i] = data[i];
  }

private:
  struct State {
    uint8_t resetResult;
    volatile uint8_t writeSink;
    uint8_t reads[64];
    uint8_t readCount;
    uint8_t readIndex;
    uint8_t searchCodes[64];
    uint8_t searchCount;
    uint8_t searchIndex;
  };

  static State& state() {
    static State s = {};
    return s;
  }

};

#endif // MOCK_OneWire_h
