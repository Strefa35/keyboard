#include <cstdio>
#include <unistd.h>
#include <termios.h>


enum class KeyType {
  Unknown,
  
  Ascii,      // 
  Up,         // 27 -> 65
  Down,       // 27 -> 66
  Left,       // 27 -> 68
  Right,      // 27 -> 67
  End,        // 27 -> 70
  Home,       // 27 -> 72
  Backspace,  // 8 or 127

  EndOfFile,  // -1 or 4
  
};

struct TKey {
  KeyType type;
  char    ch;
};

class TKeyboard {
  
public:

  TKeyboard() {
    fflush(stdout);
    setManualMode();
  }
  
  ~TKeyboard() {
    setStandardMode();
  }

  bool getKey(TKey& key) {
    bool result = false;
    
    //fflush(stdout);
    key = {KeyType::Unknown, ' '};
    auto c = getChar();
    switch(c) {
      
      case EOF: { // End of File
        key = {KeyType::EndOfFile, ' '};
        break; 
      }
      
      case 8:
      case 127: {
        key = {KeyType::Backspace, ' '};
        break;
      }
      
      case 10: {
        break;
      }
      
      case 12: {
        break;
      }

      case 27: {
        //key(KeyType::EndOfFile, ' ');
        c = getChar();
        break;
      }
      
      default: { // Ascii
        key = {KeyType::Ascii, c};
        break;
      }
      
    }
    
    result = key.type != KeyType::Unknown;
    return result;
  }  

private:
  const int STDIN_FD = 0;
  
  termios m_TermCfg;
  
  char getChar(void) {
    char c = 0;
    ssize_t bytesRead = read(STDIN_FD, &c, 1);
    
    if (bytesRead <= 0) {
      printf("[%s] Error reading character\n", __func__);
      c = 0;
    }
    printf("[%s] c: '%c' => %d [0x%02X]\n", __func__, c, c, c);
    return c;
  }

  void setManualMode() {
    termios cfg;

    tcgetattr(STDIN_FILENO, &m_TermCfg);
    cfg = m_TermCfg;
    cfg.c_lflag &= ~( ICANON | ECHO );
    tcsetattr(STDIN_FILENO, TCSANOW, &cfg);
  }

  void setStandardMode() {
    tcsetattr(STDIN_FILENO, TCSANOW, &m_TermCfg);
  }
  
};
