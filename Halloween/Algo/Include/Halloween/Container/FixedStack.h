//------------------------------------------------------------------------------
//! @file
//! @brief     固定サイズのスタックです。
//! @author    Halloween
//! @copyright (C) Halloween
//------------------------------------------------------------------------------
#pragma once

// algo
#include "Halloween/Container/StackMixin.h"
//------------------------------------------------------------------------------
namespace halloween::container {
//------------------------------------------------------------------------------
/*!
 *  @brief 固定サイズのスタックです。
 * 
 *  @tparam T       スタックに格納する要素の型です。
 *  @tparam MaxSize スタックの最大要素数です。
 */
template<class T, std::size_t MaxSize>
class FixedStack final : private StackMixin<T>
{
    ALGO_NOCOPYABLE(FixedStack);
    ALGO_NOMOVABLE(FixedStack);

private:
    static_assert(MaxSize > 0, "要素数は 0 より大きい値を指定してください。");

private:
    /*!
     *  @brief 親クラスの型です。
     */
    using Super = StackMixin<T>;

    /*!
     *  @brief 自身の型です。
     */
    using Self = FixedStack;

public:
    /*!
     *  @brief 要素の型です。
     */
    using typename Super::ValueType;

    /*!
     *  @brief 要素数の型です。
     */
    using typename Super::SizeType;

public:
    // 必要なインターフェースのみ公開する
    using Super::hasBuffer;
    using Super::isEmpty;
    using Super::isFull;
    using Super::top;
    using Super::size;
    using Super::push;
    using Super::pop;

public:
    /*!
     *  @brief コンストラクタです。
     */
    ALGO_NODISCARD explicit FixedStack() noexcept
    {
        Super::allocate(MaxSize);
    }

    /*!
     *  @brief デストラクタです。
     */
    ~FixedStack() noexcept = default;
};
//------------------------------------------------------------------------------
} // namespace halloween::container
//------------------------------------------------------------------------------