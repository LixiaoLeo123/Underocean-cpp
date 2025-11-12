#pragma once
enum ColliderType {
	CIRCLE,
	OBB
};
class GameData {
public:
	static void loadSettings();    //file to variables
	static void saveSettings();
	static void resetSettings();
	static void applySettings();    //variables to specific settings
	inline static ColliderType COLLIDER_TYPE = OBB;
	inline static int TPS = 60;    //ticks per second
	inline static int FPS = 60;    //frames per second
	inline static int TARGET_AREA = 200 * 100;   //view area
	inline static int SIMULATING_DIST = 2;  //radius by chunk (about 50px x 50px)
	inline static int PERCEPTION_DIST = 1;  //radius by chunk which fish can get access to
	inline static int FREEMODE_MAX_FISH = 10000;
	inline static float CAMERA_ALPHA = 0.02;
private:
	template<typename Stream, typename Op>
	static void processSettings(Stream& stream, Op op);
};