#include "radical_helpers.hpp"

#include <cstdint>
#include <string>
#include <vector>

namespace mcc2lm
{
    namespace detail
    {
        bool append_unique(std::vector<std::string> &target, const std::string &value)
        {
            for (const std::string &existing : target)
            {
                if (existing == value)
                {
                    return false;
                }
            }

            target.push_back(value);
            return true;
        }

        bool is_unknown_decomposition(const std::string &decomposition)
        {
            return decomposition == "?" || decomposition == "？";
        }

        std::vector<std::string> decomposition_to_components(const std::string &decomposition)
        {
            std::vector<std::string> components;

            if (decomposition.empty() || is_unknown_decomposition(decomposition))
            {
                return components;
            }

            std::size_t idx = 0;
            while (idx < decomposition.size())
            {
                const unsigned char first_byte = static_cast<unsigned char>(decomposition[idx]);
                std::size_t char_size = 0;

                if ((first_byte & 0x80U) == 0)
                {
                    char_size = 1;
                }
                else if ((first_byte & 0xE0U) == 0xC0U)
                {
                    char_size = 2;
                }
                else if ((first_byte & 0xF0U) == 0xE0U)
                {
                    char_size = 3;
                }
                else if ((first_byte & 0xF8U) == 0xF0U)
                {
                    char_size = 4;
                }
                else
                {
                    ++idx;
                    continue;
                }

                if (idx + char_size > decomposition.size())
                {
                    break;
                }

                const std::string current_char = decomposition.substr(idx, char_size);
                idx += char_size;

                if (current_char == "?" || current_char == "？")
                {
                    continue;
                }

                std::uint32_t codepoint = 0;
                if (!decode_utf8_single_codepoint(current_char, codepoint))
                {
                    continue;
                }

                if (codepoint >= 0x2FF0U && codepoint <= 0x2FFFU)
                {
                    continue;
                }

                append_unique(components, current_char);
            }

            return components;
        }
    }
}
