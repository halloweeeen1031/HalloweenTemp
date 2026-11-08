// 必須パラメータが存在するか取得
def exists() {
    return env.MSBUILD_PATH?.trim() && params.SOLUTION_PATH?.trim()
}

// MSBuild に渡す引数を構築
def buildArgs() {
    // プロジェクトファイル内で定義されているプロパティ
    def properties = [
        'Configuration' : params.CONFIGURATION,
        'Platform'      : params.PLATFORM
    ]

    // プロパティ引数の生成
    def args = properties.findAll{ k, v -> v }
                        .collect{ k, v -> """ "/p:${k}=${v}" """ }

    // 共通ビルドオプションを追加
    args += [
        """ "/m" """,          // ビルド時に使用する同時実行プロセスの最大数
        """ "/nologo" """,     // 著作権メッセージなどは表示しないか
        """ "/verbosity:m" """ // ビルドログに表示する情報量
    ]

    return args.join(" ")
}

// ビルド処理
def build () {

    if (!exists()) {
        error "必須パラメータ (MSBUILD_PATH or SOLUTION_PATH) が設定されていません。"
    }

    // MSBuild を実行
    def exitCode = bat(
        script: """ "${env.MSBUILD_PATH}" "%WORKSPACE%/${params.SOLUTION_PATH}" ${buildArgs()} """,
        returnStatus: true
    ).toInteger()

    if (exitCode != 0) {
        error "MSBuild の実行に失敗しました。終了コード: ${exitCode}"
    }
}

return this