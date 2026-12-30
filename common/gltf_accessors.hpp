#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <stdexcept>
#include <string>
#include <vector>

namespace tutorial::gltf
{
struct Layout
{
    std::size_t offset, stride, count, components, component_bytes;
    unsigned int type;
    bool normalized;
};

template<class Json>
Layout layout(const Json& document, const Json& accessor, std::size_t buffer_size)
{
    if (accessor.contains("sparse"))
        throw std::invalid_argument("Sparse glTF accessors are unsupported");

    const auto& view = document.at("bufferViews").at(accessor.at("bufferView").template get<std::size_t>());
    if (view.value("buffer", 0) != 0)
        throw std::invalid_argument("The tutorial loader supports a single external glTF buffer");

    const std::string shape = accessor.at("type");
    std::size_t components = 0;
    if (shape == "SCALAR") components = 1;
    else if (shape == "VEC2") components = 2;
    else if (shape == "VEC3") components = 3;
    else if (shape == "VEC4") components = 4;
    else throw std::invalid_argument("Unsupported glTF accessor shape: " + shape);

    const unsigned int type = accessor.at("componentType");
    std::size_t bytes = 0;
    switch (type)
    {
        case 5120: case 5121: bytes = 1; break;
        case 5122: case 5123: bytes = 2; break;
        case 5125: case 5126: bytes = 4; break;
        default: throw std::invalid_argument("Unsupported glTF component type");
    }
    const std::size_t base = view.value("byteOffset", std::size_t(0));
    const std::size_t length = view.at("byteLength");
    const std::size_t offset = accessor.value("byteOffset", std::size_t(0));
    const std::size_t count = accessor.at("count");
    const std::size_t element = components * bytes;
    const std::size_t stride = view.value("byteStride", element);
    if (base > buffer_size || length > buffer_size - base || offset > length ||
        stride < element || (count && (element > length - offset ||
        count - 1 > (length - offset - element) / stride)))
        throw std::out_of_range("glTF accessor exceeds its buffer view");

    return {base + offset, stride, count, components, bytes, type,
            accessor.value("normalized", false)};
}

inline std::uint32_t read_unsigned(const unsigned char* data, std::size_t bytes)
{
    std::uint32_t result = 0;
    for (std::size_t i = 0; i < bytes; ++i)
        result |= static_cast<std::uint32_t>(data[i]) << (8 * i);
    return result;
}

inline float read_float(const unsigned char* data, const Layout& description)
{
    const auto raw = read_unsigned(data, description.component_bytes);
    if (description.type == 5126)
    {
        static_assert(sizeof(float) == sizeof(raw), "glTF requires 32-bit floats");
        float result;
        std::memcpy(&result, &raw, sizeof(result));
        return result;
    }
    if (description.type == 5120 || description.type == 5122)
    {
        const int maximum = description.type == 5120 ? 127 : 32767;
        const int value = raw > static_cast<unsigned int>(maximum)
            ? static_cast<int>(raw) - 2 * (maximum + 1) : static_cast<int>(raw);
        return description.normalized ? std::max(-1.0f, float(value) / maximum) : float(value);
    }
    const double maximum = description.type == 5121 ? 255.0 :
                           description.type == 5123 ? 65535.0 : 4294967295.0;
    return static_cast<float>(description.normalized ? raw / maximum : raw);
}

template<class Json>
std::vector<float> attributes(const Json& document, const Json& accessor,
                              const std::vector<unsigned char>& data)
{
    const auto description = layout(document, accessor, data.size());
    std::vector<float> result;
    result.reserve(description.count * description.components);
    for (std::size_t i = 0; i < description.count; ++i)
        for (std::size_t j = 0; j < description.components; ++j)
            result.push_back(read_float(data.data() + description.offset +
                i * description.stride + j * description.component_bytes, description));
    return result;
}

template<class Json>
std::vector<unsigned int> indices(const Json& document, const Json& accessor,
                                  const std::vector<unsigned char>& data)
{
    const auto description = layout(document, accessor, data.size());
    if (description.components != 1 || description.normalized ||
        (description.type != 5121 && description.type != 5123 && description.type != 5125))
        throw std::invalid_argument("glTF indices must be unsigned integer scalars");
    std::vector<unsigned int> result;
    result.reserve(description.count);
    for (std::size_t i = 0; i < description.count; ++i)
        result.push_back(read_unsigned(data.data() + description.offset +
            i * description.stride, description.component_bytes));
    return result;
}
}
