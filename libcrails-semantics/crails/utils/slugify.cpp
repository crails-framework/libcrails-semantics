#include "semantics.hpp"
#include <cctype>

using namespace std;

namespace Crails
{
  static unsigned int read_utf8(const string_view text, size_t& i)
  {
    const unsigned char first = text[i++];
    const int extra = first >= 0xF0 ? 3 : first >= 0xE0 ? 2 : first >= 0xC0 ? 1 : 0;
    unsigned int code = extra ? first & (0x3F >> extra) : first;

    for (int n = 0 ; n < extra && i < text.length() && (text[i] & 0xC0) == 0x80 ; ++n)
      code = (code << 6) | (text[i++] & 0x3F);
    return code;
  }

  static string_view transliterate(unsigned int code)
  {
    struct Range { unsigned int first, last; string_view ascii; };
    static constexpr Range ranges[] = {
      {0xC0,0xC5,"a"},   {0xC6,0xC6,"ae"},  {0xC7,0xC7,"c"},   {0xC8,0xCB,"e"},
      {0xCC,0xCF,"i"},   {0xD0,0xD0,"d"},   {0xD1,0xD1,"n"},   {0xD2,0xD6,"o"},
      {0xD8,0xD8,"o"},   {0xD9,0xDC,"u"},   {0xDD,0xDD,"y"},   {0xDE,0xDE,"th"},
      {0xDF,0xDF,"ss"},  {0xE0,0xE5,"a"},   {0xE6,0xE6,"ae"},  {0xE7,0xE7,"c"},
      {0xE8,0xEB,"e"},   {0xEC,0xEF,"i"},   {0xF0,0xF0,"d"},   {0xF1,0xF1,"n"},
      {0xF2,0xF6,"o"},   {0xF8,0xF8,"o"},   {0xF9,0xFC,"u"},   {0xFD,0xFD,"y"},
      {0xFE,0xFE,"th"},  {0xFF,0xFF,"y"},
      {0x100,0x105,"a"}, {0x106,0x10D,"c"}, {0x10E,0x111,"d"}, {0x112,0x11B,"e"},
      {0x11C,0x123,"g"}, {0x124,0x127,"h"}, {0x128,0x131,"i"}, {0x132,0x133,"ij"},
      {0x134,0x135,"j"}, {0x136,0x138,"k"}, {0x139,0x142,"l"}, {0x143,0x14B,"n"},
      {0x14C,0x151,"o"}, {0x152,0x153,"oe"},{0x154,0x159,"r"}, {0x15A,0x161,"s"},
      {0x162,0x167,"t"}, {0x168,0x173,"u"}, {0x174,0x175,"w"}, {0x176,0x178,"y"},
      {0x179,0x17E,"z"}, {0x17F,0x17F,"s"}
    };

    for (const Range& range : ranges)
    {
      if (code >= range.first && code <= range.last)
        return range.ascii;
    }
    return {};
  }

  static bool is_word_separator(unsigned int code)
  {
    if (code >= 0x80)
    {
      return (code >= 0x80 && code <= 0xBF)      // non-breaking space, guillemets...
          || (code == 0xD7 || code == 0xF7)      // multiplication and division signs
          || (code >= 0x2000 && code <= 0x206F); // typographic quotes, dashes, ellipsis...
    }
    return !is_alphanumerical(static_cast<char>(code));
  }

  string slugify(const string_view text)
  {
    string result;
    bool   dash_on_next_character = false;

    for (size_t i = 0 ; i < text.length() ;)
    {
      const size_t start = i;
      const unsigned int code = read_utf8(text, i);

      if (code >= 0x300 && code <= 0x36F) // combining accents (decomposed unicode)
        continue ;
      if (is_word_separator(code))
      {
        dash_on_next_character = result.length() > 0;
        continue ;
      }
      if (dash_on_next_character)
        result += '-';
      dash_on_next_character = false;
      if (code < 0x80)
        result += static_cast<char>(tolower(static_cast<int>(code)));
      else if (const string_view ascii = transliterate(code) ; !ascii.empty())
        result += ascii;
      else
        result += text.substr(start, i - start); // other alphabets are kept as they are
    }
    return result;
  }
}
