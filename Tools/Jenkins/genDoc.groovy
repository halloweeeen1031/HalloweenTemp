// 必須パラメータが存在するか取得
def exists() {
    return params.DOCUMENT_PATH?.trim()
}

// ドキュメントを生成
def generate() {
    if (!exists()) {
        error "必須パラメータ (DOCUMENT_PATH) が設定されていません。\n"
    }

    def doxyfilePath = "${params.DOCUMENT_PATH}/Doxyfile"

    // Doxygen を実行
    def exitCode = bat(
        script: """ doxygen "%WORKSPACE%/${doxyfilePath}" """,
        returnStatus: true
    ).toInteger()

    if (exitCode != 0) {
        error "Doxygen の実行に失敗しました。終了コード: ${exitCode}\n"
    }
}

// ドキュメントをアーカイブ
def archive() {
    if (!exists()) {
        error "必須パラメータ (DOCUMENT_PATH) が設定されていません。\n"
    }

    def docPath = "${params.DOCUMENT_PATH}/html"

    archiveArtifacts(
        artifacts:         "${docPath}/**", 
        allowEmptyArchive: true,
        fingerprint:       true
    )
}

return this