/**
 * @file		Dialog_WaveformSynthesizer_GuiInit.cpp
 *	@author		Nahum Budin
 *	@date		22-Dec-2026
 *	@version	1.0
 *
 *	@brief		Adj Waveform Synthesizer control dialog - build wave form using harmonies.
 *
 */

#include "Dialog_WaveformSynthesizer.h"
#include "ui_Dialog_WaveformSynth.h"

#include "MainWindow.h"

#include "Defs.h"

void Dialog_WaveformSynthesizer::init_gui_elements()
{
	std::array<int, 9> values;

	values[0] = _WAVEFORM_SYNTH_EVENT;
	values[1] = _WAVEFORM_SYNTH_OSC_SUB_MODULE;
	
	// LFOs modes strings
	if (string_lfo_modes.size() == 0)
	{
		string_lfo_modes.append("No Delay");
		string_lfo_modes.append("Delay 0.5s");
		string_lfo_modes.append("Delay 1.0s");
		string_lfo_modes.append("Delay 1.5s");
		string_lfo_modes.append("Delay 2.0s");
	}

	// LFOs waveforms strings
	if (string_lfo_waveforms.size() == 0)
	{
		string_lfo_waveforms.append("Sine");
		string_lfo_waveforms.append("Square");
		string_lfo_waveforms.append("Triangle");		
	}

	adsr_plot_length = _WAVEFORM_SYNTH_ADSR_CURVE_START_POINT + _WAVEFORM_SYNTH_ADSR_CURVE_SUSTAIN_SEGMENT_LENGTH +
					   (adsr_curve_max_attack + adsr_curve_max_decay +
						adsr_curve_max_release) *
						   _WAVEFORM_SYNTH_ADSR_CURVE_TIME_MULTIPLIER;

	ui->dial_WaveformSynth_SendFilter1->setKnobColor(_KNOBS_COLOR);
	ui->dial_WaveformSynth_SendFilter1->setCircleColor(_CONTROLS_COLOR_GRAY);
	ui->dial_WaveformSynth_SendFilter1->setValue(80);

	values[2] = _WAVEFORM_SYNTH_FILTER_SEND_1;
	values[3] = 100;
	values[4] = 0;
	values[5] = 100;
	values[6] = 0;
	values[7] = _ML_TRAINNING_MODE_FIXED_PARAM; // Default.
	values[8] = _WIDGET_TYPE_DIAL;

	MainWindow::widgets_map_ml_training_info[ui->dial_WaveformSynth_SendFilter1] = values;

	// Register for click detection
	MainWindow::get_instance()->register_widget_for_click_detection(ui->dial_WaveformSynth_SendFilter1);

	ui->dial_WaveformSynth_SendFilter2->setKnobColor(_KNOBS_COLOR);
	ui->dial_WaveformSynth_SendFilter2->setCircleColor(_CONTROLS_COLOR_PURPLE);
	ui->dial_WaveformSynth_SendFilter2->setValue(80);

	values[2] = _WAVEFORM_SYNTH_FILTER_SEND_2;
	values[3] = 100;
	values[4] = 0;
	values[5] = 100;
	values[6] = 0;
	values[7] = _ML_TRAINNING_MODE_FIXED_PARAM; // Default.
	values[8] = _WIDGET_TYPE_DIAL;

	MainWindow::widgets_map_ml_training_info[ui->dial_WaveformSynth_SendFilter2] = values;

	// Register for click detection
	MainWindow::get_instance()->register_widget_for_click_detection(ui->dial_WaveformSynth_SendFilter2);

	ui->comboBox_WaveformSynth_TuneOctave->blockSignals(true);
	ui->comboBox_WaveformSynth_TuneSemitones->blockSignals(true);
	ui->comboBox_WaveformSynth_TuneCents->blockSignals(true);

	ui->comboBox_WaveformSynth_TuneOctave->setTextAlignment(Qt::AlignCenter);
	ui->comboBox_WaveformSynth_TuneSemitones->setTextAlignment(Qt::AlignCenter);
	ui->comboBox_WaveformSynth_TuneCents->setTextAlignment(Qt::AlignCenter);	

	for (int i = _OSC_DETUNE_MIN_OCTAVE; i <= _OSC_DETUNE_MAX_OCTAVE; i++)
	{
		ui->comboBox_WaveformSynth_TuneOctave->addItem(QString::number(i));
	}

	for (int i = _OSC_DETUNE_MIN_SEMITONES; i <= _OSC_DETUNE_MAX_SEMITONES; i++)
	{
		ui->comboBox_WaveformSynth_TuneSemitones->addItem(QString::number(i));
	}

	for (int i = 4 * _OSC_DETUNE_MIN_CENTS; i <= 4 * _OSC_DETUNE_MAX_CENTS; i++)
	{
		// 0.25 steps
		ui->comboBox_WaveformSynth_TuneCents->addItem(QString::number(i / 4.f));
	}

	ui->comboBox_WaveformSynth_TuneOctave->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->comboBox_WaveformSynth_TuneOctave->setFrameColor(_CONTROLS_COLOR_BLUE);
	ui->comboBox_WaveformSynth_TuneOctave->setFrameWidth(2);
	ui->comboBox_WaveformSynth_TuneOctave->setCurrentIndex(mod_synth_get_active_osc1_detune_octave() - mod_synth_get_osc_detune_min_octave());

	values[2] = _WAVEFORM_SYNTH_DETUNE_OCTAVE;
	values[3] = _OSC_DETUNE_MAX_OCTAVE;
	values[4] = _OSC_DETUNE_MIN_OCTAVE;
	values[5] = _OSC_DETUNE_MAX_OCTAVE;
	values[6] = _OSC_DETUNE_MIN_OCTAVE;
	values[7] = _ML_TRAINNING_MODE_FIXED_PARAM; // Default.
	values[8] = _WIDGET_TYPE_COMBOBOX;

	MainWindow::widgets_map_ml_training_info[ui->comboBox_WaveformSynth_TuneOctave] = values;

	// Register for click detection
	MainWindow::get_instance()->register_widget_for_click_detection(ui->comboBox_WaveformSynth_TuneOctave);

	ui->comboBox_WaveformSynth_TuneSemitones->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->comboBox_WaveformSynth_TuneSemitones->setFrameColor(_CONTROLS_COLOR_GREEN);
	ui->comboBox_WaveformSynth_TuneSemitones->setFrameWidth(2);
	ui->comboBox_WaveformSynth_TuneSemitones->setCurrentIndex(mod_synth_get_active_osc1_detune_semitones() - mod_synth_get_osc_detune_min_semitones());

	values[2] = _WAVEFORM_SYNTH_DETUNE_SEMITONES;
	values[3] = _OSC_DETUNE_MAX_SEMITONES;
	values[4] = _OSC_DETUNE_MIN_SEMITONES;
	values[5] = _OSC_DETUNE_MAX_SEMITONES;
	values[6] = _OSC_DETUNE_MIN_SEMITONES;
	values[7] = _ML_TRAINNING_MODE_FIXED_PARAM; // Default.
	values[8] = _WIDGET_TYPE_COMBOBOX;

	MainWindow::widgets_map_ml_training_info[ui->comboBox_WaveformSynth_TuneSemitones] = values;

	// Register for click detection
	MainWindow::get_instance()->register_widget_for_click_detection(ui->comboBox_WaveformSynth_TuneSemitones);
	
	ui->comboBox_WaveformSynth_TuneCents->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->comboBox_WaveformSynth_TuneCents->setFrameColor(_CONTROLS_COLOR_WHITE);
	ui->comboBox_WaveformSynth_TuneCents->setFrameWidth(2);
	ui->comboBox_WaveformSynth_TuneCents->setCurrentIndex(mod_synth_get_active_osc1_detune_cents() - mod_synth_get_osc_detune_min_cents());

	values[2] = _WAVEFORM_SYNTH_DETUNE_CENTS;
	values[3] = (int)(_OSC_DETUNE_MAX_CENTS * 4.f);
	values[4] = (int)(_OSC_DETUNE_MIN_CENTS * 4.f);
	values[5] = (int)(_OSC_DETUNE_MAX_CENTS * 4.f);
	values[6] = (int)(_OSC_DETUNE_MIN_CENTS * 4.f);
	values[7] = _ML_TRAINNING_MODE_FIXED_PARAM; // Default.
	values[8] = _WIDGET_TYPE_COMBOBOX;

	MainWindow::widgets_map_ml_training_info[ui->comboBox_WaveformSynth_TuneCents] = values;

	// Register for click detection
	MainWindow::get_instance()->register_widget_for_click_detection(ui->comboBox_WaveformSynth_TuneCents);

	ui->comboBox_WaveformSynth_TuneOctave->blockSignals(false);
	ui->comboBox_WaveformSynth_TuneSemitones->blockSignals(false);
	ui->comboBox_WaveformSynth_TuneCents->blockSignals(false);
	//ui->comboBox_WaveformSynth_TuneOctave->setFrameWidth(2);

	ui->pushButton_WaveformSynth_PresetOpen->setFrameColor(_CONTROLS_COLOR_YELLOW);
	ui->pushButton_WaveformSynth_PresetOpen->setBackgroundColor(_CONTROLS_COLOR_VERY_DARK_GRAY);
	
	ui->pushButton_WaveformSynth_PresetSave->setFrameColor(_CONTROLS_COLOR_BLACK);
	ui->pushButton_WaveformSynth_PresetSave->setBackgroundColor(_CONTROLS_COLOR_VERY_DARK_GRAY);

	ui->pushButton_WaveformSynth_Panic->setFrameColor(_CONTROLS_COLOR_RED);
	ui->pushButton_WaveformSynth_Panic->setBackgroundColor(_CONTROLS_COLOR_VERY_DARK_GRAY);

	ui->verticalSlider_WaveformSynth_Harmony_Level_1->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->verticalSlider_WaveformSynth_Harmony_Level_1->setFrameColor(_CONTROLS_COLOR_PURPLE);
	ui->verticalSlider_WaveformSynth_Harmony_Level_1->setProgressColor(_CONTROLS_COLOR_PURPLE);
	ui->verticalSlider_WaveformSynth_Harmony_Level_1->setHandleColor(_CONTROLS_COLOR_GRAY);

	values[2] = _WAVEFORM_SYNTH_HARMONY_LEVEL_1;
	values[3] = 100;
	values[4] = 0;
	values[5] = 100;
	values[6] = 0;
	values[7] = _ML_TRAINNING_MODE_FIXED_PARAM; // Default.
	values[8] = _WIDGET_TYPE_SLIDER;

	MainWindow::widgets_map_ml_training_info[ui->verticalSlider_WaveformSynth_Harmony_Level_1] = values;

	// Register for click detection
	MainWindow::get_instance()->register_widget_for_click_detection(ui->verticalSlider_WaveformSynth_Harmony_Level_1);

	ui->verticalSlider_WaveformSynth_Harmony_Level_2->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->verticalSlider_WaveformSynth_Harmony_Level_2->setFrameColor(_CONTROLS_COLOR_BLUE);
	ui->verticalSlider_WaveformSynth_Harmony_Level_2->setProgressColor(_CONTROLS_COLOR_BLUE);
	ui->verticalSlider_WaveformSynth_Harmony_Level_2->setHandleColor(_CONTROLS_COLOR_GRAY);

	values[2] = _WAVEFORM_SYNTH_HARMONY_LEVEL_2;
	values[3] = 100;
	values[4] = 0;
	values[5] = 100;
	values[6] = 0;
	values[7] = _ML_TRAINNING_MODE_FIXED_PARAM; // Default.
	values[8] = _WIDGET_TYPE_SLIDER;

	MainWindow::widgets_map_ml_training_info[ui->verticalSlider_WaveformSynth_Harmony_Level_2] = values;

	// Register for click detection
	MainWindow::get_instance()->register_widget_for_click_detection(ui->verticalSlider_WaveformSynth_Harmony_Level_2);

	ui->verticalSlider_WaveformSynth_Harmony_Level_3->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->verticalSlider_WaveformSynth_Harmony_Level_3->setFrameColor(_CONTROLS_COLOR_GREEN);
	ui->verticalSlider_WaveformSynth_Harmony_Level_3->setProgressColor(_CONTROLS_COLOR_GREEN);
	ui->verticalSlider_WaveformSynth_Harmony_Level_3->setHandleColor(_CONTROLS_COLOR_GRAY);

	values[2] = _WAVEFORM_SYNTH_HARMONY_LEVEL_3;
	values[3] = 100;
	values[4] = 0;
	values[5] = 100;
	values[6] = 0;
	values[7] = _ML_TRAINNING_MODE_FIXED_PARAM; // Default.
	values[8] = _WIDGET_TYPE_SLIDER;

	MainWindow::widgets_map_ml_training_info[ui->verticalSlider_WaveformSynth_Harmony_Level_3] = values;

	// Register for click detection
	MainWindow::get_instance()->register_widget_for_click_detection(ui->verticalSlider_WaveformSynth_Harmony_Level_3);

	ui->verticalSlider_WaveformSynth_Harmony_Level_4->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->verticalSlider_WaveformSynth_Harmony_Level_4->setFrameColor(_CONTROLS_COLOR_WHITE);
	ui->verticalSlider_WaveformSynth_Harmony_Level_4->setProgressColor(_CONTROLS_COLOR_WHITE);
	ui->verticalSlider_WaveformSynth_Harmony_Level_4->setHandleColor(_CONTROLS_COLOR_GRAY);

	values[2] = _WAVEFORM_SYNTH_HARMONY_LEVEL_4;
	values[3] = 100;
	values[4] = 0;
	values[5] = 100;
	values[6] = 0;
	values[7] = _ML_TRAINNING_MODE_FIXED_PARAM; // Default.
	values[8] = _WIDGET_TYPE_SLIDER;

	MainWindow::widgets_map_ml_training_info[ui->verticalSlider_WaveformSynth_Harmony_Level_4] = values;

	// Register for click detection
	MainWindow::get_instance()->register_widget_for_click_detection(ui->verticalSlider_WaveformSynth_Harmony_Level_4);

	ui->verticalSlider_WaveformSynth_Harmony_Level_5->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->verticalSlider_WaveformSynth_Harmony_Level_5->setFrameColor(_CONTROLS_COLOR_YELLOW);
	ui->verticalSlider_WaveformSynth_Harmony_Level_5->setProgressColor(_CONTROLS_COLOR_YELLOW);
	ui->verticalSlider_WaveformSynth_Harmony_Level_5->setHandleColor(_CONTROLS_COLOR_GRAY);

	values[2] = _WAVEFORM_SYNTH_HARMONY_LEVEL_5;
	values[3] = 100;
	values[4] = 0;
	values[5] = 100;
	values[6] = 0;
	values[7] = _ML_TRAINNING_MODE_FIXED_PARAM; // Default.
	values[8] = _WIDGET_TYPE_SLIDER;

	MainWindow::widgets_map_ml_training_info[ui->verticalSlider_WaveformSynth_Harmony_Level_5] = values;

	// Register for click detection
	MainWindow::get_instance()->register_widget_for_click_detection(ui->verticalSlider_WaveformSynth_Harmony_Level_5);

	ui->verticalSlider_WaveformSynth_Harmony_Level_6->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->verticalSlider_WaveformSynth_Harmony_Level_6->setFrameColor(_CONTROLS_COLOR_PURPLE);
	ui->verticalSlider_WaveformSynth_Harmony_Level_6->setProgressColor(_CONTROLS_COLOR_PURPLE);
	ui->verticalSlider_WaveformSynth_Harmony_Level_6->setHandleColor(_CONTROLS_COLOR_GRAY);

	values[2] = _WAVEFORM_SYNTH_HARMONY_LEVEL_6;
	values[3] = 100;
	values[4] = 0;
	values[5] = 100;
	values[6] = 0;
	values[7] = _ML_TRAINNING_MODE_FIXED_PARAM; // Default.
	values[8] = _WIDGET_TYPE_SLIDER;

	MainWindow::widgets_map_ml_training_info[ui->verticalSlider_WaveformSynth_Harmony_Level_6] = values;

	// Register for click detection
	MainWindow::get_instance()->register_widget_for_click_detection(ui->verticalSlider_WaveformSynth_Harmony_Level_6);

	ui->verticalSlider_WaveformSynth_Harmony_Level_7->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->verticalSlider_WaveformSynth_Harmony_Level_7->setFrameColor(_CONTROLS_COLOR_BLUE);
	ui->verticalSlider_WaveformSynth_Harmony_Level_7->setProgressColor(_CONTROLS_COLOR_BLUE);
	ui->verticalSlider_WaveformSynth_Harmony_Level_7->setHandleColor(_CONTROLS_COLOR_GRAY);

	values[2] = _WAVEFORM_SYNTH_HARMONY_LEVEL_7;
	values[3] = 100;
	values[4] = 0;
	values[5] = 100;
	values[6] = 0;
	values[7] = _ML_TRAINNING_MODE_FIXED_PARAM; // Default.
	values[8] = _WIDGET_TYPE_SLIDER;

	MainWindow::widgets_map_ml_training_info[ui->verticalSlider_WaveformSynth_Harmony_Level_7] = values;

	// Register for click detection
	MainWindow::get_instance()->register_widget_for_click_detection(ui->verticalSlider_WaveformSynth_Harmony_Level_7);

	ui->verticalSlider_WaveformSynth_Harmony_Level_8->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->verticalSlider_WaveformSynth_Harmony_Level_8->setFrameColor(_CONTROLS_COLOR_GREEN);
	ui->verticalSlider_WaveformSynth_Harmony_Level_8->setProgressColor(_CONTROLS_COLOR_GREEN);
	ui->verticalSlider_WaveformSynth_Harmony_Level_8->setHandleColor(_CONTROLS_COLOR_GRAY);

	values[2] = _WAVEFORM_SYNTH_HARMONY_LEVEL_8;
	values[3] = 100;
	values[4] = 0;
	values[5] = 100;
	values[6] = 0;
	values[7] = _ML_TRAINNING_MODE_FIXED_PARAM; // Default.
	values[8] = _WIDGET_TYPE_SLIDER;

	MainWindow::widgets_map_ml_training_info[ui->verticalSlider_WaveformSynth_Harmony_Level_8] = values;

	// Register for click detection
	MainWindow::get_instance()->register_widget_for_click_detection(ui->verticalSlider_WaveformSynth_Harmony_Level_8);

	ui->verticalSlider_WaveformSynth_Harmonies_DistortionLevel->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->verticalSlider_WaveformSynth_Harmonies_DistortionLevel->setFrameColor(_CONTROLS_COLOR_WHITE);
	ui->verticalSlider_WaveformSynth_Harmonies_DistortionLevel->setProgressColor(_CONTROLS_COLOR_WHITE);
	ui->verticalSlider_WaveformSynth_Harmonies_DistortionLevel->setHandleColor(_CONTROLS_COLOR_GRAY);

	values[2] = _WAVEFORM_SYNTH_HARMONY_DISTORTION;
	values[3] = 100;
	values[4] = 0;
	values[5] = 100;
	values[6] = 0;
	values[7] = _ML_TRAINNING_MODE_FIXED_PARAM; // Default.
	values[8] = _WIDGET_TYPE_SLIDER;

	MainWindow::widgets_map_ml_training_info[ui->verticalSlider_WaveformSynth_Harmonies_DistortionLevel] = values;

	// Register for click detection
	MainWindow::get_instance()->register_widget_for_click_detection(ui->verticalSlider_WaveformSynth_Harmonies_DistortionLevel);

	ui->verticalSlider_WaveformSynth_Harmonies_DetuneLevel->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->verticalSlider_WaveformSynth_Harmonies_DetuneLevel->setFrameColor(_CONTROLS_COLOR_YELLOW);
	ui->verticalSlider_WaveformSynth_Harmonies_DetuneLevel->setProgressColor(_CONTROLS_COLOR_YELLOW);
	ui->verticalSlider_WaveformSynth_Harmonies_DetuneLevel->setHandleColor(_CONTROLS_COLOR_GRAY);

	values[2] = _WAVEFORM_SYNTH_HARMONY_DETUNE;
	values[3] = 100;
	values[4] = 0;
	values[5] = 100;
	values[6] = 0;
	values[7] = _ML_TRAINNING_MODE_FIXED_PARAM; // Default.
	values[8] = _WIDGET_TYPE_SLIDER;

	MainWindow::widgets_map_ml_training_info[ui->verticalSlider_WaveformSynth_Harmonies_DetuneLevel] = values;

	// Register for click detection
	MainWindow::get_instance()->register_widget_for_click_detection(ui->verticalSlider_WaveformSynth_Harmonies_DetuneLevel);

	ui->verticalSlider_WaveformSynth_FreqMod_AdsrA->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrA->setFrameColor(_CONTROLS_COLOR_PURPLE);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrA->setProgressColor(_CONTROLS_COLOR_PURPLE);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrA->setHandleColor(_CONTROLS_COLOR_GRAY);

	values[2] = _WAVEFORM_SYNTH_FREQ_MOD_ENV_A;
	values[3] = 100;
	values[4] = 0;
	values[5] = 100;
	values[6] = 0;
	values[7] = _ML_TRAINNING_MODE_FIXED_PARAM; // Default.
	values[8] = _WIDGET_TYPE_SLIDER;

	MainWindow::widgets_map_ml_training_info[ui->verticalSlider_WaveformSynth_FreqMod_AdsrA] = values;

	// Register for click detection
	MainWindow::get_instance()->register_widget_for_click_detection(ui->verticalSlider_WaveformSynth_FreqMod_AdsrA);

	ui->verticalSlider_WaveformSynth_FreqMod_AdsrD->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrD->setFrameColor(_CONTROLS_COLOR_BLUE);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrD->setProgressColor(_CONTROLS_COLOR_BLUE);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrD->setHandleColor(_CONTROLS_COLOR_GRAY);

	values[2] = _WAVEFORM_SYNTH_FREQ_MOD_ENV_D;
	values[3] = 100;
	values[4] = 0;
	values[5] = 100;
	values[6] = 0;
	values[7] = _ML_TRAINNING_MODE_FIXED_PARAM; // Default.
	values[8] = _WIDGET_TYPE_SLIDER;

	MainWindow::widgets_map_ml_training_info[ui->verticalSlider_WaveformSynth_FreqMod_AdsrD] = values;

	// Register for click detection
	MainWindow::get_instance()->register_widget_for_click_detection(ui->verticalSlider_WaveformSynth_FreqMod_AdsrD);

	ui->verticalSlider_WaveformSynth_FreqMod_AdsrS->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrS->setFrameColor(_CONTROLS_COLOR_GREEN);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrS->setProgressColor(_CONTROLS_COLOR_GREEN);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrS->setHandleColor(_CONTROLS_COLOR_GRAY);

	values[2] = _WAVEFORM_SYNTH_FREQ_MOD_ENV_S;
	values[3] = 100;
	values[4] = 0;
	values[5] = 100;
	values[6] = 0;
	values[7] = _ML_TRAINNING_MODE_FIXED_PARAM; // Default.
	values[8] = _WIDGET_TYPE_SLIDER;

	MainWindow::widgets_map_ml_training_info[ui->verticalSlider_WaveformSynth_FreqMod_AdsrS] = values;

	// Register for click detection
	MainWindow::get_instance()->register_widget_for_click_detection(ui->verticalSlider_WaveformSynth_FreqMod_AdsrS);

	ui->verticalSlider_WaveformSynth_FreqMod_AdsrR->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrR->setFrameColor(_CONTROLS_COLOR_WHITE);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrR->setProgressColor(_CONTROLS_COLOR_WHITE);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrR->setHandleColor(_CONTROLS_COLOR_GRAY);

	values[2] = _WAVEFORM_SYNTH_FREQ_MOD_ENV_R;
	values[3] = 100;
	values[4] = 0;
	values[5] = 100;
	values[6] = 0;
	values[7] = _ML_TRAINNING_MODE_FIXED_PARAM; // Default.
	values[8] = _WIDGET_TYPE_SLIDER;

	MainWindow::widgets_map_ml_training_info[ui->verticalSlider_WaveformSynth_FreqMod_AdsrR] = values;

	// Register for click detection
	MainWindow::get_instance()->register_widget_for_click_detection(ui->verticalSlider_WaveformSynth_FreqMod_AdsrR);

	ui->dial_WaveformSynth_FreqModAdsrLevel->setKnobColor(_KNOBS_COLOR);
	ui->dial_WaveformSynth_FreqModAdsrLevel->setCircleColor(_CONTROLS_COLOR_PURPLE);
	ui->dial_WaveformSynth_FreqModAdsrLevel->setValue(0);

	values[2] = _WAVEFORM_SYNTH_FREQ_MOD_ENV_LEVEL;
	values[3] = 100;
	values[4] = 0;
	values[5] = 100;
	values[6] = 0;
	values[7] = _ML_TRAINNING_MODE_FIXED_PARAM; // Default.
	values[8] = _WIDGET_TYPE_DIAL;

	MainWindow::widgets_map_ml_training_info[ui->dial_WaveformSynth_FreqModAdsrLevel] = values;

	// Register for click detection
	MainWindow::get_instance()->register_widget_for_click_detection(ui->dial_WaveformSynth_FreqModAdsrLevel);

	ui->dial_WaveformSynth_FreqModLFOLevel->setKnobColor(_KNOBS_COLOR);
	ui->dial_WaveformSynth_FreqModLFOLevel->setCircleColor(_CONTROLS_COLOR_BLUE);
	ui->dial_WaveformSynth_FreqModLFOLevel->setValue(100);

	values[2] = _WAVEFORM_SYNTH_FREQ_MOD_LFO_LEVEL;
	values[3] = 100;
	values[4] = 0;
	values[5] = 100;
	values[6] = 0;
	values[7] = _ML_TRAINNING_MODE_FIXED_PARAM; // Default.
	values[8] = _WIDGET_TYPE_DIAL;

	MainWindow::widgets_map_ml_training_info[ui->dial_WaveformSynth_FreqModLFOLevel] = values;

	// Register for click detection
	MainWindow::get_instance()->register_widget_for_click_detection(ui->dial_WaveformSynth_FreqModLFOLevel);

	ui->dial_WaveformSynth_FreqMod_LFOsymmetry->setKnobColor(_KNOBS_COLOR);
	ui->dial_WaveformSynth_FreqMod_LFOsymmetry->setCircleColor(_CONTROLS_COLOR_GREEN);
	ui->dial_WaveformSynth_FreqMod_LFOsymmetry->setValue(50);

	values[2] = _WAVEFORM_SYNTH_FREQ_MOD_LFO_SYMMETRY;
	values[3] = 100;
	values[4] = 0;
	values[5] = 100;
	values[6] = 0;
	values[7] = _ML_TRAINNING_MODE_FIXED_PARAM; // Default.
	values[8] = _WIDGET_TYPE_DIAL;

	MainWindow::widgets_map_ml_training_info[ui->dial_WaveformSynth_FreqMod_LFOsymmetry] = values;

	// Register for click detection
	MainWindow::get_instance()->register_widget_for_click_detection(ui->dial_WaveformSynth_FreqMod_LFOsymmetry);

	ui->dial_WaveformSynth_FreqMod_LFOrate->setKnobColor(_KNOBS_COLOR);
	ui->dial_WaveformSynth_FreqMod_LFOrate->setCircleColor(_CONTROLS_COLOR_WHITE);
	ui->dial_WaveformSynth_FreqMod_LFOrate->setValue(50);

	values[2] = _WAVEFORM_SYNTH_FREQ_MOD_LFO_RATE;
	values[3] = 100;
	values[4] = 0;
	values[5] = 100;
	values[6] = 0;
	values[7] = _ML_TRAINNING_MODE_FIXED_PARAM; // Default.
	values[8] = _WIDGET_TYPE_DIAL;

	MainWindow::widgets_map_ml_training_info[ui->dial_WaveformSynth_FreqMod_LFOrate] = values;

	// Register for click detection
	MainWindow::get_instance()->register_widget_for_click_detection(ui->dial_WaveformSynth_FreqMod_LFOrate);
	
	ui->comboBox_WaveformSynth_FreqMod_LFOwaveform->blockSignals(true);
	ui->comboBox_WaveformSynth_FreqMod_LFOwaveform->addItems(string_lfo_waveforms);
	ui->comboBox_WaveformSynth_FreqMod_LFOwaveform->setTextAlignment(Qt::AlignCenter);
	ui->comboBox_WaveformSynth_FreqMod_LFOwaveform->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->comboBox_WaveformSynth_FreqMod_LFOwaveform->setFrameColor(_CONTROLS_COLOR_YELLOW);
	ui->comboBox_WaveformSynth_FreqMod_LFOwaveform->setFrameWidth(2);
	ui->comboBox_WaveformSynth_FreqMod_LFOwaveform->blockSignals(false);

	values[2] = _WAVEFORM_SYNTH_FREQ_MOD_LFO_WAVEFORM;
	values[3] = _WAVEFORM_SYNTH_LFO_WAVEFORM_TRIANGLE;
	values[4] = _WAVEFORM_SYNTH_LFO_WAVEFORM_SINE;
	values[5] = _WAVEFORM_SYNTH_LFO_WAVEFORM_TRIANGLE;
	values[6] = _WAVEFORM_SYNTH_LFO_WAVEFORM_SINE;
	values[7] = _ML_TRAINNING_MODE_FIXED_PARAM; // Default.
	values[8] = _WIDGET_TYPE_COMBOBOX;

	MainWindow::widgets_map_ml_training_info[ui->comboBox_WaveformSynth_FreqMod_LFOwaveform] = values;

	// Register for click detection
	MainWindow::get_instance()->register_widget_for_click_detection(ui->comboBox_WaveformSynth_FreqMod_LFOwaveform);

	ui->comboBox_WaveformSynth_FreqMod_LFOmode->blockSignals(true);
	ui->comboBox_WaveformSynth_FreqMod_LFOmode->addItems(string_lfo_modes);
	ui->comboBox_WaveformSynth_FreqMod_LFOmode->setTextAlignment(Qt::AlignCenter);
	ui->comboBox_WaveformSynth_FreqMod_LFOmode->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->comboBox_WaveformSynth_FreqMod_LFOmode->setFrameColor(_CONTROLS_COLOR_RED);
	ui->comboBox_WaveformSynth_FreqMod_LFOmode->setFrameWidth(2);
	ui->comboBox_WaveformSynth_FreqMod_LFOmode->blockSignals(false);

	values[2] = _WAVEFORM_SYNTH_FREQ_MOD_LFO_MODE;
	values[3] = _WAVEFORM_SYNTH_LFO_MODE_DELAYED_2000MS;
	values[4] = _WAVEFORM_SYNTH_LFO_MODE_NO_DELAY;
	values[5] = _WAVEFORM_SYNTH_LFO_MODE_DELAYED_2000MS;
	values[6] = _WAVEFORM_SYNTH_LFO_MODE_NO_DELAY;
	values[7] = _ML_TRAINNING_MODE_FIXED_PARAM; // Default.
	values[8] = _WIDGET_TYPE_COMBOBOX;

	MainWindow::widgets_map_ml_training_info[ui->comboBox_WaveformSynth_FreqMod_LFOmode] = values;

	// Register for click detection
	MainWindow::get_instance()->register_widget_for_click_detection(ui->comboBox_WaveformSynth_FreqMod_LFOmode);

	ui->verticalSlider_WaveformSynth_AmpMod_AdsrA->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->verticalSlider_WaveformSynth_AmpMod_AdsrA->setFrameColor(_CONTROLS_COLOR_PURPLE);
	ui->verticalSlider_WaveformSynth_AmpMod_AdsrA->setProgressColor(_CONTROLS_COLOR_PURPLE);
	ui->verticalSlider_WaveformSynth_AmpMod_AdsrA->setHandleColor(_CONTROLS_COLOR_GRAY);

	values[2] = _WAVEFORM_SYNTH_AMP_MOD_ENV_A;
	values[3] = 100;
	values[4] = 0;
	values[5] = 100;
	values[6] = 0;
	values[7] = _ML_TRAINNING_MODE_FIXED_PARAM; // Default.
	values[8] = _WIDGET_TYPE_SLIDER;

	MainWindow::widgets_map_ml_training_info[ui->verticalSlider_WaveformSynth_AmpMod_AdsrA] = values;

	// Register for click detection
	MainWindow::get_instance()->register_widget_for_click_detection(ui->verticalSlider_WaveformSynth_AmpMod_AdsrA);

	ui->verticalSlider_WaveformSynth_AmpMod_AdsrD->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->verticalSlider_WaveformSynth_AmpMod_AdsrD->setFrameColor(_CONTROLS_COLOR_BLUE);
	ui->verticalSlider_WaveformSynth_AmpMod_AdsrD->setProgressColor(_CONTROLS_COLOR_BLUE);
	ui->verticalSlider_WaveformSynth_AmpMod_AdsrD->setHandleColor(_CONTROLS_COLOR_GRAY);

	values[2] = _WAVEFORM_SYNTH_AMP_MOD_ENV_D;
	values[3] = 100;
	values[4] = 0;
	values[5] = 100;
	values[6] = 0;
	values[7] = _ML_TRAINNING_MODE_FIXED_PARAM; // Default.
	values[8] = _WIDGET_TYPE_SLIDER;

	MainWindow::widgets_map_ml_training_info[ui->verticalSlider_WaveformSynth_AmpMod_AdsrD] = values;

	// Register for click detection
	MainWindow::get_instance()->register_widget_for_click_detection(ui->verticalSlider_WaveformSynth_AmpMod_AdsrD);

	ui->verticalSlider_WaveformSynth_AmpMod_AdsrS->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->verticalSlider_WaveformSynth_AmpMod_AdsrS->setFrameColor(_CONTROLS_COLOR_GREEN);
	ui->verticalSlider_WaveformSynth_AmpMod_AdsrS->setProgressColor(_CONTROLS_COLOR_GREEN);
	ui->verticalSlider_WaveformSynth_AmpMod_AdsrS->setHandleColor(_CONTROLS_COLOR_GRAY);

	values[2] = _WAVEFORM_SYNTH_AMP_MOD_ENV_S;
	values[3] = 100;
	values[4] = 0;
	values[5] = 100;
	values[6] = 0;
	values[7] = _ML_TRAINNING_MODE_FIXED_PARAM; // Default.
	values[8] = _WIDGET_TYPE_SLIDER;

	MainWindow::widgets_map_ml_training_info[ui->verticalSlider_WaveformSynth_AmpMod_AdsrS] = values;

	// Register for click detection
	MainWindow::get_instance()->register_widget_for_click_detection(ui->verticalSlider_WaveformSynth_AmpMod_AdsrS);

	ui->verticalSlider_WaveformSynth_AmpMod_AdsrR->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->verticalSlider_WaveformSynth_AmpMod_AdsrR->setFrameColor(_CONTROLS_COLOR_WHITE);
	ui->verticalSlider_WaveformSynth_AmpMod_AdsrR->setProgressColor(_CONTROLS_COLOR_WHITE);
	ui->verticalSlider_WaveformSynth_AmpMod_AdsrR->setHandleColor(_CONTROLS_COLOR_GRAY);

	values[2] = _WAVEFORM_SYNTH_AMP_MOD_ENV_R;
	values[3] = 100;
	values[4] = 0;
	values[5] = 100;
	values[6] = 0;
	values[7] = _ML_TRAINNING_MODE_FIXED_PARAM; // Default.
	values[8] = _WIDGET_TYPE_SLIDER;

	MainWindow::widgets_map_ml_training_info[ui->verticalSlider_WaveformSynth_AmpMod_AdsrR] = values;

	// Register for click detection
	MainWindow::get_instance()->register_widget_for_click_detection(ui->verticalSlider_WaveformSynth_AmpMod_AdsrR);

	ui->dial_WaveformSynth_AmpModAdsrLevel->setKnobColor(_KNOBS_COLOR);
	ui->dial_WaveformSynth_AmpModAdsrLevel->setCircleColor(_CONTROLS_COLOR_PURPLE);
	ui->dial_WaveformSynth_AmpModAdsrLevel->setValue(0);

	values[2] = _WAVEFORM_SYNTH_AMP_MOD_ENV_LEVEL;
	values[3] = 100;
	values[4] = 0;
	values[5] = 100;
	values[6] = 0;
	values[7] = _ML_TRAINNING_MODE_FIXED_PARAM; // Default.
	values[8] = _WIDGET_TYPE_DIAL;

	MainWindow::widgets_map_ml_training_info[ui->dial_WaveformSynth_AmpModAdsrLevel] = values;

	// Register for click detection
	MainWindow::get_instance()->register_widget_for_click_detection(ui->dial_WaveformSynth_AmpModAdsrLevel);	

	ui->dial_WaveformSynth_AmpModLFOLevel->setKnobColor(_KNOBS_COLOR);
	ui->dial_WaveformSynth_AmpModLFOLevel->setCircleColor(_CONTROLS_COLOR_BLUE);
	ui->dial_WaveformSynth_AmpModLFOLevel->setValue(100);

	values[2] = _WAVEFORM_SYNTH_AMP_MOD_LFO_LEVEL;
	values[3] = 100;
	values[4] = 0;
	values[5] = 100;
	values[6] = 0;
	values[7] = _ML_TRAINNING_MODE_FIXED_PARAM; // Default.
	values[8] = _WIDGET_TYPE_DIAL;

	MainWindow::widgets_map_ml_training_info[ui->dial_WaveformSynth_AmpModLFOLevel] = values;

	// Register for click detection
	MainWindow::get_instance()->register_widget_for_click_detection(ui->dial_WaveformSynth_AmpModLFOLevel);

	ui->dial_WaveformSynth_AmpMod_LFOsymmetry->setKnobColor(_KNOBS_COLOR);
	ui->dial_WaveformSynth_AmpMod_LFOsymmetry->setCircleColor(_CONTROLS_COLOR_GREEN);
	ui->dial_WaveformSynth_AmpMod_LFOsymmetry->setValue(50);

	values[2] = _WAVEFORM_SYNTH_AMP_MOD_LFO_SYMMETRY;
	values[3] = 100;
	values[4] = 0;
	values[5] = 100;
	values[6] = 0;
	values[7] = _ML_TRAINNING_MODE_FIXED_PARAM; // Default.
	values[8] = _WIDGET_TYPE_DIAL;

	MainWindow::widgets_map_ml_training_info[ui->dial_WaveformSynth_AmpMod_LFOsymmetry] = values;

	// Register for click detection
	MainWindow::get_instance()->register_widget_for_click_detection(ui->dial_WaveformSynth_AmpMod_LFOsymmetry);

	ui->dial_WaveformSynth_AmpMod_LFOrate->setKnobColor(_KNOBS_COLOR);
	ui->dial_WaveformSynth_AmpMod_LFOrate->setCircleColor(_CONTROLS_COLOR_WHITE);
	ui->dial_WaveformSynth_AmpMod_LFOrate->setValue(50);

	values[2] = _WAVEFORM_SYNTH_AMP_MOD_LFO_RATE;
	values[3] = 100;
	values[4] = 0;
	values[5] = 100;
	values[6] = 0;
	values[7] = _ML_TRAINNING_MODE_FIXED_PARAM; // Default.
	values[8] = _WIDGET_TYPE_DIAL;

	MainWindow::widgets_map_ml_training_info[ui->dial_WaveformSynth_AmpMod_LFOrate] = values;

	// Register for click detection
	MainWindow::get_instance()->register_widget_for_click_detection(ui->dial_WaveformSynth_AmpMod_LFOrate);

	ui->comboBox_WaveformSynth_AmpMod_LFOwaveform->blockSignals(true);
	ui->comboBox_WaveformSynth_AmpMod_LFOwaveform->addItems(string_lfo_waveforms);
	ui->comboBox_WaveformSynth_AmpMod_LFOwaveform->setTextAlignment(Qt::AlignCenter);
	ui->comboBox_WaveformSynth_AmpMod_LFOwaveform->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->comboBox_WaveformSynth_AmpMod_LFOwaveform->setFrameColor(_CONTROLS_COLOR_YELLOW);
	ui->comboBox_WaveformSynth_AmpMod_LFOwaveform->setFrameWidth(2);
	ui->comboBox_WaveformSynth_AmpMod_LFOwaveform->blockSignals(false);

	values[2] = _WAVEFORM_SYNTH_AMP_MOD_LFO_WAVEFORM;
	values[3] = _WAVEFORM_SYNTH_LFO_WAVEFORM_TRIANGLE;
	values[4] = _WAVEFORM_SYNTH_LFO_WAVEFORM_SINE;
	values[5] = _WAVEFORM_SYNTH_LFO_WAVEFORM_TRIANGLE;
	values[6] = _WAVEFORM_SYNTH_LFO_WAVEFORM_SINE;
	values[7] = _ML_TRAINNING_MODE_FIXED_PARAM; // Default.
	values[8] = _WIDGET_TYPE_COMBOBOX;

	MainWindow::widgets_map_ml_training_info[ui->comboBox_WaveformSynth_AmpMod_LFOwaveform] = values;

	// Register for click detection
	MainWindow::get_instance()->register_widget_for_click_detection(ui->comboBox_WaveformSynth_AmpMod_LFOwaveform);

	ui->comboBox_WaveformSynth_AmpMod_LFOmode->blockSignals(true);
	ui->comboBox_WaveformSynth_AmpMod_LFOmode->addItems(string_lfo_modes);
	ui->comboBox_WaveformSynth_AmpMod_LFOmode->setTextAlignment(Qt::AlignCenter);
	ui->comboBox_WaveformSynth_AmpMod_LFOmode->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->comboBox_WaveformSynth_AmpMod_LFOmode->setFrameColor(_CONTROLS_COLOR_RED);
	ui->comboBox_WaveformSynth_AmpMod_LFOmode->setFrameWidth(2);
	ui->comboBox_WaveformSynth_AmpMod_LFOmode->blockSignals(false);

	values[2] = _WAVEFORM_SYNTH_AMP_MOD_LFO_MODE;
	values[3] = _WAVEFORM_SYNTH_LFO_MODE_DELAYED_2000MS;
	values[4] = _WAVEFORM_SYNTH_LFO_MODE_NO_DELAY;
	values[5] = _WAVEFORM_SYNTH_LFO_MODE_DELAYED_2000MS;
	values[6] = _WAVEFORM_SYNTH_LFO_MODE_NO_DELAY;
	values[7] = _ML_TRAINNING_MODE_FIXED_PARAM; // Default.
	values[8] = _WIDGET_TYPE_COMBOBOX;

	MainWindow::widgets_map_ml_training_info[ui->comboBox_WaveformSynth_AmpMod_LFOmode] = values;

	// Register for click detection
	MainWindow::get_instance()->register_widget_for_click_detection(ui->comboBox_WaveformSynth_AmpMod_LFOmode);

	if (string_filter_bands.isEmpty())
	{
		string_filter_bands.append("Low Pass");
		string_filter_bands.append("High Pass");
		string_filter_bands.append("Band Pass");
		// string_filter_bands.append("Notch");
		string_filter_bands.append("All Pass");
	}

	ui->dial_WaveformSynth_FilterFreq_1->setKnobColor(_KNOBS_COLOR);
	ui->dial_WaveformSynth_FilterFreq_1->setCircleColor(_CONTROLS_COLOR_PURPLE);
	ui->dial_WaveformSynth_FilterFreq_1->setValue(0);

	values[2] = _WAVEFORM_SYNTH_FILTER1_FREQ;
	values[3] = 100;
	values[4] = 0;
	values[5] = 100;
	values[6] = 0;
	values[7] = _ML_TRAINNING_MODE_FIXED_PARAM; // Default.
	values[8] = _WIDGET_TYPE_DIAL;

	MainWindow::widgets_map_ml_training_info[ui->dial_WaveformSynth_FilterFreq_1] = values;

	// Register for click detection
	MainWindow::get_instance()->register_widget_for_click_detection(ui->dial_WaveformSynth_FilterFreq_1);

	ui->dial_WaveformSynth_FilterOctave_1->setKnobColor(_KNOBS_COLOR);
	ui->dial_WaveformSynth_FilterOctave_1->setCircleColor(_CONTROLS_COLOR_BLUE);
	ui->dial_WaveformSynth_FilterOctave_1->setValue(100);

	values[2] = _WAVEFORM_SYNTH_FILTER1_OCT;
	values[3] = 100;
	values[4] = 0;
	values[5] = 100;
	values[6] = 0;
	values[7] = _ML_TRAINNING_MODE_FIXED_PARAM; // Default.
	values[8] = _WIDGET_TYPE_DIAL;

	MainWindow::widgets_map_ml_training_info[ui->dial_WaveformSynth_FilterOctave_1] = values;

	// Register for click detection
	MainWindow::get_instance()->register_widget_for_click_detection(ui->dial_WaveformSynth_FilterOctave_1);

	ui->dial_WaveformSynth_FilterQ_1->setKnobColor(_KNOBS_COLOR);
	ui->dial_WaveformSynth_FilterQ_1->setCircleColor(_CONTROLS_COLOR_GREEN);
	ui->dial_WaveformSynth_FilterQ_1->setValue(50);

	values[2] = _WAVEFORM_SYNTH_FILTER1_Q;
	values[3] = 100;
	values[4] = 0;
	values[5] = 100;
	values[6] = 0;
	values[7] = _ML_TRAINNING_MODE_FIXED_PARAM; // Default.
	values[8] = _WIDGET_TYPE_DIAL;

	MainWindow::widgets_map_ml_training_info[ui->dial_WaveformSynth_FilterQ_1] = values;

	// Register for click detection
	MainWindow::get_instance()->register_widget_for_click_detection(ui->dial_WaveformSynth_FilterQ_1);

	ui->dial_WaveformSynth_FilterKbdTrack_1->setKnobColor(_KNOBS_COLOR);
	ui->dial_WaveformSynth_FilterKbdTrack_1->setCircleColor(_CONTROLS_COLOR_WHITE);
	ui->dial_WaveformSynth_FilterKbdTrack_1->setValue(50);

	values[2] = _WAVEFORM_SYNTH_FILTER1_KBD_TRACK;
	values[3] = 100;
	values[4] = 0;
	values[5] = 100;
	values[6] = 0;
	values[7] = _ML_TRAINNING_MODE_FIXED_PARAM; // Default.
	values[8] = _WIDGET_TYPE_DIAL;

	MainWindow::widgets_map_ml_training_info[ui->dial_WaveformSynth_FilterKbdTrack_1] = values;

	// Register for click detection
	MainWindow::get_instance()->register_widget_for_click_detection(ui->dial_WaveformSynth_FilterKbdTrack_1);

	ui->comboBox_WaveformSynth_FilterBand_1->blockSignals(true);
	ui->comboBox_WaveformSynth_FilterBand_1->clear();
	ui->comboBox_WaveformSynth_FilterBand_1->addItems(string_filter_bands);
	ui->comboBox_WaveformSynth_FilterBand_1->setTextAlignment(Qt::AlignCenter);
	ui->comboBox_WaveformSynth_FilterBand_1->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->comboBox_WaveformSynth_FilterBand_1->setFrameColor(_CONTROLS_COLOR_YELLOW);
	ui->comboBox_WaveformSynth_FilterBand_1->setFrameWidth(2);
	ui->comboBox_WaveformSynth_FilterBand_1->blockSignals(false);

	values[2] = _WAVEFORM_SYNTH_FILTER1_BAND;
	values[3] = _FILTER_BAND_PASS_ALL;
	values[4] = _FILTER_BAND_LPF;
	values[5] = _FILTER_BAND_PASS_ALL;
	values[6] = _FILTER_BAND_LPF;
	values[7] = _ML_TRAINNING_MODE_FIXED_PARAM; // Default.
	values[8] = _WIDGET_TYPE_COMBOBOX;

	MainWindow::widgets_map_ml_training_info[ui->comboBox_WaveformSynth_FilterBand_1] = values;

	// Register for click detection
	MainWindow::get_instance()->register_widget_for_click_detection(ui->comboBox_WaveformSynth_FilterBand_1);

	ui->verticalSlider_WaveformSynth_FreqMod_AdsrA_Filter_1->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrA_Filter_1->setFrameColor(_CONTROLS_COLOR_PURPLE);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrA_Filter_1->setProgressColor(_CONTROLS_COLOR_PURPLE);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrA_Filter_1->setHandleColor(_CONTROLS_COLOR_GRAY);

	values[2] = _WAVEFORM_SYNTH_FILTER1_FREQ_MOD_ENV_A;
	values[3] = 100;
	values[4] = 0;
	values[5] = 100;
	values[6] = 0;
	values[7] = _ML_TRAINNING_MODE_FIXED_PARAM; // Default.
	values[8] = _WIDGET_TYPE_SLIDER;

	MainWindow::widgets_map_ml_training_info[ui->verticalSlider_WaveformSynth_FreqMod_AdsrA_Filter_1] = values;

	// Register for click detection
	MainWindow::get_instance()->register_widget_for_click_detection(ui->verticalSlider_WaveformSynth_FreqMod_AdsrA_Filter_1);

	ui->verticalSlider_WaveformSynth_FreqMod_AdsrD_Filter_1->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrD_Filter_1->setFrameColor(_CONTROLS_COLOR_BLUE);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrD_Filter_1->setProgressColor(_CONTROLS_COLOR_BLUE);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrD_Filter_1->setHandleColor(_CONTROLS_COLOR_GRAY);

	values[2] = _WAVEFORM_SYNTH_FILTER1_FREQ_MOD_ENV_D;
	values[3] = 100;
	values[4] = 0;
	values[5] = 100;
	values[6] = 0;
	values[7] = _ML_TRAINNING_MODE_FIXED_PARAM; // Default.
	values[8] = _WIDGET_TYPE_SLIDER;

	MainWindow::widgets_map_ml_training_info[ui->verticalSlider_WaveformSynth_FreqMod_AdsrD_Filter_1] = values;

	// Register for click detection
	MainWindow::get_instance()->register_widget_for_click_detection(ui->verticalSlider_WaveformSynth_FreqMod_AdsrD_Filter_1);

	ui->verticalSlider_WaveformSynth_FreqMod_AdsrS_Filter_1->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrS_Filter_1->setFrameColor(_CONTROLS_COLOR_GREEN);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrS_Filter_1->setProgressColor(_CONTROLS_COLOR_GREEN);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrS_Filter_1->setHandleColor(_CONTROLS_COLOR_GRAY);

	values[2] = _WAVEFORM_SYNTH_FILTER1_FREQ_MOD_ENV_S;
	values[3] = 100;
	values[4] = 0;
	values[5] = 100;
	values[6] = 0;
	values[7] = _ML_TRAINNING_MODE_FIXED_PARAM; // Default.
	values[8] = _WIDGET_TYPE_SLIDER;

	MainWindow::widgets_map_ml_training_info[ui->verticalSlider_WaveformSynth_FreqMod_AdsrS_Filter_1] = values;

	// Register for click detection
	MainWindow::get_instance()->register_widget_for_click_detection(ui->verticalSlider_WaveformSynth_FreqMod_AdsrS_Filter_1);

	ui->verticalSlider_WaveformSynth_FreqMod_AdsrR_Filter_1->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrR_Filter_1->setFrameColor(_CONTROLS_COLOR_WHITE);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrR_Filter_1->setProgressColor(_CONTROLS_COLOR_WHITE);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrR_Filter_1->setHandleColor(_CONTROLS_COLOR_GRAY);

	values[2] = _WAVEFORM_SYNTH_FILTER1_FREQ_MOD_ENV_R;
	values[3] = 100;
	values[4] = 0;
	values[5] = 100;
	values[6] = 0;
	values[7] = _ML_TRAINNING_MODE_FIXED_PARAM; // Default.
	values[8] = _WIDGET_TYPE_SLIDER;

	MainWindow::widgets_map_ml_training_info[ui->verticalSlider_WaveformSynth_FreqMod_AdsrR_Filter_1] = values;

	// Register for click detection
	MainWindow::get_instance()->register_widget_for_click_detection(ui->verticalSlider_WaveformSynth_FreqMod_AdsrR_Filter_1);

	ui->dial_WaveformSynth_FreqModAdsrLevel_Filter_1->setKnobColor(_KNOBS_COLOR);
	ui->dial_WaveformSynth_FreqModAdsrLevel_Filter_1->setCircleColor(_CONTROLS_COLOR_PURPLE);
	ui->dial_WaveformSynth_FreqModAdsrLevel_Filter_1->setValue(0);

	values[2] = _WAVEFORM_SYNTH_FILTER1_FREQ_MOD_ENV_LEVEL;
	values[3] = 100;
	values[4] = 0;
	values[5] = 100;
	values[6] = 0;
	values[7] = _ML_TRAINNING_MODE_FIXED_PARAM; // Default.
	values[8] = _WIDGET_TYPE_DIAL;

	MainWindow::widgets_map_ml_training_info[ui->dial_WaveformSynth_FreqModAdsrLevel_Filter_1] = values;

	// Register for click detection
	MainWindow::get_instance()->register_widget_for_click_detection(ui->dial_WaveformSynth_FreqModAdsrLevel_Filter_1);

	ui->dial_WaveformSynth_FreqModLFOLevel_Filter_1->setKnobColor(_KNOBS_COLOR);
	ui->dial_WaveformSynth_FreqModLFOLevel_Filter_1->setCircleColor(_CONTROLS_COLOR_BLUE);
	ui->dial_WaveformSynth_FreqModLFOLevel_Filter_1->setValue(100);

	values[2] = _WAVEFORM_SYNTH_FILTER1_FREQ_MOD_LFO_LEVEL;
	values[3] = 100;
	values[4] = 0;
	values[5] = 100;
	values[6] = 0;
	values[7] = _ML_TRAINNING_MODE_FIXED_PARAM; // Default.
	values[8] = _WIDGET_TYPE_DIAL;

	MainWindow::widgets_map_ml_training_info[ui->dial_WaveformSynth_FreqModLFOLevel_Filter_1] = values;

	// Register for click detection
	MainWindow::get_instance()->register_widget_for_click_detection(ui->dial_WaveformSynth_FreqModLFOLevel_Filter_1);

	ui->dial_WaveformSynth_FreqMod_LFOsymmetry_Filter_1->setKnobColor(_KNOBS_COLOR);
	ui->dial_WaveformSynth_FreqMod_LFOsymmetry_Filter_1->setCircleColor(_CONTROLS_COLOR_GREEN);
	ui->dial_WaveformSynth_FreqMod_LFOsymmetry_Filter_1->setValue(50);

	values[2] = _WAVEFORM_SYNTH_FILTER1_FREQ_MOD_LFO_SYMMETRY;
	values[3] = 100;
	values[4] = 0;
	values[5] = 100;
	values[6] = 0;
	values[7] = _ML_TRAINNING_MODE_FIXED_PARAM; // Default.
	values[8] = _WIDGET_TYPE_DIAL;

	MainWindow::widgets_map_ml_training_info[ui->dial_WaveformSynth_FreqMod_LFOsymmetry_Filter_1] = values;

	// Register for click detection
	MainWindow::get_instance()->register_widget_for_click_detection(ui->dial_WaveformSynth_FreqMod_LFOsymmetry_Filter_1);

	ui->dial_WaveformSynth_FreqMod_LFOrate_Filter_1->setKnobColor(_KNOBS_COLOR);
	ui->dial_WaveformSynth_FreqMod_LFOrate_Filter_1->setCircleColor(_CONTROLS_COLOR_WHITE);
	ui->dial_WaveformSynth_FreqMod_LFOrate_Filter_1->setValue(50);

	values[2] = _WAVEFORM_SYNTH_FILTER1_FREQ_MOD_LFO_RATE;
	values[3] = 100;
	values[4] = 0;
	values[5] = 100;
	values[6] = 0;
	values[7] = _ML_TRAINNING_MODE_FIXED_PARAM; // Default.
	values[8] = _WIDGET_TYPE_DIAL;

	MainWindow::widgets_map_ml_training_info[ui->dial_WaveformSynth_FreqMod_LFOrate_Filter_1] = values;

	// Register for click detection
	MainWindow::get_instance()->register_widget_for_click_detection(ui->dial_WaveformSynth_FreqMod_LFOrate_Filter_1);

	ui->comboBox_WaveformSynth_FreqMod_LFOwaveform_Filter_1->blockSignals(true);
	ui->comboBox_WaveformSynth_FreqMod_LFOwaveform_Filter_1->addItems(string_lfo_waveforms);
	ui->comboBox_WaveformSynth_FreqMod_LFOwaveform_Filter_1->setTextAlignment(Qt::AlignCenter);
	ui->comboBox_WaveformSynth_FreqMod_LFOwaveform_Filter_1->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->comboBox_WaveformSynth_FreqMod_LFOwaveform_Filter_1->setFrameColor(_CONTROLS_COLOR_YELLOW);
	ui->comboBox_WaveformSynth_FreqMod_LFOwaveform_Filter_1->setFrameWidth(2);
	ui->comboBox_WaveformSynth_FreqMod_LFOwaveform_Filter_1->blockSignals(false);

	values[2] = _WAVEFORM_SYNTH_FILTER1_FREQ_MOD_LFO_WAVEFORM;
	values[3] = _WAVEFORM_SYNTH_LFO_WAVEFORM_TRIANGLE;
	values[4] = _WAVEFORM_SYNTH_LFO_WAVEFORM_SINE;
	values[5] = _WAVEFORM_SYNTH_LFO_WAVEFORM_TRIANGLE;
	values[6] = _WAVEFORM_SYNTH_LFO_WAVEFORM_SINE;
	values[7] = _ML_TRAINNING_MODE_FIXED_PARAM; // Default.
	values[8] = _WIDGET_TYPE_COMBOBOX;

	MainWindow::widgets_map_ml_training_info[ui->comboBox_WaveformSynth_FreqMod_LFOwaveform_Filter_1] = values;

	// Register for click detection
	MainWindow::get_instance()->register_widget_for_click_detection(ui->comboBox_WaveformSynth_FreqMod_LFOwaveform_Filter_1);

	ui->comboBox_WaveformSynth_FreqMod_LFOmode_Filter_1->blockSignals(true);
	ui->comboBox_WaveformSynth_FreqMod_LFOmode_Filter_1->addItems(string_lfo_modes);
	ui->comboBox_WaveformSynth_FreqMod_LFOmode_Filter_1->setTextAlignment(Qt::AlignCenter);
	ui->comboBox_WaveformSynth_FreqMod_LFOmode_Filter_1->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->comboBox_WaveformSynth_FreqMod_LFOmode_Filter_1->setFrameColor(_CONTROLS_COLOR_RED);
	ui->comboBox_WaveformSynth_FreqMod_LFOmode_Filter_1->setFrameWidth(2);
	ui->comboBox_WaveformSynth_FreqMod_LFOmode_Filter_1->blockSignals(false);

	values[2] = _WAVEFORM_SYNTH_FILTER1_FREQ_MOD_LFO_MODE;
	values[3] = _WAVEFORM_SYNTH_LFO_MODE_DELAYED_2000MS;
	values[4] = _WAVEFORM_SYNTH_LFO_MODE_NO_DELAY;
	values[5] = _WAVEFORM_SYNTH_LFO_MODE_DELAYED_2000MS;
	values[6] = _WAVEFORM_SYNTH_LFO_MODE_NO_DELAY;
	values[7] = _ML_TRAINNING_MODE_FIXED_PARAM; // Default.
	values[8] = _WIDGET_TYPE_COMBOBOX;

	MainWindow::widgets_map_ml_training_info[ui->comboBox_WaveformSynth_FreqMod_LFOmode_Filter_1] = values;

	// Register for click detection
	MainWindow::get_instance()->register_widget_for_click_detection(ui->comboBox_WaveformSynth_FreqMod_LFOmode_Filter_1);
	

	ui->dial_WaveformSynth_FilterFreq_2->setKnobColor(_KNOBS_COLOR);
	ui->dial_WaveformSynth_FilterFreq_2->setCircleColor(_CONTROLS_COLOR_PURPLE);
	ui->dial_WaveformSynth_FilterFreq_2->setValue(0);

	values[2] = _WAVEFORM_SYNTH_FILTER2_FREQ;
	values[3] = 100;
	values[4] = 0;
	values[5] = 100;
	values[6] = 0;
	values[7] = _ML_TRAINNING_MODE_FIXED_PARAM; // Default.
	values[8] = _WIDGET_TYPE_DIAL;

	MainWindow::widgets_map_ml_training_info[ui->dial_WaveformSynth_FilterFreq_2] = values;

	// Register for click detection
	MainWindow::get_instance()->register_widget_for_click_detection(ui->dial_WaveformSynth_FilterFreq_2);

	ui->dial_WaveformSynth_FilterOctave_2->setKnobColor(_KNOBS_COLOR);
	ui->dial_WaveformSynth_FilterOctave_2->setCircleColor(_CONTROLS_COLOR_BLUE);
	ui->dial_WaveformSynth_FilterOctave_2->setValue(100);

	values[2] = _WAVEFORM_SYNTH_FILTER2_OCT;
	values[3] = 100;
	values[4] = 0;
	values[5] = 100;
	values[6] = 0;
	values[7] = _ML_TRAINNING_MODE_FIXED_PARAM; // Default.
	values[8] = _WIDGET_TYPE_DIAL;

	MainWindow::widgets_map_ml_training_info[ui->dial_WaveformSynth_FilterOctave_2] = values;

	// Register for click detection
	MainWindow::get_instance()->register_widget_for_click_detection(ui->dial_WaveformSynth_FilterOctave_2);

	ui->dial_WaveformSynth_FilterQ_2->setKnobColor(_KNOBS_COLOR);
	ui->dial_WaveformSynth_FilterQ_2->setCircleColor(_CONTROLS_COLOR_GREEN);
	ui->dial_WaveformSynth_FilterQ_2->setValue(50);

	values[2] = _WAVEFORM_SYNTH_FILTER2_Q;
	values[3] = 100;
	values[4] = 0;
	values[5] = 100;
	values[6] = 0;
	values[7] = _ML_TRAINNING_MODE_FIXED_PARAM; // Default.
	values[8] = _WIDGET_TYPE_DIAL;

	MainWindow::widgets_map_ml_training_info[ui->dial_WaveformSynth_FilterQ_2] = values;

	// Register for click detection
	MainWindow::get_instance()->register_widget_for_click_detection(ui->dial_WaveformSynth_FilterQ_2);

	ui->dial_WaveformSynth_FilterKbdTrack_2->setKnobColor(_KNOBS_COLOR);
	ui->dial_WaveformSynth_FilterKbdTrack_2->setCircleColor(_CONTROLS_COLOR_WHITE);
	ui->dial_WaveformSynth_FilterKbdTrack_2->setValue(50);

	values[2] = _WAVEFORM_SYNTH_FILTER2_KBD_TRACK;
	values[3] = 100;
	values[4] = 0;
	values[5] = 100;
	values[6] = 0;
	values[7] = _ML_TRAINNING_MODE_FIXED_PARAM; // Default.
	values[8] = _WIDGET_TYPE_DIAL;

	MainWindow::widgets_map_ml_training_info[ui->dial_WaveformSynth_FilterKbdTrack_2] = values;

	// Register for click detection
	MainWindow::get_instance()->register_widget_for_click_detection(ui->dial_WaveformSynth_FilterKbdTrack_2);

	ui->comboBox_WaveformSynth_FilterBand_2->blockSignals(true);
	ui->comboBox_WaveformSynth_FilterBand_2->clear();
	ui->comboBox_WaveformSynth_FilterBand_2->addItems(string_filter_bands);
	ui->comboBox_WaveformSynth_FilterBand_2->setTextAlignment(Qt::AlignCenter);
	ui->comboBox_WaveformSynth_FilterBand_2->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->comboBox_WaveformSynth_FilterBand_2->setFrameColor(_CONTROLS_COLOR_YELLOW);
	ui->comboBox_WaveformSynth_FilterBand_2->setFrameWidth(2);
	ui->comboBox_WaveformSynth_FilterBand_2->blockSignals(false);

	values[2] = _WAVEFORM_SYNTH_FILTER2_BAND;
	values[3] = _FILTER_BAND_PASS_ALL;
	values[4] = _FILTER_BAND_LPF;
	values[5] = _FILTER_BAND_PASS_ALL;
	values[6] = _FILTER_BAND_LPF;
	values[7] = _ML_TRAINNING_MODE_FIXED_PARAM; // Default.
	values[8] = _WIDGET_TYPE_COMBOBOX;

	MainWindow::widgets_map_ml_training_info[ui->comboBox_WaveformSynth_FilterBand_2] = values;

	// Register for click detection
	MainWindow::get_instance()->register_widget_for_click_detection(ui->comboBox_WaveformSynth_FilterBand_2);

	ui->verticalSlider_WaveformSynth_FreqMod_AdsrA_Filter_2->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrA_Filter_2->setFrameColor(_CONTROLS_COLOR_PURPLE);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrA_Filter_2->setProgressColor(_CONTROLS_COLOR_PURPLE);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrA_Filter_2->setHandleColor(_CONTROLS_COLOR_GRAY);

	values[2] = _WAVEFORM_SYNTH_FILTER2_FREQ_MOD_ENV_A;
	values[3] = 100;
	values[4] = 0;
	values[5] = 100;
	values[6] = 0;
	values[7] = _ML_TRAINNING_MODE_FIXED_PARAM; // Default.
	values[8] = _WIDGET_TYPE_SLIDER;

	MainWindow::widgets_map_ml_training_info[ui->verticalSlider_WaveformSynth_FreqMod_AdsrA_Filter_2] = values;

	// Register for click detection
	MainWindow::get_instance()->register_widget_for_click_detection(ui->verticalSlider_WaveformSynth_FreqMod_AdsrA_Filter_2);

	ui->verticalSlider_WaveformSynth_FreqMod_AdsrD_Filter_2->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrD_Filter_2->setFrameColor(_CONTROLS_COLOR_BLUE);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrD_Filter_2->setProgressColor(_CONTROLS_COLOR_BLUE);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrD_Filter_2->setHandleColor(_CONTROLS_COLOR_GRAY);

	values[2] = _WAVEFORM_SYNTH_FILTER2_FREQ_MOD_ENV_D;
	values[3] = 100;
	values[4] = 0;
	values[5] = 100;
	values[6] = 0;
	values[7] = _ML_TRAINNING_MODE_FIXED_PARAM; // Default.
	values[8] = _WIDGET_TYPE_SLIDER;

	MainWindow::widgets_map_ml_training_info[ui->verticalSlider_WaveformSynth_FreqMod_AdsrD_Filter_2] = values;

	// Register for click detection
	MainWindow::get_instance()->register_widget_for_click_detection(ui->verticalSlider_WaveformSynth_FreqMod_AdsrD_Filter_2);

	ui->verticalSlider_WaveformSynth_FreqMod_AdsrS_Filter_2->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrS_Filter_2->setFrameColor(_CONTROLS_COLOR_GREEN);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrS_Filter_2->setProgressColor(_CONTROLS_COLOR_GREEN);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrS_Filter_2->setHandleColor(_CONTROLS_COLOR_GRAY);

	values[2] = _WAVEFORM_SYNTH_FILTER2_FREQ_MOD_ENV_S;
	values[3] = 100;
	values[4] = 0;
	values[5] = 100;
	values[6] = 0;
	values[7] = _ML_TRAINNING_MODE_FIXED_PARAM; // Default.
	values[8] = _WIDGET_TYPE_SLIDER;

	MainWindow::widgets_map_ml_training_info[ui->verticalSlider_WaveformSynth_FreqMod_AdsrS_Filter_2] = values;

	// Register for click detection
	MainWindow::get_instance()->register_widget_for_click_detection(ui->verticalSlider_WaveformSynth_FreqMod_AdsrS_Filter_2);

	ui->verticalSlider_WaveformSynth_FreqMod_AdsrR_Filter_2->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrR_Filter_2->setFrameColor(_CONTROLS_COLOR_WHITE);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrR_Filter_2->setProgressColor(_CONTROLS_COLOR_WHITE);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrR_Filter_2->setHandleColor(_CONTROLS_COLOR_GRAY);

	values[2] = _WAVEFORM_SYNTH_FILTER2_FREQ_MOD_ENV_R;
	values[3] = 100;
	values[4] = 0;
	values[5] = 100;
	values[6] = 0;
	values[7] = _ML_TRAINNING_MODE_FIXED_PARAM; // Default.
	values[8] = _WIDGET_TYPE_SLIDER;

	MainWindow::widgets_map_ml_training_info[ui->verticalSlider_WaveformSynth_FreqMod_AdsrR_Filter_2] = values;

	// Register for click detection
	MainWindow::get_instance()->register_widget_for_click_detection(ui->verticalSlider_WaveformSynth_FreqMod_AdsrR_Filter_2);

	ui->dial_WaveformSynth_FreqModAdsrLevel_Filter_2->setKnobColor(_KNOBS_COLOR);
	ui->dial_WaveformSynth_FreqModAdsrLevel_Filter_2->setCircleColor(_CONTROLS_COLOR_PURPLE);
	ui->dial_WaveformSynth_FreqModAdsrLevel_Filter_2->setValue(0);

	values[2] = _WAVEFORM_SYNTH_FILTER2_FREQ_MOD_ENV_LEVEL;
	values[3] = 100;
	values[4] = 0;
	values[5] = 100;
	values[6] = 0;
	values[7] = _ML_TRAINNING_MODE_FIXED_PARAM; // Default.
	values[8] = _WIDGET_TYPE_DIAL;

	MainWindow::widgets_map_ml_training_info[ui->dial_WaveformSynth_FreqModAdsrLevel_Filter_2] = values;

	// Register for click detection
	MainWindow::get_instance()->register_widget_for_click_detection(ui->dial_WaveformSynth_FreqModAdsrLevel_Filter_2);

	ui->dial_WaveformSynth_FreqModLFOLevel_Filter_2->setKnobColor(_KNOBS_COLOR);
	ui->dial_WaveformSynth_FreqModLFOLevel_Filter_2->setCircleColor(_CONTROLS_COLOR_BLUE);
	ui->dial_WaveformSynth_FreqModLFOLevel_Filter_2->setValue(100);

	values[2] = _WAVEFORM_SYNTH_FILTER2_FREQ_MOD_LFO_LEVEL;
	values[3] = 100;
	values[4] = 0;
	values[5] = 100;
	values[6] = 0;
	values[7] = _ML_TRAINNING_MODE_FIXED_PARAM; // Default.
	values[8] = _WIDGET_TYPE_DIAL;

	MainWindow::widgets_map_ml_training_info[ui->dial_WaveformSynth_FreqModLFOLevel_Filter_2] = values;

	// Register for click detection
	MainWindow::get_instance()->register_widget_for_click_detection(ui->dial_WaveformSynth_FreqModLFOLevel_Filter_2);

	ui->dial_WaveformSynth_FreqMod_LFOsymmetry_Filter_2->setKnobColor(_KNOBS_COLOR);
	ui->dial_WaveformSynth_FreqMod_LFOsymmetry_Filter_2->setCircleColor(_CONTROLS_COLOR_GREEN);
	ui->dial_WaveformSynth_FreqMod_LFOsymmetry_Filter_2->setValue(50);

	values[2] = _WAVEFORM_SYNTH_FILTER2_FREQ_MOD_LFO_SYMMETRY;
	values[3] = 100;
	values[4] = 0;
	values[5] = 100;
	values[6] = 0;
	values[7] = _ML_TRAINNING_MODE_FIXED_PARAM; // Default.
	values[8] = _WIDGET_TYPE_DIAL;

	MainWindow::widgets_map_ml_training_info[ui->dial_WaveformSynth_FreqMod_LFOsymmetry_Filter_2] = values;

	// Register for click detection
	MainWindow::get_instance()->register_widget_for_click_detection(ui->dial_WaveformSynth_FreqMod_LFOsymmetry_Filter_2);

	ui->dial_WaveformSynth_FreqMod_LFOrate_Filter_2->setKnobColor(_KNOBS_COLOR);
	ui->dial_WaveformSynth_FreqMod_LFOrate_Filter_2->setCircleColor(_CONTROLS_COLOR_WHITE);
	ui->dial_WaveformSynth_FreqMod_LFOrate_Filter_2->setValue(50);

	values[2] = _WAVEFORM_SYNTH_FILTER2_FREQ_MOD_LFO_RATE;
	values[3] = 100;
	values[4] = 0;
	values[5] = 100;
	values[6] = 0;
	values[7] = _ML_TRAINNING_MODE_FIXED_PARAM; // Default.
	values[8] = _WIDGET_TYPE_DIAL;

	MainWindow::widgets_map_ml_training_info[ui->dial_WaveformSynth_FreqMod_LFOrate_Filter_2] = values;

	// Register for click detection
	MainWindow::get_instance()->register_widget_for_click_detection(ui->dial_WaveformSynth_FreqMod_LFOrate_Filter_2);

	ui->comboBox_WaveformSynth_FreqMod_LFOwaveform_Filter_2->blockSignals(true);
	ui->comboBox_WaveformSynth_FreqMod_LFOwaveform_Filter_2->addItems(string_lfo_waveforms);
	ui->comboBox_WaveformSynth_FreqMod_LFOwaveform_Filter_2->setTextAlignment(Qt::AlignCenter);
	ui->comboBox_WaveformSynth_FreqMod_LFOwaveform_Filter_2->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->comboBox_WaveformSynth_FreqMod_LFOwaveform_Filter_2->setFrameColor(_CONTROLS_COLOR_YELLOW);
	ui->comboBox_WaveformSynth_FreqMod_LFOwaveform_Filter_2->setFrameWidth(2);
	ui->comboBox_WaveformSynth_FreqMod_LFOwaveform_Filter_2->blockSignals(false);

	values[2] = _WAVEFORM_SYNTH_FILTER2_FREQ_MOD_LFO_WAVEFORM;
	values[3] = _WAVEFORM_SYNTH_LFO_WAVEFORM_TRIANGLE;
	values[4] = _WAVEFORM_SYNTH_LFO_WAVEFORM_SINE;
	values[5] = _WAVEFORM_SYNTH_LFO_WAVEFORM_TRIANGLE;
	values[6] = _WAVEFORM_SYNTH_LFO_WAVEFORM_SINE;
	values[7] = _ML_TRAINNING_MODE_FIXED_PARAM; // Default.
	values[8] = _WIDGET_TYPE_COMBOBOX;

	MainWindow::widgets_map_ml_training_info[ui->comboBox_WaveformSynth_FreqMod_LFOwaveform_Filter_2] = values;

	// Register for click detection
	MainWindow::get_instance()->register_widget_for_click_detection(ui->comboBox_WaveformSynth_FreqMod_LFOwaveform_Filter_2);

	ui->comboBox_WaveformSynth_FreqMod_LFOmode_Filter_2->blockSignals(true);
	ui->comboBox_WaveformSynth_FreqMod_LFOmode_Filter_2->addItems(string_lfo_modes);
	ui->comboBox_WaveformSynth_FreqMod_LFOmode_Filter_2->setTextAlignment(Qt::AlignCenter);
	ui->comboBox_WaveformSynth_FreqMod_LFOmode_Filter_2->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->comboBox_WaveformSynth_FreqMod_LFOmode_Filter_2->setFrameColor(_CONTROLS_COLOR_RED);
	ui->comboBox_WaveformSynth_FreqMod_LFOmode_Filter_2->setFrameWidth(2);
	ui->comboBox_WaveformSynth_FreqMod_LFOmode_Filter_2->blockSignals(false);

	values[2] = _WAVEFORM_SYNTH_FILTER2_FREQ_MOD_LFO_MODE;
	values[3] = _WAVEFORM_SYNTH_LFO_MODE_DELAYED_2000MS;
	values[4] = _WAVEFORM_SYNTH_LFO_MODE_NO_DELAY;
	values[5] = _WAVEFORM_SYNTH_LFO_MODE_DELAYED_2000MS;
	values[6] = _WAVEFORM_SYNTH_LFO_MODE_NO_DELAY;
	values[7] = _ML_TRAINNING_MODE_FIXED_PARAM; // Default.
	values[8] = _WIDGET_TYPE_COMBOBOX;

	MainWindow::widgets_map_ml_training_info[ui->comboBox_WaveformSynth_FreqMod_LFOmode_Filter_2] = values;

	// Register for click detection
	MainWindow::get_instance()->register_widget_for_click_detection(ui->comboBox_WaveformSynth_FreqMod_LFOmode_Filter_2);

	ui->checkBox_WaveformSynth_Filter2FollowFilter1->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->checkBox_WaveformSynth_Filter2FollowFilter1->setFrameColor(_CONTROLS_COLOR_BLACK);
	ui->checkBox_WaveformSynth_Filter2FollowFilter1->setLedStyle(true);
	ui->checkBox_WaveformSynth_Filter2FollowFilter1->setLedOnColor(_CONTROLS_COLOR_GREEN);
	ui->checkBox_WaveformSynth_Filter2FollowFilter1->setLedOffColor(_CONTROLS_COLOR_BLACK);

	values[2] = _WAVEFORM_SYNTH_FILTER_2_TRACK_FILT_1;
	values[3] = 1;
	values[4] = 0;
	values[5] = 1;
	values[6] = 0;
	values[7] = _ML_TRAINNING_MODE_FIXED_PARAM; // Default.
	values[8] = _WIDGET_TYPE_CHECKBOX;

	MainWindow::widgets_map_ml_training_info[ui->checkBox_WaveformSynth_Filter2FollowFilter1] = values;

	// Register for click detection
	MainWindow::get_instance()->register_widget_for_click_detection(ui->checkBox_WaveformSynth_Filter2FollowFilter1);
}

