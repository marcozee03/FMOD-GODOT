#pragma once

#include "classes/global_constants.hpp"
#include "core/property_info.hpp"
#include "fmod_defs.h"
#include "fmod_studio_common.h"
#include "variant/packed_string_array.hpp"
#include "variant/variant.hpp"
#include "variant/vector2i.hpp"
#include <fmod_studio.h>
#include <godot_cpp/templates/vector.hpp>
#include <variant/string.hpp>
#include <variant/vector4i.hpp>

using namespace godot;
namespace FmodGodot
{

struct ParameterCache
{
    String full_path;
    String name;
    Vector4i guid;
    GD_PARAMETER_ID id;
    float min_value;
    float default_value;
    float max_value;
    FMOD_STUDIO_PARAMETER_FLAGS flags = 0;
    FMOD_STUDIO_PARAMETER_TYPE type;
    PackedStringArray labels;
    constexpr bool is_readonly()
    {
        return flags & FMOD_STUDIO_PARAMETER_READONLY;
    }
    constexpr bool is_automatic()
    {
        return flags & FMOD_STUDIO_PARAMETER_AUTOMATIC;
    }
    constexpr bool is_global()
    {
        return flags & FMOD_STUDIO_PARAMETER_GLOBAL;
    }
    constexpr bool is_discrete()
    {
        return flags & FMOD_STUDIO_PARAMETER_DISCRETE;
    }
    constexpr bool is_labeled()
    {
        return (flags & (FMOD_STUDIO_PARAMETER_LABELED | FMOD_STUDIO_PARAMETER_DISCRETE)) ==
               (FMOD_STUDIO_PARAMETER_LABELED | FMOD_STUDIO_PARAMETER_DISCRETE);
    }
    ParameterCache() = default;
    ParameterCache(const FMOD_STUDIO_PARAMETER_DESCRIPTION &p_description);
    static PropertyInfo propInfo(const FMOD_STUDIO_PARAMETER_DESCRIPTION &p_parameter,
                                 FMOD_STUDIO_EVENTDESCRIPTION *p_event);
    void load_labels(FMOD_STUDIO_EVENTDESCRIPTION *p_description);
    explicit operator PropertyInfo()
    {
        PropertyInfo info;
        info.name = "parameters/" + name;
        if (is_readonly())
        {
            info.usage = PropertyUsageFlags::PROPERTY_USAGE_READ_ONLY;
        }
        else
        {
            info.usage = PropertyUsageFlags::PROPERTY_USAGE_DEFAULT;
        }

        // if (param.type != FMOD_STUDIO_PARAMETER_GAME_CONTROLLED)
        // {
        //     continue;
        // }
        if (is_labeled())
        {
            info.hint = PROPERTY_HINT_ENUM;
            info.type = Variant::INT;
            PackedStringArray labels2;
            labels2.resize(labels.size());
            for (int i = 0; i < labels.size(); i++)
            {
                labels2[i] = vformat("%s:%d", labels[i], i);
            }
            info.hint_string = String(",").join(labels2);
        }
        else
        {
            info.hint = PROPERTY_HINT_RANGE;
            info.type = Variant::FLOAT;
            if (is_discrete())
            {
                info.hint_string = vformat("%s,%s,1", min_value, max_value);
            }
            else
            {
                info.hint_string = vformat("%s,%s", min_value, max_value);
            }
        }
        return info;
    };
};
} // namespace FmodGodot
