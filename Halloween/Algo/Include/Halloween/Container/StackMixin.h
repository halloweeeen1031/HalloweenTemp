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

    /*!
     *  @brief スタックが空か取得します。
     *  @return スタックが空の場合は true 、それ以外の場合は false を返します。
     */
    [[nodiscard]] constexpr bool isEmpty() const noexcept;

    /*!
     *  @brief スタックが満杯か取得します。
     *  @return スタックが満杯の場合は true 、それ以外の場合は false を返します。
     */
    [[nodiscard]] constexpr bool isFull() const noexcept;

    /*!
     *  @brief 一番最後に追加された要素を取得します。
     *  @return 一番最後に追加された要素を返します。
     */
    [[nodiscard]] ValueType* top() noexcept;

    /*!
     *  @brief 一番最後に追加された要素を取得します。
     *  @return 一番最後に追加された要素を返します。
     */
    [[nodiscard]] const ValueType* top() const noexcept;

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

public:
    /*!
     *  @brief 要素を追加します。
     *  @param[in] value 追加する要素です。
     */
    void push(const ValueType& value) noexcept;

    /*!
     *  @brief 要素を追加します。
     *  @param[in] args 追加する要素のコンストラクタ引数です。
     */
    template<typename... Args>
    void push(Args&&... args) noexcept;

    /*!
     *  @brief 一番最後に追加された要素を取り出します。
     */
    void pop() noexcept;

private:
    /*!
     *  @brief バッファを設定します。
     *  @param[in] buffer   設定するバッファです。
     *  @param[in] max_size 設定するバッファの最大要素数です。
     */
    void setBuffer_(ValueType* buffer, SizeType max_size) noexcept;

private:
    ValueType*  mBuffer  = nullptr; //!< バッファです。
    SizeType    mMaxSize = 0;       //!< 最大要素数です。
    SizeType    mSize    = 0;       //!< 要素数です。
};
//------------------------------------------------------------------------------
} // namespace halloween::container
//------------------------------------------------------------------------------
#include "Halloween/Container/StackMixin.hpp"