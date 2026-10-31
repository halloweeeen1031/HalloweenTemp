//-----*-------------------------------------------------------------------------
//! @file
//! @brief     スタックの Mixin です。
//! @author    Halloween
//! @copyright (C) Halloween
//------------------------------------------------------------------------------
#pragma once

// algo
#include "Halloween/Core/Buffer.h"
#include "Halloween/Core/MacroDefine.h"

// std
#include <bit>
#include <cstddef>
//------------------------------------------------------------------------------
namespace halloween::container {
//------------------------------------------------------------------------------
/*!
 *  @brief スタックの Mixin です。
 * 
 *  @tparam T 要素の型です。
 */
template<typename T>
class StackMixin
{
    ALGO_NOCOPYABLE(StackMixin);
    ALGO_NOMOVABLE(StackMixin);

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
     * 
     *  @retval true  有効なバッファを確保しています。
     *  @retval false 有効なバッファが確保されていません。
     */
    ALGO_NODISCARD bool hasBuffer() const noexcept;

    /*!
     *  @brief スタックが空か取得します。
     * 
     *  @retval true  スタックが空です。
     *  @retval false スタックに最低 1 つは要素が追加されています。
     */
    ALGO_NODISCARD bool isEmpty() const noexcept;

    /*!
     *  @brief スタックが満杯か取得します。
     * 
     *  @retval true  スタックが満杯です。
     *  @retval false スタックは満杯ではありません。
     */
    ALGO_NODISCARD bool isFull() const noexcept;

    /*!
     *  @brief スタック内の要素数を取得します。
     * 
     *  @return スタックに追加された要素数を返します。
     */
    ALGO_NODISCARD SizeType size() const noexcept;

    /*!
     *  @brief 一番最後に追加された要素を取得します。
     * 
     *  @return 一番最後に追加された要素を返します。
     */
    ALGO_NODISCARD ValueType* top() noexcept;

    /*!
     *  @brief 一番最後に追加された要素を取得します。
     * 
     *  @return 一番最後に追加された要素を返します。
     */
    ALGO_NODISCARD const ValueType* top() const noexcept;

public:
    /*!
     *  @brief バッファを割り当てます。
     * 
     *  @param[in] max_size バッファの最大要素数です。
     */
    void allocate(SizeType max_size) noexcept;

    /*!
     *  @brief 確保しているバッファを解放します。
     */
    void free() noexcept;

public:
    /*!
     *  @brief 要素を追加します。
     * 
     *  @param[in] args 追加する要素のコンストラクタ引数です。
     */
    template<typename... Args>
    void push(Args&&... args) noexcept;

    /*!
     *  @brief 一番最後に追加された要素を取り出します。
     * 
     *  取り出した要素のデストラクタが呼ばれます。
     */
    void pop() noexcept;

protected:
    /*!
     *  @brief コンストラクタです。
     */
    StackMixin() noexcept = default;

    /*!
     *  @brief デストラクタです。
     */
    ~StackMixin() noexcept;

private:
    /*!
     *  @brief 要素のデータサイズです。
     */
    static inline constexpr SizeType cDataSize = sizeof(ValueType);
    static_assert(cDataSize > 0);

    /*!
     *  @brief 要素のアライメントです。
     */
    static inline constexpr SizeType cAlignment = alignof(ValueType);
    static_assert(std::has_single_bit(cAlignment));

private:
    /*!
     *  @brief バッファの割り当てが可能か取得します。
     *
     *  @param[in] max_size バッファの要素数です。
     *
     *  @retval true  指定要素数のバッファを割り当てることが可能です。
     *  @retval false バッファの割り当てが不可能です。
     */
    bool isAllocatable_(SizeType max_size) const noexcept;

    /*!
     *  @brief 空きバッファを取得します。
     * 
     *  @retval ポインタ バッファに空きがあります。
     *  @retval nullptr  バッファに空きがありません。
     */
    ALGO_NODISCARD ValueType* getFreeBuffer_() noexcept;

private:
    /*!
     *  @brief 一番最後に追加された要素のインデックスを取得します。
     * 
     *  @return 一番最後に追加された要素のインデックスを返します。
     */
    ALGO_NODISCARD SizeType getTopIndex_() const noexcept;

    /*!
     *  @brief 一番最後に追加された要素が配置されている位置を取得します。
     * 
     *  @return 先頭からのオフセットを返します。
     */
    ALGO_NODISCARD SizeType getTopOffset_() const noexcept;

private:
    Buffer    mBuffer{};    //!< バッファです。
    SizeType  mMaxSize = 0; //!< 最大要素数です。
    SizeType  mSize    = 0; //!< 要素数です。
};
//------------------------------------------------------------------------------
} // namespace halloween::container
//------------------------------------------------------------------------------
#include "Halloween/Container/StackMixin.hpp"