// 必須パラメータが存在するか取得
def exists() {
    return params.DOXYFILE_PATH?.trim()
}

// ドキュメントを生成
def generate() {
    if (!exists()) {
        error "必須パラメータ (DOXYFILE_PATH) が設定されていません。\n"
    }

    // Doxygen を実行
    def exitCode = bat(
        script: """ doxygen -g "%WORKSPACE%/${params.DOXYFILE_PATH}" """,
        returnStatus: true
    ).toInteger()

    if (exitCode != 0) {
        error "Doxygen の実行に失敗しました。終了コード: ${exitCode}\n"
    }
}

return this