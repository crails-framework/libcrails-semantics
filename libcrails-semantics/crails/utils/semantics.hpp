#ifndef  CRAILS_SEMANTICS_HPP
# define CRAILS_SEMANTICS_HPP

# include <string_view>
# include <string>
# include <list>

namespace Crails
{
  enum CamelizeOption {
    UpperCamelcase,
    LowerCamelcase
  };

  bool        is_alphanumerical(char);
  bool        case_insensitive_compare(const std::string_view, const std::string_view);
  std::string remove_duplicate_characters(const std::string&, char character);
  std::string underscore(const std::string&);
  std::string camelize(const std::string&, CamelizeOption = UpperCamelcase);
  std::string dasherize(const std::string&);
  std::string slugify(const std::string_view);
  std::string humanize(const std::string&);
  std::string uppercase(std::string);
  std::string lowercase(std::string);
  std::string strip(const std::string_view, char character = ' ');
  std::string trim(const std::string_view);
  std::string singularize(const std::string&);
  std::string pluralize(const std::string&);
}

#endif
