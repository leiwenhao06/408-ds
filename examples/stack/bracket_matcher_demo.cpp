#include <cstdlib>
#include <iostream>
#include <string_view>

#include "ds/stack/bracket_matcher.hpp"

int main()
{
    struct TestCase
    {
        std::string_view text;
        bool expected;
    };

    const TestCase cases[] = {
        {"", true},
        {"abc", true},
        {"()", true},
        {"()[]{}", true},
        {"{[()]}", true},
        {"a * (b + c) - arr[2]", true},
        {"([)]", false},
        {"(]", false},
        {")(", false},
        {"((()", false},
        {"())", false},
        {"{[()]", false}
    };

    for (const TestCase &test : cases)
    {
        bool matched = false;
        const ds::Status status =
            ds::BracketMatcher::match(test.text, &matched);

        if (status != ds::Status::OK)
        {
            std::cerr << "Bracket check failed. Status: "
                      << static_cast<int>(status) << '\n';
            return EXIT_FAILURE;
        }

        std::cout << '"' << test.text << "\" -> "
                  << (matched ? "Balanced" : "Not balanced") << '\n';

        if (matched != test.expected)
        {
            std::cerr << "Unexpected result.\n";
            return EXIT_FAILURE;
        }
    }

    if (ds::BracketMatcher::match("()", nullptr) !=
        ds::Status::INVALID_ARGUMENT)
    {
        std::cerr << "Null output pointer check failed.\n";
        return EXIT_FAILURE;
    }

    std::cout << "All bracket checks passed.\n";
    return EXIT_SUCCESS;
}
