/*  =================== File Information =================
	File Name: main.cpp
	Description:
	Author: Michael Shah

	Purpose: Driver for 3D program to load .ply models
	Usage:
	===================================================== */

#include <string>
#include <iostream>
#include <fstream>
#include <math.h>
#include <FL/Fl.H>
#include <FL/Fl_Window.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Pack.H>
#include <FL/Fl_Check_Button.H>
#include <FL/Fl_Value_Slider.H>
#include <FL/Fl_File_Chooser.H>
#include <FL/Fl_Gl_Window.H>
#include <FL/names.h>

#include "MyGLCanvas.h"

using namespace std;

class MyAppWindow;
MyAppWindow* win;

class MyAppWindow : public Fl_Window {
public:
	Fl_Slider* rotXSlider;
	Fl_Slider* rotYSlider;
	Fl_Slider* rotZSlider;
	Fl_Slider* lightSlider;
	Fl_Slider* scaleSlider;
	Fl_Slider* viscositySlider;
	Fl_Button* openFileButton;
	Fl_Button* reloadButton;
	Fl_Button* useNormalMapButton;
	Fl_Button* pauseButton;

	MyGLCanvas* canvas;

public:
	// APP WINDOW CONSTRUCTOR
	MyAppWindow(int W, int H, const char* L = 0);

	static void idleCB(void* userdata) {
		win->canvas->redraw();
	}

	static void timerCB(void* data) {
        win->canvas->redraw();
        Fl::repeat_timeout(1.0 / 100.0, timerCB, data);
    }

private:
	// Someone changed one of the sliders
	static void floatCB(Fl_Widget* w, void* userdata) {
		float value = ((Fl_Slider*)w)->value();
		*((float*)userdata) = value;
	}

	static void intCB(Fl_Widget* w, void* userdata) {
		int value = ((Fl_Button*)w)->value();
		printf("value: %d\n", value);
		*((int*)userdata) = value;
	}

	static void loadFileCB(Fl_Widget* w, void* data) {
		Fl_File_Chooser G_chooser("", "", Fl_File_Chooser::MULTI, "");
		G_chooser.show();
		G_chooser.directory("./data");
		while (G_chooser.shown()) {
			Fl::wait();
		}

		// Print the results
		if (G_chooser.value() == NULL) {
			printf("User cancelled file chooser\n");
			return;
		}

		cout << "Loading new PLY file from: " << G_chooser.value() << endl;
		win->canvas->loadPLY(G_chooser.value());
		win->canvas->redraw();
	}

	static void loadEnvFileCB(Fl_Widget* w, void* data) {
		Fl_File_Chooser G_chooser("", "", Fl_File_Chooser::MULTI, "");
		G_chooser.show();
		G_chooser.directory("./data");
		while (G_chooser.shown()) {
			Fl::wait();
		}

		// Print the results
		if (G_chooser.value() == NULL) {
			printf("User cancelled file chooser\n");
			return;
		}

		cout << "Loading new PPM file from: " << G_chooser.value() << endl;
		win->canvas->loadEnvironmentTexture(G_chooser.value());
		win->canvas->redraw();
	}

	static void loadTextureFileCB(Fl_Widget* w, void* data) {
		Fl_File_Chooser G_chooser("", "", Fl_File_Chooser::MULTI, "");
		G_chooser.show();
		G_chooser.directory("./data");
		while (G_chooser.shown()) {
			Fl::wait();
		}

		// Print the results
		if (G_chooser.value() == NULL) {
			printf("User cancelled file chooser\n");
			return;
		}

		cout << "Loading new PPM file from: " << G_chooser.value() << endl;
		win->canvas->loadObjectTexture(G_chooser.value());
		win->canvas->redraw();
	}


	static void reloadCB(Fl_Widget* w, void* userdata) {
		win->canvas->reload();
	}


};


MyAppWindow::MyAppWindow(int W, int H, const char* L) : Fl_Window(W, H, L) {
	begin();
	// OpenGL window

	canvas = new MyGLCanvas(10, 10, w() - 320, h() - 20);

	Fl_Pack* pack = new Fl_Pack(w() - 310, 30, 150, h(), "");
	pack->box(FL_DOWN_FRAME);
	pack->type(Fl_Pack::VERTICAL);
	pack->spacing(30);
	pack->begin();

	

	Fl_Pack* worldpack = new Fl_Pack(w() - 100, 130, 100, h(), "Eye Position");
	worldpack->box(FL_DOWN_FRAME);
	worldpack->labelfont(1);
	worldpack->type(Fl_Pack::VERTICAL);
	worldpack->spacing(0);
	worldpack->begin();

	//slider for controlling rotation
	Fl_Box* rotXTextbox = new Fl_Box(0, 0, pack->w() - 20, 20, "X");
	rotXSlider = new Fl_Value_Slider(0, 0, pack->w() - 20, 20, "");
	rotXSlider->align(FL_ALIGN_TOP);
	rotXSlider->type(FL_HOR_SLIDER);
	rotXSlider->bounds(-5, 5);
	rotXSlider->step(0.01);
	rotXSlider->value(canvas->myRenderer->eyePosition.x);
	rotXSlider->callback(floatCB, (void*)(&(canvas->myRenderer->eyePosition.x)));
	Fl_Box* rotYTextbox = new Fl_Box(0, 0, pack->w() - 20, 20, "Y");	
	rotYSlider = new Fl_Value_Slider(0, 0, pack->w() - 20, 20, "");
	rotYSlider->align(FL_ALIGN_TOP);
	rotYSlider->type(FL_HOR_SLIDER);
	rotYSlider->bounds(-5, 5);
	rotYSlider->step(0.01);
	rotYSlider->value(canvas->myRenderer->eyePosition.y);
	rotYSlider->callback(floatCB, (void*)(&(canvas->myRenderer->eyePosition.y)));
	Fl_Box* rotZTextbox = new Fl_Box(0, 0, pack->w() - 20, 20, "Z");
	rotZSlider = new Fl_Value_Slider(0, 0, pack->w() - 20, 20, "");
	rotZSlider->align(FL_ALIGN_TOP);
	rotZSlider->type(FL_HOR_SLIDER);
	rotZSlider->bounds(-5, 5);
	rotZSlider->step(0.01);
	rotZSlider->value(canvas->myRenderer->eyePosition.z);
	rotZSlider->callback(floatCB, (void*)(&(canvas->myRenderer->eyePosition.z)));

	worldpack->end();



	Fl_Pack* packCol2 = new Fl_Pack(w() - 155, 30, 150, h(), "");
	packCol2->box(FL_DOWN_FRAME);
	packCol2->type(Fl_Pack::VERTICAL);
	packCol2->spacing(30);
	packCol2->begin();

	Fl_Pack* packShaders = new Fl_Pack(w() - 100, 30, 100, h(), "Simulation");
	packShaders->box(FL_DOWN_FRAME);
	packShaders->labelfont(1);
	packShaders->type(Fl_Pack::VERTICAL);
	packShaders->spacing(0);
	packShaders->begin();

	reloadButton = new Fl_Button(0, 0, pack->w() - 20, 20, "Reload");
	reloadButton->callback(reloadCB, (void*)this);

	useNormalMapButton = new Fl_Check_Button(0, 100, pack->w() - 20, 20, "Draw normal");
	useNormalMapButton->callback(intCB, (void*)(&(canvas->myRenderer->drawNormal)));
	useNormalMapButton->value(canvas->myRenderer->drawNormal);

	pauseButton = new Fl_Check_Button(0, 100, pack->w() - 20, 20, "Pause");
	pauseButton->callback(intCB, (void*)(&(canvas->myRenderer->pause)));
	pauseButton->value(canvas->myRenderer->pause);

	Fl_Box* viscosityBox = new Fl_Box(0, 0, pack->w() - 20, 20, "");	
	viscositySlider = new Fl_Value_Slider(0, 0, pack->w() - 20, 20, "Viscosity (8e-x)");
	viscositySlider->align(FL_ALIGN_TOP);
	viscositySlider->type(FL_HOR_SLIDER);
	viscositySlider->bounds(-5, -2);
	viscositySlider->step(1);
	viscositySlider->value(canvas->myParticleSystem->viscosityExp);
	viscositySlider->callback(floatCB, (void*)(&(canvas->myParticleSystem->viscosityExp)));
	pack->end();
	packShaders->end();
	packCol2->end();

	end();
}


/**************************************** main() ********************/
int main(int argc, char** argv) {
	win = new MyAppWindow(850, 475, "Fluid");
	win->resizable(win);
	Fl::repeat_timeout(1.0 / 100.0, MyAppWindow::timerCB, win);
	win->show();
	int retval = 1;
	if (Fl::run())
        retval = 0;
    delete win;
    return retval ;
}