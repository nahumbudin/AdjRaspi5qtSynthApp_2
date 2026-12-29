/**
 * @file		Dialog_WaveformSynthesizer.h
 *	@author		Nahum Budin
 *	@date		22-Dec-2026
 *	@version	1.0
 *
 *	@brief		Adj Waveform Synthesizer control dialog - build wave form using harmonies.
 *
 */

#pragma once

#include <QDialog>
#include <QLabel>
#include <QThread>

#include <qcustomplot.h>

#include "libAdjRaspi5SynthAPI.h"
#include "GuiNavigator.h"

#define _WAVEFORM_PLOT_NUM_OF_POINTS 580
#define _WAVEFORM_NUM_OF_HARMONIES 9

namespace Ui
{
	class Dialog_WaveformSynth;
}

class Dialog_WaveformSynthesizer : public QDialog
{
	Q_OBJECT

	public:
		~Dialog_WaveformSynthesizer();
	
		static Dialog_WaveformSynthesizer *get_instance(QWidget *parent = 0);

		// Called from callback - thread-safe, just emits signal
		void control_box_event_received(int evnt, uint16_t val);
	
	signals:
		// Signal emitted when control box event is received (thread-safe)
		void control_box_event_signal(int evnt, uint16_t val);
		
	public slots:
		void closeEvent(QCloseEvent *event);
		void showEvent(QShowEvent *event);
		void hideEvent(QHideEvent *event);
		virtual void update_gui(); // Called by a Timer
		
	 private slots:
		void handle_control_box_event(int evnt, uint16_t val);
		void on_presets_open_pushbutton_clicked();
		void on_presets_save_pushbutton_clicked();
		void on_preset_file_loaded(const QString &s);
		void on_preset_file_saved(const QString &s);
		
	  protected slots:
		void on_dialog_close();
		void on_panic_clicked();

		void on_detune_octave_combobox_changed(int val);
		void on_detune_semitones_combobox_changed(int val);
		void on_detune_cents_combobox_changed(int val);

		void on_send_filter_1_dial_changed(int val);
		void on_send_filter_2_dial_changed(int val);

		void on_send_filter_1_spinbox_changed(int val);
		void on_send_filter_2_spinbox_changed(int val);

		void on_harmony1_level_slider_changed(int val);
		void on_harmony2_level_slider_changed(int val);
		void on_harmony3_level_slider_changed(int val);
		void on_harmony4_level_slider_changed(int val);
		void on_harmony5_level_slider_changed(int val);
		void on_harmony6_level_slider_changed(int val);
		void on_harmony7_level_slider_changed(int val);
		void on_harmony8_level_slider_changed(int val);
		void on_harmonies_detune_slider_changed(int val);
		void on_harmonies_distortion_slider_changed(int val);

		void on_harmoniy1_level_spinbox_changed(int val);
		void on_harmoniy2_level_spinbox_changed(int val);
		void on_harmoniy3_level_spinbox_changed(int val);
		void on_harmoniy4_level_spinbox_changed(int val);
		void on_harmoniy5_level_spinbox_changed(int val);
		void on_harmoniy6_level_spinbox_changed(int val);
		void on_harmoniy7_level_spinbox_changed(int val);
		void on_harmoniy8_level_spinbox_changed(int val);
		void on_harmonies_distortion_spinbox_changed(int val);
		void on_harmonies_detune_spinbox_changed(int val);
		
		// Osc Frequency Modulation LFO
		void on_waveform_freq_mod_lfo_waveform_combobox_changed(int val);
		void on_waveform_freq_mod_lfo_mode_combobox_changed(int val);
		void on_waveform_freq_mod_lfo_rate_dial_changed(int val);
		void on_waveform_freq_mod_lfo_symmetry_dial_changed(int val);
		void on_waveform_freq_mod_lfo_level_dial_changed(int val);
		void on_waveform_freq_mod_lfo_level_spinbox_changed(int val);

		// Osc Amplitude Modulation LFO
		void on_waveform_amp_mod_lfo_waveform_combobox_changed(int val);
		void on_waveform_amp_mod_lfo_mode_combobox_changed(int val);
		void on_waveform_amp_mod_lfo_rate_dial_changed(int val);
		void on_waveform_amp_mod_lfo_symmetry_dial_changed(int val);
		void on_waveform_amp_mod_lfo_level_dial_changed(int val);
		void on_waveform_amp_mod_lfo_level_spinbox_changed(int val);
		

		// Osc Frequency Modulation ADSR
		void on_waveform_freq_mod_adsr_A_slider_changed(int val);
		void on_waveform_freq_mod_adsr_D_slider_changed(int val);
		void on_waveform_freq_mod_adsr_S_slider_changed(int val);
		void on_waveform_freq_mod_adsr_R_slider_changed(int val);	
		void on_waveform_freq_mod_adsr_level_dial_changed(int val);
		void on_waveform_freq_mod_adsr_level_spinbox_changed(int val);

		// Osc Amplitude Modulation ADSR
		void on_waveform_amp_mod_adsr_A_slider_changed(int val);
		void on_waveform_amp_mod_adsr_D_slider_changed(int val);
		void on_waveform_amp_mod_adsr_S_slider_changed(int val);
		void on_waveform_amp_mod_adsr_R_slider_changed(int val);
		void on_waveform_amp_mod_adsr_level_dial_changed(int val);
		void on_waveform_amp_mod_adsr_level_spinbox_changed(int val);

		// Filter 1

		void on_filter1_freq_dial_changed(int val);
		void on_filter1_q_dial_changed(int val);
		void on_filter1_octave_dial_changed(int val);
		void on_filter1_kbd_track_dial_changed(int val);
		void on_filter1_band_combo_changed(int val);

		// Filter 1 Frequency Modulation LFO
		void on_filter1_freq_mod_lfo_waveform_combo_changed(int val);
		void on_filter1_freq_mod_lfo_mode_combo_changed(int val);
		void on_filter1_freq_mod_lfo_rate_dial_changed(int val);
		void on_filter1_freq_mod_lfo_symmetry_dial_changed(int val);
		void on_filter1_freq_mod_level_lfo_dial_changed(int val);
		void on_filter1_freq_mod_level_lfo_spinbox_changed(int val);

		// Filter 1 Frequency Modulation ADSR
		void on_filter1_freq_mod_adsr_A_slider_changed(int val);
		void on_filter1_freq_mod_adsr_D_slider_changed(int val);
		void on_filter1_freq_mod_adsr_S_slider_changed(int val);
		void on_filter1_freq_mod_adsr_R_slider_changed(int val);
		void on_filter1_freq_mod_level_adsr_dial_changed(int val);
		void on_filter1_freq_mod_level_adsr_spinbox_changed(int val);

		// Filter 2
		void on_filter2_freq_dial_changed(int val);
		void on_filter2_q_dial_changed(int val);
		void on_filter2_octave_dial_changed(int val);
		void on_filter2_kbd_track_dial_changed(int val);
		void on_filter2_band_combo_changed(int val);

		// Filter 2 Frequency Modulation LFO
		void on_filter2_freq_mod_lfo_waveform_combo_changed(int val);
		void on_filter2_freq_mod_lfo_mode_combo_changed(int val);
		void on_filter2_freq_mod_lfo_rate_dial_changed(int val);
		void on_filter2_freq_mod_lfo_symmetry_dial_changed(int val);
		void on_filter2_freq_mod_level_lfo_dial_changed(int val);
		void on_filter2_freq_mod_level_lfo_spinbox_changed(int val);

		// Filter 2 Frequency Modulation ADSR
		void on_filter2_freq_mod_adsr_A_slider_changed(int val);
		void on_filter2_freq_mod_adsr_D_slider_changed(int val);
		void on_filter2_freq_mod_adsr_S_slider_changed(int val);
		void on_filter2_freq_mod_adsr_R_slider_changed(int val);
		void on_filter2_freq_mod_level_adsr_dial_changed(int val);
		void on_filter2_freq_mod_level_adsr_spinbox_changed(int val);
		
		void on_filter2_track_filter1_checkbox_changed(bool val);

	
	private:
	  
		void init_gui_elements();
		void set_signal_slots_connections();
		void start_update_timer(int interval);

		void update_waveform_plot();
		void calc_waveform_table(const int *levels, int detune, int distortion, float *table);

		void copy_filter1_to_filter2();

		void set_adsr_plot_widget_points(int env_id);
		void refresh_adsr_curve_view(int env_id, QCustomPlot *adsr_plot);

		static Dialog_WaveformSynthesizer *dialog_waveform_synthesizer_instance;

		explicit Dialog_WaveformSynthesizer(QWidget *parent = 0);

		Ui::Dialog_WaveformSynth *ui;

		GuiNavigator *nav;

		func_ptr_void_void_t close_event_callback_ptr;

		bool update_waveform_plot_flag = true;

		int adsr_curve_max_attack;
		int adsr_curve_max_decay;
		int adsr_curve_max_sustain;
		int adsr_curve_max_release;
		int adsr_plot_length;

		int adsr_curve_attack_end_point;
		int adsr_curve_decay_end_point;
		int adsr_curve_sustain_end_point;
		int adsr_curve_release_end_point;

		int adsr_attack[4] = {10};
		int adsr_decay[4] = {10};
		int adsr_sustain[4] = {100};
		int adsr_release[4] = {10};

		int tune_octave = 0;
		int tune_semitones = 0;
		int tune_cents = 0;
		int send_filter_1_level = 0;
		int send_filter_2_level = 0;

		int harmonies_levels[8] = {0};
		int harmonies_distortion = 0;
		int harmonies_detune = 0;

		int waveform_freq_mod_lfo_level = 0;
		int waveform_freq_mod_adsr_level = 0;
		int waveform_freq_mod_lfo_waveform = _OSC_WAVEFORM_SINE;
		int waveform_freq_mod_lfo_mode = _LFO_1;
		int waveform_freq_mod_lfo_rate = 20;
		int waveform_freq_mod_lfo_symmetry = 50;
		int waveform_freq_mod_adsr = _ENV_1 - 1;
		int waveform_freq_mod_adsr_A = 10;
		int waveform_freq_mod_adsr_D = 10;
		int waveform_freq_mod_adsr_S = 100;
		int waveform_freq_mod_adsr_R = 10;

		int waveform_amp_mod_lfo_level = 0;
		int waveform_amp_mod_adsr_level = 0;
		int waveform_amp_mod_lfo_waveform = _OSC_WAVEFORM_SINE;
		int waveform_amp_mod_lfo_mode = _LFO_2;
		int waveform_amp_mod_lfo_rate = 20;
		int waveform_amp_mod_lfo_symmetry = 50;
		int waveform_amp_mod_adsr = _ENV_2 - 1;
		int waveform_amp_mod_adsr_A = 10;
		int waveform_amp_mod_adsr_D = 10;
		int waveform_amp_mod_adsr_S = 100;
		int waveform_amp_mod_adsr_R = 10;

		int filter1_frequency_entry = 0;
		int filter1_q_entry = 1;
		int filter1_octave_entry = 0;
		int filter1_keyboard_track = 100;
		int filter1_band = _FILTER_BAND_LPF;
		
		int filter1_freq_mod_lfo_waveform = _OSC_WAVEFORM_SINE;
		int filter1_freq_mod_lfo_mode = _LFO_3;
		int filter1_freq_mod_lfo_level = 0;
		int filter1_freq_mod_lfo_rate = 20;
		int filter1_freq_mod_lfo_symmetry = 50;

		int filter1_freq_mod_adsr_level = 100;
		int filter1_freq_mod_adsr = _ENV_3 - 1;
		int filter1_freq_mod_adsr_A = 10;
		int filter1_freq_mod_adsr_D = 10;
		int filter1_freq_mod_adsr_S = 100;
		int filter1_freq_mod_adsr_R = 10;

		int filter2_frequency_entry = 0;
		int filter2_q_entry = 1;
		int filter2_octave_entry = 0;
		int filter2_keyboard_track = 100;
		int filter2_band = _FILTER_BAND_LPF;
		
		int filter2_freq_mod_lfo_waveform = _OSC_WAVEFORM_SINE;
		int filter2_freq_mod_lfo_mode = _LFO_4;
		int filter2_freq_mod_lfo_level = 0;
		int filter2_freq_mod_lfo_rate = 20;
		int filter2_freq_mod_lfo_symmetry = 50;

		int filter2_freq_mod_adsr_level = 100;
		int filter2_freq_mod_adsr = _ENV_4 - 1;
		int filter2_freq_mod_adsr_A = 10;
		int filter2_freq_mod_adsr_D = 10;
		int filter2_freq_mod_adsr_S = 100;
		int filter2_freq_mod_adsr_R = 10;

		bool filter_2_follows_filter_1 = false;

		std::atomic<bool> update_mod_freq_mod_adsr_plot;
		std::atomic<bool> update_mod_amp_mod_adsr_plot;
		std::atomic<bool> update_mod_filter1_freq_mod_adsr_plot;
		std::atomic<bool> update_mod_filter2_freq_mod_adsr_plot;

		QString last_waveform_synth_preset_directory = "";
		QString last_waveform_synth_preset_load_file = "";
		QString last_waveform_synth_preset_save_file = "";

		QList<QString> string_lfo_modes;
		QList<QString> string_lfo_waveforms;
		QList<QString> string_filter_bands;

		QMap<int, QList<QString>> frames_per_tab;

		// Waveform plot
		float harmonies_dist_factor = 1.0f;
		float harmonies_detune_factor = 0.0f;
		float waveform_sample_points[_WAVEFORM_PLOT_NUM_OF_POINTS] = {0.0f};
};

class LoadWaveformSynthesizerPresetFileThread : public QThread
{
	Q_OBJECT
	void run();

  signals:
	void loadPresetFileDone(const QString &s);
};

class SaveWaveformSynthesizerPresetFileThread : public QThread
{
	Q_OBJECT
	void run();

  signals:
	void savePresetFileDone(const QString &s);
};
