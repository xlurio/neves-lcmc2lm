#ifndef MCC2LM_RADICAL_HELPERS_HPP

#define MCC2LM_RADICAL_HELPERS_HPP

#include <cstdint>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>
#include <mcc2lm/radical.hpp>

namespace mcc2lm
{
    namespace detail
    {
        using RadicalIndex = std::unordered_map<std::string, std::vector<std::string>>;
        using MetadataIndex = std::unordered_map<std::string, CharacterMetadata>;

        bool starts_with(const std::string &value, const std::string &prefix);
        std::string codepoint_to_utf8(std::uint32_t codepoint);
        bool decode_utf8_single_codepoint(const std::string &value, std::uint32_t &result);
        bool append_unique(std::vector<std::string> &target, const std::string &value);
        bool extract_json_string_field(const std::string &json_line, const std::string &field_name, std::string &result);
        bool extract_json_first_array_string(const std::string &json_line, const std::string &field_name, std::string &result);
        bool is_unknown_decomposition(const std::string &decomposition);
        std::vector<std::string> decomposition_to_components(const std::string &decomposition);

        void load_makemeahanzi_radicals(RadicalIndex &index);
        void load_makemeahanzi_metadata(MetadataIndex &index);

        const RadicalIndex &get_radical_index();
        const MetadataIndex &get_metadata_index();
    }
}

#endif
