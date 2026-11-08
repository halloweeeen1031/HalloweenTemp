def archive() {
    // ベースとなるパス
    def base_path = "${params.BUILD_PATH}/${params.PLATFORM}/${params.CONFIGURATION}"

    // アーカイブ対象のアーティファクトを指定
    def artifacts = "${base_path}/**/*.lib, ${base_path}/**/*.pdb"

    archiveArtifacts(
        artifacts:          artifacts,
        exclude:            "${base_path}/**/*Test*", // テスト関連は除く
        allowEmptyArchive:  false,
        fingerprint:        true
    )
}

return this