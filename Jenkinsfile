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

                    def builder = load "Tools/Jenkins/build.groovy"
                    builder.build()

                    echo "\n============ Build Completed ============\n"
                }
            }
        }

        // アーカイブ
        stage("Archive"){
            steps{
                script{
                    echo "\n============ Archive Start ============\n"

                    def archiver = load "Tools/Jenkins/archive.groovy"
                    archiver.archive()

                    echo "\n============ Archive Completed ============\n"
                }
            }
        }

        // テスト
        stage("Test"){
            steps{
                script{
                    echo "\n============ Test Start ============\n"

                    def tester = load "Tools/Jenkins/test.groovy"
                    tester.test()

                    echo "\n============ Test Completed ============\n"
                }
            }
        }

        // ドキュメント生成
        stage("Generate Documents"){
            steps{
                script{
                    echo "\n============ Generate Documents Start ============\n"

                    def docGenerator = load "Tools/Jenkins/genDoc.groovy"
                    docGenerator.generate()
                    docGenerator.archive()

                    echo "\n============ Generate Documents Completed ============\n"
                }
            }
        }
    }

    post {
        success {
            slackSend(
                color:   'good',
                message: """
                    :white_check_mark: ビルド成功
                    Job: ${env.JOB_NAME}
                    Build Number: ${env.BUILD_NUMBER}
                    URL: ${env.BUILD_URL}
                """
            )
        }

        failure {
            slackSend(
                color:   'danger',
                message: """
                    :x: ビルド失敗
                    Job: ${env.JOB_NAME}
                    Build Number: ${env.BUILD_NUMBER}
                    URL: ${env.BUILD_URL}
                """
            )
        }

        fixed {
            slackSend(
                color:   'warning',
                message: """
                    :warning: ビルド成功
                    Job: ${env.JOB_NAME}
                    Build Number: ${env.BUILD_NUMBER}
                    URL: ${env.BUILD_URL}
                """
            )
        }
    }
}