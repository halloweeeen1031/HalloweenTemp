pipeline{
    // 利用可能なエージェント上で実行
    agent any

    options{
        // デフォルトの自動チェックアウトをスキップ
        skipDefaultCheckout()
    }

    stages{
        stage("Checkout"){
            steps{
                echo ''
                echo '================================'
                echo 'Checkout'
                echo '================================'

                checkout scm
            }
        }
    }
}