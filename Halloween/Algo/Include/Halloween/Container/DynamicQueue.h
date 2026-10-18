//------------------------------------------------------------------------------
//! @file
//! @brief     動的にサイズを決めるキューです。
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
 *  @brief 動的にサイズを決めるキューです。
 *
 *  @tparam T キューに格納する要素の型です。
 */
template<class T>
class DynamicQueue final : private QueueMixin<T>
{
    ALGO_NOCOPYABLE(DynamicQueue);
    ALGO_NOMOVABLE(DynamicQueue);

private:
    /*!
     *  @brief 親クラスの型です。
     */
    using Super = QueueMixin<T>;

    /*!
     *  @brief 自身の型です。
     */
    using Self = DynamicQueue;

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
    using Super::allocate;
    using Super::free;
    using Super::enqueue;
    using Super::dequeue;

public:
    /*!
     *  @brief コンストラクタです。
     */
    ALGO_NODISCARD explicit DynamicQueue() noexcept = default;

    /*!
     *  @brief コンストラクタです。
     *
     *  @param[in] max_size 事前に確保するバッファの要素数です。
     *
     *  @see allocate
     */
    ALGO_NODISCARD explicit DynamicQueue(const SizeType max_size) noexcept
    {
        allocate(max_size);
    }

    /*!
     *  @brief デストラクタです。
     */
    ~DynamicQueue() noexcept = default;
};
//------------------------------------------------------------------------------
} // namespace halloween::container
//------------------------------------------------------------------------------