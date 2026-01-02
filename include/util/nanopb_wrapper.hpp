#pragma once

#include "commands.pb.h"
#include <pb_decode.h>
#include <pb_encode.h>

#include <array>
#include <optional>

namespace Ultramat::Util {

/// Protobuf object in byte representation
template <typename T> using ProtoBuffer = std::array<uint8_t, sizeof(T)>;

/// Pair containing protobuf byte buffer and proto message size in bytes
template <typename T> using EncodePair = std::pair<ProtoBuffer<T>, std::size_t>;

/// Generate protobuf message structure from buffer
template <typename T, const pb_msgdesc_t *fields>
constexpr std::optional<T> messageFromBuffer(const EncodePair<T> &pair)
{
    T temp;
    const auto &[buffer, msglen] = pair;
    auto stream = pb_istream_from_buffer(buffer.data(), msglen);
    const bool valid = pb_decode(&stream, fields, &temp);
    if(!valid)
        return std::nullopt;
    return {temp};
}

// primary template for nanopb fields (undefined)
// copy for new protobuf message
template <typename T> struct fields_for;

template <> struct fields_for<Message>
{
    static constexpr const pb_msgdesc_t *value = Message_fields;
};
template <> struct fields_for<Response>
{
    static constexpr const pb_msgdesc_t *value = Response_fields;
};

template <class T> class ProtoWrapper
{
public:
    /// Wrapper Object constructed from existing protobuf data
    explicit constexpr ProtoWrapper<T>(const T &elem)
        : data_{std::move(elem)}, fields_{fields_for<T>::value}
    {
    }

    constexpr ProtoWrapper<T>() : data_{}, fields_{fields_for<T>::value}
    {
    }

    ~ProtoWrapper<T>() = default;

    T getData() const
    {
        return data_;
    }

    std::optional<EncodePair<T>> serializeData() const
    {
        ProtoBuffer<T> buffer{0};
        auto stream = pb_ostream_from_buffer(buffer.data(), buffer.size());
        const bool valid = pb_encode(&stream, fields_, &data_);
        if(!valid)
            return std::nullopt;

        return {std::make_pair(buffer, stream.bytes_written)};
    }

private:
    T data_;
    const pb_msgdesc_t *fields_;
};

} // namespace Ultramat::Util
