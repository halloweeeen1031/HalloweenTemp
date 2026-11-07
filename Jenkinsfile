pipeline{
    agent any
    options{
        // デフォルトの自動チェックアウトをスキップ
        skipDefaultCheckout()
    }
    stages{
        stage("Checkout"){
            steps{
                checkout(scm: scm, changelog: false)
            }
        }
    }

}