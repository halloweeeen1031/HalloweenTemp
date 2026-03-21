//------------------------------------------------------------------------------
/*! @file
 *  @brief      デバッグロガー
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// std
#include <format>
#include <string>
//------------------------------------------------------------------------------
namespace halloween {
//------------------------------------------------------------------------------
#if _DEBUG
//------------------------------------------------------------------------------
class DebugLogger final
{
public:
    /*!
     *  @brief     エラーログを出力します。
     *  @param[in] msg 出力するメッセージ
     */
    static void LogError(const std::string& msg);

    /*!
     *  @brief     エラーログを出力します。
     *  @tparam    Args フォーマット文字列に渡す引数
     *  @param[in] fmt  出力するログのフォーマット
     *  @param[in] args フォーマットに渡す引数
     */
    template<typename... Args>
    static void LogError(std::format_string<Args...> fmt, Args&&... args);

    /*!
     *  @brief     ワーニングログを出力します。
     *  @param[in] msg 出力するメッセージ
     */
    static void LogWarning(const std::string& msg);

    /*!
     *  @brief     ワーニングログを出力します。
     *  @tparam    Args フォーマット文字列に渡す引数
     *  @param[in] fmt  出力するログのフォーマット
     *  @param[in] args フォーマットに渡す引数
     */
    template<typename... Args>
    static void LogWarning(std::format_string<Args...> fmt, Args&&... args);

    /*!
     *  @brief     デバッグログを出力します。
     *  @param[in] msg 出力するメッセージ
     */
    static void LogDebug(const std::string& msg);

    /*!
     *  @brief     デバッグログを出力します。
     *  @tparam    Args フォーマット文字列に渡す引数
     *  @param[in] fmt  出力するログのフォーマット
     *  @param[in] args フォーマットに渡す引数
     */
    template<typename... Args>
    static void LogDebug(std::format_string<Args...> fmt, Args&&... args);

private:
    /*!
     *  @brief デバッグロガークラスの実体です。
     */
    class Impl;
};
//------------------------------------------------------------------------------
#endif // _DEBUG
//------------------------------------------------------------------------------
}  //  namespace halloween
//------------------------------------------------------------------------------
#include "SDLFramework/DebugLogger.hpp"
