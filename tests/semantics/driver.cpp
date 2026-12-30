#include <crails/utils/semantics.hpp>

#undef NDEBUG
#include <cassert>

int main()
{
  using namespace std;

  assert(Crails::underscore("Coucou petite  Perruche") == "coucou_petite_perruche");
  assert(Crails::underscore("coucou-petite-perruche") == "coucou_petite_perruche");
  assert(Crails::camelize("coucou petite perruche") == "CoucouPetitePerruche");
  assert(Crails::camelize("coucou petite perruche", Crails::LowerCamelcase) == "coucouPetitePerruche");
  assert(Crails::camelize("  un_deux_trois") == "UnDeuxTrois");
  assert(Crails::dasherize("   lettre a mots ") == "lettre-a-mots");
  assert(Crails::dasherize("LettreAMots") == "lettre-a-mots");
  assert(Crails::dasherize("_lettreA_mots") == "lettre-a-mots");
  assert(Crails::slugify("Francis HUSTER") == "francis-huster");
  assert(Crails::slugify("McDonald") == "mcdonald");
  assert(Crails::slugify("  Jean-Pierre & Co !  ") == "jean-pierre-co");
  assert(Crails::slugify("snake_case, 2027.") == "snake-case-2027");
  assert(Crails::slugify("L'Anneau d'Amélie") == "l-anneau-d-amelie");
  assert(Crails::slugify("ŒUVRE Æsir Straße") == "oeuvre-aesir-strasse");
  assert(Crails::slugify("Antonín Dvořák") == "antonin-dvorak");
  assert(Crails::slugify("E\xCC\x81" "cole") == "ecole"); // decomposed accent
  assert(Crails::slugify("3×4") == "3-4");
  assert(Crails::slugify("Москва live") == "Москва-live"); // other alphabets are kept as they are
  assert(Crails::slugify("!!!") == "");
  assert(Crails::slugify("") == "");
  assert(Crails::pluralize("one") == "ones");
  assert(Crails::pluralize("worry") == "worries");
  assert(Crails::singularize("ones") == "one");
  assert(Crails::singularize("worries") == "worry");
  assert(Crails::strip("   to  strip    ") == "to  strip");
  assert(Crails::strip("++strippable+", '+') == "strippable");
  assert(Crails::uppercase("Impots et prelevements sociaux 2024") == "IMPOTS ET PRELEVEMENTS SOCIAUX 2024");
  assert(Crails::lowercase("HAPPY Thursday!0~") == "happy thursday!0~");
  assert(Crails::case_insensitive_compare("Always There", "alWaYs thEre"));
  assert(!Crails::case_insensitive_compare("Always There", "Always There "));

  return 0;
}
