pipeline{
    // 利用可能なエージェント上で実行
    agent any

    options{
        // デフォルトの自動チェックアウトをスキップ
        skipDefaultCheckout()
    }

    stages{
        // GitHub リポジトリからチェックアウト
        stage("Checkout"){
            steps{
                echo "\n============ Checkout Start ============\n"

                checkout scm

                echo "\n============ Checkout Completed ============\n"
            }
        }

        // ビルド
        stage("Build"){
            steps{
                script{
                    echo "\n============ Build Start ============\n"

                    def builder = load "${env.WORKSPACE}/Tools/Jenkins/build.groovy"
                    builder.build()

                    echo "\n============ Build Completed ============\n"
                }
            }
        }
    }
}