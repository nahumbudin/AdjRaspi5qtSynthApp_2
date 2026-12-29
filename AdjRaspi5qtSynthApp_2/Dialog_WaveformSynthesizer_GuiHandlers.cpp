/**
 * @file		Dialog_WaveformSynthesizer_GuiHandlers.cpp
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

void Dialog_WaveformSynthesizer::on_panic_clicked()
{
	mod_synth_adj_synt_panic_action();
	mod_synth_panic_action();
}

void Dialog_WaveformSynthesizer::on_detune_octave_combobox_changed(int val)
{
	ui->comboBox_WaveformSynth_TuneOctave->blockSignals(true);
	ui->comboBox_WaveformSynth_TuneOctave->setCurrentIndex(val);
	ui->comboBox_WaveformSynth_TuneOctave->blockSignals(false);

	tune_octave = val;
	mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_DETUNE_OCTAVE, val);

	/* Set focus back on the Dialog */
	this->setFocus(Qt::ActiveWindowFocusReason);
}

void Dialog_WaveformSynthesizer::on_detune_semitones_combobox_changed(int val)
{
	ui->comboBox_WaveformSynth_TuneSemitones->blockSignals(true);
	ui->comboBox_WaveformSynth_TuneSemitones->setCurrentIndex(val);
	ui->comboBox_WaveformSynth_TuneSemitones->blockSignals(false);

	tune_semitones = val;
	mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_DETUNE_SEMITONES, val);

	/* Set focus back on the Dialog */
	this->setFocus(Qt::ActiveWindowFocusReason);
}

void Dialog_WaveformSynthesizer::on_detune_cents_combobox_changed(int val)
{
	ui->comboBox_WaveformSynth_TuneCents->blockSignals(true);
	ui->comboBox_WaveformSynth_TuneCents->setCurrentIndex(val);
	ui->comboBox_WaveformSynth_TuneCents->blockSignals(false);

	tune_cents = val;
	mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_DETUNE_CENTS, val);

	/* Set focus back on the Dialog */
	this->setFocus(Qt::ActiveWindowFocusReason);
}

void Dialog_WaveformSynthesizer::on_send_filter_1_dial_changed(int val)
{
	ui->dial_WaveformSynth_SendFilter1->blockSignals(true);
	ui->dial_WaveformSynth_SendFilter1->setValue(val);
	ui->dial_WaveformSynth_SendFilter1->blockSignals(false);

	ui->spinBox_WaveformSynth_SendFilter1->blockSignals(true);
	ui->spinBox_WaveformSynth_SendFilter1->setValue(val);
	ui->spinBox_WaveformSynth_SendFilter1->blockSignals(false);

	send_filter_1_level = val;
	mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_FILTER_SEND_1, val);

	/* Set focus back on the Dialog */
	this->setFocus(Qt::ActiveWindowFocusReason);
}

void Dialog_WaveformSynthesizer::on_send_filter_2_dial_changed(int val)
{
	ui->dial_WaveformSynth_SendFilter2->blockSignals(true);
	ui->dial_WaveformSynth_SendFilter2->setValue(val);
	ui->dial_WaveformSynth_SendFilter2->blockSignals(false);

	ui->spinBox_WaveformSynth_SendFilter2->blockSignals(true);
	ui->spinBox_WaveformSynth_SendFilter2->setValue(val);
	ui->spinBox_WaveformSynth_SendFilter2->blockSignals(false);

	send_filter_2_level = val;
	mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_FILTER_SEND_2, val);

	/* Set focus back on the Dialog */
	this->setFocus(Qt::ActiveWindowFocusReason);
}

void Dialog_WaveformSynthesizer::on_send_filter_1_spinbox_changed(int val)
{
	on_send_filter_1_dial_changed(val);
}

void Dialog_WaveformSynthesizer::on_send_filter_2_spinbox_changed(int val)
{
	on_send_filter_2_dial_changed(val);
}

void Dialog_WaveformSynthesizer::on_harmony1_level_slider_changed(int val)
{
	if ((val < _OSC1_UNISON_LEVEL_MIN) || (val > _OSC1_UNISON_LEVEL_MAX))
	{
		return;
	}

	ui->verticalSlider_WaveformSynth_Harmony_Level_1->blockSignals(true);
	ui->verticalSlider_WaveformSynth_Harmony_Level_1->setValue(val);
	ui->verticalSlider_WaveformSynth_Harmony_Level_1->blockSignals(false);

	ui->spinBox_WaveformSynth_Harmony_Level_1->blockSignals(true);
	ui->spinBox_WaveformSynth_Harmony_Level_1->setValue(val);
	ui->spinBox_WaveformSynth_Harmony_Level_1->blockSignals(false);

	harmonies_levels[0] = val;

	mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_HARMONY_LEVEL_1, val);

	update_waveform_plot_flag = true;

	/* Set focus back on the Dialog */
	this->setFocus(Qt::ActiveWindowFocusReason);
}

void Dialog_WaveformSynthesizer::on_harmony2_level_slider_changed(int val)
{
	if ((val < _OSC1_UNISON_LEVEL_MIN) || (val > _OSC1_UNISON_LEVEL_MAX))
	{
		return;
	}

	ui->verticalSlider_WaveformSynth_Harmony_Level_2->blockSignals(true);
	ui->verticalSlider_WaveformSynth_Harmony_Level_2->setValue(val);
	ui->verticalSlider_WaveformSynth_Harmony_Level_2->blockSignals(false);

	ui->spinBox_WaveformSynth_Harmony_Level_2->blockSignals(true);
	ui->spinBox_WaveformSynth_Harmony_Level_2->setValue(val);
	ui->spinBox_WaveformSynth_Harmony_Level_2->blockSignals(false);

	harmonies_levels[1] = val;

	mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_HARMONY_LEVEL_2, val);

	update_waveform_plot_flag = true;

	/* Set focus back on the Dialog */
	this->setFocus(Qt::ActiveWindowFocusReason);
}

void Dialog_WaveformSynthesizer::on_harmony3_level_slider_changed(int val)
{
	if ((val < _OSC1_UNISON_LEVEL_MIN) || (val > _OSC1_UNISON_LEVEL_MAX))
	{
		return;
	}

	ui->verticalSlider_WaveformSynth_Harmony_Level_3->blockSignals(true);
	ui->verticalSlider_WaveformSynth_Harmony_Level_3->setValue(val);
	ui->verticalSlider_WaveformSynth_Harmony_Level_3->blockSignals(false);

	ui->spinBox_WaveformSynth_Harmony_Level_3->blockSignals(true);
	ui->spinBox_WaveformSynth_Harmony_Level_3->setValue(val);
	ui->spinBox_WaveformSynth_Harmony_Level_3->blockSignals(false);

	harmonies_levels[2] = val;

	mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_HARMONY_LEVEL_3, val);

	update_waveform_plot_flag = true;

	/* Set focus back on the Dialog */
	this->setFocus(Qt::ActiveWindowFocusReason);
}

void Dialog_WaveformSynthesizer::on_harmony4_level_slider_changed(int val)
{
	if ((val < _OSC1_UNISON_LEVEL_MIN) || (val > _OSC1_UNISON_LEVEL_MAX))
	{
		return;
	}

	ui->verticalSlider_WaveformSynth_Harmony_Level_4->blockSignals(true);
	ui->verticalSlider_WaveformSynth_Harmony_Level_4->setValue(val);
	ui->verticalSlider_WaveformSynth_Harmony_Level_4->blockSignals(false);

	ui->spinBox_WaveformSynth_Harmony_Level_4->blockSignals(true);
	ui->spinBox_WaveformSynth_Harmony_Level_4->setValue(val);
	ui->spinBox_WaveformSynth_Harmony_Level_4->blockSignals(false);

	harmonies_levels[3] = val;

	mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_HARMONY_LEVEL_4, val);

	update_waveform_plot_flag = true;

	/* Set focus back on the Dialog */
	this->setFocus(Qt::ActiveWindowFocusReason);
}

void Dialog_WaveformSynthesizer::on_harmony5_level_slider_changed(int val)
{
	if ((val < _OSC1_UNISON_LEVEL_MIN) || (val > _OSC1_UNISON_LEVEL_MAX))
	{
		return;
	}

	ui->verticalSlider_WaveformSynth_Harmony_Level_5->blockSignals(true);
	ui->verticalSlider_WaveformSynth_Harmony_Level_5->setValue(val);
	ui->verticalSlider_WaveformSynth_Harmony_Level_5->blockSignals(false);

	ui->spinBox_WaveformSynth_Harmony_Level_5->blockSignals(true);
	ui->spinBox_WaveformSynth_Harmony_Level_5->setValue(val);
	ui->spinBox_WaveformSynth_Harmony_Level_5->blockSignals(false);

	harmonies_levels[4] = val;

	mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_HARMONY_LEVEL_5, val);

	update_waveform_plot_flag = true;

	/* Set focus back on the Dialog */
	this->setFocus(Qt::ActiveWindowFocusReason);
}

void Dialog_WaveformSynthesizer::on_harmony6_level_slider_changed(int val)
{
	if ((val < _OSC1_UNISON_LEVEL_MIN) || (val > _OSC1_UNISON_LEVEL_MAX))
	{
		return;
	}

	ui->verticalSlider_WaveformSynth_Harmony_Level_6->blockSignals(true);
	ui->verticalSlider_WaveformSynth_Harmony_Level_6->setValue(val);
	ui->verticalSlider_WaveformSynth_Harmony_Level_6->blockSignals(false);

	ui->spinBox_WaveformSynth_Harmony_Level_6->blockSignals(true);
	ui->spinBox_WaveformSynth_Harmony_Level_6->setValue(val);
	ui->spinBox_WaveformSynth_Harmony_Level_6->blockSignals(false);

	harmonies_levels[5] = val;

	mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_HARMONY_LEVEL_6, val);

	update_waveform_plot_flag = true;

	/* Set focus back on the Dialog */
	this->setFocus(Qt::ActiveWindowFocusReason);
}

void Dialog_WaveformSynthesizer::on_harmony7_level_slider_changed(int val)
{
	if ((val < _OSC1_UNISON_LEVEL_MIN) || (val > _OSC1_UNISON_LEVEL_MAX))
	{
		return;
	}

	ui->verticalSlider_WaveformSynth_Harmony_Level_7->blockSignals(true);
	ui->verticalSlider_WaveformSynth_Harmony_Level_7->setValue(val);
	ui->verticalSlider_WaveformSynth_Harmony_Level_7->blockSignals(false);

	ui->spinBox_WaveformSynth_Harmony_Level_7->blockSignals(true);
	ui->spinBox_WaveformSynth_Harmony_Level_7->setValue(val);
	ui->spinBox_WaveformSynth_Harmony_Level_7->blockSignals(false);

	harmonies_levels[6] = val;

	mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_HARMONY_LEVEL_7, val);

	update_waveform_plot_flag = true;

	/* Set focus back on the Dialog */
	this->setFocus(Qt::ActiveWindowFocusReason);
}

void Dialog_WaveformSynthesizer::on_harmony8_level_slider_changed(int val)
{
	if ((val < _OSC1_UNISON_LEVEL_MIN) || (val > _OSC1_UNISON_LEVEL_MAX))
	{
		return;
	}

	ui->verticalSlider_WaveformSynth_Harmony_Level_8->blockSignals(true);
	ui->verticalSlider_WaveformSynth_Harmony_Level_8->setValue(val);
	ui->verticalSlider_WaveformSynth_Harmony_Level_8->blockSignals(false);

	ui->spinBox_WaveformSynth_Harmony_Level_8->blockSignals(true);
	ui->spinBox_WaveformSynth_Harmony_Level_8->setValue(val);
	ui->spinBox_WaveformSynth_Harmony_Level_8->blockSignals(false);

	harmonies_levels[7] = val;

	mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_HARMONY_LEVEL_8, val);

	update_waveform_plot_flag = true;

	/* Set focus back on the Dialog */
	this->setFocus(Qt::ActiveWindowFocusReason);
}

void Dialog_WaveformSynthesizer::on_harmonies_detune_slider_changed(int val)
{
	if ((val < _OSC1_UNISON_DETUNE_MIN) || (val > _OSC1_UNISON_DETUNE_MAX))
	{
		return;
	}

	ui->verticalSlider_WaveformSynth_Harmonies_DetuneLevel->blockSignals(true);
	ui->verticalSlider_WaveformSynth_Harmonies_DetuneLevel->setValue(val);
	ui->verticalSlider_WaveformSynth_Harmonies_DetuneLevel->blockSignals(false);

	ui->spinBox_WaveformSynth_Harmonies_DetuneLevel->blockSignals(true);
	ui->spinBox_WaveformSynth_Harmonies_DetuneLevel->setValue(val);
	ui->spinBox_WaveformSynth_Harmonies_DetuneLevel->blockSignals(false);

	harmonies_detune = val;

	mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_HARMONY_DETUNE, val);

	update_waveform_plot_flag = true;

	/* Set focus back on the Dialog */
	this->setFocus(Qt::ActiveWindowFocusReason);
}

void Dialog_WaveformSynthesizer::on_harmonies_distortion_slider_changed(int val)
{
	if ((val < _OSC1_UNISON_DISTORTION_MIN) || (val > _OSC1_UNISON_DISTORTION_MAX))
	{
		return;
	}

	ui->verticalSlider_WaveformSynth_Harmonies_DistortionLevel->blockSignals(true);
	ui->verticalSlider_WaveformSynth_Harmonies_DistortionLevel->setValue(val);
	ui->verticalSlider_WaveformSynth_Harmonies_DistortionLevel->blockSignals(false);

	ui->spinBox_WaveformSynth_Harmonies_DistortionLevel->blockSignals(true);
	ui->spinBox_WaveformSynth_Harmonies_DistortionLevel->setValue(val);
	ui->spinBox_WaveformSynth_Harmonies_DistortionLevel->blockSignals(false);

	harmonies_distortion = val;

	mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_HARMONY_DISTORTION, val);

	update_waveform_plot_flag = true;

	/* Set focus back on the Dialog */
	this->setFocus(Qt::ActiveWindowFocusReason);
}

void Dialog_WaveformSynthesizer::on_harmoniy1_level_spinbox_changed(int val)
{
	on_harmony1_level_slider_changed(val);
}

void Dialog_WaveformSynthesizer::on_harmoniy2_level_spinbox_changed(int val)
{
	on_harmony2_level_slider_changed(val);
}

void Dialog_WaveformSynthesizer::on_harmoniy3_level_spinbox_changed(int val)
{
	on_harmony3_level_slider_changed(val);
}

void Dialog_WaveformSynthesizer::on_harmoniy4_level_spinbox_changed(int val)
{
	on_harmony4_level_slider_changed(val);
}

void Dialog_WaveformSynthesizer::on_harmoniy5_level_spinbox_changed(int val)
{
	on_harmony5_level_slider_changed(val);
}

void Dialog_WaveformSynthesizer::on_harmoniy6_level_spinbox_changed(int val)
{
	on_harmony6_level_slider_changed(val);
}

void Dialog_WaveformSynthesizer::on_harmoniy7_level_spinbox_changed(int val)
{
	on_harmony7_level_slider_changed(val);
}

void Dialog_WaveformSynthesizer::on_harmoniy8_level_spinbox_changed(int val)
{
	on_harmony8_level_slider_changed(val);
}

void Dialog_WaveformSynthesizer::on_harmonies_distortion_spinbox_changed(int val)
{
	on_harmonies_distortion_slider_changed(val);
}

void Dialog_WaveformSynthesizer::on_harmonies_detune_spinbox_changed(int val)
{
	on_harmonies_detune_slider_changed(val);
}

// Osc Frequency Modulation LFO handlers
void Dialog_WaveformSynthesizer::on_waveform_freq_mod_lfo_waveform_combobox_changed(int val)
{
	ui->comboBox_WaveformSynth_FreqMod_LFOwaveform->blockSignals(true);
	ui->comboBox_WaveformSynth_FreqMod_LFOwaveform->setCurrentIndex(val);
	ui->comboBox_WaveformSynth_FreqMod_LFOwaveform->blockSignals(false);

	waveform_freq_mod_lfo_waveform = val;
	mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_FREQ_MOD_LFO_WAVEFORM, val);

	/* Set focus back on the Dialog */
	this->setFocus(Qt::ActiveWindowFocusReason);
}

void Dialog_WaveformSynthesizer::on_waveform_freq_mod_lfo_mode_combobox_changed(int val)
{
	ui->comboBox_WaveformSynth_FreqMod_LFOmode->blockSignals(true);
	ui->comboBox_WaveformSynth_FreqMod_LFOmode->setCurrentIndex(val);
	ui->comboBox_WaveformSynth_FreqMod_LFOmode->blockSignals(false);

	waveform_freq_mod_lfo_mode = val;
	mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_FREQ_MOD_LFO_MODE, val);

	/* Set focus back on the Dialog */
	this->setFocus(Qt::ActiveWindowFocusReason);
}

void Dialog_WaveformSynthesizer::on_waveform_freq_mod_lfo_rate_dial_changed(int val)
{
	char text[64];
	
	ui->dial_WaveformSynth_FreqMod_LFOrate->blockSignals(true);
	ui->dial_WaveformSynth_FreqMod_LFOrate->setValue(val);
	ui->dial_WaveformSynth_FreqMod_LFOrate->blockSignals(false);

	sprintf(text, "%.2fHz",
			mod_synth_log_scale_100_float(mod_synth_get_lfo_min_frequency(),
										  mod_synth_get_lfo_max_frequency(), 10.0,
										  val));

	ui->lineEdit_WaveformSynth_FreqMod_LFOrate->setText(QString(text));

	waveform_freq_mod_lfo_rate = val;
	mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_FREQ_MOD_LFO_RATE, val);

	/* Set focus back on the Dialog */
	this->setFocus(Qt::ActiveWindowFocusReason);
}

void Dialog_WaveformSynthesizer::on_waveform_freq_mod_lfo_symmetry_dial_changed(int val)
{
	char text[64];

	ui->dial_WaveformSynth_FreqMod_LFOsymmetry->blockSignals(true);
	ui->dial_WaveformSynth_FreqMod_LFOsymmetry->setValue(val);
	ui->dial_WaveformSynth_FreqMod_LFOsymmetry->blockSignals(false);

	sprintf(text, "%i%c", val, '%');
	ui->lineEdit_WaveformSynth_FreqMod_LFOsymmetry->setText(QString(text));

	waveform_freq_mod_lfo_symmetry = val;
	mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_FREQ_MOD_LFO_SYMMETRY, val);

	/* Set focus back on the Dialog */
	this->setFocus(Qt::ActiveWindowFocusReason);
}
void Dialog_WaveformSynthesizer::on_waveform_freq_mod_lfo_level_dial_changed(int val)
{
	ui->dial_WaveformSynth_FreqModLFOLevel->blockSignals(true);
	ui->dial_WaveformSynth_FreqModLFOLevel->setValue(val);
	ui->dial_WaveformSynth_FreqModLFOLevel->blockSignals(false);

	ui->spinBox_WaveformSynth_FreqModLfoLevel->blockSignals(true);
	ui->spinBox_WaveformSynth_FreqModLfoLevel->setValue(val);
	ui->spinBox_WaveformSynth_FreqModLfoLevel->blockSignals(false);

	waveform_freq_mod_lfo_level = val;
	mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_FREQ_MOD_LFO_LEVEL, val);

	/* Set focus back on the Dialog */
	this->setFocus(Qt::ActiveWindowFocusReason);
}

void Dialog_WaveformSynthesizer::on_waveform_freq_mod_lfo_level_spinbox_changed(int val)
{
	on_waveform_freq_mod_lfo_level_dial_changed(val);
}

// Osc Amp Modulation LFO handlers
void Dialog_WaveformSynthesizer::on_waveform_amp_mod_lfo_waveform_combobox_changed(int val)
{
	ui->comboBox_WaveformSynth_AmpMod_LFOwaveform->blockSignals(true);
	ui->comboBox_WaveformSynth_AmpMod_LFOwaveform->setCurrentIndex(val);
	ui->comboBox_WaveformSynth_AmpMod_LFOwaveform->blockSignals(false);

	waveform_freq_mod_lfo_waveform = val;
	mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_AMP_MOD_LFO_WAVEFORM, val);

	/* Set focus back on the Dialog */
	this->setFocus(Qt::ActiveWindowFocusReason);
}

void Dialog_WaveformSynthesizer::on_waveform_amp_mod_lfo_mode_combobox_changed(int val)
{
	ui->comboBox_WaveformSynth_AmpMod_LFOmode->blockSignals(true);
	ui->comboBox_WaveformSynth_AmpMod_LFOmode->setCurrentIndex(val);
	ui->comboBox_WaveformSynth_AmpMod_LFOmode->blockSignals(false);

	waveform_freq_mod_lfo_mode = val;
	mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_AMP_MOD_LFO_MODE, val);

	/* Set focus back on the Dialog */
	this->setFocus(Qt::ActiveWindowFocusReason);
}

void Dialog_WaveformSynthesizer::on_waveform_amp_mod_lfo_rate_dial_changed(int val)
{
	char text[64];

	ui->dial_WaveformSynth_AmpMod_LFOrate->blockSignals(true);
	ui->dial_WaveformSynth_AmpMod_LFOrate->setValue(val);
	ui->dial_WaveformSynth_AmpMod_LFOrate->blockSignals(false);

	sprintf(text, "%.2fHz",
			mod_synth_log_scale_100_float(mod_synth_get_lfo_min_frequency(),
										  mod_synth_get_lfo_max_frequency(), 10.0,
										  val));

	ui->lineEdit_WaveformSynth_AmpMod_LFOrate->setText(QString(text));

	waveform_freq_mod_lfo_rate = val;
	mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_AMP_MOD_LFO_RATE, val);

	/* Set focus back on the Dialog */
	this->setFocus(Qt::ActiveWindowFocusReason);
}

void Dialog_WaveformSynthesizer::on_waveform_amp_mod_lfo_symmetry_dial_changed(int val)
{
	char text[64];

	ui->dial_WaveformSynth_AmpMod_LFOsymmetry->blockSignals(true);
	ui->dial_WaveformSynth_AmpMod_LFOsymmetry->setValue(val);
	ui->dial_WaveformSynth_AmpMod_LFOsymmetry->blockSignals(false);

	sprintf(text, "%i%c", val, '%');
	ui->lineEdit_WaveformSynth_AmpMod_LFOsymmetry->setText(QString(text));

	waveform_amp_mod_lfo_symmetry = val;
	mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_AMP_MOD_LFO_SYMMETRY, val);

	/* Set focus back on the Dialog */
	this->setFocus(Qt::ActiveWindowFocusReason);
}
void Dialog_WaveformSynthesizer::on_waveform_amp_mod_lfo_level_dial_changed(int val)
{
	ui->dial_WaveformSynth_AmpModLFOLevel->blockSignals(true);
	ui->dial_WaveformSynth_AmpModLFOLevel->setValue(val);
	ui->dial_WaveformSynth_AmpModLFOLevel->blockSignals(false);

	ui->spinBox_WaveformSynth_AmpModLfoLevel->blockSignals(true);
	ui->spinBox_WaveformSynth_AmpModLfoLevel->setValue(val);
	ui->spinBox_WaveformSynth_AmpModLfoLevel->blockSignals(false);

	waveform_amp_mod_lfo_level = val;
	mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_AMP_MOD_LFO_LEVEL, val);

	/* Set focus back on the Dialog */
	this->setFocus(Qt::ActiveWindowFocusReason);
}

void Dialog_WaveformSynthesizer::on_waveform_amp_mod_lfo_level_spinbox_changed(int val)
{
	on_waveform_amp_mod_lfo_level_dial_changed(val);
}

// Osc Frequency Modulation ADSR handlers
void Dialog_WaveformSynthesizer::on_waveform_freq_mod_adsr_A_slider_changed(int val)
{
	char text[64];

	ui->verticalSlider_WaveformSynth_FreqMod_AdsrA->blockSignals(true);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrA->setValue(val);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrA->blockSignals(false);

	sprintf(text,
			"%.2fS",
			mod_synth_log_scale_100_float(0.0,
										  mod_synth_get_adsr_max_attack_time_sec(),
										  10.0, val));

	ui->lineEdit_WaveformSynth_FreqMod_AdsrA->setText(QString(text));

	mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_FREQ_MOD_ENV_A, val);
	waveform_freq_mod_adsr_A = val;

	update_mod_freq_mod_adsr_plot.store(true);
}

void Dialog_WaveformSynthesizer::on_waveform_freq_mod_adsr_D_slider_changed(int val)
{

	char text[64];

	ui->verticalSlider_WaveformSynth_FreqMod_AdsrD->blockSignals(true);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrD->setValue(val);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrD->blockSignals(false);

	sprintf(text,
			"%.2fS",
			mod_synth_log_scale_100_float(0.0,
										  mod_synth_get_adsr_max_decay_time_sec(),
										  10.0, val));

	ui->lineEdit_WaveformSynth_FreqMod_AdsrD->setText(QString(text));

	mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_FREQ_MOD_ENV_D, val);
	waveform_freq_mod_adsr_D = val;

	update_mod_freq_mod_adsr_plot.store(true);
}

void Dialog_WaveformSynthesizer::on_waveform_freq_mod_adsr_S_slider_changed(int val)
{
	char text[64];

	ui->verticalSlider_WaveformSynth_FreqMod_AdsrS->blockSignals(true);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrS->setValue(val);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrS->blockSignals(false);

	sprintf(text, "%i%c", val, '%');

	ui->lineEdit_WaveformSynth_FreqMod_AdsrS->setText(QString(text));

	mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_FREQ_MOD_ENV_S, val);
	waveform_freq_mod_adsr_S = val;

	update_mod_freq_mod_adsr_plot.store(true);
}

void Dialog_WaveformSynthesizer::on_waveform_freq_mod_adsr_R_slider_changed(int val)
{
	char text[64];

	ui->verticalSlider_WaveformSynth_FreqMod_AdsrR->blockSignals(true);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrR->setValue(val);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrR->blockSignals(false);

	sprintf(text,
			"%.2fS",
			mod_synth_log_scale_100_float(0.0,
										  mod_synth_get_adsr_max_release_time_sec(),
										  10.0, val));

	ui->lineEdit_WaveformSynth_FreqMod_AdsrR->setText(QString(text));

	mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_FREQ_MOD_ENV_R, val);
	waveform_freq_mod_adsr_R = val;

	update_mod_freq_mod_adsr_plot.store(true);
}

void Dialog_WaveformSynthesizer::on_waveform_freq_mod_adsr_level_dial_changed(int val)
{
	ui->dial_WaveformSynth_FreqModAdsrLevel->blockSignals(true);
	ui->dial_WaveformSynth_FreqModAdsrLevel->setValue(val);
	ui->dial_WaveformSynth_FreqModAdsrLevel->blockSignals(false);

	ui->spinBox_WaveformSynth_FreqModAdsrLevel->blockSignals(true);
	ui->spinBox_WaveformSynth_FreqModAdsrLevel->setValue(val);
	ui->spinBox_WaveformSynth_FreqModAdsrLevel->blockSignals(false);

	mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_FREQ_MOD_ENV_LEVEL, val);
	waveform_freq_mod_adsr_level = val;

	/* Set focus back on the Dialog */
	this->setFocus(Qt::ActiveWindowFocusReason);
}

void Dialog_WaveformSynthesizer::on_waveform_freq_mod_adsr_level_spinbox_changed(int val)
{
	on_waveform_freq_mod_adsr_level_dial_changed(val);
}

// Osc Amplitude Modulation ADSR handlers
void Dialog_WaveformSynthesizer::on_waveform_amp_mod_adsr_A_slider_changed(int val)
{
	char text[64];

	ui->verticalSlider_WaveformSynth_AmpMod_AdsrA->blockSignals(true);
	ui->verticalSlider_WaveformSynth_AmpMod_AdsrA->setValue(val);
	ui->verticalSlider_WaveformSynth_AmpMod_AdsrA->blockSignals(false);

	sprintf(text,
			"%.2fS",
			mod_synth_log_scale_100_float(0.0,
										  mod_synth_get_adsr_max_attack_time_sec(),
										  10.0, val));

	ui->lineEdit_WaveformSynth_AmpMod_AdsrA->setText(QString(text));

	mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_AMP_MOD_ENV_A, val);
	waveform_amp_mod_adsr_A = val;

	update_mod_amp_mod_adsr_plot.store(true);
}

void Dialog_WaveformSynthesizer::on_waveform_amp_mod_adsr_D_slider_changed(int val)
{
	char text[64];

	ui->verticalSlider_WaveformSynth_AmpMod_AdsrD->blockSignals(true);
	ui->verticalSlider_WaveformSynth_AmpMod_AdsrD->setValue(val);
	ui->verticalSlider_WaveformSynth_AmpMod_AdsrD->blockSignals(false);

	sprintf(text,
			"%.2fS",
			mod_synth_log_scale_100_float(0.0,
										  mod_synth_get_adsr_max_decay_time_sec(),
										  10.0, val));
	
	ui->lineEdit_WaveformSynth_AmpMod_AdsrD->setText(QString(text));

	mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_AMP_MOD_ENV_D, val);
	waveform_amp_mod_adsr_D = val;

	update_mod_amp_mod_adsr_plot.store(true);
}

void Dialog_WaveformSynthesizer::on_waveform_amp_mod_adsr_S_slider_changed(int val)
{
	char text[64];

	ui->verticalSlider_WaveformSynth_AmpMod_AdsrS->blockSignals(true);
	ui->verticalSlider_WaveformSynth_AmpMod_AdsrS->setValue(val);
	ui->verticalSlider_WaveformSynth_AmpMod_AdsrS->blockSignals(false);

	sprintf(text, "%i%c", val, '%');

	ui->lineEdit_WaveformSynth_AmpMod_AdsrS->setText(QString(text));

	mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_AMP_MOD_ENV_S, val);
	waveform_amp_mod_adsr_S = val;

	update_mod_amp_mod_adsr_plot.store(true);
}

void Dialog_WaveformSynthesizer::on_waveform_amp_mod_adsr_R_slider_changed(int val)
{
	char text[64];

	ui->verticalSlider_WaveformSynth_AmpMod_AdsrR->blockSignals(true);
	ui->verticalSlider_WaveformSynth_AmpMod_AdsrR->setValue(val);
	ui->verticalSlider_WaveformSynth_AmpMod_AdsrR->blockSignals(false);

	sprintf(text,
			"%.2fS",
			mod_synth_log_scale_100_float(0.0,
										  mod_synth_get_adsr_max_release_time_sec(),
										  10.0, val));

	ui->lineEdit_WaveformSynth_AmpMod_AdsrR->setText(QString(text));

	mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_AMP_MOD_ENV_R, val);
	waveform_amp_mod_adsr_R = val;

	update_mod_amp_mod_adsr_plot.store(true);
}


void Dialog_WaveformSynthesizer::on_waveform_amp_mod_adsr_level_dial_changed(int val)
{
	ui->dial_WaveformSynth_AmpModAdsrLevel->blockSignals(true);
	ui->dial_WaveformSynth_AmpModAdsrLevel->setValue(val);
	ui->dial_WaveformSynth_AmpModAdsrLevel->blockSignals(false);

	ui->spinBox_WaveformSynth_AmpModAdsrLevel->blockSignals(true);
	ui->spinBox_WaveformSynth_AmpModAdsrLevel->setValue(val);
	ui->spinBox_WaveformSynth_AmpModAdsrLevel->blockSignals(false);

	waveform_amp_mod_adsr_level = val;
	mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_AMP_MOD_ENV_LEVEL, val);

	/* Set focus back on the Dialog */
	this->setFocus(Qt::ActiveWindowFocusReason);
}

void Dialog_WaveformSynthesizer::on_waveform_amp_mod_adsr_level_spinbox_changed(int val)
{
	on_waveform_amp_mod_adsr_level_dial_changed(val);
}

// Filter 1 controls handlers
void Dialog_WaveformSynthesizer::on_filter1_freq_dial_changed(int val)
{
	char frequency[32];

	ui->dial_WaveformSynth_FilterFreq_1->blockSignals(true);
	ui->dial_WaveformSynth_FilterFreq_1->setValue(val);
	ui->dial_WaveformSynth_FilterFreq_1->blockSignals(false);

	sprintf(frequency,
			"%.1f Hz",
			mod_synth_get_filter_min_center_freq() +
				(mod_synth_get_filter_max_center_freq() -
				 mod_synth_get_filter_min_center_freq()) *
					val / 100.0f);

	ui->lineEdit_WaveformSynth_FilterFreq_1->setText(QString(frequency));

	filter1_frequency_entry = val;
	mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_FILTER1_FREQ, val);

	if (filter_2_follows_filter_1)
	{
		ui->dial_WaveformSynth_FilterFreq_2->blockSignals(true);
		ui->dial_WaveformSynth_FilterFreq_2->setValue(val);
		ui->dial_WaveformSynth_FilterFreq_2->blockSignals(false);

		ui->lineEdit_WaveformSynth_FilterFreq_2->setText(QString(frequency));

		filter2_frequency_entry = val;
		mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_FILTER2_FREQ, val);
	}

	/* Set focus back on the Dialog */
	this->setFocus(Qt::ActiveWindowFocusReason);
}

void Dialog_WaveformSynthesizer::on_filter1_q_dial_changed(int val)
{
	char q[32];

	ui->dial_WaveformSynth_FilterQ_1->blockSignals(true);
	ui->dial_WaveformSynth_FilterQ_1->setValue(val);
	ui->dial_WaveformSynth_FilterQ_1->blockSignals(false);

	sprintf(q,
			"%.1f",
			mod_synth_get_filter_min_Q() +
				(mod_synth_get_filter_max_Q() -
				 mod_synth_get_filter_min_Q()) *
					val / 100.0f);

	ui->lineEdit_WaveformSynth_FilterQ_1->setText(QString(q));

	filter1_q_entry = val;
	mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_FILTER1_Q, val);

	if (filter_2_follows_filter_1)
	{
		ui->dial_WaveformSynth_FilterQ_2->blockSignals(true);
		ui->dial_WaveformSynth_FilterQ_2->setValue(val);
		ui->dial_WaveformSynth_FilterQ_2->blockSignals(false);

		ui->lineEdit_WaveformSynth_FilterQ_2->setText(QString(q));

		filter2_q_entry = val;
		mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_FILTER2_Q, val);
	}

	/* Set focus back on the Dialog */
	this->setFocus(Qt::ActiveWindowFocusReason);
}

void Dialog_WaveformSynthesizer::on_filter1_octave_dial_changed(int val)
{
	char octave[16];

	ui->dial_WaveformSynth_FilterOctave_1->blockSignals(true);
	ui->dial_WaveformSynth_FilterOctave_1->setValue(val);
	ui->dial_WaveformSynth_FilterOctave_1->blockSignals(false);

	sprintf(octave,
			"%.4f",
			val * 6.9999f / 100.0f);

	ui->lineEdit_WaveformSynth_FilterOctave_1->setText(QString(octave));

	filter1_octave_entry = val;
	mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_FILTER1_OCT, val);

	if (filter_2_follows_filter_1)
	{
		ui->dial_WaveformSynth_FilterOctave_2->blockSignals(true);
		ui->dial_WaveformSynth_FilterOctave_2->setValue(val);
		ui->dial_WaveformSynth_FilterOctave_2->blockSignals(false);

		ui->lineEdit_WaveformSynth_FilterOctave_2->setText(QString(octave));

		filter2_octave_entry = val;
		mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_FILTER2_OCT, val);
	}

	/* Set focus back on the Dialog */
	this->setFocus(Qt::ActiveWindowFocusReason);
}

void Dialog_WaveformSynthesizer::on_filter1_kbd_track_dial_changed(int val)
{
	ui->dial_WaveformSynth_FilterKbdTrack_1->blockSignals(true);
	ui->dial_WaveformSynth_FilterKbdTrack_1->setValue(val);
	ui->dial_WaveformSynth_FilterKbdTrack_1->blockSignals(false);

	ui->lineEdit_WaveformSynth_FilterKbdTrack_1->setText(QString::number(val));

	filter1_keyboard_track = val;
	mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_FILTER1_KBD_TRACK, val);

	if (filter_2_follows_filter_1)
	{
		ui->dial_WaveformSynth_FilterKbdTrack_2->blockSignals(true);
		ui->dial_WaveformSynth_FilterKbdTrack_2->setValue(val);
		ui->dial_WaveformSynth_FilterKbdTrack_2->blockSignals(false);

		ui->lineEdit_WaveformSynth_FilterKbdTrack_2->setText(QString::number(val));

		filter2_keyboard_track = val;
		mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_FILTER2_KBD_TRACK, val);
	}

	/* Set focus back on the Dialog */
	this->setFocus(Qt::ActiveWindowFocusReason);
}

void Dialog_WaveformSynthesizer::on_filter1_band_combo_changed(int val)
{
	ui->comboBox_WaveformSynth_FilterBand_1->blockSignals(true);
	ui->comboBox_WaveformSynth_FilterBand_1->setCurrentIndex(val);
	ui->comboBox_WaveformSynth_FilterBand_1->blockSignals(false);

	filter1_band = val;
	mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_FILTER1_BAND, val);

	if (filter_2_follows_filter_1)
	{
		ui->comboBox_WaveformSynth_FilterBand_2->blockSignals(true);
		ui->comboBox_WaveformSynth_FilterBand_2->setCurrentIndex(val);
		ui->comboBox_WaveformSynth_FilterBand_2->blockSignals(false);

		filter2_band = val;
		mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_FILTER2_BAND, val);
	}

	/* Set focus back on the Dialog */
	this->setFocus(Qt::ActiveWindowFocusReason);
}

// Filter 1 Frequency Modulation LFO and ADSR handlers
void Dialog_WaveformSynthesizer::on_filter1_freq_mod_lfo_waveform_combo_changed(int val)
{
	ui->comboBox_WaveformSynth_FreqMod_LFOwaveform_Filter_1->blockSignals(true);
	ui->comboBox_WaveformSynth_FreqMod_LFOwaveform_Filter_1->setCurrentIndex(val);
	ui->comboBox_WaveformSynth_FreqMod_LFOwaveform_Filter_1->blockSignals(false);

	filter1_freq_mod_lfo_waveform = val;
	mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_FILTER1_FREQ_MOD_LFO_WAVEFORM, val);

	if (filter_2_follows_filter_1)
	{
		ui->comboBox_WaveformSynth_FreqMod_LFOwaveform_Filter_2->blockSignals(true);
		ui->comboBox_WaveformSynth_FreqMod_LFOwaveform_Filter_2->setCurrentIndex(val);
		ui->comboBox_WaveformSynth_FreqMod_LFOwaveform_Filter_2->blockSignals(false);

		filter2_freq_mod_lfo_waveform = val;
		mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_FILTER2_FREQ_MOD_LFO_WAVEFORM, val);
	}

	/* Set focus back on the Dialog */
	this->setFocus(Qt::ActiveWindowFocusReason);
}

void Dialog_WaveformSynthesizer::on_filter1_freq_mod_lfo_mode_combo_changed(int val)
{
	ui->comboBox_WaveformSynth_FreqMod_LFOmode_Filter_1->blockSignals(true);
	ui->comboBox_WaveformSynth_FreqMod_LFOmode_Filter_1->setCurrentIndex(val);
	ui->comboBox_WaveformSynth_FreqMod_LFOmode_Filter_1->blockSignals(false);

	filter1_freq_mod_lfo_mode = val;
	mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_FILTER1_FREQ_MOD_LFO_MODE, val);

	if (filter_2_follows_filter_1)
	{
		ui->comboBox_WaveformSynth_FreqMod_LFOmode_Filter_2->blockSignals(true);
		ui->comboBox_WaveformSynth_FreqMod_LFOmode_Filter_2->setCurrentIndex(val);
		ui->comboBox_WaveformSynth_FreqMod_LFOmode_Filter_2->blockSignals(false);

		filter2_freq_mod_lfo_mode = val;
		mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_FILTER2_FREQ_MOD_LFO_MODE, val);
	}

	/* Set focus back on the Dialog */
	this->setFocus(Qt::ActiveWindowFocusReason);
}

void Dialog_WaveformSynthesizer::on_filter1_freq_mod_lfo_rate_dial_changed(int val)
{
	char text[64];

	ui->dial_WaveformSynth_FreqMod_LFOrate_Filter_1->blockSignals(true);
	ui->dial_WaveformSynth_FreqMod_LFOrate_Filter_1->setValue(val);
	ui->dial_WaveformSynth_FreqMod_LFOrate_Filter_1->blockSignals(false);

	sprintf(text, "%.2fHz",
			mod_synth_log_scale_100_float(mod_synth_get_lfo_min_frequency(),
										  mod_synth_get_lfo_max_frequency(), 10.0,
										  val));

	ui->lineEdit_WaveformSynth_FreqMod_LFOrate_Filter_1->setText(QString(text));

	waveform_freq_mod_lfo_rate = val;
	mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_FILTER1_FREQ_MOD_LFO_RATE, val);

	if (filter_2_follows_filter_1)
	{
		on_filter2_freq_mod_lfo_rate_dial_changed(val);
	}

	/* Set focus back on the Dialog */
	this->setFocus(Qt::ActiveWindowFocusReason);
}

void Dialog_WaveformSynthesizer::on_filter1_freq_mod_lfo_symmetry_dial_changed(int val)
{
	char text[64];

	ui->dial_WaveformSynth_FreqMod_LFOsymmetry_Filter_1->blockSignals(true);
	ui->dial_WaveformSynth_FreqMod_LFOsymmetry_Filter_1->setValue(val);
	ui->dial_WaveformSynth_FreqMod_LFOsymmetry_Filter_1->blockSignals(false);

	sprintf(text, "%i%c", val, '%');
	ui->lineEdit_WaveformSynth_FreqMod_LFOsymmetry_Filter_1->setText(QString(text));

	waveform_freq_mod_lfo_rate = val;
	mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_FILTER1_FREQ_MOD_LFO_SYMMETRY, val);

	if (filter_2_follows_filter_1)
	{
		on_filter2_freq_mod_lfo_symmetry_dial_changed(val);
	}

	/* Set focus back on the Dialog */
	this->setFocus(Qt::ActiveWindowFocusReason);
}	

void Dialog_WaveformSynthesizer::on_filter1_freq_mod_level_lfo_dial_changed(int val)
{
	ui->dial_WaveformSynth_FreqModLFOLevel_Filter_1->blockSignals(true);
	ui->dial_WaveformSynth_FreqModLFOLevel_Filter_1->setValue(val);
	ui->dial_WaveformSynth_FreqModLFOLevel_Filter_1->blockSignals(false);

	ui->spinBox_WaveformSynth_FreqModLfoLevel_Filter_1->blockSignals(true);
	ui->spinBox_WaveformSynth_FreqModLfoLevel_Filter_1->setValue(val);
	ui->spinBox_WaveformSynth_FreqModLfoLevel_Filter_1->blockSignals(false);

	filter1_freq_mod_lfo_level = val;
	mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_FILTER1_FREQ_MOD_LFO_LEVEL, val);

	if (filter_2_follows_filter_1)
	{
		ui->dial_WaveformSynth_FreqModLFOLevel_Filter_2->blockSignals(true);
		ui->dial_WaveformSynth_FreqModLFOLevel_Filter_2->setValue(val);
		ui->dial_WaveformSynth_FreqModLFOLevel_Filter_2->blockSignals(false);

		ui->spinBox_WaveformSynth_FreqModLfoLevel_Filter_2->blockSignals(true);
		ui->spinBox_WaveformSynth_FreqModLfoLevel_Filter_2->setValue(val);
		ui->spinBox_WaveformSynth_FreqModLfoLevel_Filter_2->blockSignals(false);

		filter2_freq_mod_lfo_level = val;
		mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_FILTER2_FREQ_MOD_LFO_LEVEL, val);
	}

	/* Set focus back on the Dialog */
	this->setFocus(Qt::ActiveWindowFocusReason);
}

void Dialog_WaveformSynthesizer::on_filter1_freq_mod_level_lfo_spinbox_changed(int val)
{
	on_filter1_freq_mod_level_lfo_dial_changed(val);
}

void Dialog_WaveformSynthesizer::on_filter1_freq_mod_adsr_A_slider_changed(int val)
{
	char text[64];

	ui->verticalSlider_WaveformSynth_FreqMod_AdsrA_Filter_1->blockSignals(true);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrA_Filter_1->setValue(val);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrA_Filter_1->blockSignals(false);

	sprintf(text,
			"%.2fS",
			mod_synth_log_scale_100_float(0.0,
										  mod_synth_get_adsr_max_attack_time_sec(),
										  10.0, val));

	ui->lineEdit_WaveformSynth_FreqMod_AdsrA_Filter_1->setText(QString(text));

	mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_FILTER1_FREQ_MOD_ENV_A, val);
	filter1_freq_mod_adsr_A = val;

	if (filter_2_follows_filter_1)
	{
		on_filter2_freq_mod_adsr_A_slider_changed(val);
	}

	update_mod_filter1_freq_mod_adsr_plot.store(true);
}

void Dialog_WaveformSynthesizer::on_filter1_freq_mod_adsr_D_slider_changed(int val)
{
	char text[64];

	ui->verticalSlider_WaveformSynth_FreqMod_AdsrD_Filter_1->blockSignals(true);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrD_Filter_1->setValue(val);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrD_Filter_1->blockSignals(false);

	sprintf(text,
			"%.2fS",
			mod_synth_log_scale_100_float(0.0,
										  mod_synth_get_adsr_max_decay_time_sec(),
										  10.0, val));
	ui->lineEdit_WaveformSynth_FreqMod_AdsrD_Filter_1->setText(QString(text));

	mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_FILTER1_FREQ_MOD_ENV_D, val);
	filter1_freq_mod_adsr_D = val;

	if (filter_2_follows_filter_1)
	{
		on_filter2_freq_mod_adsr_D_slider_changed(val);
	}

	update_mod_filter1_freq_mod_adsr_plot.store(true);
}

void Dialog_WaveformSynthesizer::on_filter1_freq_mod_adsr_S_slider_changed(int val)
{
	char text[64];

	ui->verticalSlider_WaveformSynth_FreqMod_AdsrS_Filter_1->blockSignals(true);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrS_Filter_1->setValue(val);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrS_Filter_1->blockSignals(false);

	sprintf(text, "%i%c", val, '%');

	ui->lineEdit_WaveformSynth_FreqMod_AdsrS_Filter_1->setText(QString(text));

	mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_FILTER1_FREQ_MOD_ENV_S, val);
	filter1_freq_mod_adsr_S = val;

	if (filter_2_follows_filter_1)
	{
		on_filter2_freq_mod_adsr_S_slider_changed(val);
	}

	update_mod_filter1_freq_mod_adsr_plot.store(true);
}

void Dialog_WaveformSynthesizer::on_filter1_freq_mod_adsr_R_slider_changed(int val)
{
	char text[64];

	ui->verticalSlider_WaveformSynth_FreqMod_AdsrR_Filter_1->blockSignals(true);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrR_Filter_1->setValue(val);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrR_Filter_1->blockSignals(false);

	sprintf(text,
			"%.2fS",
			mod_synth_log_scale_100_float(0.0,
										  mod_synth_get_adsr_max_release_time_sec(),
										  10.0, val));

	ui->lineEdit_WaveformSynth_FreqMod_AdsrR_Filter_1->setText(QString(text));

	mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_FILTER1_FREQ_MOD_ENV_R, val);
	filter1_freq_mod_adsr_R = val;

	if (filter_2_follows_filter_1)
	{
		on_filter2_freq_mod_adsr_D_slider_changed(val);
	}

	update_mod_filter1_freq_mod_adsr_plot.store(true);
}

void Dialog_WaveformSynthesizer::on_filter1_freq_mod_level_adsr_dial_changed(int val)
{
	ui->dial_WaveformSynth_FreqModAdsrLevel_Filter_1->blockSignals(true);
	ui->dial_WaveformSynth_FreqModAdsrLevel_Filter_1->setValue(val);
	ui->dial_WaveformSynth_FreqModAdsrLevel_Filter_1->blockSignals(false);

	ui->spinBox_WaveformSynth_FreqModAdsrLevel_Filter_1->blockSignals(true);
	ui->spinBox_WaveformSynth_FreqModAdsrLevel_Filter_1->setValue(val);
	ui->spinBox_WaveformSynth_FreqModAdsrLevel_Filter_1->blockSignals(false);

	filter1_freq_mod_adsr_level = val;
	mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_FILTER1_FREQ_MOD_ENV_LEVEL, val);

	if (filter_2_follows_filter_1)
	{
		ui->dial_WaveformSynth_FreqModAdsrLevel_Filter_2->blockSignals(true);
		ui->dial_WaveformSynth_FreqModAdsrLevel_Filter_2->setValue(val);
		ui->dial_WaveformSynth_FreqModAdsrLevel_Filter_2->blockSignals(false);

		ui->spinBox_WaveformSynth_FreqModAdsrLevel_Filter_2->blockSignals(true);
		ui->spinBox_WaveformSynth_FreqModAdsrLevel_Filter_2->setValue(val);
		ui->spinBox_WaveformSynth_FreqModAdsrLevel_Filter_2->blockSignals(false);

		filter2_freq_mod_adsr_level = val;
		mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_FILTER2_FREQ_MOD_ENV_LEVEL, val);
	}

	/* Set focus back on the Dialog */
	this->setFocus(Qt::ActiveWindowFocusReason);
}

void Dialog_WaveformSynthesizer::on_filter1_freq_mod_level_adsr_spinbox_changed(int val)
{
	on_filter1_freq_mod_level_adsr_dial_changed(val);
}

// Filter 2 controls handlers
void Dialog_WaveformSynthesizer::on_filter2_freq_dial_changed(int val)
{
	char frequency[32];

	ui->dial_WaveformSynth_FilterFreq_2->blockSignals(true);
	ui->dial_WaveformSynth_FilterFreq_2->setValue(val);
	ui->dial_WaveformSynth_FilterFreq_2->blockSignals(false);

	sprintf(frequency,
			"%.1f Hz",
			mod_synth_get_filter_min_center_freq() +
				(mod_synth_get_filter_max_center_freq() -
				 mod_synth_get_filter_min_center_freq()) *
					val / 100.0f);

	ui->lineEdit_WaveformSynth_FilterFreq_2->setText(QString(frequency));

	filter2_frequency_entry = val;
	mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_FILTER2_FREQ, val);

	/* Set focus back on the Dialog */
	this->setFocus(Qt::ActiveWindowFocusReason);
}

void Dialog_WaveformSynthesizer::on_filter2_q_dial_changed(int val)
{
	char q[32];

	ui->dial_WaveformSynth_FilterQ_2->blockSignals(true);
	ui->dial_WaveformSynth_FilterQ_2->setValue(val);
	ui->dial_WaveformSynth_FilterQ_2->blockSignals(false);

	sprintf(q,
			"%.1f",
			mod_synth_get_filter_min_Q() +
				(mod_synth_get_filter_max_Q() -
				 mod_synth_get_filter_min_Q()) *
					val / 100.0f);

	ui->lineEdit_WaveformSynth_FilterQ_2->setText(QString(q));

	filter2_q_entry = val;
	mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_FILTER2_Q, val);

	/* Set focus back on the Dialog */
	this->setFocus(Qt::ActiveWindowFocusReason);
}

void Dialog_WaveformSynthesizer::on_filter2_octave_dial_changed(int val)
{
	char octave[16];

	ui->dial_WaveformSynth_FilterOctave_2->blockSignals(true);
	ui->dial_WaveformSynth_FilterOctave_2->setValue(val);
	ui->dial_WaveformSynth_FilterOctave_2->blockSignals(false);

	sprintf(octave,
			"%.4f",
			val * 6.9999f / 100.0f);

	ui->lineEdit_WaveformSynth_FilterOctave_2->setText(QString(octave));

	filter2_octave_entry = val;
	mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_FILTER2_OCT, val);

	/* Set focus back on the Dialog */
	this->setFocus(Qt::ActiveWindowFocusReason);
}

void Dialog_WaveformSynthesizer::on_filter2_kbd_track_dial_changed(int val)
{
	ui->dial_WaveformSynth_FilterKbdTrack_2->blockSignals(true);
	ui->dial_WaveformSynth_FilterKbdTrack_2->setValue(val);
	ui->dial_WaveformSynth_FilterKbdTrack_2->blockSignals(false);

	ui->lineEdit_WaveformSynth_FilterKbdTrack_2->setText(QString::number(val));

	filter2_keyboard_track = val;
	mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_FILTER2_KBD_TRACK, val);

	/* Set focus back on the Dialog */
	this->setFocus(Qt::ActiveWindowFocusReason);
}

void Dialog_WaveformSynthesizer::on_filter2_band_combo_changed(int val)
{
	ui->comboBox_WaveformSynth_FilterBand_2->blockSignals(true);
	ui->comboBox_WaveformSynth_FilterBand_2->setCurrentIndex(val);
	ui->comboBox_WaveformSynth_FilterBand_2->blockSignals(false);

	filter2_band = val;
	mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_FILTER2_BAND, val);

	/* Set focus back on the Dialog */
	this->setFocus(Qt::ActiveWindowFocusReason);
}

// Filter 1 Frequency Modulation LFO and ADSR handlers
void Dialog_WaveformSynthesizer::on_filter2_freq_mod_lfo_waveform_combo_changed(int val)
{
	ui->comboBox_WaveformSynth_FreqMod_LFOwaveform_Filter_2->blockSignals(true);
	ui->comboBox_WaveformSynth_FreqMod_LFOwaveform_Filter_2->setCurrentIndex(val);
	ui->comboBox_WaveformSynth_FreqMod_LFOwaveform_Filter_2->blockSignals(false);

	filter2_freq_mod_lfo_waveform = val;
	mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_FILTER2_FREQ_MOD_LFO_WAVEFORM, val);

	/* Set focus back on the Dialog */
	this->setFocus(Qt::ActiveWindowFocusReason);
}

void Dialog_WaveformSynthesizer::on_filter2_freq_mod_lfo_mode_combo_changed(int val)
{
	ui->comboBox_WaveformSynth_FreqMod_LFOmode_Filter_2->blockSignals(true);
	ui->comboBox_WaveformSynth_FreqMod_LFOmode_Filter_2->setCurrentIndex(val);
	ui->comboBox_WaveformSynth_FreqMod_LFOmode_Filter_2->blockSignals(false);

	filter2_freq_mod_lfo_mode = val;
	mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_FILTER2_FREQ_MOD_LFO_MODE, val);

	/* Set focus back on the Dialog */
	this->setFocus(Qt::ActiveWindowFocusReason);
}

void Dialog_WaveformSynthesizer::on_filter2_freq_mod_lfo_rate_dial_changed(int val)
{
	char text[64];

	ui->dial_WaveformSynth_FreqMod_LFOrate_Filter_2->blockSignals(true);
	ui->dial_WaveformSynth_FreqMod_LFOrate_Filter_2->setValue(val);
	ui->dial_WaveformSynth_FreqMod_LFOrate_Filter_2->blockSignals(false);

	sprintf(text, "%.2fHz",
			mod_synth_log_scale_100_float(mod_synth_get_lfo_min_frequency(),
										  mod_synth_get_lfo_max_frequency(), 10.0,
										  val));

	ui->lineEdit_WaveformSynth_FreqMod_LFOrate_Filter_2->setText(QString(text));

	waveform_freq_mod_lfo_rate = val;
	mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_FILTER2_FREQ_MOD_LFO_RATE, val);

	/* Set focus back on the Dialog */
	this->setFocus(Qt::ActiveWindowFocusReason);
}

void Dialog_WaveformSynthesizer::on_filter2_freq_mod_lfo_symmetry_dial_changed(int val)
{
	char text[64];

	ui->dial_WaveformSynth_FreqMod_LFOsymmetry_Filter_2->blockSignals(true);
	ui->dial_WaveformSynth_FreqMod_LFOsymmetry_Filter_2->setValue(val);
	ui->dial_WaveformSynth_FreqMod_LFOsymmetry_Filter_2->blockSignals(false);

	sprintf(text, "%i%c", val, '%');
	ui->lineEdit_WaveformSynth_FreqMod_LFOsymmetry_Filter_2->setText(QString(text));

	waveform_freq_mod_lfo_rate = val;
	mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_FILTER2_FREQ_MOD_LFO_SYMMETRY, val);

	/* Set focus back on the Dialog */
	this->setFocus(Qt::ActiveWindowFocusReason);
}

void Dialog_WaveformSynthesizer::on_filter2_freq_mod_level_lfo_dial_changed(int val)
{
	ui->dial_WaveformSynth_FreqModLFOLevel_Filter_2->blockSignals(true);
	ui->dial_WaveformSynth_FreqModLFOLevel_Filter_2->setValue(val);
	ui->dial_WaveformSynth_FreqModLFOLevel_Filter_2->blockSignals(false);

	ui->spinBox_WaveformSynth_FreqModLfoLevel_Filter_2->blockSignals(true);
	ui->spinBox_WaveformSynth_FreqModLfoLevel_Filter_2->setValue(val);
	ui->spinBox_WaveformSynth_FreqModLfoLevel_Filter_2->blockSignals(false);

	filter2_freq_mod_lfo_level = val;
	mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_FILTER2_FREQ_MOD_LFO_LEVEL, val);

	/* Set focus back on the Dialog */
	this->setFocus(Qt::ActiveWindowFocusReason);
}

void Dialog_WaveformSynthesizer::on_filter2_freq_mod_level_lfo_spinbox_changed(int val)
{
	on_filter2_freq_mod_level_lfo_dial_changed(val);
}

void Dialog_WaveformSynthesizer::on_filter2_freq_mod_adsr_A_slider_changed(int val)
{
	char text[64];

	ui->verticalSlider_WaveformSynth_FreqMod_AdsrA_Filter_2->blockSignals(true);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrA_Filter_2->setValue(val);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrA_Filter_2->blockSignals(false);

	sprintf(text,
			"%.2fS",
			mod_synth_log_scale_100_float(0.0,
										  mod_synth_get_adsr_max_attack_time_sec(),
										  10.0, val));

	ui->lineEdit_WaveformSynth_FreqMod_AdsrA_Filter_2->setText(QString(text));

	mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_FILTER2_FREQ_MOD_ENV_A, val);
	filter2_freq_mod_adsr_A = val;

	update_mod_filter2_freq_mod_adsr_plot.store(true);
}

void Dialog_WaveformSynthesizer::on_filter2_freq_mod_adsr_D_slider_changed(int val)
{
	char text[64];

	ui->verticalSlider_WaveformSynth_FreqMod_AdsrD_Filter_2->blockSignals(true);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrD_Filter_2->setValue(val);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrD_Filter_2->blockSignals(false);

	sprintf(text,
			"%.2fS",
			mod_synth_log_scale_100_float(0.0,
										  mod_synth_get_adsr_max_decay_time_sec(),
										  10.0, val));
	ui->lineEdit_WaveformSynth_FreqMod_AdsrD_Filter_2->setText(QString(text));

	mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_FILTER2_FREQ_MOD_ENV_D, val);
	filter2_freq_mod_adsr_D = val;

	update_mod_filter2_freq_mod_adsr_plot.store(true);
}

void Dialog_WaveformSynthesizer::on_filter2_freq_mod_adsr_S_slider_changed(int val)
{
	char text[64];

	ui->verticalSlider_WaveformSynth_FreqMod_AdsrS_Filter_2->blockSignals(true);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrS_Filter_2->setValue(val);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrS_Filter_2->blockSignals(false);

	sprintf(text, "%i%c", val, '%');

	ui->lineEdit_WaveformSynth_FreqMod_AdsrS_Filter_2->setText(QString(text));

	mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_FILTER2_FREQ_MOD_ENV_S, val);
	filter2_freq_mod_adsr_S = val;

	update_mod_filter2_freq_mod_adsr_plot.store(true);
}

void Dialog_WaveformSynthesizer::on_filter2_freq_mod_adsr_R_slider_changed(int val)
{
	char text[64];

	ui->verticalSlider_WaveformSynth_FreqMod_AdsrR_Filter_2->blockSignals(true);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrR_Filter_2->setValue(val);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrR_Filter_2->blockSignals(false);

	sprintf(text,
			"%.2fS",
			mod_synth_log_scale_100_float(0.0,
										  mod_synth_get_adsr_max_release_time_sec(),
										  10.0, val));

	ui->lineEdit_WaveformSynth_FreqMod_AdsrR_Filter_2->setText(QString(text));

	mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_FILTER2_FREQ_MOD_ENV_R, val);
	filter2_freq_mod_adsr_R = val;

	update_mod_filter2_freq_mod_adsr_plot.store(true);
}

void Dialog_WaveformSynthesizer::on_filter2_freq_mod_level_adsr_dial_changed(int val)
{
	ui->dial_WaveformSynth_FreqModAdsrLevel_Filter_2->blockSignals(true);
	ui->dial_WaveformSynth_FreqModAdsrLevel_Filter_2->setValue(val);
	ui->dial_WaveformSynth_FreqModAdsrLevel_Filter_2->blockSignals(false);

	ui->spinBox_WaveformSynth_FreqModAdsrLevel_Filter_2->blockSignals(true);
	ui->spinBox_WaveformSynth_FreqModAdsrLevel_Filter_2->setValue(val);
	ui->spinBox_WaveformSynth_FreqModAdsrLevel_Filter_2->blockSignals(false);

	filter2_freq_mod_adsr_level = val;
	mod_synth_waveform_synth_event_int(_WAVEFORM_SYNTH_EVENT, _WAVEFORM_SYNTH_FILTER2_FREQ_MOD_ENV_LEVEL, val);


	/* Set focus back on the Dialog */
	this->setFocus(Qt::ActiveWindowFocusReason);
}

void Dialog_WaveformSynthesizer::on_filter2_freq_mod_level_adsr_spinbox_changed(int val)
{
	on_filter2_freq_mod_level_adsr_dial_changed(val);
}


void Dialog_WaveformSynthesizer::on_filter2_track_filter1_checkbox_changed(bool val)
{
	ui->checkBox_WaveformSynth_Filter2FollowFilter1->blockSignals(true);

	if (val)
	{
		ui->checkBox_WaveformSynth_Filter2FollowFilter1->setCheckState(Qt::Checked);
		filter_2_follows_filter_1 = true;
		copy_filter1_to_filter2();
	}
	else
	{
		ui->checkBox_WaveformSynth_Filter2FollowFilter1->setCheckState(Qt::Unchecked);
		filter_2_follows_filter_1 = false;
	}

	ui->checkBox_WaveformSynth_Filter2FollowFilter1->blockSignals(false);

	/* Set focus back on the Dialog */
	this->setFocus(Qt::ActiveWindowFocusReason);
}


