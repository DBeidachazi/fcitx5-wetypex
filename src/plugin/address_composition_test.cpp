#include "address_composition.hpp"

#include <cstdlib>
#include <iostream>
#include <string_view>

namespace {

int failures = 0;

void expect(bool condition, std::string_view message) {
  if (condition)
    return;
  std::cerr << "FAIL: " << message << '\n';
  ++failures;
}

} // namespace

int main() {
  using wetype::addressComposition;

  expect(!addressComposition(""), "empty spelling is not an address");
  expect(!addressComposition("shenqi"),
         "plain pinyin is not an address composition");
  expect(!addressComposition("shen'qi"),
         "pinyin syllable separators are not address characters");
  expect(!addressComposition("ShenQi"),
         "mixed-case pinyin is not an address composition");
  expect(!addressComposition("nihao"),
         "Chinese candidate spellings stay selectable with digits");

  expect(addressComposition("abc@"),
         "an at-sign starts an email composition");
  expect(addressComposition("abc@163"),
         "digits after an at-sign stay in the email spelling");
  expect(addressComposition("abc@163.com"),
         "a completed email spelling remains an address composition");
  expect(addressComposition("foo.bar"),
         "a dotted spelling is an address composition");
  expect(addressComposition("a_b"),
         "an underscore spelling is an address composition");
  expect(addressComposition("a-b"),
         "a hyphen spelling is an address composition");
  expect(addressComposition("a+b"),
         "a plus spelling is an address composition");
  expect(addressComposition("www.example"),
         "a URL host spelling with a dot is an address composition");

  if (failures) {
    std::cerr << failures << " address composition checks failed\n";
    return EXIT_FAILURE;
  }
  return EXIT_SUCCESS;
}
