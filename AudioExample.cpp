//#pragma once
//#include <iostream>
//#include "GamesEngineeringBase.h"
//
//int main() {
//	GamesEngineeringBase::Window canvas;									
//	canvas.create(500	,500, "Hello World");						
//	
//	GamesEngineeringBase::SoundManager sm1;
//	GamesEngineeringBase::SoundManager sm2;
//	GamesEngineeringBase::SoundManager sm3;
//
//
//	sm1.loadMusic("audio/sng_tristram.wav");		// READ HERE FOR AN EXAMPLANTION!
//	sm2.loadMusic("audio/sng_caves.wav");		// Each Soundmanager needs to .load sounds or songs to play it.
//	sm3.loadMusic("audio/sng_dintro.wav");		// You can only have a single song playing per soundmanager.
//	sm1.load("audio/snd_bump.wav");				// The difference is that music repeats while sounds don't.
//	sm2.load("audio/snd_egg.wav");				
//	sm3.load("audio/snd_item.wav");				// However, you CAN play multiple sounds at once.
//
//	while (true)
//	{
//		if (canvas.keyPressed(VK_ESCAPE)) break;
//		canvas.present();
//
//		Sleep(500);
//		sm1.playMusic();
//		sm1.play("audio/snd_bump.wav");
//		sm2.playMusic();
//		sm2.play("audio/snd_egg.wav");
//		//sm3.playMusic();
//		//sm3.play("audio/snd_item.wav");
//	}
//
//	return 0;
//}
