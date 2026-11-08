def archive() {
    // ベースとなるパス
    def basePath = "${params.BUILD_PATH}/${params.PLATFORM}/${params.CONFIGURATION}"

    // アーカイブ対象のアーティファクトを指定
    def artifacts = "${basePath}/**/*.lib, ${basePath}/**/*.pdb"

    archiveArtifacts(
        artifacts:          artifacts,
        excludes:           "${basePath}/**/*Test*", // テスト関連は除く
        allowEmptyArchive:  false,
        fingerprint:        true
    )
}

return this