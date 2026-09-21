//------------------------------------------------------------------------------
//! @file
//! @brief     スタックの Mixin です。
//! @author    Halloween
//! @copyright (C) Halloween
//------------------------------------------------------------------------------
#pragma once

// std
#include <cstddef>
#include <cstdint>
//------------------------------------------------------------------------------
namespace halloween::container {
//------------------------------------------------------------------------------
template<typename T>
class StackMixin
{
public:
    /*!
     *  @brief 要素の型です。
     */
    using ValueType = T;

    /*!
     *  @brief 要素数の型です。
     */
    using SizeType = std::ptrdiff_t;

public:
    /*!
     *  @brief 有効なバッファを確保しているか取得します。
     *  @return バッファを確保している場合は true 、それ以外の場合は false を返します。
     */
    [[nodiscard]] constexpr bool hasBuffer() const noexcept;

public:
    /*!
     *  @brief バッファを割り当てます。
     *  @param[in] max_size 割り当てる要素数です。
     */
    void allocate(SizeType max_size) noexcept;

    /*!
     *  @brief バッファを解放します。
     */
    void free() noexcept;

private:
    ValueType*  mBuffer  = nullptr; //!< バッファです。
    SizeType    mMaxSize = 0;       //!< 最大要素数です。
    SizeType    mSize    = 0;       //!< 要素数です。
};
//------------------------------------------------------------------------------
} // namespace halloween::container
//------------------------------------------------------------------------------
#include "Halloween/Container/StackMixin.hpp"