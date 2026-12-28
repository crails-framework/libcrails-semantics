#ifndef  CRAILS_UTILS_COOKIES_HPP
# define CRAILS_UTILS_COOKIES_HPP

# include <string_view>

namespace Crails
{
  template<typename CALLBACK>
  void split_cookies(std::string_view source, CALLBACK callback)
  {
    while (!source.empty())
    {
      const auto             end  = source.find(';');
      const std::string_view pair = source.substr(0, end);
      const auto             name = pair.find_first_not_of(" \t");
      const auto             equal = pair.find('=');

      source.remove_prefix(end == std::string_view::npos ? source.size() : end + 1);
      if (equal != std::string_view::npos && name < equal)
      {
        if (!callback(pair.substr(name, equal - name), pair.substr(equal + 1)))
          break ;
      }
    }
  }
}

#endif
