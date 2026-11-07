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
                echo "\n============= Checkout Start =============\n"

                checkout scm

                echo "\n============ Checkout Complete ============\n"
            }
        }
    }
}