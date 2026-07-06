#include "radical_helpers.hpp"

#include <mutex>

namespace mcc2lm
{
    namespace detail
    {
        const RadicalIndex &get_radical_index()
        {
            static RadicalIndex index;
            static std::once_flag loaded;

            std::call_once(loaded, []()
                           { load_makemeahanzi_radicals(index); });

            return index;
        }

        const MetadataIndex &get_metadata_index()
        {
            static MetadataIndex index;
            static std::once_flag loaded;

            std::call_once(loaded, []()
                           { load_makemeahanzi_metadata(index); });

            return index;
        }
    }
}
