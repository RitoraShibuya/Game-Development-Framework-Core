対応バージョン
Unreal Engine 5.7系（5.7.5で動作確認）

導入方法
1.Unreal Engine 5.7系でプロジェクトを作成します。
2.プロジェクトフォルダ直下に「Plugins」フォルダを作成します（存在しない場合）。
3.「GDF_Core」フォルダをそのまま「Plugins」フォルダ内に配置します。

フォルダ構成例

ProjectName/
├─ Plugins/
│ └─ GDF_Core/
├─ Content/
├─ Config/
└─ ProjectName.uproject

4.プロジェクトを起動します。
5.プラグインの再ビルドを求められた場合は「はい」を選択してください。

概要
開発効率の向上を目的とした、学習用フレームワークプラグインです。プレイヤー、敵AI、UI、ゲームモード、インタラクト、武器などの基礎クラスを提供し、Blueprintのみでもゲームのプロトタイプを迅速に構築できることを目標としています。

種類	機能名				概要
C++	MyBluePrintFunctionLibrary	どのBPでも使えるノードをまとめた関数ライブラリー
C++	CharactorBase			プレイヤーやエネミーの共通基礎
C++	ObjectBase			移動するなどの機能を持つオブジェクトの共通基礎
C++	PlayerBase			プレイヤーの基礎
C++	ThirdPersonPlayerBase		TPSゲーム用プレイヤー基礎
C++	EnemyBase			巡回などのAI機能を持つ敵キャラの基礎
C++	InteractableBase		プレイヤーのインタラクトできるオブジェクトの基礎
C++	RespawnPointBase		プレイヤーのリスポーンポイントを設定できるオブジェクトの基礎
C++	PickupItemBase			プレイヤーが触れたら自動で消えるオブジェクトの基礎
C++	SpawerBase			設定したアクタを一定間隔で生成するスポナーの基礎
C++	InGameModeBase			スコアなどのゲーム勝利条件を設定できるインゲーム用ゲームモードの基礎
C++	OutGameModeBase			起動時UIの自動表示といった、タイトルなどのアウトゲーム用ゲームモードの基礎
C++	UIManagerBase			UIの管理を行うHUDの基礎
C++	WeaponBase			ProjectileBaseを発射する銃の基礎
C++	ProjectileBase			弾の基礎
C++	CombatComponent			攻撃判定を持たせることができるコンポーネント
BP	ABP_CharactorBase		ステート設定ずみのABPのベース
BP	WBP_PlayerStaminaBase		体力バーUIの基礎
BP	WBP_PlayerHPBase		スタミナバーUIの基礎
BP	WBP_ScoreWidgetBase		スコア表示UIの基礎
BP	WBP_SceneTransitionButtonBase	シーン移行ボタンUIの基礎
BP	WBP_TimerWidgetBase		タイマーUIの基礎

内部システム
				
C++	InteractInterface		インタラクトできるようになるインターフェース
C++	CharactorAnimInstanceBase	キャラクター移動コンポーネントを持つキャラクターへ付けられるアニメーションの基礎。
C++	MyGameInstanceSubsytem		シーン移行や移行時のデータの保持ができるGameInstance
C++	PlayerHPWidget			HPBarの基礎
C++	PlayerStaminaWidget		スタミナバーの基礎