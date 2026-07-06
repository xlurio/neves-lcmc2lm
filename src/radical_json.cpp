#include "radical_helpers.hpp"

#include <cstddef>
#include <cstdint>
#include <string>

namespace mcc2lm
{
    namespace detail
    {
        namespace
        {
            bool is_hex(char value)
            {
                return (value >= '0' && value <= '9') ||
                       (value >= 'a' && value <= 'f') ||
                       (value >= 'A' && value <= 'F');
            }
            bool parse_four_hex_digits(const std::string &value, std::size_t start_idx, std::uint32_t &result)
            {
                if (start_idx + 4 > value.size())
                {
                    return false;
                }
                result = 0;
                for (std::size_t idx = 0; idx < 4; ++idx)
                {
                    const char current = value[start_idx + idx];
                    if (!is_hex(current))
                    {
                        return false;
                    }

                    result <<= 4U;
                    if (current >= '0' && current <= '9')
                    {
                        result |= static_cast<std::uint32_t>(current - '0');
                    }
                    else if (current >= 'a' && current <= 'f')
                    {
                        result |= static_cast<std::uint32_t>(10 + current - 'a');
                    }
                    else
                    {
                        result |= static_cast<std::uint32_t>(10 + current - 'A');
                    }
                }
                return true;
            }
            std::size_t skip_spaces(const std::string &value, std::size_t idx)
            {
                while (idx < value.size())
                {
                    const char current = value[idx];
                    if (current != ' ' && current != '\t' && current != '\n' && current != '\r')
                    {
                        break;
                    }

                    ++idx;
                }
                return idx;
            }
            bool parse_json_string(const std::string &value, std::size_t start_idx, std::string &result, std::size_t &next_idx)
            {
                if (start_idx >= value.size() || value[start_idx] != '"')
                {
                    return false;
                }
                std::string parsed;
                std::size_t idx = start_idx + 1;
                while (idx < value.size())
                {
                    const char current = value[idx];
                    if (current == '"')
                    {
                        result = parsed;
                        next_idx = idx + 1;
                        return true;
                    }
                    if (current != '\\')
                    {
                        parsed.push_back(current);
                        ++idx;
                        continue;
                    }
                    ++idx;
                    if (idx >= value.size())
                    {
                        return false;
                    }
                    const char escaped = value[idx];
                    switch (escaped)
                    {
                    case '"':
                    case '\\':
                    case '/':
                        parsed.push_back(escaped);
                        ++idx;
                        break;
                    case 'b':
                        parsed.push_back('\b');
                        ++idx;
                        break;
                    case 'f':
                        parsed.push_back('\f');
                        ++idx;
                        break;
                    case 'n':
                        parsed.push_back('\n');
                        ++idx;
                        break;
                    case 'r':
                        parsed.push_back('\r');
                        ++idx;
                        break;
                    case 't':
                        parsed.push_back('\t');
                        ++idx;
                        break;
                    case 'u':
                        ++idx;
                        {
                            std::uint32_t codepoint = 0;
                            if (!parse_four_hex_digits(value, idx, codepoint))
                            {
                                return false;
                            }

                            parsed += codepoint_to_utf8(codepoint);
                            idx += 4;
                        }
                        break;
                    default:
                        return false;
                    }
                }
                return false;
            }
            bool locate_field_value_start(const std::string &json_line, const std::string &field_name, std::size_t &value_start)
            {
                const std::string quoted_name = "\"" + field_name + "\"";
                std::size_t search_pos = 0;
                while (true)
                {
                    const std::size_t key_pos = json_line.find(quoted_name, search_pos);
                    if (key_pos == std::string::npos)
                    {
                        return false;
                    }
                    std::size_t idx = skip_spaces(json_line, key_pos + quoted_name.size());
                    if (idx >= json_line.size() || json_line[idx] != ':')
                    {
                        search_pos = key_pos + quoted_name.size();
                        continue;
                    }
                    value_start = skip_spaces(json_line, idx + 1);
                    return value_start < json_line.size();
                }
            }
        }
        bool extract_json_string_field(const std::string &json_line, const std::string &field_name, std::string &result)
        {
            std::size_t value_start = 0;
            if (!locate_field_value_start(json_line, field_name, value_start))
            {
                return false;
            }
            std::size_t next_idx = 0;
            return parse_json_string(json_line, value_start, result, next_idx);
        }
        bool extract_json_first_array_string(const std::string &json_line, const std::string &field_name, std::string &result)
        {
            std::size_t value_start = 0;
            if (!locate_field_value_start(json_line, field_name, value_start))
            {
                return false;
            }
            if (json_line[value_start] != '[')
            {
                return false;
            }
            std::size_t idx = skip_spaces(json_line, value_start + 1);
            if (idx >= json_line.size() || json_line[idx] == ']')
            {
                return false;
            }
            std::size_t next_idx = 0;
            return parse_json_string(json_line, idx, result, next_idx);
        }
    }
}
