//------------------------------------------------------------------------------
//! @file
//! @brief     スタックの Mixin です。
//! @author    Halloween
//! @copyright (C) Halloween
//------------------------------------------------------------------------------
#pragma once

// algo
#include "Halloween/Container/MacroDefine.h"

// std
#include <cstddef>
#include <cstdint>
#include <new>
//------------------------------------------------------------------------------
namespace halloween::container {
//------------------------------------------------------------------------------
/*!
 *  @brief バッファの型です。
 */
using Buffer = std::byte*;
//------------------------------------------------------------------------------
/*!
 *  @brief スタックの Mixin です。
 *  @tparam T 要素の型です。
 */
template<typename T>
class StackMixin
{
    ALGO_NOCOPYABLE(StackMixin);
    ALGO_NOMOVABLE(StackMixin);

protected:
    /*!
     *  @brief コンストラクタです。
     */
    StackMixin() noexcept = default;

    /*!
     *  @brief デストラクタです。
     */
    ~StackMixin() noexcept;

public:
    /*!
     *  @brief 要素の型です。
     */
    using ValueType = T;

    /*!
     *  @brief 要素数の型です。
     */
    using SizeType = std::size_t;

public:
    /*!
     *  @brief 有効なバッファを確保しているか取得します。
     *  @return バッファを確保している場合は true 、それ以外の場合は false を返します。
     */
    ALGO_NODISCARD bool hasBuffer() const noexcept;

    /*!
     *  @brief スタックが空か取得します。
     *  @return スタックが空の場合は true 、それ以外の場合は false を返します。
     */
    ALGO_NODISCARD bool isEmpty() const noexcept;

    /*!
     *  @brief スタックが満杯か取得します。
     *  @return スタックが満杯の場合は true 、それ以外の場合は false を返します。
     */
    ALGO_NODISCARD bool isFull() const noexcept;

    /*!
     *  @brief 一番最後に追加された要素を取得します。
     *  @return 一番最後に追加された要素を返します。
     */
    ALGO_NODISCARD ValueType* top() noexcept;

    /*!
     *  @brief 一番最後に追加された要素を取得します。
     *  @return 一番最後に追加された要素を返します。
     */
    ALGO_NODISCARD const ValueType* top() const noexcept;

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
     *  @brief 要素のデータサイズです。
     */
    static inline constexpr SizeType cDataSize = sizeof(ValueType);

    /*!
     *  @brief 要素のアライメントです。
     */
    static inline constexpr std::align_val_t cAlignment{alignof(ValueType)};

private:
    /*!
     *  @brief 空きバッファを取得します。
     *  @return 空きがある場合はポインタ、それ以外の場合は nullptr を返します。
     */
    ALGO_NODISCARD ValueType* getFreeBuffer_() noexcept;

    /*!
     *  @brief バッファを設定します。
     *  @param[in] buffer   設定するバッファです。
     *  @param[in] max_size 設定するバッファの最大要素数です。
     */
    void setBuffer_(Buffer buffer, SizeType max_size) noexcept;

private:
    /*!
     *  @brief 一番最後に追加された要素のインデックスを取得します。
     *  @return 一番最後に追加された要素のインデックスを返します。
     */
    ALGO_NODISCARD SizeType getTopIndex_() const noexcept;

    /*!
     *  @brief 一番最後に追加された要素が配置されている位置を取得します。
     *  @return 先頭からのオフセットを返します。
     */
    ALGO_NODISCARD SizeType getTopOffset_() const noexcept;

private:
    Buffer    mBuffer  = nullptr; //!< バッファです。
    SizeType  mMaxSize = 0;       //!< 最大要素数です。
    SizeType  mSize    = 0;       //!< 要素数です。
};
//------------------------------------------------------------------------------
} // namespace halloween::container
//------------------------------------------------------------------------------
#include "Halloween/Container/StackMixin.hpp"