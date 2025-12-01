#include <cstdio>

#include "keyboard.hpp"

int main() {
  TKey key;
  TKeyboard kb;
  
  while (1) {
    bool isKey = kb.getKey(key);
    
    printf("---> isKey: %d -----> type: %d, ch: c='%c', DEC: %d, HEX: 0x%02X\n\n", isKey, static_cast<int>(key.type), key.ch, key.ch, key.ch);
  }

  return 0;
}
