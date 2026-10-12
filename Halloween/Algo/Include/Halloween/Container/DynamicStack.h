//------------------------------------------------------------------------------
//! @file
//! @brief     動的にサイズを決めるスタックです。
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
 *  @brief 動的にサイズを決めるスタックです。
 *
 *  @tparam T スタックに格納する要素の型です。
 */
template<class T>
class DynamicStack final : private StackMixin<T>
{
    ALGO_NOCOPYABLE(DynamicStack);
    ALGO_NOMOVABLE(DynamicStack);

private:
    /*!
     *  @brief 親クラスの型です。
     */
    using Super = StackMixin<T>;

    /*!
     *  @brief 自身の型です。
     */
    using Self = DynamicStack;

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
    using Super::allocate;
    using Super::free;
    using Super::push;
    using Super::pop;

public:
    /*!
     *  @brief コンストラクタです。
     */
    ALGO_NODISCARD explicit DynamicStack() noexcept = default;

    /*!
     *  @brief コンストラクタです。
     * 
     *  @param[in] max_size 事前に確保するバッファの要素数です。
     * 
     *  @see allocate
     */
    ALGO_NODISCARD explicit DynamicStack(const SizeType max_size) noexcept
    {
        allocate(max_size);
    }

    /*!
     *  @brief デストラクタです。
     */
    ~DynamicStack() noexcept = default;
};
//------------------------------------------------------------------------------
} // namespace halloween::container
//------------------------------------------------------------------------------