// 必須パラメータが存在するか取得
def exists() {
    return env.VSTEST_PATH?.trim()
}

// VSTest に渡す引数を構築
def buildArgs() {
    // コマンドラインオプション
    def options = [
        '/Platform' : params.PLATFORM,
        '/Logger'   : "console;verbosity=minimal",
    ]

    // オプション引数の生成
    def args = options.findAll{ k, v -> v }
                        .collect{ k, v -> "${k}:\"${v}\"" }

    return args.join(" ")
}

// テストを実行
def test() {

    if (!exists()) {
        error "\n必須パラメータ (VSTEST_PATH) が設定されていません。\n"
    }

    // テスト対象の .dll ファイル
    def dllFiles = "%WORKSPACE%/${params.BUILD_PATH}/${params.PLATFORM}/${params.CONFIGURATION}/UnitTest*/*.dll"

    // VSTest を実行
    def exitCode = bat(
        script: """ "${env.VSTEST_PATH}" \"${dllFiles}\" ${buildArgs()}""",
        returnStatus: true
    ).toInteger()

    if (exitCode != 0) {
        error "\nVSTest の実行に失敗しました。終了コード: ${exitCode}\n"
    }
}

return this