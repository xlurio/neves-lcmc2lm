#include "radical_helpers.hpp"

#include <string>
#include <vector>

namespace mcc2lm
{
    std::vector<std::string> get_radicals_from_logogram(std::string logogram_value)
    {
        Logger logger("get_radicals_from_logogram('" + logogram_value + "')");

        if (logogram_value.empty())
        {
            return {};
        }

        const detail::RadicalIndex &index = detail::get_radical_index();
        const detail::RadicalIndex::const_iterator it = index.find(logogram_value);

        if (it == index.end())
        {
            logger.Debug("No dictionary radical mapping found");
            return {};
        }

        const detail::MetadataIndex &metadata_index = detail::get_metadata_index();
        std::vector<std::string> filtered;
        for (const std::string &radical_value : it->second)
        {
            const detail::MetadataIndex::const_iterator metadata_it = metadata_index.find(radical_value);
            if (metadata_it == metadata_index.end() ||
                metadata_it->second.pinyin.empty() ||
                metadata_it->second.meaning.empty())
            {
                continue;
            }

            filtered.push_back(radical_value);
        }

        return filtered;
    }

    CharacterMetadata get_character_metadata(const std::string &logogram_value)
    {
        if (logogram_value.empty())
        {
            return CharacterMetadata{"", ""};
        }

        const detail::MetadataIndex &index = detail::get_metadata_index();
        const detail::MetadataIndex::const_iterator it = index.find(logogram_value);
        if (it == index.end())
        {
            return CharacterMetadata{"", ""};
        }

        return it->second;
    }
}
