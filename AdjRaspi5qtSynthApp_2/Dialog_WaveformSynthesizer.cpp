/**
 * @file		Dialog_WaveformSynthesizer.cpp
 *	@author		Nahum Budin
 *	@date		22-Dec-2026
 *	@version	1.0
 *
 *	@brief		Adj Waveform Synthesizer control dialog - build wave form using harmonies.
 *
 */

#include <filesystem>
#include <algorithm>
#include <cmath>

#include "Dialog_WaveformSynthesizer.h"
#include "ui_Dialog_WaveformSynth.h"

#include <filesystem>

#include "utils.h"
#include "Defs.h"

#include "GuiNavigator.h"
#include "MainWindow.h"

#include "CustomFileDialog.h"

#define _UPDATE_TIMER_PERIOD_MS 250

Dialog_WaveformSynthesizer *Dialog_WaveformSynthesizer::dialog_waveform_synthesizer_instance = nullptr;

LoadWaveformSynthesizerPresetFileThread *load_waveform_synthesizer_preset_file_thread = nullptr;
SaveWaveformSynthesizerPresetFileThread *save_waveform_synthesizer_preset_file_thread = nullptr;

QString waveform_synth_preset_file_name;

void waveform_synthesizer_control_box_event_update_ui_callback_wrapper(int evnt, uint16_t val)
{
	Dialog_WaveformSynthesizer *instance = Dialog_WaveformSynthesizer::get_instance();
	if (instance != nullptr)
	{
		instance->control_box_event_received(evnt, val);
	}
}

void SaveWaveformSynthesizerPresetFileThread::run()
{
	int res;

	QString result = QString("Preset File Saved");
	res = mod_synth_save_waveform_synthesizer_preset_file(waveform_synth_preset_file_name.toStdString());

	emit savePresetFileDone(result);
}

void LoadWaveformSynthesizerPresetFileThread::run()
{
	int res;

	QString result = QString("Preset File Loaded");
	res = mod_synth_load_waveform_synthesizer_preset_file(waveform_synth_preset_file_name.toStdString());

	emit loadPresetFileDone(result);
}


// ##############################################################################

Dialog_WaveformSynthesizer::Dialog_WaveformSynthesizer(QWidget *parent)
	: QDialog(parent), ui(new Ui::Dialog_WaveformSynth)
{
	ui->setupUi(this);

	// Prevent dialog from being deleted when closed - only hide it
	setAttribute(Qt::WA_DeleteOnClose, false);

	ui->frame_WaveformSynthMainFrame->setAutoFillBackground(true);
	ui->frame_WaveformSynthMainFrame->setStyleSheet("background-color: rgb(5, 5, 5);");

	dialog_waveform_synthesizer_instance = this;
	close_event_callback_ptr = NULL;

	// Connect signal to slot with Qt::QueuedConnection for thread-safety
	// This ensures the slot runs in the GUI thread
	connect(this, &Dialog_WaveformSynthesizer::control_box_event_signal,
			this, &Dialog_WaveformSynthesizer::handle_control_box_event,
			Qt::QueuedConnection);

	// Register control box event callback
	mod_synth_register_callback_control_box_event_update_ui(
		&waveform_synthesizer_control_box_event_update_ui_callback_wrapper);

	adsr_curve_max_attack = mod_synth_get_adsr_max_attack_time_sec();
	adsr_curve_max_decay = mod_synth_get_adsr_max_decay_time_sec();
	adsr_curve_max_sustain = 100; //%
	adsr_curve_max_release = mod_synth_get_adsr_max_release_time_sec();

	init_gui_elements();
	set_signal_slots_connections();

	update_mod_freq_mod_adsr_plot.store(true);
	update_mod_amp_mod_adsr_plot.store(true);
	update_mod_filter1_freq_mod_adsr_plot.store(true);
	update_mod_filter2_freq_mod_adsr_plot.store(true);

	harmonies_levels[0] = 100;

	// Also register with MainWindow for compatibility
	//MainWindow::get_instance()->register_active_dialog(this);

	// Fix Frames. - Currently not needed, but kept for future use.
	////ui->frame_PADsynth_Haromonies1_6->setBorderColor(_CONTROLS_COLOR_GRAY);
	////ui->frame_PADsynth_Haromonies1_6->setBorderWidth(3);

	//GuiNavigator *
	nav = GuiNavigator::get_instance();

	// Define frames for the single "tab" (tab 0)
	//QMap<int, QList<QString>> frames_per_tab;

	// All frames go under tab index 0
	frames_per_tab[0] << "General&Harmonies" << "Wave Modulations" << "Filter 1" << "Filter 2";

	// Register dialog WITHOUT a tab widget (nullptr)
	// Moved to onshow event
	nav->register_dialog(
		this,
		"Waveform Synthesizer",
		nullptr, // No tab widget
		frames_per_tab);

	nav->set_gray_frame_widgets(this, 0, 0, // tab_index = 0, frame_index = 0
								ui->frame_WaveformSynth_Waveform,
								ui->frame_WaveformSynth_TuneOffset,
								ui->frame_WaveformSynth_Presetes,
								ui->frame_WaveformSynth_Drawbars_1_6);

	nav->set_white_frame_widgets(this, 0, 0, // tab_index = 0, frame_index = 0
								 ui->frame_WaveformSynth_Drawbars_7_9,
								 nullptr,
								 nullptr,
								 nullptr);

	nav->set_gray_frame_widgets(this, 0, 1, // tab_index = 0, frame_index = 1
								ui->frame_WaveformSynth_FrequencyModulation,
								nullptr,
								nullptr,
								nullptr);

	nav->set_white_frame_widgets(this, 0, 1, // tab_index = 0, frame_index = 1
								 ui->frame_WaveformSynth_AmplitudeModulation,
								 nullptr,
								 nullptr,
								 nullptr);

	nav->set_gray_frame_widgets(this, 0, 2, // tab_index = 0, frame_index = 2
								ui->frame_WaveformSynth__Filter_1,
								nullptr,
								nullptr,
								nullptr);

	nav->set_white_frame_widgets(this, 0, 2, // tab_index = 0, frame_index = 2
								 ui->frame_WaveformSynth_Filter1_FrequencyModulation,
								 nullptr,
								 nullptr,
								 nullptr);

	nav->set_gray_frame_widgets(this, 0, 3, // tab_index = 0, frame_index = 3
								ui->frame_WaveformSynth__Filter_2,
								nullptr,
								nullptr,
								nullptr);

	nav->set_white_frame_widgets(this, 0, 3, // tab_index = 0, frame_index = 3
								 ui->frame_WaveformSynth_Filter2_FrequencyModulation,
								 nullptr,
								 nullptr,
								 nullptr);

	// Highlight the first frame
	nav->refresh_current_highlight();

	// Also register with MainWindow for compatibility
	MainWindow::get_instance()->register_active_dialog(this);

	// GUI Update timer start
	start_update_timer(_UPDATE_TIMER_PERIOD_MS);

	/* Set focus on the Dialog */
	this->setFocus(Qt::ActiveWindowFocusReason);
}

Dialog_WaveformSynthesizer::~Dialog_WaveformSynthesizer()
{
	// Reset static instance pointer when destroyed
	dialog_waveform_synthesizer_instance = nullptr;
	delete ui;
}

Dialog_WaveformSynthesizer *Dialog_WaveformSynthesizer::get_instance(QWidget *parent)
{
	if (dialog_waveform_synthesizer_instance == NULL)
	{
		dialog_waveform_synthesizer_instance = new Dialog_WaveformSynthesizer(parent);
	}
	
	return dialog_waveform_synthesizer_instance;
}

// Thread-safe function called from callback - just emits signal
void Dialog_WaveformSynthesizer::control_box_event_received(int evnt, uint16_t val)
{
	// Emit signal - Qt will queue it to run in GUI thread
	emit control_box_event_signal(evnt, val);
}

void Dialog_WaveformSynthesizer::set_signal_slots_connections()
{
	connect(ui->pushButton_WaveformSynth_Panic,
			SIGNAL(clicked()),
			this,
			SLOT(on_panic_clicked()));

	connect(ui->pushButton_WaveformSynth_PresetOpen,
			SIGNAL(clicked()),
			this,
			SLOT(on_presets_open_pushbutton_clicked()));

	connect(ui->pushButton_WaveformSynth_PresetSave,
			SIGNAL(clicked()),
			this,
			SLOT(on_presets_save_pushbutton_clicked()));
	
	// Oscilator tones controls
	connect(ui->dial_WaveformSynth_SendFilter1,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_send_filter_1_dial_changed(int)));

	connect(ui->dial_WaveformSynth_SendFilter2,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_send_filter_2_dial_changed(int)));

	connect(ui->spinBox_WaveformSynth_SendFilter1,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_send_filter_1_spinbox_changed(int)));

	connect(ui->spinBox_WaveformSynth_SendFilter2,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_send_filter_2_spinbox_changed(int)));

	connect(ui->comboBox_WaveformSynth_TuneOctave,
			SIGNAL(currentIndexChanged(int)),
			this,
			SLOT(on_detune_octave_combobox_changed(int)));

	connect(ui->comboBox_WaveformSynth_TuneSemitones,
			SIGNAL(currentIndexChanged(int)),
			this,
			SLOT(on_detune_semitones_combobox_changed(int)));

	connect(ui->comboBox_WaveformSynth_TuneCents,
			SIGNAL(currentIndexChanged(int)),
			this,
			SLOT(on_detune_cents_combobox_changed(int)));

	connect(ui->verticalSlider_WaveformSynth_Harmony_Level_1,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_harmony1_level_slider_changed(int)));

	connect(ui->verticalSlider_WaveformSynth_Harmony_Level_2,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_harmony2_level_slider_changed(int)));

	connect(ui->verticalSlider_WaveformSynth_Harmony_Level_3,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_harmony3_level_slider_changed(int)));

	connect(ui->verticalSlider_WaveformSynth_Harmony_Level_4,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_harmony4_level_slider_changed(int)));

	connect(ui->verticalSlider_WaveformSynth_Harmony_Level_5,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_harmony5_level_slider_changed(int)));

	connect(ui->verticalSlider_WaveformSynth_Harmony_Level_6,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_harmony6_level_slider_changed(int)));

	connect(ui->verticalSlider_WaveformSynth_Harmony_Level_7,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_harmony7_level_slider_changed(int)));

	connect(ui->verticalSlider_WaveformSynth_Harmony_Level_8,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_harmony8_level_slider_changed(int)));

	connect(ui->verticalSlider_WaveformSynth_Harmonies_DistortionLevel,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_harmonies_distortion_slider_changed(int)));

	connect(ui->verticalSlider_WaveformSynth_Harmonies_DetuneLevel,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_harmonies_detune_slider_changed(int)));

	connect(ui->spinBox_WaveformSynth_Harmony_Level_1,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_harmoniy1_level_spinbox_changed(int)));

	connect(ui->spinBox_WaveformSynth_Harmony_Level_2,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_harmoniy2_level_spinbox_changed(int)));

	connect(ui->spinBox_WaveformSynth_Harmony_Level_3,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_harmoniy3_level_spinbox_changed(int)));

	connect(ui->spinBox_WaveformSynth_Harmony_Level_4,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_harmoniy4_level_spinbox_changed(int)));

	connect(ui->spinBox_WaveformSynth_Harmony_Level_5,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_harmoniy5_level_spinbox_changed(int)));

	connect(ui->spinBox_WaveformSynth_Harmony_Level_6,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_harmoniy6_level_spinbox_changed(int)));

	connect(ui->spinBox_WaveformSynth_Harmony_Level_7,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_harmoniy7_level_spinbox_changed(int)));

	connect(ui->spinBox_WaveformSynth_Harmony_Level_8,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_harmoniy8_level_spinbox_changed(int)));

	connect(ui->spinBox_WaveformSynth_Harmonies_DistortionLevel,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_harmonies_distortion_spinbox_changed(int)));

	connect(ui->spinBox_WaveformSynth_Harmonies_DetuneLevel,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_harmonies_detune_spinbox_changed(int)));

	// Osc Frequency Modulation LFO
	connect(ui->comboBox_WaveformSynth_FreqMod_LFOwaveform,
			SIGNAL(currentIndexChanged(int)),
			this,
			SLOT(on_waveform_freq_mod_lfo_waveform_combobox_changed(int)));

	connect(ui->comboBox_WaveformSynth_FreqMod_LFOmode,
			SIGNAL(currentIndexChanged(int)),
			this,
			SLOT(on_waveform_freq_mod_lfo_mode_combobox_changed(int)));

	connect(ui->dial_WaveformSynth_FreqMod_LFOrate,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_waveform_freq_mod_lfo_rate_dial_changed(int)));

	connect(ui->dial_WaveformSynth_FreqMod_LFOsymmetry,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_waveform_freq_mod_lfo_symmetry_dial_changed(int)));

	connect(ui->dial_WaveformSynth_FreqModLFOLevel,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_waveform_freq_mod_lfo_level_dial_changed(int)));

	connect(ui->spinBox_WaveformSynth_FreqModLfoLevel,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_waveform_freq_mod_lfo_level_spinbox_changed(int)));

	// Osc Frequency Modulation ADSR
	connect(ui->verticalSlider_WaveformSynth_FreqMod_AdsrA,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_waveform_freq_mod_adsr_A_slider_changed(int)));

	connect(ui->verticalSlider_WaveformSynth_FreqMod_AdsrD,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_waveform_freq_mod_adsr_D_slider_changed(int)));

	connect(ui->verticalSlider_WaveformSynth_FreqMod_AdsrS,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_waveform_freq_mod_adsr_S_slider_changed(int)));

	connect(ui->verticalSlider_WaveformSynth_FreqMod_AdsrR,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_waveform_freq_mod_adsr_R_slider_changed(int)));

	connect(ui->dial_WaveformSynth_FreqModAdsrLevel,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_waveform_freq_mod_adsr_level_dial_changed(int)));

	connect(ui->spinBox_WaveformSynth_FreqModAdsrLevel,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_waveform_freq_mod_adsr_level_spinbox_changed(int)));

	// Osc Amplitude Modulation LFO
	connect(ui->comboBox_WaveformSynth_AmpMod_LFOwaveform,
			SIGNAL(currentIndexChanged(int)),
			this,
			SLOT(on_waveform_amp_mod_lfo_waveform_combobox_changed(int)));

	connect(ui->comboBox_WaveformSynth_AmpMod_LFOmode,
			SIGNAL(currentIndexChanged(int)),
			this,
			SLOT(on_waveform_amp_mod_lfo_mode_combobox_changed(int)));

	connect(ui->dial_WaveformSynth_AmpMod_LFOrate,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_waveform_amp_mod_lfo_rate_dial_changed(int)));

	connect(ui->dial_WaveformSynth_AmpMod_LFOsymmetry,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_waveform_amp_mod_lfo_symmetry_dial_changed(int)));

	connect(ui->dial_WaveformSynth_AmpModLFOLevel,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_waveform_amp_mod_lfo_level_dial_changed(int)));

	connect(ui->spinBox_WaveformSynth_AmpModLfoLevel,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_waveform_amp_mod_lfo_level_spinbox_changed(int)));

	// Osc Amplitude Modulation ADSR
	connect(ui->verticalSlider_WaveformSynth_AmpMod_AdsrA,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_waveform_amp_mod_adsr_A_slider_changed(int)));

	connect(ui->verticalSlider_WaveformSynth_AmpMod_AdsrD,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_waveform_amp_mod_adsr_D_slider_changed(int)));

	connect(ui->verticalSlider_WaveformSynth_AmpMod_AdsrS,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_waveform_amp_mod_adsr_S_slider_changed(int)));

	connect(ui->verticalSlider_WaveformSynth_AmpMod_AdsrR,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_waveform_amp_mod_adsr_R_slider_changed(int)));

	connect(ui->dial_WaveformSynth_AmpModAdsrLevel,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_waveform_amp_mod_adsr_level_dial_changed(int)));

	connect(ui->spinBox_WaveformSynth_AmpModAdsrLevel,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_waveform_amp_mod_adsr_level_spinbox_changed(int)));

	// Filter 1 controls
	connect(ui->dial_WaveformSynth_FilterFreq_1,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_filter1_freq_dial_changed(int)));

	connect(ui->dial_WaveformSynth_FilterOctave_1,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_filter1_octave_dial_changed(int)));

	connect(ui->dial_WaveformSynth_FilterQ_1,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_filter1_q_dial_changed(int)));

	connect(ui->dial_WaveformSynth_FilterKbdTrack_1,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_filter1_kbd_track_dial_changed(int)));

	connect(ui->comboBox_WaveformSynth_FilterBand_1,
			SIGNAL(currentIndexChanged(int)),
			this,
			SLOT(on_filter1_band_combo_changed(int)));

	// Filter 1 Frequency Modulation LFO controls
	connect(ui->comboBox_WaveformSynth_FreqMod_LFOwaveform_Filter_1,
			SIGNAL(currentIndexChanged(int)),
			this,
			SLOT(on_filter1_freq_mod_lfo_waveform_combo_changed(int)));

	connect(ui->comboBox_WaveformSynth_FreqMod_LFOmode_Filter_1,
			SIGNAL(currentIndexChanged(int)),
			this,
			SLOT(on_filter1_freq_mod_lfo_mode_combo_changed(int)));

	connect(ui->dial_WaveformSynth_FreqMod_LFOrate_Filter_1,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_filter1_freq_mod_lfo_rate_dial_changed(int)));

	connect(ui->dial_WaveformSynth_FreqMod_LFOsymmetry_Filter_1,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_filter1_freq_mod_lfo_symmetry_dial_changed(int)));

	connect(ui->dial_WaveformSynth_FreqModLFOLevel_Filter_1,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_filter1_freq_mod_level_lfo_dial_changed(int)));

	connect(ui->spinBox_WaveformSynth_FreqModLfoLevel_Filter_1,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_filter1_freq_mod_level_lfo_spinbox_changed(int)));

	// Filter 1 Frequency Modulation ADSR controls
	connect(ui->verticalSlider_WaveformSynth_FreqMod_AdsrA_Filter_1,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_filter1_freq_mod_adsr_A_slider_changed(int)));

	connect(ui->verticalSlider_WaveformSynth_FreqMod_AdsrD_Filter_1,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_filter1_freq_mod_adsr_D_slider_changed(int)));

	connect(ui->verticalSlider_WaveformSynth_FreqMod_AdsrS_Filter_1,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_filter1_freq_mod_adsr_S_slider_changed(int)));

	connect(ui->verticalSlider_WaveformSynth_FreqMod_AdsrR_Filter_1,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_filter1_freq_mod_adsr_R_slider_changed(int)));
	
	connect(ui->dial_WaveformSynth_FreqModAdsrLevel_Filter_1,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_filter1_freq_mod_level_adsr_dial_changed(int)));

	connect(ui->spinBox_WaveformSynth_FreqModAdsrLevel_Filter_1,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_filter1_freq_mod_level_adsr_spinbox_changed(int)));

	// Filter 2 controls
	connect(ui->dial_WaveformSynth_FilterFreq_2,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_filter2_freq_dial_changed(int)));

	connect(ui->dial_WaveformSynth_FilterOctave_2,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_filter2_octave_dial_changed(int)));

	connect(ui->dial_WaveformSynth_FilterQ_2,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_filter2_q_dial_changed(int)));

	connect(ui->dial_WaveformSynth_FilterKbdTrack_2,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_filter2_kbd_track_dial_changed(int)));

	connect(ui->comboBox_WaveformSynth_FilterBand_2,
			SIGNAL(currentIndexChanged(int)),
			this,
			SLOT(on_filter2_band_combo_changed(int)));

	// Filter 2 Frequency Modulation LFO controls
	connect(ui->comboBox_WaveformSynth_FreqMod_LFOwaveform_Filter_2,
			SIGNAL(currentIndexChanged(int)),
			this,
			SLOT(on_filter2_freq_mod_lfo_waveform_combo_changed(int)));

	connect(ui->comboBox_WaveformSynth_FreqMod_LFOmode_Filter_2,
			SIGNAL(currentIndexChanged(int)),
			this,
			SLOT(on_filter2_freq_mod_lfo_mode_combo_changed(int)));

	connect(ui->dial_WaveformSynth_FreqMod_LFOrate_Filter_2,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_filter2_freq_mod_lfo_rate_dial_changed(int)));

	connect(ui->dial_WaveformSynth_FreqMod_LFOsymmetry_Filter_2,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_filter2_freq_mod_lfo_symmetry_dial_changed(int)));

	connect(ui->dial_WaveformSynth_FreqModLFOLevel_Filter_2,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_filter2_freq_mod_level_lfo_dial_changed(int)));

	connect(ui->spinBox_WaveformSynth_FreqModLfoLevel_Filter_2,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_filter2_freq_mod_level_lfo_spinbox_changed(int)));

	// Filter 2 Frequency Modulation ADSR controls
	

	connect(ui->dial_WaveformSynth_FreqModAdsrLevel_Filter_2,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_filter2_freq_mod_level_adsr_dial_changed(int)));

	connect(ui->spinBox_WaveformSynth_FreqModAdsrLevel_Filter_2,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_filter2_freq_mod_level_adsr_spinbox_changed(int)));

	connect(ui->verticalSlider_WaveformSynth_FreqMod_AdsrA_Filter_2,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_filter2_freq_mod_adsr_A_slider_changed(int)));

	connect(ui->verticalSlider_WaveformSynth_FreqMod_AdsrD_Filter_2,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_filter2_freq_mod_adsr_D_slider_changed(int)));

	connect(ui->verticalSlider_WaveformSynth_FreqMod_AdsrS_Filter_2,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_filter2_freq_mod_adsr_S_slider_changed(int)));

	connect(ui->verticalSlider_WaveformSynth_FreqMod_AdsrR_Filter_2,
			SIGNAL(valueChanged(int)),
			this,
			SLOT(on_filter2_freq_mod_adsr_R_slider_changed(int)));

	connect(ui->checkBox_WaveformSynth_Filter2FollowFilter1,
			SIGNAL(toggled(bool)),
			this,
			SLOT(on_filter2_track_filter1_checkbox_changed(bool)));
	
}

void Dialog_WaveformSynthesizer::start_update_timer(int interval)
{
	QTimer *timer = new QTimer(this);
	connect(timer, SIGNAL(timeout()), this, SLOT(update_gui()));
	timer->start(interval);
}

void Dialog_WaveformSynthesizer::update_gui()
{
	char text[64];
	
	// Don't update if dialog is not visible
	if (!isVisible())
	{
		return;
	}

	//if (update_waveform_plot_flag)
	//{
		update_waveform_plot();
		update_waveform_plot_flag = false;
	//}

	//if (update_mod_freq_mod_adsr_plot.load())
	//{
		refresh_adsr_curve_view(waveform_freq_mod_adsr, ui->widget_WaveformSynth_FreqMod_ADSRplot);
		update_mod_freq_mod_adsr_plot.store(false);
	//}

	//if (update_mod_amp_mod_adsr_plot.load())
	//{
		refresh_adsr_curve_view(waveform_amp_mod_adsr, ui->widget_WaveformSynth_AmpMod_ADSRplot);
		update_mod_amp_mod_adsr_plot.store(false);
	//}

	//if (update_mod_filter1_freq_mod_adsr_plot.load())
	//{
		refresh_adsr_curve_view(filter1_freq_mod_adsr, ui->widget_WaveformSynth_FreqMod_ADSRplot_Filter_1);
		update_mod_filter1_freq_mod_adsr_plot.store(false);
	//}

	//if (update_mod_filter2_freq_mod_adsr_plot.load())
	//{
		refresh_adsr_curve_view(filter2_freq_mod_adsr, ui->widget_WaveformSynth_FreqMod_ADSRplot_Filter_2);
		update_mod_filter2_freq_mod_adsr_plot.store(false);
	//}

	ui->dial_WaveformSynth_SendFilter1->blockSignals(true);
	ui->spinBox_WaveformSynth_SendFilter1->blockSignals(true);
	send_filter_1_level = mod_synth_get_waveform_synth_int_param(_WAVEFORM_SYNTH_FILTER_SEND_1);
	ui->dial_WaveformSynth_SendFilter1->setValue(send_filter_1_level);
	ui->spinBox_WaveformSynth_SendFilter1->setValue(send_filter_1_level);
	ui->dial_WaveformSynth_SendFilter1->blockSignals(false);
	ui->spinBox_WaveformSynth_SendFilter1->blockSignals(false);

	ui->dial_WaveformSynth_SendFilter2->blockSignals(true);
	ui->spinBox_WaveformSynth_SendFilter2->blockSignals(true);
	send_filter_2_level = mod_synth_get_waveform_synth_int_param(_WAVEFORM_SYNTH_FILTER_SEND_2);
	ui->dial_WaveformSynth_SendFilter2->setValue(send_filter_2_level);
	ui->spinBox_WaveformSynth_SendFilter2->setValue(send_filter_2_level);
	ui->dial_WaveformSynth_SendFilter2->blockSignals(false);
	ui->spinBox_WaveformSynth_SendFilter2->blockSignals(false);

	ui->comboBox_WaveformSynth_TuneOctave->blockSignals(true);
	tune_octave = mod_synth_get_waveform_synth_int_param(_WAVEFORM_SYNTH_DETUNE_OCTAVE);
	ui->comboBox_WaveformSynth_TuneOctave->setCurrentIndex(tune_octave - _OSC_DETUNE_MIN_OCTAVE);
	ui->comboBox_WaveformSynth_TuneOctave->blockSignals(false);

	ui->comboBox_WaveformSynth_TuneSemitones->blockSignals(true);
	tune_semitones = mod_synth_get_waveform_synth_int_param(_WAVEFORM_SYNTH_DETUNE_SEMITONES);
	ui->comboBox_WaveformSynth_TuneSemitones->setCurrentIndex(tune_semitones - _OSC_DETUNE_MIN_SEMITONES);
	ui->comboBox_WaveformSynth_TuneSemitones->blockSignals(false);

	ui->comboBox_WaveformSynth_TuneCents->blockSignals(true);
	tune_cents = mod_synth_get_waveform_synth_int_param(_WAVEFORM_SYNTH_DETUNE_CENTS);
	ui->comboBox_WaveformSynth_TuneCents->setCurrentIndex(tune_cents - (int)(_OSC_DETUNE_MIN_CENTS * 4.f));
	ui->comboBox_WaveformSynth_TuneCents->blockSignals(false);

	ui->verticalSlider_WaveformSynth_Harmony_Level_1->blockSignals(true);
	ui->spinBox_WaveformSynth_Harmony_Level_1->blockSignals(true);
	harmonies_levels[0] = mod_synth_get_waveform_synth_int_param(_WAVEFORM_SYNTH_HARMONY_LEVEL_1);
	ui->verticalSlider_WaveformSynth_Harmony_Level_1->setValue(harmonies_levels[0]);
	ui->spinBox_WaveformSynth_Harmony_Level_1->setValue(harmonies_levels[0]);
	ui->verticalSlider_WaveformSynth_Harmony_Level_1->blockSignals(false);
	ui->spinBox_WaveformSynth_Harmony_Level_1->blockSignals(false);
	
	ui->verticalSlider_WaveformSynth_Harmony_Level_2->blockSignals(true);
	ui->spinBox_WaveformSynth_Harmony_Level_2->blockSignals(true);
	harmonies_levels[1] = mod_synth_get_waveform_synth_int_param(_WAVEFORM_SYNTH_HARMONY_LEVEL_2);
	ui->verticalSlider_WaveformSynth_Harmony_Level_2->setValue(harmonies_levels[1]);
	ui->spinBox_WaveformSynth_Harmony_Level_2->setValue(harmonies_levels[1]);
	ui->verticalSlider_WaveformSynth_Harmony_Level_2->blockSignals(false);
	ui->spinBox_WaveformSynth_Harmony_Level_2->blockSignals(false);

	ui->verticalSlider_WaveformSynth_Harmony_Level_3->blockSignals(true);
	ui->spinBox_WaveformSynth_Harmony_Level_3->blockSignals(true);
	harmonies_levels[2] = mod_synth_get_waveform_synth_int_param(_WAVEFORM_SYNTH_HARMONY_LEVEL_3);
	ui->verticalSlider_WaveformSynth_Harmony_Level_3->setValue(harmonies_levels[2]);
	ui->spinBox_WaveformSynth_Harmony_Level_3->setValue(harmonies_levels[2]);
	ui->verticalSlider_WaveformSynth_Harmony_Level_3->blockSignals(false);
	ui->spinBox_WaveformSynth_Harmony_Level_3->blockSignals(false);

	ui->verticalSlider_WaveformSynth_Harmony_Level_4->blockSignals(true);
	ui->spinBox_WaveformSynth_Harmony_Level_4->blockSignals(true);
	harmonies_levels[3] = mod_synth_get_waveform_synth_int_param(_WAVEFORM_SYNTH_HARMONY_LEVEL_4);
	ui->verticalSlider_WaveformSynth_Harmony_Level_4->setValue(harmonies_levels[3]);
	ui->spinBox_WaveformSynth_Harmony_Level_4->setValue(harmonies_levels[3]);
	ui->verticalSlider_WaveformSynth_Harmony_Level_4->blockSignals(false);
	ui->spinBox_WaveformSynth_Harmony_Level_4->blockSignals(false);

	ui->verticalSlider_WaveformSynth_Harmony_Level_5->blockSignals(true);
	ui->spinBox_WaveformSynth_Harmony_Level_5->blockSignals(true);
	harmonies_levels[4] = mod_synth_get_waveform_synth_int_param(_WAVEFORM_SYNTH_HARMONY_LEVEL_5);
	ui->verticalSlider_WaveformSynth_Harmony_Level_5->setValue(harmonies_levels[4]);
	ui->spinBox_WaveformSynth_Harmony_Level_5->setValue(harmonies_levels[4]);
	ui->verticalSlider_WaveformSynth_Harmony_Level_5->blockSignals(false);
	ui->spinBox_WaveformSynth_Harmony_Level_5->blockSignals(false);

	ui->verticalSlider_WaveformSynth_Harmony_Level_6->blockSignals(true);
	ui->spinBox_WaveformSynth_Harmony_Level_6->blockSignals(true);
	harmonies_levels[5] = mod_synth_get_waveform_synth_int_param(_WAVEFORM_SYNTH_HARMONY_LEVEL_6);
	ui->verticalSlider_WaveformSynth_Harmony_Level_6->setValue(harmonies_levels[5]);
	ui->spinBox_WaveformSynth_Harmony_Level_6->setValue(harmonies_levels[5]);	
	ui->verticalSlider_WaveformSynth_Harmony_Level_6->blockSignals(false);
	ui->spinBox_WaveformSynth_Harmony_Level_6->blockSignals(false);

	ui->verticalSlider_WaveformSynth_Harmony_Level_7->blockSignals(true);
	ui->spinBox_WaveformSynth_Harmony_Level_7->blockSignals(true);
	harmonies_levels[6] = mod_synth_get_waveform_synth_int_param(_WAVEFORM_SYNTH_HARMONY_LEVEL_7);
	ui->verticalSlider_WaveformSynth_Harmony_Level_7->setValue(harmonies_levels[6]);
	ui->spinBox_WaveformSynth_Harmony_Level_7->setValue(harmonies_levels[6]);
	ui->verticalSlider_WaveformSynth_Harmony_Level_7->blockSignals(false);
	ui->spinBox_WaveformSynth_Harmony_Level_7->blockSignals(false);

	ui->verticalSlider_WaveformSynth_Harmony_Level_8->blockSignals(true);
	ui->spinBox_WaveformSynth_Harmony_Level_8->blockSignals(true);
	harmonies_levels[7] = mod_synth_get_waveform_synth_int_param(_WAVEFORM_SYNTH_HARMONY_LEVEL_8);
	ui->verticalSlider_WaveformSynth_Harmony_Level_8->setValue(harmonies_levels[7]);
	ui->spinBox_WaveformSynth_Harmony_Level_8->setValue(harmonies_levels[7]);
	ui->verticalSlider_WaveformSynth_Harmony_Level_8->blockSignals(false);
	ui->spinBox_WaveformSynth_Harmony_Level_8->blockSignals(false);

	ui->verticalSlider_WaveformSynth_Harmonies_DistortionLevel->blockSignals(true);
	ui->spinBox_WaveformSynth_Harmonies_DistortionLevel->blockSignals(true);
	harmonies_distortion = mod_synth_get_waveform_synth_int_param(_WAVEFORM_SYNTH_HARMONY_DISTORTION);
	ui->verticalSlider_WaveformSynth_Harmonies_DistortionLevel->setValue(harmonies_distortion);
	ui->spinBox_WaveformSynth_Harmonies_DistortionLevel->setValue(harmonies_distortion);
	ui->spinBox_WaveformSynth_Harmonies_DistortionLevel->blockSignals(false);
	ui->verticalSlider_WaveformSynth_Harmonies_DistortionLevel->blockSignals(false);

	ui->verticalSlider_WaveformSynth_Harmonies_DetuneLevel->blockSignals(true);
	ui->spinBox_WaveformSynth_Harmonies_DetuneLevel->blockSignals(true);
	harmonies_detune = mod_synth_get_waveform_synth_int_param(_WAVEFORM_SYNTH_HARMONY_DETUNE);
	ui->verticalSlider_WaveformSynth_Harmonies_DetuneLevel->setValue(harmonies_detune);
	ui->spinBox_WaveformSynth_Harmonies_DetuneLevel->setValue(harmonies_detune);
	ui->spinBox_WaveformSynth_Harmonies_DetuneLevel->blockSignals(false);
	ui->verticalSlider_WaveformSynth_Harmonies_DetuneLevel->blockSignals(false);

	ui->verticalSlider_WaveformSynth_FreqMod_AdsrA->blockSignals(true);
	waveform_freq_mod_adsr_A = mod_synth_get_waveform_synth_int_param(_WAVEFORM_SYNTH_FREQ_MOD_ENV_A);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrA->setValue(waveform_freq_mod_adsr_A);
	sprintf(text,
			"%.2fS",
			mod_synth_log_scale_100_float(0.0,
										  mod_synth_get_adsr_max_attack_time_sec(),
										  10.0, waveform_freq_mod_adsr_A));
	ui->lineEdit_WaveformSynth_FreqMod_AdsrA->setText(text);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrA->blockSignals(false);

	ui->verticalSlider_WaveformSynth_FreqMod_AdsrD->blockSignals(true);
	waveform_freq_mod_adsr_D = mod_synth_get_waveform_synth_int_param(_WAVEFORM_SYNTH_FREQ_MOD_ENV_D);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrD->setValue(waveform_freq_mod_adsr_D);
	sprintf(text,
			"%.2fS",
			mod_synth_log_scale_100_float(0.0,
										  mod_synth_get_adsr_max_decay_time_sec(),
										  10.0, waveform_freq_mod_adsr_D));
	ui->lineEdit_WaveformSynth_FreqMod_AdsrD->setText(text);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrD->blockSignals(false);

	ui->verticalSlider_WaveformSynth_FreqMod_AdsrS->blockSignals(true);
	waveform_freq_mod_adsr_S = mod_synth_get_waveform_synth_int_param(_WAVEFORM_SYNTH_FREQ_MOD_ENV_S);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrS->setValue(waveform_freq_mod_adsr_S);
	sprintf(text, "%i%c", waveform_freq_mod_adsr_S, '%');
	ui->lineEdit_WaveformSynth_FreqMod_AdsrS->setText(text);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrS->blockSignals(false);

	ui->verticalSlider_WaveformSynth_FreqMod_AdsrR->blockSignals(true);
	waveform_freq_mod_adsr_R = mod_synth_get_waveform_synth_int_param(_WAVEFORM_SYNTH_FREQ_MOD_ENV_R);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrR->setValue(waveform_freq_mod_adsr_R);
	sprintf(text,
			"%.2fS",
			mod_synth_log_scale_100_float(0.0,
										  mod_synth_get_adsr_max_release_time_sec(),
										  10.0, waveform_freq_mod_adsr_R));
	ui->lineEdit_WaveformSynth_FreqMod_AdsrR->setText(text);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrR->blockSignals(false);

	ui->dial_WaveformSynth_FreqModAdsrLevel->blockSignals(true);
	ui->spinBox_WaveformSynth_FreqModAdsrLevel->blockSignals(true);
	waveform_freq_mod_adsr_level = mod_synth_get_waveform_synth_int_param(_WAVEFORM_SYNTH_FREQ_MOD_ENV_LEVEL);
	ui->dial_WaveformSynth_FreqModAdsrLevel->setValue(waveform_freq_mod_adsr_level);
	ui->spinBox_WaveformSynth_FreqModAdsrLevel->setValue(waveform_freq_mod_adsr_level);
	ui->dial_WaveformSynth_FreqModAdsrLevel->blockSignals(false);
	ui->spinBox_WaveformSynth_FreqModAdsrLevel->blockSignals(false);

	ui->dial_WaveformSynth_FreqModLFOLevel->blockSignals(true);
	ui->spinBox_WaveformSynth_FreqModLfoLevel->blockSignals(true);
	waveform_freq_mod_lfo_level = mod_synth_get_waveform_synth_int_param(_WAVEFORM_SYNTH_FREQ_MOD_LFO_LEVEL);
	ui->dial_WaveformSynth_FreqModLFOLevel->setValue(waveform_freq_mod_lfo_level);
	ui->spinBox_WaveformSynth_FreqModLfoLevel->setValue(waveform_freq_mod_lfo_level);
	ui->dial_WaveformSynth_FreqModLFOLevel->blockSignals(false);
	ui->spinBox_WaveformSynth_FreqModLfoLevel->blockSignals(false);

	ui->dial_WaveformSynth_FreqMod_LFOsymmetry->blockSignals(true);
	waveform_freq_mod_lfo_symmetry = mod_synth_get_waveform_synth_int_param(_WAVEFORM_SYNTH_FREQ_MOD_LFO_SYMMETRY);
	ui->dial_WaveformSynth_FreqMod_LFOsymmetry->setValue(waveform_freq_mod_lfo_symmetry);
	sprintf(text, "%i%c", waveform_freq_mod_lfo_symmetry, '%');
	ui->lineEdit_WaveformSynth_FreqMod_LFOsymmetry->setText(text);
	ui->dial_WaveformSynth_FreqMod_LFOsymmetry->blockSignals(false);

	ui->dial_WaveformSynth_FreqMod_LFOrate->blockSignals(true);
	waveform_freq_mod_lfo_rate = mod_synth_get_waveform_synth_int_param(_WAVEFORM_SYNTH_FREQ_MOD_LFO_RATE);
	ui->dial_WaveformSynth_FreqMod_LFOrate->setValue(waveform_freq_mod_lfo_rate);
	sprintf(text, "%.2fHz",
			mod_synth_log_scale_100_float(mod_synth_get_lfo_min_frequency(),
										  mod_synth_get_lfo_max_frequency(), 10.0,
										  waveform_freq_mod_lfo_rate));
	ui->lineEdit_WaveformSynth_FreqMod_LFOrate->setText(text);
	ui->dial_WaveformSynth_FreqMod_LFOrate->blockSignals(false);

	ui->comboBox_WaveformSynth_FreqMod_LFOwaveform->blockSignals(true);
	waveform_freq_mod_lfo_waveform = mod_synth_get_waveform_synth_int_param(_WAVEFORM_SYNTH_FREQ_MOD_LFO_WAVEFORM);
	ui->comboBox_WaveformSynth_FreqMod_LFOwaveform->setCurrentIndex(waveform_freq_mod_lfo_waveform);
	ui->comboBox_WaveformSynth_FreqMod_LFOwaveform->blockSignals(false);

	ui->comboBox_WaveformSynth_FreqMod_LFOmode->blockSignals(true);
	waveform_freq_mod_lfo_mode = mod_synth_get_waveform_synth_int_param(_WAVEFORM_SYNTH_FREQ_MOD_LFO_MODE) - _LFO_1;
	ui->comboBox_WaveformSynth_FreqMod_LFOmode->setCurrentIndex(waveform_freq_mod_lfo_mode);
	ui->comboBox_WaveformSynth_FreqMod_LFOmode->blockSignals(false);

	ui->verticalSlider_WaveformSynth_AmpMod_AdsrA->blockSignals(true);
	waveform_amp_mod_adsr_A = mod_synth_get_waveform_synth_int_param(_WAVEFORM_SYNTH_AMP_MOD_ENV_A);
	ui->verticalSlider_WaveformSynth_AmpMod_AdsrA->setValue(waveform_amp_mod_adsr_A);
	sprintf(text,
			"%.2fS",
			mod_synth_log_scale_100_float(0.0,
										  mod_synth_get_adsr_max_attack_time_sec(),
										  10.0, waveform_amp_mod_adsr_A));
	ui->lineEdit_WaveformSynth_AmpMod_AdsrA->setText(text);
	ui->verticalSlider_WaveformSynth_AmpMod_AdsrA->blockSignals(false);

	ui->verticalSlider_WaveformSynth_AmpMod_AdsrD->blockSignals(true);
	waveform_amp_mod_adsr_D = mod_synth_get_waveform_synth_int_param(_WAVEFORM_SYNTH_AMP_MOD_ENV_D);
	ui->verticalSlider_WaveformSynth_AmpMod_AdsrD->setValue(waveform_amp_mod_adsr_D);
	sprintf(text,
			"%.2fS",
			mod_synth_log_scale_100_float(0.0,
										  mod_synth_get_adsr_max_decay_time_sec(),
										  10.0, waveform_amp_mod_adsr_D));
	ui->lineEdit_WaveformSynth_AmpMod_AdsrD->setText(text);
	ui->verticalSlider_WaveformSynth_AmpMod_AdsrD->blockSignals(false);

	ui->verticalSlider_WaveformSynth_AmpMod_AdsrS->blockSignals(true);
	waveform_amp_mod_adsr_S = mod_synth_get_waveform_synth_int_param(_WAVEFORM_SYNTH_AMP_MOD_ENV_S);
	ui->verticalSlider_WaveformSynth_AmpMod_AdsrS->setValue(waveform_amp_mod_adsr_S);
	sprintf(text, "%i%c", waveform_amp_mod_adsr_S, '%');
	ui->verticalSlider_WaveformSynth_AmpMod_AdsrS->blockSignals(false);

	ui->verticalSlider_WaveformSynth_AmpMod_AdsrR->blockSignals(true);
	waveform_amp_mod_adsr_R = mod_synth_get_waveform_synth_int_param(_WAVEFORM_SYNTH_AMP_MOD_ENV_R);
	ui->verticalSlider_WaveformSynth_AmpMod_AdsrR->setValue(waveform_amp_mod_adsr_R);
	sprintf(text,
			"%.2fS",
			mod_synth_log_scale_100_float(0.0,
										  mod_synth_get_adsr_max_release_time_sec(),
										  10.0, waveform_amp_mod_adsr_R));
	ui->lineEdit_WaveformSynth_AmpMod_AdsrR->setText(text);
	ui->verticalSlider_WaveformSynth_AmpMod_AdsrR->blockSignals(false);

	ui->dial_WaveformSynth_AmpModAdsrLevel->blockSignals(true);
	ui->spinBox_WaveformSynth_AmpModAdsrLevel->blockSignals(true);
	waveform_amp_mod_adsr_level = mod_synth_get_waveform_synth_int_param(_WAVEFORM_SYNTH_AMP_MOD_ENV_LEVEL);
	ui->dial_WaveformSynth_AmpModAdsrLevel->setValue(waveform_amp_mod_adsr_level);
	ui->spinBox_WaveformSynth_AmpModAdsrLevel->setValue(waveform_amp_mod_adsr_level);
	ui->dial_WaveformSynth_AmpModAdsrLevel->blockSignals(false);
	ui->spinBox_WaveformSynth_AmpModAdsrLevel->blockSignals(false);

	ui->dial_WaveformSynth_AmpModLFOLevel->blockSignals(true);
	ui->spinBox_WaveformSynth_AmpModLfoLevel->blockSignals(true);
	waveform_amp_mod_lfo_level = mod_synth_get_waveform_synth_int_param(_WAVEFORM_SYNTH_AMP_MOD_LFO_LEVEL);
	ui->dial_WaveformSynth_AmpModLFOLevel->setValue(waveform_amp_mod_lfo_level);
	ui->spinBox_WaveformSynth_AmpModLfoLevel->setValue(waveform_amp_mod_lfo_level);
	ui->dial_WaveformSynth_AmpModLFOLevel->blockSignals(false);
	ui->spinBox_WaveformSynth_AmpModLfoLevel->blockSignals(false);

	ui->dial_WaveformSynth_AmpMod_LFOsymmetry->blockSignals(true);
	waveform_amp_mod_lfo_symmetry = mod_synth_get_waveform_synth_int_param(_WAVEFORM_SYNTH_AMP_MOD_LFO_SYMMETRY);
	ui->dial_WaveformSynth_AmpMod_LFOsymmetry->setValue(waveform_amp_mod_lfo_symmetry);
	sprintf(text, "%i%c", waveform_amp_mod_lfo_symmetry, '%');
	ui->lineEdit_WaveformSynth_AmpMod_LFOsymmetry->setText(text);
	ui->dial_WaveformSynth_AmpMod_LFOsymmetry->blockSignals(false);

	ui->dial_WaveformSynth_AmpMod_LFOrate->blockSignals(true);
	waveform_amp_mod_lfo_rate = mod_synth_get_waveform_synth_int_param(_WAVEFORM_SYNTH_AMP_MOD_LFO_RATE);
	ui->dial_WaveformSynth_AmpMod_LFOrate->setValue(waveform_amp_mod_lfo_rate);
	sprintf(text, "%.2fHz",
			mod_synth_log_scale_100_float(mod_synth_get_lfo_min_frequency(),
										  mod_synth_get_lfo_max_frequency(), 10.0,
										  waveform_amp_mod_lfo_rate));
	ui->lineEdit_WaveformSynth_AmpMod_LFOrate->setText(text);
	ui->dial_WaveformSynth_AmpMod_LFOrate->blockSignals(false);

	ui->comboBox_WaveformSynth_AmpMod_LFOwaveform->blockSignals(true);
	waveform_amp_mod_lfo_waveform = mod_synth_get_waveform_synth_int_param(_WAVEFORM_SYNTH_AMP_MOD_LFO_WAVEFORM);
	ui->comboBox_WaveformSynth_AmpMod_LFOwaveform->setCurrentIndex(waveform_amp_mod_lfo_waveform);
	ui->comboBox_WaveformSynth_AmpMod_LFOwaveform->blockSignals(false);

	ui->comboBox_WaveformSynth_AmpMod_LFOmode->blockSignals(true);
	waveform_amp_mod_lfo_mode = mod_synth_get_waveform_synth_int_param(_WAVEFORM_SYNTH_AMP_MOD_LFO_MODE) - _LFO_2;
	ui->comboBox_WaveformSynth_AmpMod_LFOmode->setCurrentIndex(waveform_amp_mod_lfo_mode);
	ui->comboBox_WaveformSynth_AmpMod_LFOmode->blockSignals(false);

	ui->dial_WaveformSynth_FilterFreq_1->blockSignals(true);
	filter1_frequency_entry = mod_synth_get_waveform_synth_int_param(_WAVEFORM_SYNTH_FILTER1_FREQ);
	ui->dial_WaveformSynth_FilterFreq_1->setValue(filter1_frequency_entry);
	sprintf(text,
			"%.1f Hz",
			mod_synth_get_filter_min_center_freq() +
				(mod_synth_get_filter_max_center_freq() -
				 mod_synth_get_filter_min_center_freq()) *
					filter1_frequency_entry / 100.0f);
	ui->lineEdit_WaveformSynth_FilterFreq_1->setText(text);
	ui->dial_WaveformSynth_FilterFreq_1->blockSignals(false);

	ui->dial_WaveformSynth_FilterOctave_1->blockSignals(true);
	filter1_octave_entry = mod_synth_get_waveform_synth_int_param(_WAVEFORM_SYNTH_FILTER1_OCT);
	ui->dial_WaveformSynth_FilterOctave_1->setValue(filter1_octave_entry);
	sprintf(text,
			"%.4f",
			filter1_octave_entry * 6.9999f / 100.0f);
	ui->lineEdit_WaveformSynth_FilterOctave_1->setText(text);
	ui->dial_WaveformSynth_FilterOctave_1->blockSignals(false);

	ui->dial_WaveformSynth_FilterQ_1->blockSignals(true);
	filter1_q_entry = mod_synth_get_waveform_synth_int_param(_WAVEFORM_SYNTH_FILTER1_Q);
	ui->dial_WaveformSynth_FilterQ_1->setValue(filter1_q_entry);
	sprintf(text,
			"%.1f",
			mod_synth_get_filter_min_Q() +
				(mod_synth_get_filter_max_Q() -
				 mod_synth_get_filter_min_Q()) *
					filter1_q_entry / 100.0f);
	ui->lineEdit_WaveformSynth_FilterQ_1->setText(text);
	ui->dial_WaveformSynth_FilterQ_1->blockSignals(false);

	ui->dial_WaveformSynth_FilterKbdTrack_1->blockSignals(true);
	filter1_keyboard_track = mod_synth_get_waveform_synth_int_param(_WAVEFORM_SYNTH_FILTER1_KBD_TRACK);
	ui->dial_WaveformSynth_FilterKbdTrack_1->setValue(filter1_keyboard_track);
	ui->lineEdit_WaveformSynth_FilterKbdTrack_1->setText(QString::number(filter1_keyboard_track));
	ui->dial_WaveformSynth_FilterKbdTrack_1->blockSignals(false);

	ui->comboBox_WaveformSynth_FilterBand_1->blockSignals(true);
	filter1_band = mod_synth_get_waveform_synth_int_param(_WAVEFORM_SYNTH_FILTER1_BAND);
	ui->comboBox_WaveformSynth_FilterBand_1->setCurrentIndex(filter1_band);
	ui->comboBox_WaveformSynth_FilterBand_1->blockSignals(false);

	ui->verticalSlider_WaveformSynth_FreqMod_AdsrA_Filter_1->blockSignals(true);
	filter1_freq_mod_adsr_A = mod_synth_get_waveform_synth_int_param(_WAVEFORM_SYNTH_FILTER1_FREQ_MOD_ENV_A);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrA_Filter_1->setValue(filter1_freq_mod_adsr_A);
	sprintf(text,
			"%.2fS",
			mod_synth_log_scale_100_float(0.0,
										  mod_synth_get_adsr_max_attack_time_sec(),
										  10.0, filter1_freq_mod_adsr_A));
	ui->lineEdit_WaveformSynth_FreqMod_AdsrA_Filter_1->setText(text);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrA_Filter_1->blockSignals(false);

	ui->verticalSlider_WaveformSynth_FreqMod_AdsrD_Filter_1->blockSignals(true);
	filter1_freq_mod_adsr_D = mod_synth_get_waveform_synth_int_param(_WAVEFORM_SYNTH_FILTER1_FREQ_MOD_ENV_D);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrD_Filter_1->setValue(filter1_freq_mod_adsr_D);
	sprintf(text,
			"%.2fS",
			mod_synth_log_scale_100_float(0.0,
										  mod_synth_get_adsr_max_decay_time_sec(),
										  10.0, filter1_freq_mod_adsr_D));
	ui->lineEdit_WaveformSynth_FreqMod_AdsrD_Filter_1->setText(text);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrD_Filter_1->blockSignals(false);

	ui->verticalSlider_WaveformSynth_FreqMod_AdsrS_Filter_1->blockSignals(true);
	filter1_freq_mod_adsr_S = mod_synth_get_waveform_synth_int_param(_WAVEFORM_SYNTH_FILTER1_FREQ_MOD_ENV_S);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrS_Filter_1->setValue(filter1_freq_mod_adsr_S);
	sprintf(text, "%i%c", filter1_freq_mod_adsr_S, '%');
	ui->lineEdit_WaveformSynth_FreqMod_AdsrS_Filter_1->setText(text);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrS_Filter_1->blockSignals(false);

	ui->verticalSlider_WaveformSynth_FreqMod_AdsrR_Filter_1->blockSignals(true);
	filter1_freq_mod_adsr_R = mod_synth_get_waveform_synth_int_param(_WAVEFORM_SYNTH_FILTER1_FREQ_MOD_ENV_R);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrR_Filter_1->setValue(filter1_freq_mod_adsr_R);
	sprintf(text,
			"%.2fS",
			mod_synth_log_scale_100_float(0.0,
										  mod_synth_get_adsr_max_release_time_sec(),
										  10.0, filter1_freq_mod_adsr_R));
	ui->lineEdit_WaveformSynth_FreqMod_AdsrR_Filter_1->setText(text);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrR_Filter_1->blockSignals(false);

	ui->dial_WaveformSynth_FreqModAdsrLevel_Filter_1->blockSignals(true);
	ui->spinBox_WaveformSynth_FreqModAdsrLevel_Filter_1->blockSignals(true);
	filter1_freq_mod_adsr_level = mod_synth_get_waveform_synth_int_param(_WAVEFORM_SYNTH_FILTER1_FREQ_MOD_ENV_LEVEL);
	ui->dial_WaveformSynth_FreqModAdsrLevel_Filter_1->setValue(filter1_freq_mod_adsr_level);
	ui->spinBox_WaveformSynth_FreqModAdsrLevel_Filter_1->setValue(filter1_freq_mod_adsr_level);
	ui->dial_WaveformSynth_FreqModAdsrLevel_Filter_1->blockSignals(false);
	ui->spinBox_WaveformSynth_FreqModAdsrLevel_Filter_1->blockSignals(false);

	ui->dial_WaveformSynth_FreqModLFOLevel_Filter_1->blockSignals(true);
	ui->spinBox_WaveformSynth_FreqModLfoLevel_Filter_1->blockSignals(true);
	filter1_freq_mod_lfo_level = mod_synth_get_waveform_synth_int_param(_WAVEFORM_SYNTH_FILTER1_FREQ_MOD_LFO_LEVEL);
	ui->dial_WaveformSynth_FreqModLFOLevel_Filter_1->setValue(filter1_freq_mod_lfo_level);
	ui->spinBox_WaveformSynth_FreqModLfoLevel_Filter_1->setValue(filter1_freq_mod_lfo_level);
	ui->dial_WaveformSynth_FreqModLFOLevel_Filter_1->blockSignals(false);
	ui->spinBox_WaveformSynth_FreqModLfoLevel_Filter_1->blockSignals(false);

	ui->dial_WaveformSynth_FreqMod_LFOsymmetry_Filter_1->blockSignals(true);
	filter1_freq_mod_lfo_symmetry = mod_synth_get_waveform_synth_int_param(_WAVEFORM_SYNTH_FILTER1_FREQ_MOD_LFO_SYMMETRY);
	ui->dial_WaveformSynth_FreqMod_LFOsymmetry_Filter_1->setValue(filter1_freq_mod_lfo_symmetry);
	sprintf(text, "%i%c", filter1_freq_mod_lfo_symmetry, '%');
	ui->dial_WaveformSynth_FreqMod_LFOsymmetry_Filter_1->blockSignals(false);

	ui->dial_WaveformSynth_FreqMod_LFOrate_Filter_1->blockSignals(true);
	filter1_freq_mod_lfo_rate = mod_synth_get_waveform_synth_int_param(_WAVEFORM_SYNTH_FILTER1_FREQ_MOD_LFO_RATE);
	ui->dial_WaveformSynth_FreqMod_LFOrate_Filter_1->setValue(filter1_freq_mod_lfo_rate);
	sprintf(text, "%.2fHz",
			mod_synth_log_scale_100_float(mod_synth_get_lfo_min_frequency(),
										  mod_synth_get_lfo_max_frequency(), 10.0,
										  filter1_freq_mod_lfo_rate));
	ui->lineEdit_WaveformSynth_FreqMod_LFOrate_Filter_1->setText(text);
	ui->dial_WaveformSynth_FreqMod_LFOrate_Filter_1->blockSignals(false);

	ui->comboBox_WaveformSynth_FreqMod_LFOwaveform_Filter_1->blockSignals(true);
	filter1_freq_mod_lfo_waveform = mod_synth_get_waveform_synth_int_param(_WAVEFORM_SYNTH_FILTER1_FREQ_MOD_LFO_WAVEFORM);
	ui->comboBox_WaveformSynth_FreqMod_LFOwaveform_Filter_1->setCurrentIndex(filter1_freq_mod_lfo_waveform);
	ui->comboBox_WaveformSynth_FreqMod_LFOwaveform_Filter_1->blockSignals(false);

	ui->comboBox_WaveformSynth_FreqMod_LFOmode_Filter_1->blockSignals(true);
	filter1_freq_mod_lfo_mode = mod_synth_get_waveform_synth_int_param(_WAVEFORM_SYNTH_FILTER1_FREQ_MOD_LFO_MODE) - _LFO_3;
	ui->comboBox_WaveformSynth_FreqMod_LFOmode_Filter_1->setCurrentIndex(filter1_freq_mod_lfo_mode);
	ui->comboBox_WaveformSynth_FreqMod_LFOmode_Filter_1->blockSignals(false);

	ui->dial_WaveformSynth_FilterFreq_2->blockSignals(true);
	filter2_frequency_entry = mod_synth_get_waveform_synth_int_param(_WAVEFORM_SYNTH_FILTER2_FREQ);
	ui->dial_WaveformSynth_FilterFreq_2->setValue(filter2_frequency_entry);
	sprintf(text,
			"%.1f Hz",
			mod_synth_get_filter_min_center_freq() +
				(mod_synth_get_filter_max_center_freq() -
				 mod_synth_get_filter_min_center_freq()) *
					filter2_frequency_entry / 100.0f);
	ui->lineEdit_WaveformSynth_FilterFreq_2->setText(text);
	ui->dial_WaveformSynth_FilterFreq_2->blockSignals(false);

	ui->dial_WaveformSynth_FilterOctave_2->blockSignals(true);
	filter2_octave_entry = mod_synth_get_waveform_synth_int_param(_WAVEFORM_SYNTH_FILTER2_OCT);
	ui->dial_WaveformSynth_FilterOctave_2->setValue(filter2_octave_entry);
	sprintf(text,
			"%.4f",
			filter2_octave_entry * 6.9999f / 100.0f);
	ui->lineEdit_WaveformSynth_FilterOctave_2->setText(text);
	ui->dial_WaveformSynth_FilterOctave_2->blockSignals(false);

	ui->dial_WaveformSynth_FilterQ_2->blockSignals(true);
	filter2_q_entry = mod_synth_get_waveform_synth_int_param(_WAVEFORM_SYNTH_FILTER2_Q);
	ui->dial_WaveformSynth_FilterQ_2->setValue(filter2_q_entry);
	sprintf(text,
			"%.1f",
			mod_synth_get_filter_min_Q() +
				(mod_synth_get_filter_max_Q() -
				 mod_synth_get_filter_min_Q()) *
					filter2_q_entry / 100.0f);
	ui->lineEdit_WaveformSynth_FilterQ_2->setText(text);
	ui->dial_WaveformSynth_FilterQ_2->blockSignals(false);

	ui->dial_WaveformSynth_FilterKbdTrack_2->blockSignals(true);
	filter2_keyboard_track = mod_synth_get_waveform_synth_int_param(_WAVEFORM_SYNTH_FILTER2_KBD_TRACK);
	ui->dial_WaveformSynth_FilterKbdTrack_2->setValue(filter2_keyboard_track);
	ui->lineEdit_WaveformSynth_FilterKbdTrack_2->setText(QString::number(filter2_keyboard_track));
	ui->dial_WaveformSynth_FilterKbdTrack_2->blockSignals(false);

	ui->comboBox_WaveformSynth_FilterBand_2->blockSignals(true);
	filter2_band = mod_synth_get_waveform_synth_int_param(_WAVEFORM_SYNTH_FILTER2_BAND);
	ui->comboBox_WaveformSynth_FilterBand_2->setCurrentIndex(filter2_band);
	ui->comboBox_WaveformSynth_FilterBand_2->blockSignals(false);

	ui->verticalSlider_WaveformSynth_FreqMod_AdsrA_Filter_2->blockSignals(true);
	filter2_freq_mod_adsr_A = mod_synth_get_waveform_synth_int_param(_WAVEFORM_SYNTH_FILTER2_FREQ_MOD_ENV_A);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrA_Filter_2->setValue(filter2_freq_mod_adsr_A);
	sprintf(text,
			"%.2fS",
			mod_synth_log_scale_100_float(0.0,
										  mod_synth_get_adsr_max_attack_time_sec(),
										  10.0, filter2_freq_mod_adsr_A));
	ui->lineEdit_WaveformSynth_FreqMod_AdsrA_Filter_2->setText(text);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrA_Filter_2->blockSignals(false);

	ui->verticalSlider_WaveformSynth_FreqMod_AdsrD_Filter_2->blockSignals(true);
	filter2_freq_mod_adsr_D = mod_synth_get_waveform_synth_int_param(_WAVEFORM_SYNTH_FILTER2_FREQ_MOD_ENV_D);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrD_Filter_2->setValue(filter2_freq_mod_adsr_D);
	sprintf(text,
			"%.2fS",
			mod_synth_log_scale_100_float(0.0,
										  mod_synth_get_adsr_max_decay_time_sec(),
										  10.0, filter2_freq_mod_adsr_D));
	ui->lineEdit_WaveformSynth_FreqMod_AdsrD_Filter_2->setText(text);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrD_Filter_2->blockSignals(false);

	ui->verticalSlider_WaveformSynth_FreqMod_AdsrS_Filter_2->blockSignals(true);
	filter2_freq_mod_adsr_S = mod_synth_get_waveform_synth_int_param(_WAVEFORM_SYNTH_FILTER2_FREQ_MOD_ENV_S);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrS_Filter_2->setValue(filter2_freq_mod_adsr_S);
	sprintf(text, "%i%c", filter2_freq_mod_adsr_S, '%');
	ui->lineEdit_WaveformSynth_FreqMod_AdsrS_Filter_2->setText(text);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrS_Filter_2->blockSignals(false);

	ui->verticalSlider_WaveformSynth_FreqMod_AdsrR_Filter_2->blockSignals(true);
	filter2_freq_mod_adsr_R = mod_synth_get_waveform_synth_int_param(_WAVEFORM_SYNTH_FILTER2_FREQ_MOD_ENV_R);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrR_Filter_2->setValue(filter2_freq_mod_adsr_R);
	sprintf(text,
			"%.2fS",
			mod_synth_log_scale_100_float(0.0,
										  mod_synth_get_adsr_max_release_time_sec(),
										  10.0, filter2_freq_mod_adsr_R));
	ui->lineEdit_WaveformSynth_FreqMod_AdsrR_Filter_2->setText(text);
	ui->verticalSlider_WaveformSynth_FreqMod_AdsrR_Filter_2->blockSignals(false);

	ui->dial_WaveformSynth_FreqModAdsrLevel_Filter_2->blockSignals(true);
	ui->spinBox_WaveformSynth_FreqModAdsrLevel_Filter_2->blockSignals(true);
	filter2_freq_mod_adsr_level = mod_synth_get_waveform_synth_int_param(_WAVEFORM_SYNTH_FILTER2_FREQ_MOD_ENV_LEVEL);
	ui->dial_WaveformSynth_FreqModAdsrLevel_Filter_2->setValue(filter2_freq_mod_adsr_level);
	ui->spinBox_WaveformSynth_FreqModAdsrLevel_Filter_2->setValue(filter2_freq_mod_adsr_level);
	ui->dial_WaveformSynth_FreqModAdsrLevel_Filter_2->blockSignals(false);
	ui->spinBox_WaveformSynth_FreqModAdsrLevel_Filter_2->blockSignals(false);

	ui->dial_WaveformSynth_FreqModLFOLevel_Filter_2->blockSignals(true);
	ui->spinBox_WaveformSynth_FreqModLfoLevel_Filter_2->blockSignals(true);
	filter2_freq_mod_lfo_level = mod_synth_get_waveform_synth_int_param(_WAVEFORM_SYNTH_FILTER2_FREQ_MOD_LFO_LEVEL);
	ui->dial_WaveformSynth_FreqModLFOLevel_Filter_2->setValue(filter2_freq_mod_lfo_level);
	ui->spinBox_WaveformSynth_FreqModLfoLevel_Filter_2->setValue(filter2_freq_mod_lfo_level);
	ui->dial_WaveformSynth_FreqModLFOLevel_Filter_2->blockSignals(false);
	ui->spinBox_WaveformSynth_FreqModLfoLevel_Filter_2->blockSignals(false);

	ui->dial_WaveformSynth_FreqMod_LFOsymmetry_Filter_2->blockSignals(true);
	filter2_freq_mod_lfo_symmetry = mod_synth_get_waveform_synth_int_param(_WAVEFORM_SYNTH_FILTER2_FREQ_MOD_LFO_SYMMETRY);
	ui->dial_WaveformSynth_FreqMod_LFOsymmetry_Filter_2->setValue(filter2_freq_mod_lfo_symmetry);
	sprintf(text, "%i%c", filter2_freq_mod_lfo_symmetry, '%');
	ui->lineEdit_WaveformSynth_FreqMod_LFOsymmetry_Filter_2->setText(text);
	ui->dial_WaveformSynth_FreqMod_LFOsymmetry_Filter_2->blockSignals(false);

	ui->dial_WaveformSynth_FreqMod_LFOrate_Filter_2->blockSignals(true);
	filter2_freq_mod_lfo_rate = mod_synth_get_waveform_synth_int_param(_WAVEFORM_SYNTH_FILTER2_FREQ_MOD_LFO_RATE);
	ui->dial_WaveformSynth_FreqMod_LFOrate_Filter_2->setValue(filter2_freq_mod_lfo_rate);
	sprintf(text, "%.2fHz",
			mod_synth_log_scale_100_float(mod_synth_get_lfo_min_frequency(),
										  mod_synth_get_lfo_max_frequency(), 10.0,
										  filter2_freq_mod_lfo_rate));
	ui->lineEdit_WaveformSynth_FreqMod_LFOrate_Filter_2->setText(text);
	ui->dial_WaveformSynth_FreqMod_LFOrate_Filter_2->blockSignals(false);

	ui->comboBox_WaveformSynth_FreqMod_LFOwaveform_Filter_2->blockSignals(true);
	filter2_freq_mod_lfo_waveform = mod_synth_get_waveform_synth_int_param(_WAVEFORM_SYNTH_FILTER2_FREQ_MOD_LFO_WAVEFORM);
	ui->comboBox_WaveformSynth_FreqMod_LFOwaveform_Filter_2->setCurrentIndex(filter2_freq_mod_lfo_waveform);
	ui->comboBox_WaveformSynth_FreqMod_LFOwaveform_Filter_2->blockSignals(false);

	ui->comboBox_WaveformSynth_FreqMod_LFOmode_Filter_2->blockSignals(true);
	filter2_freq_mod_lfo_mode = mod_synth_get_waveform_synth_int_param(_WAVEFORM_SYNTH_FILTER2_FREQ_MOD_LFO_MODE) - _LFO_4;
	ui->comboBox_WaveformSynth_FreqMod_LFOmode_Filter_2->setCurrentIndex(filter2_freq_mod_lfo_mode);
	ui->comboBox_WaveformSynth_FreqMod_LFOmode_Filter_2->blockSignals(false);
}

/**
*	@brief	Calculates a single fundamental period waveform table built of harmonies 1-9.
*			Mirrors DSP_SineWaveGenerator (unison mode 12345678): detune shifts the harmonies
*			frequencies and distortion warps each harmony phase; output is normalized by the
*			sum of the harmonies levels.
*	@param	levels		harmonies levels array [_WAVEFORM_NUM_OF_HARMONIES] 0-100
*	@param	detune		harmonies detune 0-100
*	@param	distortion	harmonies distortion 0-100
*	@param	table		output table [_WAVEFORM_PLOT_NUM_OF_POINTS] values -1.0 to 1.0
*	@return void
*/
void Dialog_WaveformSynthesizer::calc_waveform_table(const int *levels, int detune, int distortion, float *table)
{
	// Same ranges as libAdjRaspi5Synth2 synthesizer.h
	const float min_detune_factor = 0.0f, max_detune_factor = 0.08f;
	const float min_dist_factor = 1.0f, max_dist_factor = 3.0f;
	const double two_pi = 6.283185307179586;

	if ((levels == nullptr) || (table == nullptr))
	{
		return;
	}

	detune = std::clamp(detune, 0, 100);
	distortion = std::clamp(distortion, 0, 100);

	float det = min_detune_factor + (max_detune_factor - min_detune_factor) * (float)detune / 100.0f;
	float dist = min_dist_factor + (max_dist_factor - min_dist_factor) * (float)distortion / 100.0f;

	const float harmonizing_frequencies[_WAVEFORM_NUM_OF_HARMONIES] = {
		1.0f,
		2.0f + det,
		3.0f - det,
		4.0f + det / 2.0f,
		5.0f - det / 2.0f,
		6.0f + det / 3.0f,
		7.0f - det / 3.0f,
		8.0f + det / 4.0f,
		9.0f - det / 4.0f};

	float harmony_levels[_WAVEFORM_NUM_OF_HARMONIES];
	float normalize = 0.0f;

	for (int harmony = 0; harmony < _WAVEFORM_NUM_OF_HARMONIES; harmony++)
	{
		harmony_levels[harmony] = (float)std::clamp(levels[harmony], 0, 100) / 100.0f;
		normalize += harmony_levels[harmony];
	}

	if (normalize == 0.0f)
	{
		normalize = 1.0f;
	}

	for (int point = 0; point < _WAVEFORM_PLOT_NUM_OF_POINTS; point++)
	{
		// Fundamental phase 0 to 1 over the whole table (single period)
		double fund_phase = (double)point / (double)_WAVEFORM_PLOT_NUM_OF_POINTS;
		double value = 0.0;

		for (int harmony = 0; harmony < _WAVEFORM_NUM_OF_HARMONIES; harmony++)
		{
			if (harmony_levels[harmony] <= 0.0f)
			{
				continue;
			}

			double phase = fund_phase * harmonizing_frequencies[harmony];
			phase -= std::floor(phase);

			// Distortion phase warp (DSP: index = d*index + index^2*(1-d)/size)
			phase = dist * phase + phase * phase * (1.0 - dist);
			phase -= std::floor(phase);

			value += std::sin(two_pi * phase) * harmony_levels[harmony];
		}

		table[point] = (float)(value / normalize);
	}
}

void Dialog_WaveformSynthesizer::update_waveform_plot()
{
	calc_waveform_table(harmonies_levels, harmonies_detune,
						harmonies_distortion, waveform_sample_points);

	QCustomPlot *plot = ui->widget_WaveformSynth_WaveformPlot;
	if (plot->graphCount() == 0)
	{
		plot->addGraph();
	}

	QPen pen;
	pen.setStyle(Qt::SolidLine);
	pen.setWidth(3);
	pen.setColor(Qt::white);
	plot->graph(0)->setPen(pen);
	plot->setBackground(QBrush(_CONTROLS_COLOR_BLACK));

	QVector<double> x(_WAVEFORM_PLOT_NUM_OF_POINTS);
	QVector<double> y(_WAVEFORM_PLOT_NUM_OF_POINTS);
	for (int i = 0; i < _WAVEFORM_PLOT_NUM_OF_POINTS; ++i)
	{
		x[i] = i;
		y[i] = waveform_sample_points[i];
	}

	plot->xAxis->setVisible(false);
	plot->xAxis->setTickLabels(false);
	plot->yAxis->setVisible(false);
	plot->yAxis->setTickLabels(false);
	plot->graph(0)->setData(x, y);
	plot->graph(0)->rescaleAxes();
	plot->replot();
}

void Dialog_WaveformSynthesizer::closeEvent(QCloseEvent *event)
{
	if (close_event_callback_ptr != NULL)
	{
		close_event_callback_ptr();
	}

	// Disable callback when hiding
	mod_synth_register_callback_control_box_event_update_ui(NULL);

	// Unregister from GuiNavigator
	////GuiNavigator::get_instance()->unregister_dialog(this);
	

	// Hide instead of accept (which could trigger deletion)
	event->ignore(); // Don't accept the close event

	hide();
}

void Dialog_WaveformSynthesizer::showEvent(QShowEvent *event)
{
	QDialog::showEvent(event);

	// Re-register callback when showing
	mod_synth_register_callback_control_box_event_update_ui(
		&waveform_synthesizer_control_box_event_update_ui_callback_wrapper);

	GuiNavigator::get_instance()->focus_on_dialog(this);

	// Register with GuiNavigator (no tabs, for Waveform Synthesizer)
	//nav->register_dialog(
	//	this,
	//	"Waveform Synthesizer",
	//	nullptr, // No tab widget
	//	frames_per_tab);
}

void Dialog_WaveformSynthesizer::hideEvent(QHideEvent *event)
{
	QDialog::hideEvent(event);
	GuiNavigator::get_instance()->deactivate_dialog(this);
}


void Dialog_WaveformSynthesizer::on_dialog_close()
{
	close();
}

void Dialog_WaveformSynthesizer::on_presets_open_pushbutton_clicked()
{
	QString startDir = last_waveform_synth_preset_directory.isEmpty() ? QString(_WAVEFORM_SYNTH_PRESETS_FILES_DEFAULT_DIR) : last_waveform_synth_preset_directory;

	CustomFileDialog dialog(this,
							tr("Open Preset File"),
							startDir,
							tr("Presets (*.xml *.XML);;All Files (*)"),
							Qt::black,
							CustomFileDialog::OpenMode,
							"waveform_synth_load_presets");
	// If we have a last file, select it and scroll to it
	if (!last_waveform_synth_preset_load_file.isEmpty())
	{
		dialog.selectFile(last_waveform_synth_preset_load_file);
	}

	if (dialog.exec() == QDialog::Accepted)
	{
		waveform_synth_preset_file_name = dialog.selectedFile();

		if (!waveform_synth_preset_file_name.isEmpty())
		{
			// Remember the directory and file for next time
			last_waveform_synth_preset_directory = QFileInfo(waveform_synth_preset_file_name).absolutePath();
			last_waveform_synth_preset_load_file = waveform_synth_preset_file_name;

			std::string file_name;
			// file_name = std::string("Now Loading: ");
			file_name = std::filesystem::path(waveform_synth_preset_file_name.toStdString()).stem();

			ui->textEdit_WaveformSynth_PresetText->setText(QString::fromStdString(file_name));

			MainWindow *mainWin = MainWindow::get_instance();
			if (mainWin)
			{
				InstrumentPannel *panel =
					mainWin->get_instrument_panel_by_id(en_instruments_ids_t::adj_waveform_synthesizer);
				if (panel)
				{
					panel->set_preset_text(QString::fromStdString(file_name));
				}
			}

			// Check if thread is still running
			if (load_waveform_synthesizer_preset_file_thread != nullptr &&
				!load_waveform_synthesizer_preset_file_thread->isFinished())
			{
				return;
			}

			load_waveform_synthesizer_preset_file_thread = new LoadWaveformSynthesizerPresetFileThread();
			connect(load_waveform_synthesizer_preset_file_thread,
					&LoadWaveformSynthesizerPresetFileThread::finished, load_waveform_synthesizer_preset_file_thread, &QObject::deleteLater);
			connect(load_waveform_synthesizer_preset_file_thread, &LoadWaveformSynthesizerPresetFileThread::loadPresetFileDone,
					this, &Dialog_WaveformSynthesizer::on_preset_file_loaded);
			// Reset pointer when thread is destroyed
			connect(load_waveform_synthesizer_preset_file_thread,
					&QObject::destroyed,
					[]() { load_waveform_synthesizer_preset_file_thread = nullptr; });
			load_waveform_synthesizer_preset_file_thread->start();
		}
	}
}

void Dialog_WaveformSynthesizer::on_presets_save_pushbutton_clicked()
{
	QString startDir = last_waveform_synth_preset_directory.isEmpty() ? QString(_WAVEFORM_SYNTH_PRESETS_FILES_DEFAULT_DIR) : last_waveform_synth_preset_directory;

	// Use CustomFileDialog in Save mode
	CustomFileDialog dialog(this,
							tr("Save Preset File"),
							startDir,
							tr("Presets (*.xml *.XML);;All Files (*)"),
							Qt::black,
							CustomFileDialog::SaveMode,
							"waveform_synth_save_presets"); // Set to Save mode

	if (dialog.exec() == QDialog::Accepted)
	{
		waveform_synth_preset_file_name = dialog.selectedFile();

		if (!waveform_synth_preset_file_name.isEmpty())
		{
			// Ensure .xml extension
			if (!waveform_synth_preset_file_name.endsWith(".xml", Qt::CaseInsensitive))
			{
				waveform_synth_preset_file_name += ".xml";
			}

			// Check if file exists and ask for confirmation
			if (QFile::exists(waveform_synth_preset_file_name))
			{
				QMessageBox msgBox;
				msgBox.setIcon(QMessageBox::Warning);
				msgBox.setWindowTitle("Confirm Overwrite");
				msgBox.setText(QString("File '%1' already exists.")
								   .arg(QFileInfo(waveform_synth_preset_file_name).fileName()));
				msgBox.setInformativeText("Do you want to overwrite it?");
				msgBox.setStandardButtons(QMessageBox::Yes | QMessageBox::Cancel);
				msgBox.setDefaultButton(QMessageBox::Cancel);

				if (msgBox.exec() != QMessageBox::Yes)
				{
					return;
				}
			}

			// Remember the directory and file for next time
			last_waveform_synth_preset_directory = QFileInfo(waveform_synth_preset_file_name).absolutePath();
			last_waveform_synth_preset_save_file = waveform_synth_preset_file_name;

			// Display saving message
			std::string file_name = std::string("Now Saving: ");
			file_name += std::filesystem::path(waveform_synth_preset_file_name.toStdString()).stem().string();
			// ui->textEdit_HammondPresetText->setText(QString::fromStdString(file_name));

			// Check if thread is still running
			if (save_waveform_synthesizer_preset_file_thread != nullptr &&
				!save_waveform_synthesizer_preset_file_thread->isFinished())
			{
				return;
			}

			// Start the save thread
			save_waveform_synthesizer_preset_file_thread = new SaveWaveformSynthesizerPresetFileThread();
			connect(save_waveform_synthesizer_preset_file_thread,
					&SaveWaveformSynthesizerPresetFileThread::finished,
					save_waveform_synthesizer_preset_file_thread,
					&QObject::deleteLater);
			connect(save_waveform_synthesizer_preset_file_thread,
					&SaveWaveformSynthesizerPresetFileThread::savePresetFileDone,
					this,
					&Dialog_WaveformSynthesizer::on_preset_file_saved);
			// Reset pointer when thread is destroyed
			connect(save_waveform_synthesizer_preset_file_thread,
					&QObject::destroyed,
					[]() { save_waveform_synthesizer_preset_file_thread = nullptr; });

			save_waveform_synthesizer_preset_file_thread->start();
		}
	}
}

void Dialog_WaveformSynthesizer::on_preset_file_loaded(const QString &s)
{
	////update_adsr_plot = true;
	////update_profile_plot = true;
	////update_spectrum_plot = true;
	////update_spectrum_params = true;
}

void Dialog_WaveformSynthesizer::on_preset_file_saved(const QString &s)
{
}

void Dialog_WaveformSynthesizer::copy_filter1_to_filter2()
{
	on_filter2_freq_dial_changed(filter1_frequency_entry);
	on_filter2_q_dial_changed(filter1_q_entry);
	on_filter2_octave_dial_changed(filter1_octave_entry);
	on_filter2_kbd_track_dial_changed(filter1_keyboard_track);
	on_filter2_band_combo_changed(filter1_band);
	
	on_filter2_freq_mod_lfo_waveform_combo_changed(filter1_freq_mod_lfo_waveform);
	on_filter2_freq_mod_lfo_mode_combo_changed(filter1_freq_mod_lfo_mode);
	on_filter2_freq_mod_level_lfo_dial_changed(filter1_freq_mod_lfo_level);
	on_filter2_freq_mod_level_lfo_spinbox_changed(filter1_freq_mod_lfo_level);
	on_filter2_freq_mod_lfo_rate_dial_changed(filter1_freq_mod_lfo_rate);
	on_filter2_freq_mod_lfo_symmetry_dial_changed(filter1_freq_mod_lfo_symmetry);

	on_filter2_freq_mod_level_adsr_dial_changed(filter1_freq_mod_adsr_level);
	on_filter2_freq_mod_level_adsr_spinbox_changed(filter1_freq_mod_adsr_level);
	on_filter2_freq_mod_adsr_A_slider_changed(filter1_freq_mod_adsr_A);
	on_filter2_freq_mod_adsr_D_slider_changed(filter1_freq_mod_adsr_D);
	on_filter2_freq_mod_adsr_S_slider_changed(filter1_freq_mod_adsr_S);
	on_filter2_freq_mod_adsr_R_slider_changed(filter1_freq_mod_adsr_R);
}

void Dialog_WaveformSynthesizer::set_adsr_plot_widget_points(int env_id)
{
	if (waveform_freq_mod_adsr < 0 || env_id > filter2_freq_mod_adsr)
	{
		return;
	}

	int A, D, S, R;

	switch (env_id)
	{
	case _ENV_1 - 1:
		A = waveform_freq_mod_adsr_A;
		D = waveform_freq_mod_adsr_D;
		S = waveform_freq_mod_adsr_S;
		R = waveform_freq_mod_adsr_R;
		break;

	case _ENV_2 - 1:
		A = waveform_amp_mod_adsr_A;
		D = waveform_amp_mod_adsr_D;
		S = waveform_amp_mod_adsr_S;
		R = waveform_amp_mod_adsr_R;
		break;

	case _ENV_3 - 1:
		A = filter1_freq_mod_adsr_A;
		D = filter1_freq_mod_adsr_D;
		S = filter1_freq_mod_adsr_S;
		R = filter1_freq_mod_adsr_R;
		break;

	case _ENV_4 - 1:
		A = filter2_freq_mod_adsr_A;
		D = filter2_freq_mod_adsr_D;
		S = filter2_freq_mod_adsr_S;
		R = filter2_freq_mod_adsr_R;
		break;
	}

	const int max_param_value = 100;

	adsr_attack[env_id] = mod_synth_log_scale_100_int(0, max_param_value, 10, A);
	adsr_decay[env_id] = mod_synth_log_scale_100_int(0, max_param_value, 10, D);
	adsr_release[env_id] = mod_synth_log_scale_100_int(0, max_param_value, 10, R);
	adsr_sustain[env_id] = S;

	adsr_curve_attack_end_point =
		_WAVEFORM_SYNTH_ADSR_CURVE_START_POINT + 1 +
		((adsr_attack[env_id] * adsr_curve_max_attack * _WAVEFORM_SYNTH_ADSR_CURVE_TIME_MULTIPLIER) /
		 max_param_value);

	adsr_curve_decay_end_point =
		adsr_curve_attack_end_point + 1 +
		((adsr_decay[env_id] * adsr_curve_max_decay * _WAVEFORM_SYNTH_ADSR_CURVE_TIME_MULTIPLIER) /
		 max_param_value);

	adsr_curve_sustain_end_point =
		adsr_curve_decay_end_point + 1 +
		_WAVEFORM_SYNTH_ADSR_CURVE_SUSTAIN_SEGMENT_LENGTH;

	adsr_curve_release_end_point =
		adsr_curve_sustain_end_point + 1 +
		((adsr_release[env_id] * adsr_curve_max_release *
		  _WAVEFORM_SYNTH_ADSR_CURVE_TIME_MULTIPLIER) /
		 max_param_value);
	
}

void Dialog_WaveformSynthesizer::refresh_adsr_curve_view(int env_id, QCustomPlot *adsr_plot)
{
	if (waveform_freq_mod_adsr < 0 || env_id > filter2_freq_mod_adsr || adsr_plot == NULL)
	{
		return;
	}

	if (adsr_plot->graphCount() == 0)
	{
		adsr_plot->addGraph();
	}

	QPen pen;
	pen.setStyle(Qt::SolidLine);
	pen.setWidth(3);
	pen.setColor(Qt::white);
	adsr_plot->graph(0)->setPen(pen);
	adsr_plot->setBackground(QBrush(_CONTROLS_COLOR_BLACK));
	adsr_plot->xAxis->setVisible(false);
	adsr_plot->xAxis->setTickLabels(true);
	adsr_plot->yAxis->setVisible(false);
	adsr_plot->yAxis->setTickLabels(true);

	QCPGraph *adsr_graph = adsr_plot->graph(0);
	if (adsr_graph == NULL)
	{
		return;
	}

	set_adsr_plot_widget_points(env_id);

	QVector<double> x(8), y(8);

	x[0] = 0;
	y[0] = 0;

	x[1] = _WAVEFORM_SYNTH_ADSR_CURVE_START_POINT;
	y[1] = 0;

	x[2] = adsr_curve_attack_end_point;
	y[2] = _WAVEFORM_SYNTH_ADSR_CURVE_HEIGHT;

	x[3] = adsr_curve_decay_end_point;
	y[3] = adsr_sustain[env_id] * _WAVEFORM_SYNTH_ADSR_CURVE_HEIGHT / 100;

	x[4] = adsr_curve_sustain_end_point;
	y[4] = adsr_sustain[env_id] * _WAVEFORM_SYNTH_ADSR_CURVE_HEIGHT / 100;

	x[5] = adsr_curve_release_end_point;
	y[5] = 0;

	x[6] = adsr_plot_length;
	y[6] = 0;

	adsr_graph->setData(x, y);
	adsr_plot->xAxis->setRange(0, adsr_plot_length);

	adsr_plot->graph(0)->rescaleAxes();
	adsr_plot->replot();
}



