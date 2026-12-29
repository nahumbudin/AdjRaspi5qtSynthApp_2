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

#include "Defs.h"

void Dialog_WaveformSynthesizer::init_gui_elements()
{
	std::array<int, 9> values;

	values[0] = _WAVEFORM_SYNTH_EVENT;
	values[1] = _HAMMOND_SUB_MODULE_OSC_EVENT;
	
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

	ui->dial_WaveformSynth_SendFilter2->setKnobColor(_KNOBS_COLOR);
	ui->dial_WaveformSynth_SendFilter2->setCircleColor(_CONTROLS_COLOR_PURPLE);
	ui->dial_WaveformSynth_SendFilter2->setValue(80);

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

	ui->comboBox_WaveformSynth_TuneSemitones->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->comboBox_WaveformSynth_TuneSemitones->setFrameColor(_CONTROLS_COLOR_GREEN);
	ui->comboBox_WaveformSynth_TuneSemitones->setFrameWidth(2);
	ui->comboBox_WaveformSynth_TuneSemitones->setCurrentIndex(mod_synth_get_active_osc1_detune_semitones() - mod_synth_get_osc_detune_min_semitones());

	ui->comboBox_WaveformSynth_TuneCents->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->comboBox_WaveformSynth_TuneCents->setFrameColor(_CONTROLS_COLOR_WHITE);
	ui->comboBox_WaveformSynth_TuneCents->setFrameWidth(2);
	ui->comboBox_WaveformSynth_TuneCents->setCurrentIndex(mod_synth_get_active_osc1_detune_cents() - mod_synth_get_osc_detune_min_cents());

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

	ui->verticalSlider_WaveformSynth_Harmony_Level_2->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->verticalSlider_WaveformSynth_Harmony_Level_2->setFrameColor(_CONTROLS_COLOR_BLUE);
	ui->verticalSlider_WaveformSynth_Harmony_Level_2->setProgressColor(_CONTROLS_COLOR_BLUE);
	ui->verticalSlider_WaveformSynth_Harmony_Level_2->setHandleColor(_CONTROLS_COLOR_GRAY);

	ui->verticalSlider_WaveformSynth_Harmony_Level_3->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->verticalSlider_WaveformSynth_Harmony_Level_3->setFrameColor(_CONTROLS_COLOR_GREEN);
	ui->verticalSlider_WaveformSynth_Harmony_Level_3->setProgressColor(_CONTROLS_COLOR_GREEN);
	ui->verticalSlider_WaveformSynth_Harmony_Level_3->setHandleColor(_CONTROLS_COLOR_GRAY);

	ui->verticalSlider_WaveformSynth_Harmony_Level_4->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->verticalSlider_WaveformSynth_Harmony_Level_4->setFrameColor(_CONTROLS_COLOR_WHITE);
	ui->verticalSlider_WaveformSynth_Harmony_Level_4->setProgressColor(_CONTROLS_COLOR_WHITE);
	ui->verticalSlider_WaveformSynth_Harmony_Level_4->setHandleColor(_CONTROLS_COLOR_GRAY);

	ui->verticalSlider_WaveformSynth_Harmony_Level_5->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->verticalSlider_WaveformSynth_Harmony_Level_5->setFrameColor(_CONTROLS_COLOR_YELLOW);
	ui->verticalSlider_WaveformSynth_Harmony_Level_5->setProgressColor(_CONTROLS_COLOR_YELLOW);
	ui->verticalSlider_WaveformSynth_Harmony_Level_5->setHandleColor(_CONTROLS_COLOR_GRAY);

	ui->verticalSlider_WaveformSynth_Harmony_Level_6->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->verticalSlider_WaveformSynth_Harmony_Level_6->setFrameColor(_CONTROLS_COLOR_PURPLE);
	ui->verticalSlider_WaveformSynth_Harmony_Level_6->setProgressColor(_CONTROLS_COLOR_PURPLE);
	ui->verticalSlider_WaveformSynth_Harmony_Level_6->setHandleColor(_CONTROLS_COLOR_GRAY);

	ui->verticalSlider_WaveformSynth_Harmony_Level_7->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->verticalSlider_WaveformSynth_Harmony_Level_7->setFrameColor(_CONTROLS_COLOR_BLUE);
	ui->verticalSlider_WaveformSynth_Harmony_Level_7->setProgressColor(_CONTROLS_COLOR_BLUE);
	ui->verticalSlider_WaveformSynth_Harmony_Level_7->setHandleColor(_CONTROLS_COLOR_GRAY);

	ui->verticalSlider_WaveformSynth_Harmony_Level_8->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->verticalSlider_WaveformSynth_Harmony_Level_8->setFrameColor(_CONTROLS_COLOR_GREEN);
	ui->verticalSlider_WaveformSynth_Harmony_Level_8->setProgressColor(_CONTROLS_COLOR_GREEN);
	ui->verticalSlider_WaveformSynth_Harmony_Level_8->setHandleColor(_CONTROLS_COLOR_GRAY);

	ui->verticalSlider_WaveformSynth_Harmonies_DistortionLevel->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->verticalSlider_WaveformSynth_Harmonies_DistortionLevel->setFrameColor(_CONTROLS_COLOR_WHITE);
	ui->verticalSlider_WaveformSynth_Harmonies_DistortionLevel->setProgressColor(_CONTROLS_COLOR_WHITE);
	ui->verticalSlider_WaveformSynth_Harmonies_DistortionLevel->setHandleColor(_CONTROLS_COLOR_GRAY);

	ui->verticalSlider_WaveformSynth_Harmonies_DetuneLevel->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->verticalSlider_WaveformSynth_Harmonies_DetuneLevel->setFrameColor(_CONTROLS_COLOR_YELLOW);
	ui->verticalSlider_WaveformSynth_Harmonies_DetuneLevel->setProgressColor(_CONTROLS_COLOR_YELLOW);
	ui->verticalSlider_WaveformSynth_Harmonies_DetuneLevel->setHandleColor(_CONTROLS_COLOR_GRAY);

	ui->verticalSlider_WaveformSynth_FreqMod_AdsrA->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrA->setFrameColor(_CONTROLS_COLOR_PURPLE);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrA->setProgressColor(_CONTROLS_COLOR_PURPLE);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrA->setHandleColor(_CONTROLS_COLOR_GRAY);

	ui->verticalSlider_WaveformSynth_FreqMod_AdsrD->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrD->setFrameColor(_CONTROLS_COLOR_BLUE);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrD->setProgressColor(_CONTROLS_COLOR_BLUE);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrD->setHandleColor(_CONTROLS_COLOR_GRAY);

	ui->verticalSlider_WaveformSynth_FreqMod_AdsrS->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrS->setFrameColor(_CONTROLS_COLOR_GREEN);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrS->setProgressColor(_CONTROLS_COLOR_GREEN);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrS->setHandleColor(_CONTROLS_COLOR_GRAY);

	ui->verticalSlider_WaveformSynth_FreqMod_AdsrR->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrR->setFrameColor(_CONTROLS_COLOR_WHITE);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrR->setProgressColor(_CONTROLS_COLOR_WHITE);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrR->setHandleColor(_CONTROLS_COLOR_GRAY);

	ui->dial_WaveformSynth_FreqModAdsrLevel->setKnobColor(_KNOBS_COLOR);
	ui->dial_WaveformSynth_FreqModAdsrLevel->setCircleColor(_CONTROLS_COLOR_PURPLE);
	ui->dial_WaveformSynth_FreqModAdsrLevel->setValue(0);

	ui->dial_WaveformSynth_FreqModLFOLevel->setKnobColor(_KNOBS_COLOR);
	ui->dial_WaveformSynth_FreqModLFOLevel->setCircleColor(_CONTROLS_COLOR_BLUE);
	ui->dial_WaveformSynth_FreqModLFOLevel->setValue(100);

	ui->dial_WaveformSynth_FreqMod_LFOsymmetry->setKnobColor(_KNOBS_COLOR);
	ui->dial_WaveformSynth_FreqMod_LFOsymmetry->setCircleColor(_CONTROLS_COLOR_GREEN);
	ui->dial_WaveformSynth_FreqMod_LFOsymmetry->setValue(50);

	ui->dial_WaveformSynth_FreqMod_LFOrate->setKnobColor(_KNOBS_COLOR);
	ui->dial_WaveformSynth_FreqMod_LFOrate->setCircleColor(_CONTROLS_COLOR_WHITE);
	ui->dial_WaveformSynth_FreqMod_LFOrate->setValue(50);
	
	ui->comboBox_WaveformSynth_FreqMod_LFOwaveform->blockSignals(true);
	ui->comboBox_WaveformSynth_FreqMod_LFOwaveform->addItems(string_lfo_waveforms);
	ui->comboBox_WaveformSynth_FreqMod_LFOwaveform->setTextAlignment(Qt::AlignCenter);
	ui->comboBox_WaveformSynth_FreqMod_LFOwaveform->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->comboBox_WaveformSynth_FreqMod_LFOwaveform->setFrameColor(_CONTROLS_COLOR_YELLOW);
	ui->comboBox_WaveformSynth_FreqMod_LFOwaveform->setFrameWidth(2);
	ui->comboBox_WaveformSynth_FreqMod_LFOwaveform->blockSignals(false);

	ui->comboBox_WaveformSynth_FreqMod_LFOmode->blockSignals(true);
	ui->comboBox_WaveformSynth_FreqMod_LFOmode->addItems(string_lfo_modes);
	ui->comboBox_WaveformSynth_FreqMod_LFOmode->setTextAlignment(Qt::AlignCenter);
	ui->comboBox_WaveformSynth_FreqMod_LFOmode->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->comboBox_WaveformSynth_FreqMod_LFOmode->setFrameColor(_CONTROLS_COLOR_RED);
	ui->comboBox_WaveformSynth_FreqMod_LFOmode->setFrameWidth(2);
	ui->comboBox_WaveformSynth_FreqMod_LFOmode->blockSignals(false);

	ui->verticalSlider_WaveformSynth_AmpMod_AdsrA->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->verticalSlider_WaveformSynth_AmpMod_AdsrA->setFrameColor(_CONTROLS_COLOR_PURPLE);
	ui->verticalSlider_WaveformSynth_AmpMod_AdsrA->setProgressColor(_CONTROLS_COLOR_PURPLE);
	ui->verticalSlider_WaveformSynth_AmpMod_AdsrA->setHandleColor(_CONTROLS_COLOR_GRAY);

	ui->verticalSlider_WaveformSynth_AmpMod_AdsrD->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->verticalSlider_WaveformSynth_AmpMod_AdsrD->setFrameColor(_CONTROLS_COLOR_BLUE);
	ui->verticalSlider_WaveformSynth_AmpMod_AdsrD->setProgressColor(_CONTROLS_COLOR_BLUE);
	ui->verticalSlider_WaveformSynth_AmpMod_AdsrD->setHandleColor(_CONTROLS_COLOR_GRAY);

	ui->verticalSlider_WaveformSynth_AmpMod_AdsrS->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->verticalSlider_WaveformSynth_AmpMod_AdsrS->setFrameColor(_CONTROLS_COLOR_GREEN);
	ui->verticalSlider_WaveformSynth_AmpMod_AdsrS->setProgressColor(_CONTROLS_COLOR_GREEN);
	ui->verticalSlider_WaveformSynth_AmpMod_AdsrS->setHandleColor(_CONTROLS_COLOR_GRAY);

	ui->verticalSlider_WaveformSynth_AmpMod_AdsrR->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->verticalSlider_WaveformSynth_AmpMod_AdsrR->setFrameColor(_CONTROLS_COLOR_WHITE);
	ui->verticalSlider_WaveformSynth_AmpMod_AdsrR->setProgressColor(_CONTROLS_COLOR_WHITE);
	ui->verticalSlider_WaveformSynth_AmpMod_AdsrR->setHandleColor(_CONTROLS_COLOR_GRAY);

	ui->dial_WaveformSynth_AmpModAdsrLevel->setKnobColor(_KNOBS_COLOR);
	ui->dial_WaveformSynth_AmpModAdsrLevel->setCircleColor(_CONTROLS_COLOR_PURPLE);
	ui->dial_WaveformSynth_AmpModAdsrLevel->setValue(0);

	ui->dial_WaveformSynth_AmpModLFOLevel->setKnobColor(_KNOBS_COLOR);
	ui->dial_WaveformSynth_AmpModLFOLevel->setCircleColor(_CONTROLS_COLOR_BLUE);
	ui->dial_WaveformSynth_AmpModLFOLevel->setValue(100);

	ui->dial_WaveformSynth_AmpMod_LFOsymmetry->setKnobColor(_KNOBS_COLOR);
	ui->dial_WaveformSynth_AmpMod_LFOsymmetry->setCircleColor(_CONTROLS_COLOR_GREEN);
	ui->dial_WaveformSynth_AmpMod_LFOsymmetry->setValue(50);

	ui->dial_WaveformSynth_AmpMod_LFOrate->setKnobColor(_KNOBS_COLOR);
	ui->dial_WaveformSynth_AmpMod_LFOrate->setCircleColor(_CONTROLS_COLOR_WHITE);
	ui->dial_WaveformSynth_AmpMod_LFOrate->setValue(50);

	ui->comboBox_WaveformSynth_AmpMod_LFOwaveform->blockSignals(true);
	ui->comboBox_WaveformSynth_AmpMod_LFOwaveform->addItems(string_lfo_waveforms);
	ui->comboBox_WaveformSynth_AmpMod_LFOwaveform->setTextAlignment(Qt::AlignCenter);
	ui->comboBox_WaveformSynth_AmpMod_LFOwaveform->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->comboBox_WaveformSynth_AmpMod_LFOwaveform->setFrameColor(_CONTROLS_COLOR_YELLOW);
	ui->comboBox_WaveformSynth_AmpMod_LFOwaveform->setFrameWidth(2);
	ui->comboBox_WaveformSynth_AmpMod_LFOwaveform->blockSignals(false);

	ui->comboBox_WaveformSynth_AmpMod_LFOmode->blockSignals(true);
	ui->comboBox_WaveformSynth_AmpMod_LFOmode->addItems(string_lfo_modes);
	ui->comboBox_WaveformSynth_AmpMod_LFOmode->setTextAlignment(Qt::AlignCenter);
	ui->comboBox_WaveformSynth_AmpMod_LFOmode->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->comboBox_WaveformSynth_AmpMod_LFOmode->setFrameColor(_CONTROLS_COLOR_RED);
	ui->comboBox_WaveformSynth_AmpMod_LFOmode->setFrameWidth(2);
	ui->comboBox_WaveformSynth_AmpMod_LFOmode->blockSignals(false);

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

	ui->dial_WaveformSynth_FilterOctave_1->setKnobColor(_KNOBS_COLOR);
	ui->dial_WaveformSynth_FilterOctave_1->setCircleColor(_CONTROLS_COLOR_BLUE);
	ui->dial_WaveformSynth_FilterOctave_1->setValue(100);

	ui->dial_WaveformSynth_FilterQ_1->setKnobColor(_KNOBS_COLOR);
	ui->dial_WaveformSynth_FilterQ_1->setCircleColor(_CONTROLS_COLOR_GREEN);
	ui->dial_WaveformSynth_FilterQ_1->setValue(50);

	ui->dial_WaveformSynth_FilterKbdTrack_1->setKnobColor(_KNOBS_COLOR);
	ui->dial_WaveformSynth_FilterKbdTrack_1->setCircleColor(_CONTROLS_COLOR_WHITE);
	ui->dial_WaveformSynth_FilterKbdTrack_1->setValue(50);

	ui->comboBox_WaveformSynth_FilterBand_1->blockSignals(true);
	ui->comboBox_WaveformSynth_FilterBand_1->clear();
	ui->comboBox_WaveformSynth_FilterBand_1->addItems(string_filter_bands);
	ui->comboBox_WaveformSynth_FilterBand_1->setTextAlignment(Qt::AlignCenter);
	ui->comboBox_WaveformSynth_FilterBand_1->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->comboBox_WaveformSynth_FilterBand_1->setFrameColor(_CONTROLS_COLOR_YELLOW);
	ui->comboBox_WaveformSynth_FilterBand_1->setFrameWidth(2);
	ui->comboBox_WaveformSynth_FilterBand_1->blockSignals(false);

	ui->verticalSlider_WaveformSynth_FreqMod_AdsrA_Filter_1->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrA_Filter_1->setFrameColor(_CONTROLS_COLOR_PURPLE);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrA_Filter_1->setProgressColor(_CONTROLS_COLOR_PURPLE);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrA_Filter_1->setHandleColor(_CONTROLS_COLOR_GRAY);

	ui->verticalSlider_WaveformSynth_FreqMod_AdsrD_Filter_1->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrD_Filter_1->setFrameColor(_CONTROLS_COLOR_BLUE);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrD_Filter_1->setProgressColor(_CONTROLS_COLOR_BLUE);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrD_Filter_1->setHandleColor(_CONTROLS_COLOR_GRAY);

	ui->verticalSlider_WaveformSynth_FreqMod_AdsrS_Filter_1->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrS_Filter_1->setFrameColor(_CONTROLS_COLOR_GREEN);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrS_Filter_1->setProgressColor(_CONTROLS_COLOR_GREEN);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrS_Filter_1->setHandleColor(_CONTROLS_COLOR_GRAY);

	ui->verticalSlider_WaveformSynth_FreqMod_AdsrR_Filter_1->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrR_Filter_1->setFrameColor(_CONTROLS_COLOR_WHITE);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrR_Filter_1->setProgressColor(_CONTROLS_COLOR_WHITE);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrR_Filter_1->setHandleColor(_CONTROLS_COLOR_GRAY);

	ui->dial_WaveformSynth_FreqModAdsrLevel_Filter_1->setKnobColor(_KNOBS_COLOR);
	ui->dial_WaveformSynth_FreqModAdsrLevel_Filter_1->setCircleColor(_CONTROLS_COLOR_PURPLE);
	ui->dial_WaveformSynth_FreqModAdsrLevel_Filter_1->setValue(0);

	ui->dial_WaveformSynth_FreqModLFOLevel_Filter_1->setKnobColor(_KNOBS_COLOR);
	ui->dial_WaveformSynth_FreqModLFOLevel_Filter_1->setCircleColor(_CONTROLS_COLOR_BLUE);
	ui->dial_WaveformSynth_FreqModLFOLevel_Filter_1->setValue(100);

	ui->dial_WaveformSynth_FreqMod_LFOsymmetry_Filter_1->setKnobColor(_KNOBS_COLOR);
	ui->dial_WaveformSynth_FreqMod_LFOsymmetry_Filter_1->setCircleColor(_CONTROLS_COLOR_GREEN);
	ui->dial_WaveformSynth_FreqMod_LFOsymmetry_Filter_1->setValue(50);

	ui->dial_WaveformSynth_FreqMod_LFOrate_Filter_1->setKnobColor(_KNOBS_COLOR);
	ui->dial_WaveformSynth_FreqMod_LFOrate_Filter_1->setCircleColor(_CONTROLS_COLOR_WHITE);
	ui->dial_WaveformSynth_FreqMod_LFOrate_Filter_1->setValue(50);

	ui->comboBox_WaveformSynth_FreqMod_LFOwaveform_Filter_1->blockSignals(true);
	ui->comboBox_WaveformSynth_FreqMod_LFOwaveform_Filter_1->addItems(string_lfo_waveforms);
	ui->comboBox_WaveformSynth_FreqMod_LFOwaveform_Filter_1->setTextAlignment(Qt::AlignCenter);
	ui->comboBox_WaveformSynth_FreqMod_LFOwaveform_Filter_1->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->comboBox_WaveformSynth_FreqMod_LFOwaveform_Filter_1->setFrameColor(_CONTROLS_COLOR_YELLOW);
	ui->comboBox_WaveformSynth_FreqMod_LFOwaveform_Filter_1->setFrameWidth(2);
	ui->comboBox_WaveformSynth_FreqMod_LFOwaveform_Filter_1->blockSignals(false);

	ui->comboBox_WaveformSynth_FreqMod_LFOmode_Filter_1->blockSignals(true);
	ui->comboBox_WaveformSynth_FreqMod_LFOmode_Filter_1->addItems(string_lfo_modes);
	ui->comboBox_WaveformSynth_FreqMod_LFOmode_Filter_1->setTextAlignment(Qt::AlignCenter);
	ui->comboBox_WaveformSynth_FreqMod_LFOmode_Filter_1->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->comboBox_WaveformSynth_FreqMod_LFOmode_Filter_1->setFrameColor(_CONTROLS_COLOR_RED);
	ui->comboBox_WaveformSynth_FreqMod_LFOmode_Filter_1->setFrameWidth(2);
	ui->comboBox_WaveformSynth_FreqMod_LFOmode_Filter_1->blockSignals(false);

	ui->dial_WaveformSynth_FilterFreq_2->setKnobColor(_KNOBS_COLOR);
	ui->dial_WaveformSynth_FilterFreq_2->setCircleColor(_CONTROLS_COLOR_PURPLE);
	ui->dial_WaveformSynth_FilterFreq_2->setValue(0);

	ui->dial_WaveformSynth_FilterOctave_2->setKnobColor(_KNOBS_COLOR);
	ui->dial_WaveformSynth_FilterOctave_2->setCircleColor(_CONTROLS_COLOR_BLUE);
	ui->dial_WaveformSynth_FilterOctave_2->setValue(100);

	ui->dial_WaveformSynth_FilterQ_2->setKnobColor(_KNOBS_COLOR);
	ui->dial_WaveformSynth_FilterQ_2->setCircleColor(_CONTROLS_COLOR_GREEN);
	ui->dial_WaveformSynth_FilterQ_2->setValue(50);

	ui->dial_WaveformSynth_FilterKbdTrack_2->setKnobColor(_KNOBS_COLOR);
	ui->dial_WaveformSynth_FilterKbdTrack_2->setCircleColor(_CONTROLS_COLOR_WHITE);
	ui->dial_WaveformSynth_FilterKbdTrack_2->setValue(50);

	ui->comboBox_WaveformSynth_FilterBand_2->blockSignals(true);
	ui->comboBox_WaveformSynth_FilterBand_2->clear();
	ui->comboBox_WaveformSynth_FilterBand_2->addItems(string_filter_bands);
	ui->comboBox_WaveformSynth_FilterBand_2->setTextAlignment(Qt::AlignCenter);
	ui->comboBox_WaveformSynth_FilterBand_2->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->comboBox_WaveformSynth_FilterBand_2->setFrameColor(_CONTROLS_COLOR_YELLOW);
	ui->comboBox_WaveformSynth_FilterBand_2->setFrameWidth(2);
	ui->comboBox_WaveformSynth_FilterBand_2->blockSignals(false);

	ui->verticalSlider_WaveformSynth_FreqMod_AdsrA_Filter_2->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrA_Filter_2->setFrameColor(_CONTROLS_COLOR_PURPLE);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrA_Filter_2->setProgressColor(_CONTROLS_COLOR_PURPLE);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrA_Filter_2->setHandleColor(_CONTROLS_COLOR_GRAY);

	ui->verticalSlider_WaveformSynth_FreqMod_AdsrD_Filter_2->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrD_Filter_2->setFrameColor(_CONTROLS_COLOR_BLUE);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrD_Filter_2->setProgressColor(_CONTROLS_COLOR_BLUE);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrD_Filter_2->setHandleColor(_CONTROLS_COLOR_GRAY);

	ui->verticalSlider_WaveformSynth_FreqMod_AdsrS_Filter_2->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrS_Filter_2->setFrameColor(_CONTROLS_COLOR_GREEN);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrS_Filter_2->setProgressColor(_CONTROLS_COLOR_GREEN);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrS_Filter_2->setHandleColor(_CONTROLS_COLOR_GRAY);

	ui->verticalSlider_WaveformSynth_FreqMod_AdsrR_Filter_2->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrR_Filter_2->setFrameColor(_CONTROLS_COLOR_WHITE);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrR_Filter_2->setProgressColor(_CONTROLS_COLOR_WHITE);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrR_Filter_2->setHandleColor(_CONTROLS_COLOR_GRAY);

	ui->dial_WaveformSynth_FreqModAdsrLevel_Filter_2->setKnobColor(_KNOBS_COLOR);
	ui->dial_WaveformSynth_FreqModAdsrLevel_Filter_2->setCircleColor(_CONTROLS_COLOR_PURPLE);
	ui->dial_WaveformSynth_FreqModAdsrLevel_Filter_2->setValue(0);

	ui->dial_WaveformSynth_FreqModLFOLevel_Filter_2->setKnobColor(_KNOBS_COLOR);
	ui->dial_WaveformSynth_FreqModLFOLevel_Filter_2->setCircleColor(_CONTROLS_COLOR_BLUE);
	ui->dial_WaveformSynth_FreqModLFOLevel_Filter_2->setValue(100);

	ui->dial_WaveformSynth_FreqMod_LFOsymmetry_Filter_2->setKnobColor(_KNOBS_COLOR);
	ui->dial_WaveformSynth_FreqMod_LFOsymmetry_Filter_2->setCircleColor(_CONTROLS_COLOR_GREEN);
	ui->dial_WaveformSynth_FreqMod_LFOsymmetry_Filter_2->setValue(50);

	ui->dial_WaveformSynth_FreqMod_LFOrate_Filter_2->setKnobColor(_KNOBS_COLOR);
	ui->dial_WaveformSynth_FreqMod_LFOrate_Filter_2->setCircleColor(_CONTROLS_COLOR_WHITE);
	ui->dial_WaveformSynth_FreqMod_LFOrate_Filter_2->setValue(50);

	ui->comboBox_WaveformSynth_FreqMod_LFOwaveform_Filter_2->blockSignals(true);
	ui->comboBox_WaveformSynth_FreqMod_LFOwaveform_Filter_2->addItems(string_lfo_waveforms);
	ui->comboBox_WaveformSynth_FreqMod_LFOwaveform_Filter_2->setTextAlignment(Qt::AlignCenter);
	ui->comboBox_WaveformSynth_FreqMod_LFOwaveform_Filter_2->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->comboBox_WaveformSynth_FreqMod_LFOwaveform_Filter_2->setFrameColor(_CONTROLS_COLOR_YELLOW);
	ui->comboBox_WaveformSynth_FreqMod_LFOwaveform_Filter_2->setFrameWidth(2);
	ui->comboBox_WaveformSynth_FreqMod_LFOwaveform_Filter_2->blockSignals(false);

	ui->comboBox_WaveformSynth_FreqMod_LFOmode_Filter_2->blockSignals(true);
	ui->comboBox_WaveformSynth_FreqMod_LFOmode_Filter_2->addItems(string_lfo_modes);
	ui->comboBox_WaveformSynth_FreqMod_LFOmode_Filter_2->setTextAlignment(Qt::AlignCenter);
	ui->comboBox_WaveformSynth_FreqMod_LFOmode_Filter_2->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->comboBox_WaveformSynth_FreqMod_LFOmode_Filter_2->setFrameColor(_CONTROLS_COLOR_RED);
	ui->comboBox_WaveformSynth_FreqMod_LFOmode_Filter_2->setFrameWidth(2);
	ui->comboBox_WaveformSynth_FreqMod_LFOmode_Filter_2->blockSignals(false);

	ui->checkBox_WaveformSynth_Filter2FollowFilter1->setBackgroundColor(_CONTROLS_COLOR_DARK_GRAY);
	ui->checkBox_WaveformSynth_Filter2FollowFilter1->setFrameColor(_CONTROLS_COLOR_BLACK);
	ui->checkBox_WaveformSynth_Filter2FollowFilter1->setLedStyle(true);
	ui->checkBox_WaveformSynth_Filter2FollowFilter1->setLedOnColor(_CONTROLS_COLOR_GREEN);
	ui->checkBox_WaveformSynth_Filter2FollowFilter1->setLedOffColor(_CONTROLS_COLOR_BLACK);
}

