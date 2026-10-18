//------------------------------------------------------------------------------
//! @file
//! @brief     固定サイズのキューです。
//! @author    Halloween
//! @copyright (C) Halloween
//------------------------------------------------------------------------------
#pragma once

// algo
#include "Halloween/Container/QueueMixin.h"
//------------------------------------------------------------------------------
namespace halloween::container {
//------------------------------------------------------------------------------
/*!
 *  @brief 固定サイズのキューです。
 *
 *  @tparam T       キューに格納する要素の型です。
 *  @tparam MaxSize キューの最大要素数です。
 */
template<class T, std::size_t MaxSize>
class FixedQueue final : private QueueMixin<T>
{
    ALGO_NOCOPYABLE(FixedQueue);
    ALGO_NOMOVABLE(FixedQueue);

private:
    static_assert(MaxSize > 0, "要素数は 0 より大きい値を指定してください。");

private:
    /*!
     *  @brief 親クラスの型です。
     */
    using Super = QueueMixin<T>;

    /*!
     *  @brief 自身の型です。
     */
    using Self = FixedQueue;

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
    using Super::front;
    using Super::size;
    using Super::enqueue;
    using Super::dequeue;

public:
    /*!
     *  @brief コンストラクタです。
     */
    ALGO_NODISCARD explicit FixedQueue() noexcept
    {
        Super::allocate(MaxSize);
    }

    /*!
     *  @brief デストラクタです。
     */
    ~FixedQueue() noexcept = default;
};
//------------------------------------------------------------------------------
} // namespace halloween::container
//------------------------------------------------------------------------------