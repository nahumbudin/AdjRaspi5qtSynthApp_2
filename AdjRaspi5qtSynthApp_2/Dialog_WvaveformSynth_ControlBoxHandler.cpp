

#include "Dialog_WaveformSynthesizer.h"
#include "ui_Dialog_WaveformSynth.h"
#include "GuiNavigator.h"
#include "Defs.h"
#include "Utils.h"

void Dialog_WaveformSynthesizer::handle_control_box_event(int evnt, uint16_t val)
{
	// Only process events if this dialog has focus
	if (!this->hasFocus())
	{
		return;
	}

	GuiNavigator *nav = GuiNavigator::get_instance();

	int current_frame_index = nav->get_current_frame_index();

	int slider_level_gap = 0;

	const int waveform_control_max = 100;
	const int waveform_control_min = 0;

	const int tune_offset_octave_max = 12; // -6 octave offset (min) to +6 octave offset (max), with 0 octave offset centered (13 steps total starting at 0)
	const int tune_offset_octave_min = 0;
	const int tune_offset_semitone_max = 22; // -11 semitone offset (min) to +11 semitone offset (max), with 0 semitone offset centered (23 steps total starting at 0)
	const int tune_offset_semitone_min = 0;
	const int tune_offset_cents_max = 60; // -7.5 to +7.5 cents, with 0.25 cent steps (61 steps total starting at 0), with 0 cent offset centered
	const int tune_offset_cents_min = 0;

	static int waveform_send_filter_1 = 80;
	static int waveform_send_filter_2 = 80;
	static int waveform_tune_offset_octave = 7;	   // 0 octave offset (centered), with range of -6 to +6 octaves (13 steps total)
	static int waveform_tune_offset_semitone = 12; // 0 semitone offset (centered), with range of -11 to +11 semitones (23 steps total)
	static int waveform_tune_offset_cents = 30;	   // 0 cent offset (centered), with range of -7.5 to +7.5 cents (61 steps total)

	static int waveform_harmony_1_level = 100;
	static int waveform_harmony_2_level = 0;
	static int waveform_harmony_3_level = 0;
	static int waveform_harmony_4_level = 0;
	static int waveform_harmony_5_level = 0;
	static int waveform_harmony_6_level = 0;
	static int waveform_harmony_7_level = 0;
	static int waveform_harmony_8_level = 0;
	static int waveform_harmony_distortion = 0;
	static int waveform_harmonies_detune = 0;

	static int waveform_freq_mod_lfo_level = 0;
	static int waveform_freq_mod_lfo_waveform = 0;
	static int waveform_freq_mod_lfo_mode = 0;
	static int waveform_freq_mod_lfo_rate = 0;
	static int waveform_freq_mod_lfo_symmetry = 0;

	static int waveform_freq_mod_adsr_level = 0;
	static int waveform_freq_mod_adsr_attack = 0;
	static int waveform_freq_mod_adsr_decay = 0;
	static int waveform_freq_mod_adsr_sustain = 0;
	static int waveform_freq_mod_adsr_release = 0;

	static int waveform_amp_mod_lfo_level = 0;
	static int waveform_amp_mod_lfo_waveform = 0;
	static int waveform_amp_mod_lfo_mode = 0;
	static int waveform_amp_mod_lfo_rate = 0;
	static int waveform_amp_mod_lfo_symmetry = 0;

	static int waveform_amp_mod_adsr_level = 0;
	static int waveform_amp_mod_adsr_attack = 0;
	static int waveform_amp_mod_adsr_decay = 0;
	static int waveform_amp_mod_adsr_sustain = 0;
	static int waveform_amp_mod_adsr_release = 0;

	static int filter1_frequency = 0;
	static int filter1_octave = 0;
	static int filter1_q = 0;
	static int filter1_kbd_track = 0;
	static int filter1_band = 0;

	static int filter1_freq_mod_lfo_level = 0;
	static int filter1_freq_mod_lfo_waveform = 0;
	static int filter1_freq_mod_lfo_mode = 0;
	static int filter1_freq_mod_lfo_rate = 0;
	static int filter1_freq_mod_lfo_symmetry = 0;

	static int filter_1_freq_mod_adsr_level = 0;
	static int filter_1_freq_mod_adsr_attack = 0;
	static int filter_1_freq_mod_adsr_decay = 0;
	static int filter_1_freq_mod_adsr_sustain = 0;
	static int filter_1_freq_mod_adsr_release = 0;

	static int filter2_frequency = 0;
	static int filter2_octave = 0;
	static int filter2_q = 0;
	static int filter2_kbd_track = 0;
	static int filter2_band = 0;

	static int filter2_freq_mod_lfo_level = 0;
	static int filter2_freq_mod_lfo_waveform = 0;
	static int filter2_freq_mod_lfo_mode = 0;
	static int filter2_freq_mod_lfo_rate = 0;
	static int filter2_freq_mod_lfo_symmetry = 0;

	static int filter_2_freq_mod_adsr_level = 0;
	static int filter_2_freq_mod_adsr_attack = 0;
	static int filter_2_freq_mod_adsr_decay = 0;
	static int filter_2_freq_mod_adsr_sustain = 0;
	static int filter_2_freq_mod_adsr_release = 0;

	bool filter2_follow_filter1 = false;

	static int prev_waveform_send_filter_1 = 80;
	static int prev_waveform_send_filter_2 = 80;
	static int prev_waveform_tune_offset_octave = 7;	// 0 octave offset (centered), with range of -6 to +6 octaves (13 steps total)
	static int prev_waveform_tune_offset_semitone = 12; // 0 semitone offset (centered), with range of -11 to +11 semitones (23 steps total)
	static int prev_waveform_tune_offset_cents = 30;	// 0 cent offset (centered), with range of -7.5 to +7.5 cents (61 steps total)

	static int prev_waveform_harmony_1_level = 100;
	static int prev_waveform_harmony_2_level = 0;
	static int prev_waveform_harmony_3_level = 0;
	static int prev_waveform_harmony_4_level = 0;
	static int prev_waveform_harmony_5_level = 0;
	static int prev_waveform_harmony_6_level = 0;
	static int prev_waveform_harmony_7_level = 0;
	static int prev_waveform_harmony_8_level = 0;
	static int prev_waveform_harmony_distortion = 0;
	static int prev_waveform_harmonies_detune = 0;

	static int prev_waveform_freq_mod_lfo_level = 0;
	static int prev_waveform_freq_mod_lfo_waveform = 0;
	static int prev_waveform_freq_mod_lfo_mode = 0;
	static int prev_waveform_freq_mod_lfo_rate = 0;
	static int prev_waveform_freq_mod_lfo_symmetry = 0;

	static int prev_waveform_freq_mod_adsr_level = 0;
	static int prev_waveform_freq_mod_adsr_attack = 0;
	static int prev_waveform_freq_mod_adsr_decay = 0;
	static int prev_waveform_freq_mod_adsr_sustain = 0;
	static int prev_waveform_freq_mod_adsr_release = 0;

	static int prev_waveform_amp_mod_lfo_level = 0;
	static int prev_waveform_amp_mod_lfo_waveform = 0;
	static int prev_waveform_amp_mod_lfo_mode = 0;
	static int prev_waveform_amp_mod_lfo_rate = 0;
	static int prev_waveform_amp_mod_lfo_symmetry = 0;

	static int prev_waveform_amp_mod_adsr_level = 0;
	static int prev_waveform_amp_mod_adsr_attack = 0;
	static int prev_waveform_amp_mod_adsr_decay = 0;
	static int prev_waveform_amp_mod_adsr_sustain = 0;
	static int prev_waveform_amp_mod_adsr_release = 0;

	static int prev_filter1_frequency = 0;
	static int prev_filter1_octave = 0;
	static int prev_filter1_q = 0;
	static int prev_filter1_kbd_track = 0;
	static int prev_filter1_band = 0;

	static int prev_filter1_freq_mod_lfo_level = 0;
	static int prev_filter1_freq_mod_lfo_waveform = 0;
	static int prev_filter1_freq_mod_lfo_mode = 0;
	static int prev_filter1_freq_mod_lfo_rate = 0;
	static int prev_filter1_freq_mod_lfo_symmetry = 0;

	static int prev_filter1_freq_mod_adsr_level = 0;
	static int prev_filter1_freq_mod_adsr_attack = 0;
	static int prev_filter1_freq_mod_adsr_decay = 0;
	static int prev_filter1_freq_mod_adsr_sustain = 0;
	static int prev_filter1_freq_mod_adsr_release = 0;

	static int prev_filter2_frequency = 0;
	static int prev_filter2_octave = 0;
	static int prev_filter2_q = 0;
	static int prev_filter2_kbd_track = 0;
	static int prev_filter2_band = 0;

	static int prev_filter2_freq_mod_lfo_level = 0;
	static int prev_filter2_freq_mod_lfo_waveform = 0;
	static int prev_filter2_freq_mod_lfo_mode = 0;
	static int prev_filter2_freq_mod_lfo_rate = 0;
	static int prev_filter2_freq_mod_lfo_symmetry = 0;

	static int prev_filter2_freq_mod_adsr_level = 0;
	static int prev_filter2_freq_mod_adsr_attack = 0;
	static int prev_filter2_freq_mod_adsr_decay = 0;
	static int prev_filter2_freq_mod_adsr_sustain = 0;
	static int prev_filter2_freq_mod_adsr_release = 0;

	bool prev_filter2_follow_filter1 = false;

	if (evnt == _I2C_CONTROL_ENCODER_1)
	{
		// Gray Gray Knob
		if (current_frame_index == 0)
		{
			// Send Filter 1
			waveform_send_filter_1 = update_rotary_encoder_value(
				waveform_send_filter_1,
				val,
				&prev_waveform_send_filter_1,
				waveform_control_min,
				waveform_control_max,
				_DIAL_INCREMENTS);

			ui->dial_WaveformSynth_SendFilter1->setValue(waveform_send_filter_1);
		}
	}
	else if (evnt == _I2C_CONTROL_ENCODER_2)
	{
		// Gray Purple Knob
		if (current_frame_index == 0)
		{
			// Send Filter 2
			waveform_send_filter_2 = update_rotary_encoder_value(
				waveform_send_filter_2,
				val,
				&prev_waveform_send_filter_2,
				waveform_control_min,
				waveform_control_max,
				_DIAL_INCREMENTS);

			ui->dial_WaveformSynth_SendFilter2->setValue(waveform_send_filter_2);
		}
		else if (current_frame_index == 1)
		{
			// Waveform Frequency Modulation ADSR Level
			waveform_freq_mod_adsr_level = update_rotary_encoder_value(
				waveform_freq_mod_adsr_level,
				val,
				&prev_waveform_freq_mod_adsr_level,
				waveform_control_min,
				waveform_control_max,
				_DIAL_INCREMENTS);

			ui->dial_WaveformSynth_FreqModAdsrLevel->setValue(waveform_freq_mod_adsr_level);
		}
		else if (current_frame_index == 2)
		{
			// Filter 1 Frequency
			filter1_frequency = update_rotary_encoder_value(
				filter1_frequency,
				val,
				&prev_filter1_frequency,
				waveform_control_min,
				waveform_control_max,
				_DIAL_INCREMENTS);

			ui->dial_WaveformSynth_FilterFreq_1->setValue(filter1_frequency);
		}
		else if (current_frame_index == 3)
		{
			// Filter 2 Frequency
			filter2_frequency = update_rotary_encoder_value(
				filter2_frequency,
				val,
				&prev_filter2_frequency,
				waveform_control_min,
				waveform_control_max,
				_DIAL_INCREMENTS);

			ui->dial_WaveformSynth_FilterFreq_2->setValue(filter2_frequency);
		}
	}
	else if (evnt == _I2C_CONTROL_ENCODER_3)
	{
		// Gray Blue Knob
		if (current_frame_index == 0)
		{
			// Detune Octave
			waveform_tune_offset_octave = update_rotary_encoder_value(
				waveform_tune_offset_octave,
				val,
				&prev_waveform_tune_offset_octave,
				tune_offset_octave_min,
				tune_offset_octave_max,
				1,
				_COMBOBOX_TIME_GUARD_MS);

			ui->comboBox_WaveformSynth_TuneOctave->setCurrentIndex(waveform_tune_offset_octave);
		}
		else if (current_frame_index == 1)
		{
			// Waveform Frequency Modulation LFO Level
			waveform_freq_mod_lfo_level = update_rotary_encoder_value(
				waveform_freq_mod_lfo_level,
				val,
				&prev_waveform_freq_mod_lfo_level,
				waveform_control_min,
				waveform_control_max,
				_DIAL_INCREMENTS);

			ui->dial_WaveformSynth_FreqModLFOLevel->setValue(waveform_freq_mod_lfo_level);
		}
		else if (current_frame_index == 2)
		{
			// Filter 1 Modulation Octave
			filter1_octave = update_rotary_encoder_value(
				filter1_octave,
				val,
				&prev_filter1_octave,
				waveform_control_min,
				waveform_control_max,
				_DIAL_INCREMENTS);

			ui->dial_WaveformSynth_FilterOctave_1->setValue(filter1_octave);
		}
		else if (current_frame_index == 3)
		{
			// Filter 2 Modulation Octave
			filter2_octave = update_rotary_encoder_value(
				filter2_octave,
				val,
				&prev_filter2_octave,
				waveform_control_min,
				waveform_control_max,
				_DIAL_INCREMENTS);

			ui->dial_WaveformSynth_FilterOctave_2->setValue(filter2_octave);
		}
	}
	else if (evnt == _I2C_CONTROL_ENCODER_4)
	{
		// Gray Green Knob
		if (current_frame_index == 0)
		{
			// Detune Sentones
			waveform_tune_offset_semitone = update_rotary_encoder_value(
				waveform_tune_offset_semitone,
				val,
				&prev_waveform_tune_offset_semitone,
				tune_offset_semitone_min,
				tune_offset_semitone_max,
				1,
				_COMBOBOX_TIME_GUARD_MS);

			ui->comboBox_WaveformSynth_TuneSemitones->setCurrentIndex(waveform_tune_offset_semitone);
		}
		else if (current_frame_index == 1)
		{
			// Waveform Frequency Modulation LFO Symmetry
			waveform_freq_mod_lfo_symmetry = update_rotary_encoder_value(
				waveform_freq_mod_lfo_symmetry,
				val,
				&prev_waveform_freq_mod_lfo_symmetry,
				waveform_control_min,
				waveform_control_max,
				_DIAL_INCREMENTS);

			ui->dial_WaveformSynth_FreqMod_LFOsymmetry->setValue(waveform_freq_mod_lfo_symmetry);
		}
		else if (current_frame_index == 2)
		{
			// Filter 1 Q
			filter1_q = update_rotary_encoder_value(
				filter1_q,
				val,
				&prev_filter1_q,
				waveform_control_min,
				waveform_control_max,
				_DIAL_INCREMENTS);

			ui->dial_WaveformSynth_FilterQ_1->setValue(filter1_q);
		}
		else if (current_frame_index == 3)
		{
			// Filter 2 Q
			filter2_q = update_rotary_encoder_value(
				filter2_q,
				val,
				&prev_filter2_q,
				waveform_control_min,
				waveform_control_max,
				_DIAL_INCREMENTS);
			
			ui->dial_WaveformSynth_FilterQ_2->setValue(filter2_q);
		}
	}
	else if (evnt == _I2C_CONTROL_ENCODER_5)
	{
		// Gray Whitw=e Knob
		if (current_frame_index == 0)
		{
			// Detune Cents
			waveform_tune_offset_cents = update_rotary_encoder_value(
				waveform_tune_offset_cents,
				val,
				&prev_waveform_tune_offset_cents,
				tune_offset_cents_min,
				tune_offset_cents_max,
				1,
				_COMBOBOX_TIME_GUARD_MS);

			ui->comboBox_WaveformSynth_TuneCents->setCurrentIndex(waveform_tune_offset_cents);
		}
		else if (current_frame_index == 1)
		{
			// Waveform Frequency Modulation LFO Rate
			waveform_freq_mod_lfo_rate = update_rotary_encoder_value(
				waveform_freq_mod_lfo_rate,
				val,
				&prev_waveform_freq_mod_lfo_rate,
				waveform_control_min,
				waveform_control_max,
				_DIAL_INCREMENTS);

			ui->dial_WaveformSynth_FreqMod_LFOrate->setValue(waveform_freq_mod_lfo_rate);
		}
		else if (current_frame_index == 2)
		{
			// Filter 1 Kbd Track
			filter1_kbd_track = update_rotary_encoder_value(
				filter1_kbd_track,
				val,
				&prev_filter1_kbd_track,
				waveform_control_min,
				waveform_control_max,
				_DIAL_INCREMENTS);

			ui->dial_WaveformSynth_FilterKbdTrack_1->setValue(filter1_kbd_track);
		}
		else if (current_frame_index == 3)
		{
			// Filter 2 Kbd Track
			filter2_kbd_track = update_rotary_encoder_value(
				filter2_kbd_track,
				val,
				&prev_filter2_kbd_track,
				waveform_control_min,
				waveform_control_max,
				_DIAL_INCREMENTS);

			ui->dial_WaveformSynth_FilterKbdTrack_2->setValue(filter2_kbd_track);
		}
	}
	else if (evnt == _I2C_CONTROL_ENCODER_6)
	{
		// Gray Yellow Knob
		if (current_frame_index == 0)
		{
			if (val == 4096)
			{
				// pressed - open presets dialog
				on_presets_open_pushbutton_clicked();
			}
		}
		else if (current_frame_index == 1)
		{
			// Waveform Frequency Modulation LFO Waveform
			waveform_freq_mod_lfo_waveform = update_rotary_encoder_value(
				waveform_freq_mod_lfo_waveform,
				val,
				&prev_waveform_freq_mod_lfo_waveform,
				waveform_control_min,
				waveform_control_max,
				1,
				_COMBOBOX_TIME_GUARD_MS);

			ui->comboBox_WaveformSynth_FreqMod_LFOwaveform->setCurrentIndex(waveform_freq_mod_lfo_waveform);
		}
		else if (current_frame_index == 2)
		{
			// Filter 1 Band
			filter1_band = update_rotary_encoder_value(
				filter1_band,
				val,
				&prev_filter1_band,
				waveform_control_min,
				waveform_control_max,
				1,
				_COMBOBOX_TIME_GUARD_MS);

			ui->comboBox_WaveformSynth_FilterBand_1->setCurrentIndex(filter1_band);
		}
		else if (current_frame_index == 3)
		{
			// Filter 2 Band
			filter2_band = update_rotary_encoder_value(
				filter2_band,
				val,
				&prev_filter2_band,
				waveform_control_min,
				waveform_control_max,
				1,
				_COMBOBOX_TIME_GUARD_MS);

			ui->comboBox_WaveformSynth_FilterBand_2->setCurrentIndex(filter2_band);
		}
	}
	else if (evnt == _I2C_CONTROL_ENCODER_7)
	{
		// Gray Red Knob
		if (val == 4096) // all frames
		{
			// pressed - Panic button
			on_panic_clicked();
		}

		if (current_frame_index == 1)
		{
			// Waveform Frequency Modulation LFO Mode
			waveform_freq_mod_lfo_mode = update_rotary_encoder_value(
				waveform_freq_mod_lfo_mode,
				val,
				&prev_waveform_freq_mod_lfo_mode,
				waveform_control_min,
				waveform_control_max,
				1,
				_COMBOBOX_TIME_GUARD_MS);

			ui->comboBox_WaveformSynth_FreqMod_LFOmode->setCurrentIndex(waveform_freq_mod_lfo_mode);
		}
	}
	if (evnt == _I2C_CONTROL_ENCODER_8)
	{
		// Gray Black Knob
		if (current_frame_index == 0)
		{
			if (val == 4096)
			{
				// pressed - save presets dialog
				on_presets_save_pushbutton_clicked();
			}
		}
		else if (current_frame_index == 3)
		{
			if (val == 4096)
			{
				// pressed - toggle filter 2 follows filter 1
				filter_2_follows_filter_1 = !filter_2_follows_filter_1;
				on_filter2_track_filter1_checkbox_changed(filter_2_follows_filter_1);
			}
		}
	}
	if (evnt == _I2C_CONTROL_ENCODER_10)
	{
		// White Purple Knob
		if (current_frame_index == 1)
		{
			// Waveform Amplitude Modulation ADSR Level
			waveform_amp_mod_adsr_level = update_rotary_encoder_value(
				waveform_amp_mod_adsr_level,
				val,
				&prev_waveform_amp_mod_adsr_level,
				waveform_control_min,
				waveform_control_max,
				_DIAL_INCREMENTS);

			ui->dial_WaveformSynth_AmpModAdsrLevel->setValue(waveform_amp_mod_adsr_level);
		}
		else if (current_frame_index == 2)
		{
			// Filter 1 Frequency Modulation ADSR Level
			filter1_freq_mod_adsr_level = update_rotary_encoder_value(
				filter1_freq_mod_adsr_level,
				val,
				&prev_filter1_freq_mod_adsr_level,
				waveform_control_min,
				waveform_control_max,
				_DIAL_INCREMENTS);

			ui->dial_WaveformSynth_FreqModAdsrLevel_Filter_1->setValue(filter1_freq_mod_adsr_level);
		}
		else if (current_frame_index == 3)
		{
			// Filter 2 Frequency Modulation ADSR Level
			filter2_freq_mod_adsr_level = update_rotary_encoder_value(
				filter2_freq_mod_adsr_level,
				val,
				&prev_filter2_freq_mod_adsr_level,
				waveform_control_min,
				waveform_control_max,
				_DIAL_INCREMENTS);

			ui->dial_WaveformSynth_FreqModAdsrLevel_Filter_2->setValue(filter2_freq_mod_adsr_level);
		}
	}
	else if (evnt == _I2C_CONTROL_ENCODER_11)
	{
		// White Blue Knob
		if (current_frame_index == 1)
		{
			// Waveform Amplitude Modulation LFO Level
			waveform_amp_mod_lfo_level = update_rotary_encoder_value(
				waveform_amp_mod_lfo_level,
				val,
				&prev_waveform_amp_mod_lfo_level,
				waveform_control_min,
				waveform_control_max,
				_DIAL_INCREMENTS);

			ui->dial_WaveformSynth_AmpModLFOLevel->setValue(waveform_amp_mod_lfo_level);
		}
		else if (current_frame_index == 2)
		{
			// Filter 1 Frequency Modulation LFO Level
			filter1_freq_mod_lfo_level = update_rotary_encoder_value(
				filter1_freq_mod_lfo_level,
				val,
				&prev_filter1_freq_mod_lfo_level,
				waveform_control_min,
				waveform_control_max,
				_DIAL_INCREMENTS);

			ui->dial_WaveformSynth_FreqModLFOLevel_Filter_1->setValue(filter1_freq_mod_lfo_level);
		}
		else if (current_frame_index == 3)
		{
			// Filter 2 Frequency Modulation LFO Level
			filter2_freq_mod_lfo_level = update_rotary_encoder_value(
				filter2_freq_mod_lfo_level,
				val,
				&prev_filter2_freq_mod_lfo_level,
				waveform_control_min,
				waveform_control_max,
				_DIAL_INCREMENTS);

			ui->dial_WaveformSynth_FreqModLFOLevel_Filter_2->setValue(filter2_freq_mod_lfo_level);
		}
	}
	if (evnt == _I2C_CONTROL_ENCODER_12)
	{
		// White Green Knob
		if (current_frame_index == 1)
		{
			// Waveform Amplitude Modulation LFO Symmetry
			waveform_amp_mod_lfo_symmetry = update_rotary_encoder_value(
				waveform_amp_mod_lfo_symmetry,
				val,
				&prev_waveform_amp_mod_lfo_symmetry,
				waveform_control_min,
				waveform_control_max,
				_DIAL_INCREMENTS);

			ui->dial_WaveformSynth_AmpModAdsrLevel->setValue(waveform_amp_mod_lfo_symmetry);
		}
		else if (current_frame_index == 2)
		{
			// Filter 1 Frequency Modulation LFO Symmetry
			filter1_freq_mod_lfo_symmetry = update_rotary_encoder_value(
				filter1_freq_mod_lfo_symmetry,
				val,
				&prev_filter1_freq_mod_lfo_symmetry,
				waveform_control_min,
				waveform_control_max,
				_DIAL_INCREMENTS);

			ui->dial_WaveformSynth_FreqMod_LFOsymmetry_Filter_1->setValue(filter1_freq_mod_lfo_symmetry);
		}
		else if (current_frame_index == 3)
		{
			// Filter 2 Frequency Modulation LFO Symmetry
			filter2_freq_mod_lfo_symmetry = update_rotary_encoder_value(
				filter2_freq_mod_lfo_symmetry,
				val,
				&prev_filter2_freq_mod_lfo_symmetry,
				waveform_control_min,
				waveform_control_max,
				_DIAL_INCREMENTS);

			ui->dial_WaveformSynth_FreqMod_LFOsymmetry_Filter_2->setValue(filter2_freq_mod_lfo_symmetry);
		}
	}
	if (evnt == _I2C_CONTROL_ENCODER_13)
	{
		// White White Knob
		if (current_frame_index == 1)
		{
			// Waveform Amplitude Modulation LFO Rate
			waveform_amp_mod_lfo_rate = update_rotary_encoder_value(
				waveform_amp_mod_lfo_rate,
				val,
				&prev_waveform_amp_mod_lfo_rate,
				waveform_control_min,
				waveform_control_max,
				_DIAL_INCREMENTS);

			ui->dial_WaveformSynth_AmpModAdsrLevel->setValue(waveform_amp_mod_lfo_rate);
		}
		else if (current_frame_index == 2)
		{
			// Filter 1 Frequency Modulation LFO Rate
			filter1_freq_mod_lfo_rate = update_rotary_encoder_value(
				filter1_freq_mod_lfo_rate,
				val,
				&prev_filter1_freq_mod_lfo_rate,
				waveform_control_min,
				waveform_control_max,
				_DIAL_INCREMENTS);

			ui->dial_WaveformSynth_FreqMod_LFOrate_Filter_1->setValue(filter1_freq_mod_lfo_rate);
		}
		else if (current_frame_index == 3)
		{
			// Filter 2 Frequency Modulation LFO Rate
			filter2_freq_mod_lfo_rate = update_rotary_encoder_value(
				filter2_freq_mod_lfo_rate,
				val,
				&prev_filter2_freq_mod_lfo_rate,
				waveform_control_min,
				waveform_control_max,
				_DIAL_INCREMENTS);

			ui->dial_WaveformSynth_FreqMod_LFOrate_Filter_2->setValue(filter2_freq_mod_lfo_rate);
		}
	}
	if (evnt == _I2C_CONTROL_ENCODER_14)
	{
		// White Yellow Knob
		if (current_frame_index == 1)
		{
			// Waveform Amplitude Modulation LFO Waveform
			waveform_amp_mod_lfo_waveform = update_rotary_encoder_value(
				waveform_amp_mod_lfo_waveform,
				val,
				&prev_waveform_amp_mod_lfo_waveform,
				waveform_control_min,
				waveform_control_max,
				1,
				_COMBOBOX_TIME_GUARD_MS);

			ui->comboBox_WaveformSynth_AmpMod_LFOwaveform->setCurrentIndex(waveform_amp_mod_lfo_waveform);
		}
		else if (current_frame_index == 2)
		{
			// Filter 1 Frequency Modulation LFO Waveform
			filter1_freq_mod_lfo_waveform = update_rotary_encoder_value(
				filter1_freq_mod_lfo_waveform,
				val,
				&prev_filter1_freq_mod_lfo_waveform,
				waveform_control_min,
				waveform_control_max,
				1,
				_COMBOBOX_TIME_GUARD_MS);

			ui->comboBox_WaveformSynth_FreqMod_LFOwaveform_Filter_1->setCurrentIndex(filter1_freq_mod_lfo_waveform);
		}
		else if (current_frame_index == 3)
		{
			// Filter 2 Frequency Modulation LFO Waveform
			filter2_freq_mod_lfo_waveform = update_rotary_encoder_value(
				filter2_freq_mod_lfo_waveform,
				val,
				&prev_filter2_freq_mod_lfo_waveform,
				waveform_control_min,
				waveform_control_max,
				1, 
				_COMBOBOX_TIME_GUARD_MS);

			ui->comboBox_WaveformSynth_FreqMod_LFOwaveform_Filter_2->setCurrentIndex(filter2_freq_mod_lfo_waveform);
		}
	}
	if (evnt == _I2C_CONTROL_ENCODER_15)
	{
		// White Red Knob
		if (current_frame_index == 1)
		{
			// Waveform Amplitude Modulation LFO Mode
			waveform_amp_mod_lfo_mode = update_rotary_encoder_value(
				waveform_amp_mod_lfo_mode,
				val,
				&prev_waveform_amp_mod_lfo_mode,
				waveform_control_min,
				waveform_control_max,
				1,
				_COMBOBOX_TIME_GUARD_MS);

			ui->dial_WaveformSynth_AmpModAdsrLevel->setValue(waveform_amp_mod_lfo_mode);
		}
		else if (current_frame_index == 2)
		{
			// Filter 1 Frequency Modulation LFO Mode
			filter1_freq_mod_lfo_mode = update_rotary_encoder_value(
				filter1_freq_mod_lfo_mode,
				val,
				&prev_filter1_freq_mod_lfo_mode,
				waveform_control_min,
				waveform_control_max,
				1,
				_COMBOBOX_TIME_GUARD_MS);

			ui->comboBox_WaveformSynth_FreqMod_LFOmode_Filter_1->setCurrentIndex(filter1_freq_mod_lfo_mode);
		}
		else if (current_frame_index == 3)
		{
			// Filter 2 Frequency Modulation LFO Mode
			filter2_freq_mod_lfo_mode = update_rotary_encoder_value(
				filter2_freq_mod_lfo_mode,
				val,
				&prev_filter2_freq_mod_lfo_mode,
				waveform_control_min,
				waveform_control_max,
				1,
				_COMBOBOX_TIME_GUARD_MS);

			ui->comboBox_WaveformSynth_FreqMod_LFOmode_Filter_2->setCurrentIndex(filter2_freq_mod_lfo_mode);
		}
	}
	else if (evnt == _I2C_CONTROL_SLIDER_2)
	{
		// Gray Purple slider
		if (current_frame_index == 0)
		{
			// Waveform Harmony 1 Level control
			// Get new level value from slider and calculate gap from current UI value
			waveform_harmony_1_level = normalize_slider_value(val / 37, 100, 0);									 // 0-3700
			slider_level_gap = waveform_harmony_1_level - ui->verticalSlider_WaveformSynth_Harmony_Level_1->value(); // 0-100

			// Change slider value only when it matches the UI slider position.
			if (abs((float)slider_level_gap) < 100 / 5.0)
			{
				// Emits value changed signal.
				ui->verticalSlider_WaveformSynth_Harmony_Level_1->setValue(waveform_harmony_1_level);
			}
		}
		else if (current_frame_index == 1)
		{
			// Waveform Frequency Modulation ADSR Attack
			waveform_freq_mod_adsr_attack = normalize_slider_value(val / 37, 100, 0);									// 0-3700
			slider_level_gap = waveform_freq_mod_adsr_attack - ui->verticalSlider_WaveformSynth_FreqMod_AdsrA->value(); // 0-100

			// Change slider value only when it matches the UI slider position.
			if (abs((float)slider_level_gap) < 100 / 5.0)
			{
				// Emits value changed signal.
				ui->verticalSlider_WaveformSynth_FreqMod_AdsrA->setValue(waveform_freq_mod_adsr_attack);
			}
		}
	}
	else if (evnt == _I2C_CONTROL_SLIDER_3)
	{
		// Gray Blue slider
		if (current_frame_index == 0)
		{
			// Waveform Harmony 2 Level control
			waveform_harmony_2_level = normalize_slider_value(val / 37, 100, 0);									 // 0-3700
			slider_level_gap = waveform_harmony_2_level - ui->verticalSlider_WaveformSynth_Harmony_Level_2->value(); // 0-100

			// Change slider value only when it matches the UI slider position.
			if (abs((float)slider_level_gap) < 100 / 5.0)
			{
				// Emits value changed signal.
				ui->verticalSlider_WaveformSynth_Harmony_Level_2->setValue(waveform_harmony_2_level);
			}
		}
		else if (current_frame_index == 1)
		{
			// Waveform Frequency Modulation ADSR Decay
			waveform_freq_mod_adsr_decay = normalize_slider_value(val / 37, 100, 0);								   // 0-3700
			slider_level_gap = waveform_freq_mod_adsr_decay - ui->verticalSlider_WaveformSynth_FreqMod_AdsrD->value(); // 0-100

			// Change slider value only when it matches the UI slider position.
			if (abs((float)slider_level_gap) < 100 / 5.0)
			{
				// Emits value changed signal.
				ui->verticalSlider_WaveformSynth_FreqMod_AdsrD->setValue(waveform_freq_mod_adsr_decay);
			}
		}
	}
	else if (evnt == _I2C_CONTROL_SLIDER_4)
	{
		// Gray Green slider
		if (current_frame_index == 0)
		{
			// Waveform Harmony 3 Level control
			waveform_harmony_3_level = normalize_slider_value(val / 37, 100, 0);									 // 0-3700
			slider_level_gap = waveform_harmony_3_level - ui->verticalSlider_WaveformSynth_Harmony_Level_3->value(); // 0-100

			// Change slider value only when it matches the UI slider position.
			if (abs((float)slider_level_gap) < 100 / 5.0)
			{
				// Emits value changed signal.
				ui->verticalSlider_WaveformSynth_Harmony_Level_3->setValue(waveform_harmony_3_level);
			}
		}
		else if (current_frame_index == 1)
		{
			// Waveform Frequency Modulation ADSR Sustain
			waveform_freq_mod_adsr_sustain = normalize_slider_value(val / 37, 100, 0);									 // 0-3700
			slider_level_gap = waveform_freq_mod_adsr_sustain - ui->verticalSlider_WaveformSynth_FreqMod_AdsrS->value(); // 0-100

			// Change slider value only when it matches the UI slider position.
			if (abs((float)slider_level_gap) < 100 / 5.0)
			{
				// Emits value changed signal.
				ui->verticalSlider_WaveformSynth_FreqMod_AdsrS->setValue(waveform_freq_mod_adsr_sustain);
			}
		}
	}
	else if (evnt == _I2C_CONTROL_SLIDER_5)
	{
		// Gray White slider
		if (current_frame_index == 0)
		{
			// Waveform Harmony 4 Level control
			waveform_harmony_4_level = normalize_slider_value(val / 37, 100, 0);									 // 0-3700
			slider_level_gap = waveform_harmony_4_level - ui->verticalSlider_WaveformSynth_Harmony_Level_4->value(); // 0-100

			// Change slider value only when it matches the UI slider position.
			if (abs((float)slider_level_gap) < 100 / 5.0)
			{
				// Emits value changed signal.
				ui->verticalSlider_WaveformSynth_Harmony_Level_4->setValue(waveform_harmony_4_level);
			}
		}
		else if (current_frame_index == 1)
		{
			// Waveform Frequency Modulation ADSR Release
			waveform_freq_mod_adsr_release = normalize_slider_value(val / 37, 100, 0);									 // 0-3700
			slider_level_gap = waveform_freq_mod_adsr_release - ui->verticalSlider_WaveformSynth_FreqMod_AdsrR->value(); // 0-100

			// Change slider value only when it matches the UI slider position.
			if (abs((float)slider_level_gap) < 100 / 5.0)
			{
				// Emits value changed signal.
				ui->verticalSlider_WaveformSynth_FreqMod_AdsrR->setValue(waveform_freq_mod_adsr_release);
			}
		}
	}
	else if (evnt == _I2C_CONTROL_SLIDER_6)
	{
		// Gray Yelow slider 
		if (current_frame_index == 0)
		{
			// Waveform Harmony 5 Level control
			waveform_harmony_5_level = normalize_slider_value(val / 37, 100, 0);									 // 0-3700
			slider_level_gap = waveform_harmony_5_level - ui->verticalSlider_WaveformSynth_Harmony_Level_4->value(); // 0-100

			// Change slider value only when it matches the UI slider position.
			if (abs((float)slider_level_gap) < 100 / 5.0)
			{
				// Emits value changed signal.
				ui->verticalSlider_WaveformSynth_Harmony_Level_5->setValue(waveform_harmony_5_level);
			}
		}
	}
	else if (evnt == _I2C_CONTROL_SLIDER_10)
	{
		// White Purple slider
		if (current_frame_index == 1)
		{
			// Waveform Amplitude Modulation ADSR Attack
			waveform_amp_mod_adsr_attack = normalize_slider_value(val / 37, 100, 0);									 // 0-3700
			slider_level_gap = waveform_amp_mod_adsr_attack - ui->verticalSlider_WaveformSynth_AmpMod_AdsrA->value(); // 0-100

			// Change slider value only when it matches the UI slider position.
			if (abs((float)slider_level_gap) < 100 / 5.0)
			{
				// Emits value changed signal.
				ui->verticalSlider_WaveformSynth_AmpMod_AdsrA->setValue(waveform_amp_mod_adsr_attack);
			}
		}
		else if (current_frame_index == 2)
		{
			// Filter 1 Frequency Modulation ADSR Attack
			filter_1_freq_mod_adsr_attack = normalize_slider_value(val / 37, 100, 0);									// 0-3700
			slider_level_gap = filter_1_freq_mod_adsr_attack - ui->verticalSlider_WaveformSynth_FreqMod_AdsrA_Filter_1->value(); // 0-100

			// Change slider value only when it matches the UI slider position.
			if (abs((float)slider_level_gap) < 100 / 5.0)
			{
				// Emits value changed signal.
				ui->verticalSlider_WaveformSynth_FreqMod_AdsrA_Filter_1->setValue(filter_1_freq_mod_adsr_attack);
			}
		}
		else if (current_frame_index == 3)
		{
			// Filter 2 Frequency Modulation ADSR Attack
			filter_2_freq_mod_adsr_attack = normalize_slider_value(val / 37, 100, 0);											 // 0-3700
			slider_level_gap = filter_2_freq_mod_adsr_attack - ui->verticalSlider_WaveformSynth_FreqMod_AdsrA_Filter_2->value(); // 0-100

			// Change slider value only when it matches the UI slider position.
			if (abs((float)slider_level_gap) < 100 / 5.0)
			{
				// Emits value changed signal.
				ui->verticalSlider_WaveformSynth_FreqMod_AdsrA_Filter_2->setValue(filter_2_freq_mod_adsr_attack);
			}
		}
	}
	else if (evnt == _I2C_CONTROL_SLIDER_11)
	{
		// White Blue slider
		if (current_frame_index == 1)
		{
			// Waveform Amplitude Modulation ADSR Decay
			waveform_amp_mod_adsr_decay = normalize_slider_value(val / 37, 100, 0);								  // 0-3700
			slider_level_gap = waveform_amp_mod_adsr_decay - ui->verticalSlider_WaveformSynth_AmpMod_AdsrD->value(); // 0-100

			// Change slider value only when it matches the UI slider position.
			if (abs((float)slider_level_gap) < 100 / 5.0)
			{
				// Emits value changed signal.
				ui->verticalSlider_WaveformSynth_AmpMod_AdsrD->setValue(waveform_amp_mod_adsr_decay);
			}
		}
		else if (current_frame_index == 2)
		{
			// Filter 1 Frequency Modulation ADSR Decay
			filter_1_freq_mod_adsr_decay = normalize_slider_value(val / 37, 100, 0);											 // 0-3700
			slider_level_gap = filter_1_freq_mod_adsr_decay - ui->verticalSlider_WaveformSynth_FreqMod_AdsrD_Filter_1->value(); // 0-100

			// Change slider value only when it matches the UI slider position.
			if (abs((float)slider_level_gap) < 100 / 5.0)
			{
				// Emits value changed signal.
				ui->verticalSlider_WaveformSynth_FreqMod_AdsrD_Filter_1->setValue(filter_1_freq_mod_adsr_decay);
			}
		}
		else if (current_frame_index == 3)
		{
			// Filter 2 Frequency Modulation ADSR Decay
			filter_2_freq_mod_adsr_decay = normalize_slider_value(val / 37, 100, 0);											 // 0-3700
			slider_level_gap = filter_2_freq_mod_adsr_decay - ui->verticalSlider_WaveformSynth_FreqMod_AdsrD_Filter_2->value(); // 0-100

			// Change slider value only when it matches the UI slider position.
			if (abs((float)slider_level_gap) < 100 / 5.0)
			{
				// Emits value changed signal.
				ui->verticalSlider_WaveformSynth_FreqMod_AdsrD_Filter_2->setValue(filter_2_freq_mod_adsr_decay);
			}
		}
	}
	else if (evnt == _I2C_CONTROL_SLIDER_12)
	{
		// White Green slider
		if (current_frame_index == 1)
		{
			// Waveform Amplitude Modulation ADSR Sustain
			waveform_amp_mod_adsr_sustain = normalize_slider_value(val / 37, 100, 0);								  // 0-3700
			slider_level_gap = waveform_amp_mod_adsr_sustain - ui->verticalSlider_WaveformSynth_AmpMod_AdsrS->value(); // 0-100

			// Change slider value only when it matches the UI slider position.
			if (abs((float)slider_level_gap) < 100 / 5.0)
			{
				// Emits value changed signal.
				ui->verticalSlider_WaveformSynth_AmpMod_AdsrS->setValue(waveform_amp_mod_adsr_sustain);
			}
		}
		else if (current_frame_index == 2)
		{
			// Filter 1 Frequency Modulation ADSR Sustain
			filter_1_freq_mod_adsr_sustain = normalize_slider_value(val / 37, 100, 0);											 // 0-3700
			slider_level_gap = filter_1_freq_mod_adsr_sustain - ui->verticalSlider_WaveformSynth_FreqMod_AdsrS_Filter_1->value(); // 0-100

			// Change slider value only when it matches the UI slider position.
			if (abs((float)slider_level_gap) < 100 / 5.0)
			{
				// Emits value changed signal.
				ui->verticalSlider_WaveformSynth_FreqMod_AdsrS_Filter_1->setValue(filter_1_freq_mod_adsr_sustain);
			}
		}
		else if (current_frame_index == 3)
		{
			// Filter 2 Frequency Modulation ADSR Sustain
			filter_2_freq_mod_adsr_sustain = normalize_slider_value(val / 37, 100, 0);											 // 0-3700
			slider_level_gap = filter_2_freq_mod_adsr_sustain - ui->verticalSlider_WaveformSynth_FreqMod_AdsrS_Filter_2->value(); // 0-100

			// Change slider value only when it matches the UI slider position.
			if (abs((float)slider_level_gap) < 100 / 5.0)
			{
				// Emits value changed signal.
				ui->verticalSlider_WaveformSynth_FreqMod_AdsrS_Filter_2->setValue(filter_2_freq_mod_adsr_sustain);
			}
		}
	}
	else if (evnt == _I2C_CONTROL_SLIDER_13)
	{
		// White White slider
		if (current_frame_index == 1)
		{
			// Waveform Amplitude Modulation ADSR Release
			waveform_amp_mod_adsr_release = normalize_slider_value(val / 37, 100, 0);								   // 0-3700
			slider_level_gap = waveform_amp_mod_adsr_release - ui->verticalSlider_WaveformSynth_AmpMod_AdsrR->value(); // 0-100

			// Change slider value only when it matches the UI slider position.
			if (abs((float)slider_level_gap) < 100 / 5.0)
			{
				// Emits value changed signal.
				ui->verticalSlider_WaveformSynth_AmpMod_AdsrR->setValue(waveform_amp_mod_adsr_release);
			}
		}
		else if (current_frame_index == 2)
		{
			// Filter 1 Frequency Modulation ADSR Release
			filter_1_freq_mod_adsr_release = normalize_slider_value(val / 37, 100, 0);											  // 0-3700
			slider_level_gap = filter_1_freq_mod_adsr_release - ui->verticalSlider_WaveformSynth_FreqMod_AdsrR_Filter_1->value(); // 0-100

			// Change slider value only when it matches the UI slider position.
			if (abs((float)slider_level_gap) < 100 / 5.0)
			{
				// Emits value changed signal.
				ui->verticalSlider_WaveformSynth_FreqMod_AdsrR_Filter_1->setValue(filter_1_freq_mod_adsr_release);
			}
		}
		else if (current_frame_index == 3)
		{
			// Filter 2 Frequency Modulation ADSR Release
			filter_2_freq_mod_adsr_release = normalize_slider_value(val / 37, 100, 0);											  // 0-3700
			slider_level_gap = filter_2_freq_mod_adsr_release - ui->verticalSlider_WaveformSynth_FreqMod_AdsrR_Filter_2->value(); // 0-100

			// Change slider value only when it matches the UI slider position.
			if (abs((float)slider_level_gap) < 100 / 5.0)
			{
				// Emits value changed signal.
				ui->verticalSlider_WaveformSynth_FreqMod_AdsrR_Filter_2->setValue(filter_2_freq_mod_adsr_release);
			}
		}
	}
}
