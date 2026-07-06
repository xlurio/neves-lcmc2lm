#include "radical_helpers.hpp"

#include <fstream>
#include <string>

#include <mcc2lm/constants.hpp>
#include <mcc2lm/exceptions.hpp>
#include <mcc2lm/logger.hpp>

namespace mcc2lm
{
    namespace detail
    {
        void load_makemeahanzi_radicals(RadicalIndex &index)
        {
            Logger logger("get_radicals_from_logogram::load_makemeahanzi_radicals");

            std::ifstream infile(MAKEMEAHANZI_DICTIONARY_PATH);
            if (!infile.is_open())
            {
                throw ParserException(
                    "[get_radicals_from_logogram] Failed to open makemeahanzi dictionary file: " +
                    MAKEMEAHANZI_DICTIONARY_PATH);
            }

            std::size_t row_count = 0;
            std::size_t mapped_count = 0;

            std::string line;
            while (std::getline(infile, line))
            {
                if (line.empty())
                {
                    continue;
                }

                std::string character;
                if (!extract_json_string_field(line, "character", character) || character.empty())
                {
                    continue;
                }

                std::string decomposition;
                if (!extract_json_string_field(line, "decomposition", decomposition))
                {
                    continue;
                }

                if (is_unknown_decomposition(decomposition))
                {
                    ++row_count;
                    continue;
                }

                const std::vector<std::string> components = decomposition_to_components(decomposition);
                bool mapped_this_row = false;

                std::vector<std::string> &radicals = index[character];
                for (const std::string &component : components)
                {
                    if (append_unique(radicals, component))
                    {
                        mapped_this_row = true;
                    }
                }

                ++row_count;
                if (mapped_this_row)
                {
                    ++mapped_count;
                }
            }

            logger.Info("Loaded makemeahanzi radical index with {} mapped logograms ({} rows scanned)", mapped_count, row_count);
        }

        void load_makemeahanzi_metadata(MetadataIndex &index)
        {
            Logger logger("get_character_metadata::load_makemeahanzi_metadata");

            std::ifstream infile(MAKEMEAHANZI_DICTIONARY_PATH);
            if (!infile.is_open())
            {
                throw ParserException(
                    "[get_character_metadata] Failed to open makemeahanzi dictionary file: " +
                    MAKEMEAHANZI_DICTIONARY_PATH);
            }

            std::size_t row_count = 0;
            std::size_t with_pinyin = 0;
            std::size_t with_meaning = 0;

            std::string line;
            while (std::getline(infile, line))
            {
                if (line.empty())
                {
                    continue;
                }

                std::string character;
                if (!extract_json_string_field(line, "character", character) || character.empty())
                {
                    continue;
                }

                std::string pinyin;
                std::string meaning;
                const bool has_pinyin = extract_json_first_array_string(line, "pinyin", pinyin) && !pinyin.empty();
                const bool has_meaning = extract_json_string_field(line, "definition", meaning) && !meaning.empty();

                if (!has_pinyin && !has_meaning)
                {
                    ++row_count;
                    continue;
                }

                CharacterMetadata &metadata = index[character];
                if (has_pinyin)
                {
                    metadata.pinyin = pinyin;
                }
                if (!metadata.pinyin.empty())
                {
                    ++with_pinyin;
                }

                if (has_meaning)
                {
                    metadata.meaning = meaning;
                }
                if (!metadata.meaning.empty())
                {
                    ++with_meaning;
                }

                ++row_count;
            }

            logger.Info(
                "Loaded makemeahanzi metadata index (rows scanned: {}, pinyin entries: {}, meaning entries: {})",
                row_count,
                with_pinyin,
                with_meaning);
        }
    }
}
