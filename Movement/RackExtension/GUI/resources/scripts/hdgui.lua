-- Movement GUI Script
-- Copyright 2013 Blamsoft, Inc.
format_version = "2.0"

front = jbox.panel{
	graphics= { main_node="/root/Panel" },
	widgets = {
		-- Device Name
		jbox.device_name{
			graphics={
				main_node="/root/gui/Device_Name",
			},
		},
		-- Patch Browser
		jbox.patch_browse_group{
			graphics={
				main_node="/root/gui/Patch_Browse_Group",
			},
		},
		jbox.patch_name{
			graphics={
				main_node="/root/gui/Patch_Display",
				boundaries={left=-32, right=32, bottom=-3.5, top=4}
			},
			text_style = "Bold LCD font",
			fg_color = {235,0,0},
			loader_alt_color = {0,0,0},
			center = true,
		},
		-- Pitch Bend
		--jbox.number{
			-- value="/custom_properties/pitch_bend",
			-- performance = pitchbend
			-- iir = 0.99
		--},
		-- Waveform Display
		jbox.static_decoration{
			graphics={
				main_node="/root/gui/Waveform_Display/Waveform_Display/Display/Display/Glass",
			},
			blend_mode="normal"
	    },
		jbox.custom_display{
			graphics={
				main_node="/root/gui/Waveform_Display/Waveform_Display/Display/Display/Pixels",
			},
			display_width_pixels = 278,
			display_height_pixels = 62,
			draw_function="display_waveform",
			gesture_function="recognize_gesture",
			values={ 
				"/custom_properties/level_1",
				"/custom_properties/level_2",
				"/custom_properties/level_3",
				"/custom_properties/level_4",
				"/custom_properties/level_5",
				"/custom_properties/level_6",
				"/custom_properties/level_7",
				"/custom_properties/level_8",
				"/custom_properties/time_1",
				"/custom_properties/time_2",
				"/custom_properties/time_3",
				"/custom_properties/time_4",
				"/custom_properties/time_5",
				"/custom_properties/time_6",
				"/custom_properties/time_7",
				"/custom_properties/time_8",
				"/custom_properties/time_1_synced",
				"/custom_properties/time_2_synced",
				"/custom_properties/time_3_synced",
				"/custom_properties/time_4_synced",
				"/custom_properties/time_5_synced",
				"/custom_properties/time_6_synced",
				"/custom_properties/time_7_synced",
				"/custom_properties/time_8_synced",
				"/custom_properties/curve_1",
				"/custom_properties/curve_2",
				"/custom_properties/curve_3",
				"/custom_properties/curve_4",
				"/custom_properties/curve_5",
				"/custom_properties/curve_6",
				"/custom_properties/curve_7",
				"/custom_properties/curve_8",
				"/custom_properties/loop_1",
				"/custom_properties/loop_2",
				"/custom_properties/loop_3",
				"/custom_properties/loop_4",
				"/custom_properties/loop_5",
				"/custom_properties/loop_6",
				"/custom_properties/loop_7",
				"/custom_properties/loop_8",
				"/custom_properties/sustain",
				"/custom_properties/mode",
				"/custom_properties/trigger_mode",
				"/custom_properties/attack_mode",
				"/custom_properties/smoothing",
				"/custom_properties/polarity",
				"/custom_properties/seconds",
			},
			-- ui_text = "Change Stage 1 Time"
			-- ui_text = "Change Stage 2 Time"
			-- ui_text = "Change Stage 3 Time"
			-- ui_text = "Change Stage 4 Time"
			-- ui_text = "Change Stage 5 Time"
			-- ui_text = "Change Stage 6 Time"
			-- ui_text = "Change Stage 7 Time"
			-- ui_text = "Change Stage 8 Time"
			-- ui_text = "Change Stage 1 Properties"
			-- ui_text = "Change Stage 2 Properties"
			-- ui_text = "Change Stage 3 Properties"
			-- ui_text = "Change Stage 4 Properties"
			-- ui_text = "Change Stage 5 Properties"
			-- ui_text = "Change Stage 6 Properties"
			-- ui_text = "Change Stage 7 Properties"
			-- ui_text = "Change Stage 8 Properties"
			-- ui_text = "Change Stage 1 Curve"
			-- ui_text = "Change Stage 2 Curve"
			-- ui_text = "Change Stage 3 Curve"
			-- ui_text = "Change Stage 4 Curve"
			-- ui_text = "Change Stage 5 Curve"
			-- ui_text = "Change Stage 6 Curve"
			-- ui_text = "Change Stage 7 Curve"
			-- ui_text = "Change Stage 8 Curve"
			-- ui_text = "Change Stage 1 Level"
			-- ui_text = "Change Stage 2 Level"
			-- ui_text = "Change Stage 3 Level"
			-- ui_text = "Change Stage 4 Level"
			-- ui_text = "Change Stage 5 Level"
			-- ui_text = "Change Stage 6 Level"
			-- ui_text = "Change Stage 7 Level"
			-- ui_text = "Change Stage 8 Level"
        },
		--jbox.number{
			-- value="/custom_properties/seconds",
			-- ui_name = "Seconds"
			-- rt_owner = true
		--},
		-- Controls
		-- ui_group = "Main Controls"
		jbox.sequence_fader{
			graphics={
				main_node="/root/gui/Controls/Trigger_Mode",
				boundaries={left=-6, right=6, bottom=-10, top=7}
			},
			value = "/custom_properties/trigger_mode",
			-- ui_name = "Trigger Mode"
			-- short_ui_name = "Trig"
			-- shortest_ui_name = "Trig"
			-- ui_selector_text = "Legato"
			-- ui_selector_text = "Retrigger"
			-- ui_selector_text = "Hold"
		},
		jbox.sequence_fader{
			graphics={
				main_node="/root/gui/Mode",
				boundaries={left=-25, right=25, bottom=-6, top=6},
				hit_boundaries={left=-25, right=25, bottom=-6, top=6},
			},
			value = "/custom_properties/mode",
			orientation = "horizontal"
			-- ui_name = "Main Mode"
			-- short_ui_name = "Mode"
			-- shortest_ui_name = "Mode"
			-- ui_selector_text = "Low Frequency"
			-- ui_selector_text = "Sync"
			-- ui_selector_text = "Fit"
			-- ui_selector_text = "High Frequency"
			-- crossfade = 10 ms
		},
		jbox.zero_snap_knob{
			graphics={
				main_node="/root/gui/Controls/Coarse_Trim",
				boundaries={left=-10, right=10, bottom=-15, top=7},
				hit_boundaries={left=-10, right=10, bottom=-10, top=7},
			},
			value_switch = "/custom_properties/mode",
			values = {
				"/custom_properties/coarse_trim",
				-- ui_name = "Coarse Trim"
				-- short_ui_name = "TLF"
				-- shortest_ui_name = "TLF"
				-- data_to_gui = math.pow(10, 2*data_value - 1)
				-- gui_to_data = 0.5*(math.log10(gui_value) + 1)
				-- decimals = 1
				-- default = 0.5
				"/custom_properties/coarse_trim_synced",
				-- ui_name = "Coarse Multiplier"
				-- short_ui_name = "TSyn"
				-- shortest_ui_name = "TSyn"
				-- ui_selector_text = "1/10"
				-- ui_selector_text = "1/9"
				-- ui_selector_text = "1/8"
				-- ui_selector_text = "1/7"
				-- ui_selector_text = "1/6"
				-- ui_selector_text = "1/5"
				-- ui_selector_text = "1/4"
				-- ui_selector_text = "1/3"
				-- ui_selector_text = "1/2"
				-- ui_selector_text = "1"
				-- ui_selector_text = "2"
				-- ui_selector_text = "3"
				-- ui_selector_text = "4"
				-- ui_selector_text = "5"
				-- ui_selector_text = "6"
				-- ui_selector_text = "7"
				-- ui_selector_text = "8"
				-- ui_selector_text = "9"
				-- ui_selector_text = "10"
				-- default = 9
				"/custom_properties/coarse_trim_fit",
				-- ui_name = "Time Fit"
				-- short_ui_name = "TFit"
				-- shortest_ui_name = "TFit"
				-- ui_selector_text = "1/128"
				-- ui_selector_text = "1/64"
				-- ui_selector_text = "1/32"
				-- ui_selector_text = "1/32T"
				-- ui_selector_text = "1/16"
				-- ui_selector_text = "1/16T"
				-- ui_selector_text = "1/8"
				-- ui_selector_text = "1/8T"
				-- ui_selector_text = "3/16"
				-- ui_selector_text = "1/4"
				-- ui_selector_text = "3/8"
				-- ui_selector_text = "1/2"
				-- ui_selector_text = "3/4"
				-- ui_selector_text = "4/4"
				-- ui_selector_text = "5/4"
				-- ui_selector_text = "3/2"
				-- ui_selector_text = "7/4"
				-- ui_selector_text = "8/4"
				-- ui_selector_text = "12/4"
				-- ui_selector_text = "16/4"
				-- default = 9
				"/custom_properties/coarse_semitones",
				-- ui_name = "Coarse Semitones"
				-- short_ui_name = "Semi"
				-- shortest_ui_name = "Semi"
				-- min = -36
				-- max = 36
				-- default = 0
				-- stepped = true
			},
		},
		jbox.zero_snap_knob{
			graphics={
				main_node="/root/gui/Controls/Fine_Trim",
				boundaries={left=-10, right=10, bottom=-15, top=7},
				hit_boundaries={left=-10, right=10, bottom=-10, top=7},
			},
			value_switch = "/custom_properties/mode",
			values = {
				"/custom_properties/fine_trim",
				-- ui_name = "Fine Trim"
				-- short_ui_name = "Fine"
				-- shortest_ui_name = "Fine"
				-- data_to_gui = math.pow(2, 2*data_value - 1)
				-- gui_to_data = 0.5*(math.log10(gui_value)/math.log10(2) + 1)
				-- decimals = 2
				-- default = 0.5
				"/custom_properties/fine_trim",
				"/custom_properties/fine_trim",
				"/custom_properties/fine_seimtones",
				-- ui_name = "Fine Semitones"
				-- short_ui_name = "Fine Sem"
				-- shortest_ui_name = "FSem"
				-- min = -0.5
				-- max = 0.5
				-- decimals = 3
				-- default = 0.0
			},
		},
		jbox.zero_snap_knob{
			graphics={
				main_node="/root/gui/Controls/Key_Span",
				boundaries={left=-10, right=10, bottom=-15, top=7},
				hit_boundaries={left=-10, right=10, bottom=-10, top=7},
			},
			value_switch = "/custom_properties/mode",
			values = {
				"/custom_properties/note_amount",
				-- ui_name = "Note Amount"
				-- short_ui_name = "Note"
				-- shortest_ui_name = "Note"
				-- min = 0
				-- max = 127
				"/custom_properties/note_amount",
				"/custom_properties/note_amount",
				"/custom_properties/note_semitones",
				-- ui_name = "Note Semitones"
				-- short_ui_name = "NSem"
				-- shortest_ui_name = "NSem"
				-- min = 0
				-- max = 2
				-- default = 1
				-- decimals = 2
			},
		},
		jbox.sequence_fader{
			graphics={
				main_node="/root/gui/Controls/Attack_Mode",
				boundaries={left=-6, right=6, bottom=-10, top=7}
			},
			value = "/custom_properties/attack_mode",
			-- ui_name = "Attack Mode"
			-- short_ui_name = "Attack"
			-- shortest_ui_name = "Atck"
			-- ui_selector_text = "Adaptive"
			-- ui_selector_text = "Reset"
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Controls/Smoothing",
				boundaries={left=-10, right=10, bottom=-15, top=7},
				hit_boundaries={left=-10, right=10, bottom=-10, top=7},
			},
			value = "/custom_properties/smoothing",
			-- ui_name = "Smoothing"
			-- short_ui_name = "Smooth"
			-- shortest_ui_name = "Smth"
			-- min = 0
			-- max = 127
			-- iir = 0.99
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Controls/Velocity_Amount",
				boundaries={left=-10, right=10, bottom=-15, top=7},
				hit_boundaries={left=-10, right=10, bottom=-10, top=7},
			},
			value = "/custom_properties/velocity_amount",
			-- ui_name = "Velocity Amount"
			-- short_ui_name = "Vel Amt"
			-- shortest_ui_name = "Vel"
			-- min = 0
			-- max = 127
			-- iir = 0.99
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Controls/Amp_Trim",
				boundaries={left=-10, right=10, bottom=-15, top=9},
				hit_boundaries={left=-10, right=10, bottom=-10, top=9},
			},
			value = "/custom_properties/amp_trim",
			-- ui_name = "Amp Level"
			-- short_ui_name = "Amp"
			-- shortest_ui_name = "Amp"
			-- data_to_gui = 100*data_value*data_value*data_value
			-- gui_to_data = math.pow(0.01*gui_value, 1.0/3.0)
			-- decimals = 1
			-- units = "%"
			-- default = 0.75
			-- iir = 0.99
		},
		-- Sustains
		jbox.radio_button{
			graphics={
				main_node="/root/gui/Sustains/Sustain_Stage_1",
				boundaries={left=-5, right=5, bottom=-5, top=5}
			},
			value = "/custom_properties/sustain",
			index = 0,
			-- min = 1
			-- max = 8
			-- ui_name = "Sustain Stage"
			-- short_ui_name = "Sustain"
			-- shortest_ui_name = "Sust"
		},
		jbox.radio_button{
			graphics={
				main_node="/root/gui/Sustains/Sustain_Stage_2",
				boundaries={left=-5, right=5, bottom=-5, top=5}
			},
			value = "/custom_properties/sustain",
			index = 1,
			-- min = 1
			-- max = 8
			-- ui_name = "Sustain Stage"
			-- short_ui_name = "Sustain"
			-- shortest_ui_name = "Sust"
		},
		jbox.radio_button{
			graphics={
				main_node="/root/gui/Sustains/Sustain_Stage_3",
				boundaries={left=-5, right=5, bottom=-5, top=5}
			},
			value = "/custom_properties/sustain",
			index = 2,
			-- min = 1
			-- max = 8
			-- ui_name = "Sustain Stage"
			-- short_ui_name = "Sustain"
			-- shortest_ui_name = "Sust"
		},
		jbox.radio_button{
			graphics={
				main_node="/root/gui/Sustains/Sustain_Stage_4",
				boundaries={left=-5, right=5, bottom=-5, top=5}
			},
			value = "/custom_properties/sustain",
			index = 3,
			-- min = 1
			-- max = 8
			-- ui_name = "Sustain Stage"
			-- short_ui_name = "Sustain"
			-- shortest_ui_name = "Sust"
		},
		jbox.radio_button{
			graphics={
				main_node="/root/gui/Sustains/Sustain_Stage_5",
				boundaries={left=-5, right=5, bottom=-5, top=5}
			},
			value = "/custom_properties/sustain",
			index = 4,
			-- min = 1
			-- max = 8
			-- ui_name = "Sustain Stage"
			-- short_ui_name = "Sustain"
			-- shortest_ui_name = "Sust"
		},
		jbox.radio_button{
			graphics={
				main_node="/root/gui/Sustains/Sustain_Stage_6",
				boundaries={left=-5, right=5, bottom=-5, top=5}
			},
			value = "/custom_properties/sustain",
			index = 5,
			-- min = 1
			-- max = 8
			-- ui_name = "Sustain Stage"
			-- short_ui_name = "Sustain"
			-- shortest_ui_name = "Sust"
		},
		jbox.radio_button{
			graphics={
				main_node="/root/gui/Sustains/Sustain_Stage_7",
				boundaries={left=-5, right=5, bottom=-5, top=5}
			},
			value = "/custom_properties/sustain",
			index = 6,
			-- min = 1
			-- max = 8
			-- ui_name = "Sustain Stage"
			-- short_ui_name = "Sustain"
			-- shortest_ui_name = "Sust"
		},
		jbox.radio_button{
			graphics={
				main_node="/root/gui/Sustains/Sustain_Stage_8",
				boundaries={left=-5, right=5, bottom=-5, top=5}
			},
			value = "/custom_properties/sustain",
			index = 7,
			-- min = 1
			-- max = 8
			-- ui_name = "Sustain Stage"
			-- short_ui_name = "Sustain"
			-- shortest_ui_name = "Sust"
		},
		-- Levels
		-- ui_group = "Stage Levels"
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Levels/Level_Stage_1",
				boundaries={left=-6.5, right=6.5, bottom=-8, top=6.3},
				hit_boundaries={left=-6.5, right=6.5, bottom=-6.5, top=6.3},
			},
			value = "/custom_properties/level_1",
			-- ui_name = "Stage 1 Level"
			-- short_ui_name = "Level 1"
			-- shortest_ui_name = "Lev1"
			-- data_to_gui = 100*data_value*data_value*data_value
			-- gui_to_data = math.pow(0.01*gui_value, 1.0/3.0)
			-- decimals = 1
			-- units = "%"
			-- iir = 0.99
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Levels/Level_Stage_2",
				boundaries={left=-6.5, right=6.5, bottom=-8, top=6.3},
				hit_boundaries={left=-6.5, right=6.5, bottom=-6.5, top=6.3},
			},
			value = "/custom_properties/level_2",
			-- ui_name = "Stage 2 Level"
			-- short_ui_name = "Level 2"
			-- shortest_ui_name = "Lev2"
			-- data_to_gui = 100*data_value*data_value*data_value
			-- gui_to_data = math.pow(0.01*gui_value, 1.0/3.0)
			-- decimals = 1
			-- units = "%"
			-- iir = 0.99
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Levels/Level_Stage_3",
				boundaries={left=-6.5, right=6.5, bottom=-8, top=6.3},
				hit_boundaries={left=-6.5, right=6.5, bottom=-6.5, top=6.3},
			},
			value = "/custom_properties/level_3",
			-- ui_name = "Stage 3 Level"
			-- short_ui_name = "Level 3"
			-- shortest_ui_name = "Lev3"
			-- data_to_gui = 100*data_value*data_value*data_value
			-- gui_to_data = math.pow(0.01*gui_value, 1.0/3.0)
			-- decimals = 1
			-- units = "%"
			-- iir = 0.99
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Levels/Level_Stage_4",
				boundaries={left=-6.5, right=6.5, bottom=-8, top=6.3},
				hit_boundaries={left=-6.5, right=6.5, bottom=-6.5, top=6.3},
			},
			value = "/custom_properties/level_4",
			-- ui_name = "Stage 4 Level"
			-- short_ui_name = "Level 4"
			-- shortest_ui_name = "Lev4"
			-- data_to_gui = 100*data_value*data_value*data_value
			-- gui_to_data = math.pow(0.01*gui_value, 1.0/3.0)
			-- decimals = 1
			-- units = "%"
			-- iir = 0.99
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Levels/Level_Stage_5",
				boundaries={left=-6.5, right=6.5, bottom=-8, top=6.3},
				hit_boundaries={left=-6.5, right=6.5, bottom=-6.5, top=6.3},
			},
			value = "/custom_properties/level_5",
			-- ui_name = "Stage 5 Level"
			-- short_ui_name = "Level 5"
			-- shortest_ui_name = "Lev5"
			-- data_to_gui = 100*data_value*data_value*data_value
			-- gui_to_data = math.pow(0.01*gui_value, 1.0/3.0)
			-- decimals = 1
			-- units = "%"
			-- iir = 0.99
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Levels/Level_Stage_6",
				boundaries={left=-6.5, right=6.5, bottom=-8, top=6.3},
				hit_boundaries={left=-6.5, right=6.5, bottom=-6.5, top=6.3},
			},
			value = "/custom_properties/level_6",
			-- ui_name = "Stage 6 Level"
			-- short_ui_name = "Level 6"
			-- shortest_ui_name = "Lev6"
			-- data_to_gui = 100*data_value*data_value*data_value
			-- gui_to_data = math.pow(0.01*gui_value, 1.0/3.0)
			-- decimals = 1
			-- units = "%"
			-- iir = 0.99
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Levels/Level_Stage_7",
				boundaries={left=-6.5, right=6.5, bottom=-8, top=6.3},
				hit_boundaries={left=-6.5, right=6.5, bottom=-6.5, top=6.3},
			},
			value = "/custom_properties/level_7",
			-- ui_name = "Stage 7 Level"
			-- short_ui_name = "Level 7"
			-- shortest_ui_name = "Lev7"
			-- data_to_gui = 100*data_value*data_value*data_value
			-- gui_to_data = math.pow(0.01*gui_value, 1.0/3.0)
			-- decimals = 1
			-- units = "%"
			-- iir = 0.99
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Levels/Level_Stage_8",
				boundaries={left=-6.5, right=6.5, bottom=-8, top=6.3},
				hit_boundaries={left=-6.5, right=6.5, bottom=-6.5, top=6.3},
			},
			value = "/custom_properties/level_8",
			-- ui_name = "Stage 8 Level"
			-- short_ui_name = "Level 8"
			-- shortest_ui_name = "Lev8"
			-- data_to_gui = 100*data_value*data_value*data_value
			-- gui_to_data = math.pow(0.01*gui_value, 1.0/3.0)
			-- decimals = 1
			-- units = "%"
			-- iir = 0.99
		},
		-- Times
		-- ui_group = "Stage Times"
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Times/Time_Stage_1",
				boundaries={left=-6.5, right=6.5, bottom=-8, top=6.3},
				hit_boundaries={left=-6.5, right=6.5, bottom=-6.5, top=6.3},
			},
			value_switch = "/custom_properties/mode",
			values = {
				"/custom_properties/time_1",
				-- ui_name = "Stage 1 Time"
				-- short_ui_name = "Time 1"
				-- shortest_ui_name = "Tim1"
				-- data_to_gui = math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001
				-- gui_to_data = 0.24999728582466339409682143297594*(math.log10(gui_value + 0.001) + 3.0)
				-- decimals = 4
				-- default = 0.675
				-- units = "s"
				-- iir = 0.99
				"/custom_properties/time_1_synced",
				-- ui_name = "Stage 1 Time Synced"
				-- short_ui_name = "T1Synced"
				-- shortest_ui_name = "T1Sy"
				-- default = 10
				-- ui_selector_text = "0"
				-- ui_selector_text = "1/128"
				-- ui_selector_text = "1/64"
				-- ui_selector_text = "1/32"
				-- ui_selector_text = "1/32T"
				-- ui_selector_text = "1/16"
				-- ui_selector_text = "1/16T"
				-- ui_selector_text = "1/8"
				-- ui_selector_text = "1/8T"
				-- ui_selector_text = "3/16"
				-- ui_selector_text = "1/4"
				-- ui_selector_text = "3/8"
				-- ui_selector_text = "1/2"
				-- ui_selector_text = "3/4"
				-- ui_selector_text = "4/4"
				-- ui_selector_text = "5/4"
				-- ui_selector_text = "3/2"
				-- ui_selector_text = "7/4"
				-- ui_selector_text = "8/4"
				-- ui_selector_text = "12/4"
				-- ui_selector_text = "16/4"
				"/custom_properties/time_1",
				"/custom_properties/time_1",
			},
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Times/Time_Stage_2",
				boundaries={left=-6.5, right=6.5, bottom=-8, top=6.3},
				hit_boundaries={left=-6.5, right=6.5, bottom=-6.5, top=6.3},
			},
			value_switch = "/custom_properties/mode",
			values = {
				"/custom_properties/time_2",
				-- ui_name = "Stage 2 Time"
				-- short_ui_name = "Time 2"
				-- shortest_ui_name = "Tim2"
				-- data_to_gui = math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001
				-- gui_to_data = 0.24999728582466339409682143297594*(math.log10(gui_value + 0.001) + 3.0)
				-- decimals = 4
				-- default = 0.675
				-- units = "s"
				-- iir = 0.99
				"/custom_properties/time_2_synced",
				-- ui_name = "Stage 2 Time Synced"
				-- short_ui_name = "T2Synced"
				-- shortest_ui_name = "T2Sy"
				-- default = 10
				-- ui_selector_text = "0"
				-- ui_selector_text = "1/128"
				-- ui_selector_text = "1/64"
				-- ui_selector_text = "1/32"
				-- ui_selector_text = "1/32T"
				-- ui_selector_text = "1/16"
				-- ui_selector_text = "1/16T"
				-- ui_selector_text = "1/8"
				-- ui_selector_text = "1/8T"
				-- ui_selector_text = "3/16"
				-- ui_selector_text = "1/4"
				-- ui_selector_text = "3/8"
				-- ui_selector_text = "1/2"
				-- ui_selector_text = "3/4"
				-- ui_selector_text = "4/4"
				-- ui_selector_text = "5/4"
				-- ui_selector_text = "3/2"
				-- ui_selector_text = "7/4"
				-- ui_selector_text = "8/4"
				-- ui_selector_text = "12/4"
				-- ui_selector_text = "16/4"
				"/custom_properties/time_2",
				"/custom_properties/time_2",
			},
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Times/Time_Stage_3",
				boundaries={left=-6.5, right=6.5, bottom=-8, top=6.3},
				hit_boundaries={left=-6.5, right=6.5, bottom=-6.5, top=6.3},
			},
			value_switch = "/custom_properties/mode",
			values = {
				"/custom_properties/time_3",
				-- ui_name = "Stage 3 Time"
				-- short_ui_name = "Time 3"
				-- shortest_ui_name = "Tim3"
				-- data_to_gui = math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001
				-- gui_to_data = 0.24999728582466339409682143297594*(math.log10(gui_value + 0.001) + 3.0)
				-- decimals = 4
				-- default = 0.675
				-- units = "s"
				-- iir = 0.99
				"/custom_properties/time_3_synced",
				-- ui_name = "Stage 3 Time Synced"
				-- short_ui_name = "T3Synced"
				-- shortest_ui_name = "T3Sy"
				-- default = 10
				-- ui_selector_text = "0"
				-- ui_selector_text = "1/128"
				-- ui_selector_text = "1/64"
				-- ui_selector_text = "1/32"
				-- ui_selector_text = "1/32T"
				-- ui_selector_text = "1/16"
				-- ui_selector_text = "1/16T"
				-- ui_selector_text = "1/8"
				-- ui_selector_text = "1/8T"
				-- ui_selector_text = "3/16"
				-- ui_selector_text = "1/4"
				-- ui_selector_text = "3/8"
				-- ui_selector_text = "1/2"
				-- ui_selector_text = "3/4"
				-- ui_selector_text = "4/4"
				-- ui_selector_text = "5/4"
				-- ui_selector_text = "3/2"
				-- ui_selector_text = "7/4"
				-- ui_selector_text = "8/4"
				-- ui_selector_text = "12/4"
				-- ui_selector_text = "16/4"
				"/custom_properties/time_3",
				"/custom_properties/time_3",
			},
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Times/Time_Stage_4",
				boundaries={left=-6.5, right=6.5, bottom=-8, top=6.3},
				hit_boundaries={left=-6.5, right=6.5, bottom=-6.5, top=6.3},
			},
			value_switch = "/custom_properties/mode",
			values = {
				"/custom_properties/time_4",
				-- ui_name = "Stage 4 Time"
				-- short_ui_name = "Time 4"
				-- shortest_ui_name = "Tim4"
				-- data_to_gui = math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001
				-- gui_to_data = 0.24999728582466339409682143297594*(math.log10(gui_value + 0.001) + 3.0)
				-- decimals = 4
				-- default = 0.675
				-- units = "s"
				-- iir = 0.99
				"/custom_properties/time_4_synced",
				-- ui_name = "Stage 4 Time Synced"
				-- short_ui_name = "T4Synced"
				-- shortest_ui_name = "T4Sy"
				-- default = 10
				-- ui_selector_text = "0"
				-- ui_selector_text = "1/128"
				-- ui_selector_text = "1/64"
				-- ui_selector_text = "1/32"
				-- ui_selector_text = "1/32T"
				-- ui_selector_text = "1/16"
				-- ui_selector_text = "1/16T"
				-- ui_selector_text = "1/8"
				-- ui_selector_text = "1/8T"
				-- ui_selector_text = "3/16"
				-- ui_selector_text = "1/4"
				-- ui_selector_text = "3/8"
				-- ui_selector_text = "1/2"
				-- ui_selector_text = "3/4"
				-- ui_selector_text = "4/4"
				-- ui_selector_text = "5/4"
				-- ui_selector_text = "3/2"
				-- ui_selector_text = "7/4"
				-- ui_selector_text = "8/4"
				-- ui_selector_text = "12/4"
				-- ui_selector_text = "16/4"
				"/custom_properties/time_4",
				"/custom_properties/time_4",
			},
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Times/Time_Stage_5",
				boundaries={left=-6.5, right=6.5, bottom=-8, top=6.3},
				hit_boundaries={left=-6.5, right=6.5, bottom=-6.5, top=6.3},
			},
			value_switch = "/custom_properties/mode",
			values = {
				"/custom_properties/time_5",
				-- ui_name = "Stage 5 Time"
				-- short_ui_name = "Time 5"
				-- shortest_ui_name = "Tim5"
				-- data_to_gui = math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001
				-- gui_to_data = 0.24999728582466339409682143297594*(math.log10(gui_value + 0.001) + 3.0)
				-- decimals = 4
				-- default = 0.675
				-- units = "s"
				-- iir = 0.99
				"/custom_properties/time_5_synced",
				-- ui_name = "Stage 5 Time Synced"
				-- short_ui_name = "T5Synced"
				-- shortest_ui_name = "T5Sy"
				-- default = 10
				-- ui_selector_text = "0"
				-- ui_selector_text = "1/128"
				-- ui_selector_text = "1/64"
				-- ui_selector_text = "1/32"
				-- ui_selector_text = "1/32T"
				-- ui_selector_text = "1/16"
				-- ui_selector_text = "1/16T"
				-- ui_selector_text = "1/8"
				-- ui_selector_text = "1/8T"
				-- ui_selector_text = "3/16"
				-- ui_selector_text = "1/4"
				-- ui_selector_text = "3/8"
				-- ui_selector_text = "1/2"
				-- ui_selector_text = "3/4"
				-- ui_selector_text = "4/4"
				-- ui_selector_text = "5/4"
				-- ui_selector_text = "3/2"
				-- ui_selector_text = "7/4"
				-- ui_selector_text = "8/4"
				-- ui_selector_text = "12/4"
				-- ui_selector_text = "16/4"
				"/custom_properties/time_5",
				"/custom_properties/time_5",
			},
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Times/Time_Stage_6",
				boundaries={left=-6.5, right=6.5, bottom=-8, top=6.3},
				hit_boundaries={left=-6.5, right=6.5, bottom=-6.5, top=6.3},
			},
			value_switch = "/custom_properties/mode",
			values = {
				"/custom_properties/time_6",
				-- ui_name = "Stage 6 Time"
				-- short_ui_name = "Time 6"
				-- shortest_ui_name = "Tim6"
				-- data_to_gui = math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001
				-- gui_to_data = 0.24999728582466339409682143297594*(math.log10(gui_value + 0.001) + 3.0)
				-- decimals = 4
				-- default = 0.675
				-- units = "s"
				-- iir = 0.99
				"/custom_properties/time_6_synced",
				-- ui_name = "Stage 6 Time Synced"
				-- short_ui_name = "T6Synced"
				-- shortest_ui_name = "T6Sy"
				-- default = 10
				-- ui_selector_text = "0"
				-- ui_selector_text = "1/128"
				-- ui_selector_text = "1/64"
				-- ui_selector_text = "1/32"
				-- ui_selector_text = "1/32T"
				-- ui_selector_text = "1/16"
				-- ui_selector_text = "1/16T"
				-- ui_selector_text = "1/8"
				-- ui_selector_text = "1/8T"
				-- ui_selector_text = "3/16"
				-- ui_selector_text = "1/4"
				-- ui_selector_text = "3/8"
				-- ui_selector_text = "1/2"
				-- ui_selector_text = "3/4"
				-- ui_selector_text = "4/4"
				-- ui_selector_text = "5/4"
				-- ui_selector_text = "3/2"
				-- ui_selector_text = "7/4"
				-- ui_selector_text = "8/4"
				-- ui_selector_text = "12/4"
				-- ui_selector_text = "16/4"
				"/custom_properties/time_6",
				"/custom_properties/time_6",
			},
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Times/Time_Stage_7",
				boundaries={left=-6.5, right=6.5, bottom=-8, top=6.3},
				hit_boundaries={left=-6.5, right=6.5, bottom=-6.5, top=6.3},
			},
			value_switch = "/custom_properties/mode",
			values = {
				"/custom_properties/time_7",
				-- ui_name = "Stage 7 Time"
				-- short_ui_name = "Time 7"
				-- shortest_ui_name = "Tim7"
				-- data_to_gui = math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001
				-- gui_to_data = 0.24999728582466339409682143297594*(math.log10(gui_value + 0.001) + 3.0)
				-- decimals = 4
				-- default = 0.675
				-- units = "s"
				-- iir = 0.99
				"/custom_properties/time_7_synced",
				-- ui_name = "Stage 7 Time Synced"
				-- short_ui_name = "T7Synced"
				-- shortest_ui_name = "T7Sy"
				-- default = 10
				-- ui_selector_text = "0"
				-- ui_selector_text = "1/128"
				-- ui_selector_text = "1/64"
				-- ui_selector_text = "1/32"
				-- ui_selector_text = "1/32T"
				-- ui_selector_text = "1/16"
				-- ui_selector_text = "1/16T"
				-- ui_selector_text = "1/8"
				-- ui_selector_text = "1/8T"
				-- ui_selector_text = "3/16"
				-- ui_selector_text = "1/4"
				-- ui_selector_text = "3/8"
				-- ui_selector_text = "1/2"
				-- ui_selector_text = "3/4"
				-- ui_selector_text = "4/4"
				-- ui_selector_text = "5/4"
				-- ui_selector_text = "3/2"
				-- ui_selector_text = "7/4"
				-- ui_selector_text = "8/4"
				-- ui_selector_text = "12/4"
				-- ui_selector_text = "16/4"
				"/custom_properties/time_7",
				"/custom_properties/time_7",
			},
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Times/Time_Stage_8",
				boundaries={left=-6.5, right=6.5, bottom=-8, top=6.3},
				hit_boundaries={left=-6.5, right=6.5, bottom=-6.5, top=6.3},
			},
			value_switch = "/custom_properties/mode",
			values = {
				"/custom_properties/time_8",
				-- ui_name = "Stage 8 Time"
				-- short_ui_name = "Time 8"
				-- shortest_ui_name = "Tim8"
				-- data_to_gui = math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001
				-- gui_to_data = 0.24999728582466339409682143297594*(math.log10(gui_value + 0.001) + 3.0)
				-- decimals = 4
				-- default = 0.675
				-- units = "s"
				-- iir = 0.99
				"/custom_properties/time_8_synced",
				-- ui_name = "Stage 8 Time Synced"
				-- short_ui_name = "T8Synced"
				-- shortest_ui_name = "T8Sy"
				-- default = 10
				-- ui_selector_text = "0"
				-- ui_selector_text = "1/128"
				-- ui_selector_text = "1/64"
				-- ui_selector_text = "1/32"
				-- ui_selector_text = "1/32T"
				-- ui_selector_text = "1/16"
				-- ui_selector_text = "1/16T"
				-- ui_selector_text = "1/8"
				-- ui_selector_text = "1/8T"
				-- ui_selector_text = "3/16"
				-- ui_selector_text = "1/4"
				-- ui_selector_text = "3/8"
				-- ui_selector_text = "1/2"
				-- ui_selector_text = "3/4"
				-- ui_selector_text = "4/4"
				-- ui_selector_text = "5/4"
				-- ui_selector_text = "3/2"
				-- ui_selector_text = "7/4"
				-- ui_selector_text = "8/4"
				-- ui_selector_text = "12/4"
				-- ui_selector_text = "16/4"
				"/custom_properties/time_8",
				"/custom_properties/time_8",
			},
		},
		-- Curves
		-- ui_group = "Stage Curves"
		jbox.zero_snap_knob{
			graphics={
				main_node="/root/gui/Curves/Curve_Stage_1",
				boundaries={left=-6.5, right=6.5, bottom=-7.6, top=6.3},
				hit_boundaries={left=-6.5, right=6.5, bottom=-6.5, top=6.3},
			},
			value = "/custom_properties/curve_1",
			-- ui_name = "Stage 1 Curve"
			-- short_ui_name = "Curve 1"
			-- shortest_ui_name = "Crv1"
			-- min = -64
			-- max = 64
			-- default = 0
			-- iir = 0.99
		},
		jbox.zero_snap_knob{
			graphics={
				main_node="/root/gui/Curves/Curve_Stage_2",
				boundaries={left=-6.5, right=6.5, bottom=-7.6, top=6.3},
				hit_boundaries={left=-6.5, right=6.5, bottom=-6.5, top=6.3},
			},
			value = "/custom_properties/curve_2",
			-- ui_name = "Stage 2 Curve"
			-- short_ui_name = "Curve 2"
			-- shortest_ui_name = "Crv2"
			-- min = -64
			-- max = 64
			-- default = 0
			-- iir = 0.99
		},
		jbox.zero_snap_knob{
			graphics={
				main_node="/root/gui/Curves/Curve_Stage_3",
				boundaries={left=-6.5, right=6.5, bottom=-7.6, top=6.3},
				hit_boundaries={left=-6.5, right=6.5, bottom=-6.5, top=6.3},
			},
			value = "/custom_properties/curve_3",
			-- ui_name = "Stage 3 Curve"
			-- short_ui_name = "Curve 3"
			-- shortest_ui_name = "Crv3"
			-- min = -64
			-- max = 64
			-- default = 0
			-- iir = 0.99
		},
		jbox.zero_snap_knob{
			graphics={
				main_node="/root/gui/Curves/Curve_Stage_4",
				boundaries={left=-6.5, right=6.5, bottom=-7.6, top=6.3},
				hit_boundaries={left=-6.5, right=6.5, bottom=-6.5, top=6.3},
			},
			value = "/custom_properties/curve_4",
			-- ui_name = "Stage 4 Curve"
			-- short_ui_name = "Curve 4"
			-- shortest_ui_name = "Crv4"
			-- min = -64
			-- max = 64
			-- default = 0
			-- iir = 0.99
		},
		jbox.zero_snap_knob{
			graphics={
				main_node="/root/gui/Curves/Curve_Stage_5",
				boundaries={left=-6.5, right=6.5, bottom=-7.6, top=6.3},
				hit_boundaries={left=-6.5, right=6.5, bottom=-6.5, top=6.3},
			},
			value = "/custom_properties/curve_5",
			-- ui_name = "Stage 5 Curve"
			-- short_ui_name = "Curve 5"
			-- shortest_ui_name = "Crv5"
			-- min = -64
			-- max = 64
			-- default = 0
			-- iir = 0.99
		},
		jbox.zero_snap_knob{
			graphics={
				main_node="/root/gui/Curves/Curve_Stage_6",
				boundaries={left=-6.5, right=6.5, bottom=-7.6, top=6.3},
				hit_boundaries={left=-6.5, right=6.5, bottom=-6.5, top=6.3},
			},
			value = "/custom_properties/curve_6",
			-- ui_name = "Stage 6 Curve"
			-- short_ui_name = "Curve 6"
			-- shortest_ui_name = "Crv6"
			-- min = -64
			-- max = 64
			-- default = 0
			-- iir = 0.99
		},
		jbox.zero_snap_knob{
			graphics={
				main_node="/root/gui/Curves/Curve_Stage_7",
				boundaries={left=-6.5, right=6.5, bottom=-7.6, top=6.3},
				hit_boundaries={left=-6.5, right=6.5, bottom=-6.5, top=6.3},
			},
			value = "/custom_properties/curve_7",
			-- ui_name = "Stage 7 Curve"
			-- short_ui_name = "Curve 7"
			-- shortest_ui_name = "Crv7"
			-- min = -64
			-- max = 64
			-- default = 0
			-- iir = 0.99
		},
		jbox.zero_snap_knob{
			graphics={
				main_node="/root/gui/Curves/Curve_Stage_8",
				boundaries={left=-6.5, right=6.5, bottom=-7.6, top=6.3},
				hit_boundaries={left=-6.5, right=6.5, bottom=-6.5, top=6.3},
			},
			value = "/custom_properties/curve_8",
			-- ui_name = "Stage 8 Curve"
			-- short_ui_name = "Curve 8"
			-- shortest_ui_name = "Crv8"
			-- min = -64
			-- max = 64
			-- default = 0
			-- iir = 0.99
		},
		-- Loops
		-- ui_group = "Stage Loops"
		jbox.toggle_button{
			graphics={
				main_node="/root/gui/Loops/Loop_Stage_1",
				boundaries={left=-5, right=5, bottom=-5, top=4}
			},
			value = "/custom_properties/loop_1",
			-- ui_name = "Stage 1 Loop"
			-- short_ui_name = "Loop 1"
			-- shortest_ui_name = "Lp1"
			-- crossfade = 10 ms
		},
		jbox.toggle_button{
			graphics={
				main_node="/root/gui/Loops/Loop_Stage_2",
				boundaries={left=-5, right=5, bottom=-5, top=4}
			},
			value = "/custom_properties/loop_2",
			-- ui_name = "Stage 2 Loop"
			-- short_ui_name = "Loop 2"
			-- shortest_ui_name = "Lp2"
			-- crossfade = 10 ms
		},
		jbox.toggle_button{
			graphics={
				main_node="/root/gui/Loops/Loop_Stage_3",
				boundaries={left=-5, right=5, bottom=-5, top=4}
			},
			value = "/custom_properties/loop_3",
			-- ui_name = "Stage 3 Loop"
			-- short_ui_name = "Loop 3"
			-- shortest_ui_name = "Lp3"
			-- crossfade = 10 ms
		},
		jbox.toggle_button{
			graphics={
				main_node="/root/gui/Loops/Loop_Stage_4",
				boundaries={left=-5, right=5, bottom=-5, top=4}
			},
			value = "/custom_properties/loop_4",
			-- ui_name = "Stage 4 Loop"
			-- short_ui_name = "Loop 4"
			-- shortest_ui_name = "Lp4"
			-- crossfade = 10 ms
		},
		jbox.toggle_button{
			graphics={
				main_node="/root/gui/Loops/Loop_Stage_5",
				boundaries={left=-5, right=5, bottom=-5, top=4}
			},
			value = "/custom_properties/loop_5",
			-- ui_name = "Stage 5 Loop"
			-- short_ui_name = "Loop 5"
			-- shortest_ui_name = "Lp5"
			-- crossfade = 10 ms
		},
		jbox.toggle_button{
			graphics={
				main_node="/root/gui/Loops/Loop_Stage_6",
				boundaries={left=-5, right=5, bottom=-5, top=4}
			},
			value = "/custom_properties/loop_6",
			-- ui_name = "Stage 6 Loop"
			-- short_ui_name = "Loop 6"
			-- shortest_ui_name = "Lp6"
			-- crossfade = 10 ms
		},
		jbox.toggle_button{
			graphics={
				main_node="/root/gui/Loops/Loop_Stage_7",
				boundaries={left=-5, right=5, bottom=-5, top=4}
			},
			value = "/custom_properties/loop_7",
			-- ui_name = "Stage 7 Loop"
			-- short_ui_name = "Loop 7"
			-- shortest_ui_name = "Lp7"
			-- crossfade = 10 ms
		},
		jbox.toggle_button{
			graphics={
				main_node="/root/gui/Loops/Loop_Stage_8",
				boundaries={left=-5, right=5, bottom=-5, top=4}
			},
			value = "/custom_properties/loop_8",
			-- ui_name = "Stage 8 Loop"
			-- short_ui_name = "Loop 8"
			-- shortest_ui_name = "Lp8"
			-- crossfade = 10 ms
		},
	},
}

back = jbox.panel{
	graphics={ main_node="/root/Panel" },
	widgets = {
		-- Device Name
		jbox.device_name{
			graphics={
				main_node="/root/Device_Name",
			},
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Drift_Amount",
			},
			value="/custom_properties/drift_amount",
			-- ui_name = "HF Drift Amount"
			-- min = 0
			-- max = 127
			-- default = 64
			-- midi_cc = none
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Glide_Amount",
			},
			value="/custom_properties/glide_amount",
			-- ui_name = "HF Glide Amount"
			-- min = 0
			-- max = 127
			-- default = 0
			-- midi_cc = none
		},
		jbox.sequence_fader{
			graphics={
				main_node="/root/gui/Polarity",
				boundaries={left=-5, right=5, bottom=-10, top=10},
			},
			value = "/custom_properties/polarity",
			-- ui_name = "CV Output Polarity"
			-- default = 0
			-- ui_selector_text = "Unipolar"
			-- ui_selector_text = "Bipolar"
			-- midi_cc = none
		},
		-- CV Inputs
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Controls/CV_Coarse",
			},
			socket = "/cv_inputs/cv_in_coarse",
			-- ui_name = "CV Input Coarse"
			-- value = "/custom_properties/coarse_trim",
			-- value = "/custom_properties/coarse_trim_synced",
			-- value = "/custom_properties/coarse_trim_fit",
			-- iir = 0.95
		},
		jbox.cv_trim_knob{
			graphics={
				main_node="/root/gui/CV_Sockets_Controls/CV_Coarse_Trim",
			},
			socket = "/cv_inputs/cv_in_coarse",
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Controls/CV_Bend",
			},
			socket = "/cv_inputs/cv_in_bend",
			-- ui_name = "CV Input Bend"
			-- iir = 0.95
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/CV_Sockets_Controls/CV_Bend_Trim",
			},
			value="/custom_properties/bend_semitones",
			-- ui_name = "Bend Semitones"
			-- min = 0
			-- max = 36
			-- stepped = true
			-- default = 12
			-- midi_cc = none
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Controls/CV_Fine",
			},
			socket = "/cv_inputs/cv_in_fine",
			-- ui_name = "CV Input Fine"
			-- value = "/custom_properties/fine_trim",
			-- value = "/custom_properties/fine_seimtones",
		},
		jbox.cv_trim_knob{
			graphics={
				main_node="/root/gui/CV_Sockets_Controls/CV_Fine_Trim",
			},
			socket = "/cv_inputs/cv_in_fine",
		},
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Controls/CV_Amp",
			},
			socket = "/cv_inputs/cv_in_amp",
			-- ui_name = "CV Input Amp"
			-- value = "/custom_properties/amp_trim"
		},
		jbox.cv_trim_knob{
			graphics={
				main_node="/root/gui/CV_Sockets_Controls/CV_Amp_Trim",
			},
			socket = "/cv_inputs/cv_in_amp",
		},
		-- Gate
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Gate/CV_In_1",
			},
			socket = "/cv_inputs/cv_in_gate",
			-- ui_name = "CV Input Gate"
			-- routing_target = gate
		},
		-- Note
		jbox.cv_input_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Note/CV_In_1",
			},
			socket = "/cv_inputs/cv_in_note",
			-- ui_name = "CV Input Note"
			-- routing_target = pitch
		},
		-- Main CV Outputs
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Output/CV_Out_1",
			},
			socket = "/cv_outputs/cv_out_1",
			-- ui_name = "CV Output 1"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Output/CV_Out_2",
			},
			socket = "/cv_outputs/cv_out_2",
			-- ui_name = "CV Output 2"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Output/CV_Out_3",
			},
			socket = "/cv_outputs/cv_out_3",
			-- ui_name = "CV Output 3"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Output/CV_Out_4",
			},
			socket = "/cv_outputs/cv_out_4",
			-- ui_name = "CV Output 4"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Output/CV_Out_5",
			},
			socket = "/cv_outputs/cv_out_5",
			-- ui_name = "CV Output 5"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Output/CV_Out_6",
			},
			socket = "/cv_outputs/cv_out_6",
			-- ui_name = "CV Output 6"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Output/CV_Out_7",
			},
			socket = "/cv_outputs/cv_out_7",
			-- ui_name = "CV Output 7"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Output/CV_Out_8",
			},
			socket = "/cv_outputs/cv_out_8",
			-- ui_name = "CV Output 8"
		},
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Output/CV_Out_9",
			},
			socket = "/cv_outputs/cv_out_mono",
			-- ui_name = "CV Output Mono"
		},
		-- Main Audio Outputs
		jbox.audio_output_socket{
			graphics={
				main_node="/root/gui/Audio_Sockets_Output/Audio_Out_1",
			},
			socket = "/audio_outputs/audio_out_1",
			-- ui_name = "Audio Output 1"
		},
		jbox.audio_output_socket{
			graphics={
				main_node="/root/gui/Audio_Sockets_Output/Audio_Out_2",
			},
			socket = "/audio_outputs/audio_out_2",
			-- ui_name = "Audio Output 2"
		},
		jbox.audio_output_socket{
			graphics={
				main_node="/root/gui/Audio_Sockets_Output/Audio_Out_3",
			},
			socket = "/audio_outputs/audio_out_3",
			-- ui_name = "Audio Output 3"
		},
		jbox.audio_output_socket{
			graphics={
				main_node="/root/gui/Audio_Sockets_Output/Audio_Out_4",
			},
			socket = "/audio_outputs/audio_out_4",
			-- ui_name = "Audio Output 4"
		},
		jbox.audio_output_socket{
			graphics={
				main_node="/root/gui/Audio_Sockets_Output/Audio_Out_5",
			},
			socket = "/audio_outputs/audio_out_5",
			-- ui_name = "Audio Output 5"
		},
		jbox.audio_output_socket{
			graphics={
				main_node="/root/gui/Audio_Sockets_Output/Audio_Out_6",
			},
			socket = "/audio_outputs/audio_out_6",
			-- ui_name = "Audio Output 6"
		},
		jbox.audio_output_socket{
			graphics={
				main_node="/root/gui/Audio_Sockets_Output/Audio_Out_7",
			},
			socket = "/audio_outputs/audio_out_7",
			-- ui_name = "Audio Output 7"
		},
		jbox.audio_output_socket{
			graphics={
				main_node="/root/gui/Audio_Sockets_Output/Audio_Out_8",
			},
			socket = "/audio_outputs/audio_out_8",
			-- ui_name = "Audio Output 8"
		},
		jbox.audio_output_socket{
			graphics={
				main_node="/root/gui/Audio_Sockets_Output/Audio_Out_9",
			},
			socket = "/audio_outputs/audio_out_mono",
			-- ui_name = "Audio Output Mono"
		},
		-- Audio Tuning
		jbox.zero_snap_knob{
			graphics={
				main_node="/root/gui/Audio_Tuning/Audio_Out_1_Tuning",
			},
			value="/custom_properties/audio_out_1_tuning",
			-- ui_name = "Audio Out 1 Tuning"
			-- min = -0.5
			-- max = 0.5
			-- default = 0
			-- decimals = 2
			-- midi_cc = none
		},
		jbox.zero_snap_knob{
			graphics={
				main_node="/root/gui/Audio_Tuning/Audio_Out_2_Tuning",
			},
			value="/custom_properties/audio_out_2_tuning",
			-- ui_name = "Audio Out 2 Tuning"
			-- min = -0.5
			-- max = 0.5
			-- default = 0
			-- decimals = 2
			-- midi_cc = none
		},
		jbox.zero_snap_knob{
			graphics={
				main_node="/root/gui/Audio_Tuning/Audio_Out_3_Tuning",
			},
			value="/custom_properties/audio_out_3_tuning",
			-- ui_name = "Audio Out 3 Tuning"
			-- min = -0.5
			-- max = 0.5
			-- default = 0
			-- decimals = 2
			-- midi_cc = none
		},
		jbox.zero_snap_knob{
			graphics={
				main_node="/root/gui/Audio_Tuning/Audio_Out_4_Tuning",
			},
			value="/custom_properties/audio_out_4_tuning",
			-- ui_name = "Audio Out 4 Tuning"
			-- min = -0.5
			-- max = 0.5
			-- default = 0
			-- decimals = 2
			-- midi_cc = none
		},
		jbox.zero_snap_knob{
			graphics={
				main_node="/root/gui/Audio_Tuning/Audio_Out_5_Tuning",
			},
			value="/custom_properties/audio_out_5_tuning",
			-- ui_name = "Audio Out 5 Tuning"
			-- min = -0.5
			-- max = 0.5
			-- default = 0
			-- decimals = 2
			-- midi_cc = none
		},
		jbox.zero_snap_knob{
			graphics={
				main_node="/root/gui/Audio_Tuning/Audio_Out_6_Tuning",
			},
			value="/custom_properties/audio_out_6_tuning",
			-- ui_name = "Audio Out 6 Tuning"
			-- min = -0.5
			-- max = 0.5
			-- default = 0
			-- decimals = 2
			-- midi_cc = none
		},
		jbox.zero_snap_knob{
			graphics={
				main_node="/root/gui/Audio_Tuning/Audio_Out_7_Tuning",
			},
			value="/custom_properties/audio_out_7_tuning",
			-- ui_name = "Audio Out 7 Tuning"
			-- min = -0.5
			-- max = 0.5
			-- default = 0
			-- decimals = 2
			-- midi_cc = none
		},
		jbox.zero_snap_knob{
			graphics={
				main_node="/root/gui/Audio_Tuning/Audio_Out_8_Tuning",
			},
			value="/custom_properties/audio_out_8_tuning",
			-- ui_name = "Audio Out 8 Tuning"
			-- min = -0.5
			-- max = 0.5
			-- default = 0
			-- decimals = 2
			-- midi_cc = none
		},
		-- Gate Thru CV Outputs
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Gate_Thru/CV_Out_1",
			},
			socket = "/cv_outputs/cv_out_gate_thru",
			-- ui_name = "CV Output Gate Thru"
			-- routing_target = gate
		},
		-- Note Thru CV Outputs
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Note_Thru/CV_Out_1",
			},
			socket = "/cv_outputs/cv_out_note_thru",
			-- ui_name = "CV Output Note Thru"
			-- routing_target = pitch
		},
		-- Gate Out CV Outputs
		jbox.cv_output_socket{
			graphics={
				main_node="/root/gui/CV_Sockets_Gate_Out/CV_Out_1",
			},
			socket = "/cv_outputs/cv_out_gate_out",
			-- ui_name = "CV Output Gate Out"
			-- routing_target = gate
		},
		-- FM
		jbox.audio_input_socket{
			graphics={
				main_node="/root/gui/Audio_In_Sockets/Audio_In_FM",
			},
			socket = "/audio_inputs/audio_in_fm",
			-- ui_name = "Audio Input FM"
		},
		jbox.analog_knob{
			graphics={
				main_node="/root/gui/Audio_In_Sockets/FM_Trim",
			},
			value="/custom_properties/audio_in_fm_trim",
			-- ui_name = "FM Trim"
			-- min = 0
			-- max = 127
			-- default = 127
			-- midi_cc = none
		},
		-- Placeholder
		jbox.placeholder{
			graphics={
				main_node="/root/gui/Placeholder",
			},
		},
	}
}

folded_front = jbox.panel{
	graphics={ main_node="/root/Panel" },
	widgets = {
		-- Device Name
		jbox.device_name{
			graphics={
				main_node="/root/Device_Name",
			},
		},
		-- Patch Browser
		jbox.patch_browse_group{
			graphics={
				main_node="/root/Patch_Browse_Group",
			},
		},
		jbox.patch_name{
			graphics={
				main_node="/root/Patch_Display",
				boundaries={left=-32, right=32, bottom=-3.5, top=4}
			},
			text_style = "Bold LCD font",
			fg_color = {255,0,0},
			loader_alt_color = {0,0,0},
			center = true,
		},
	}
}

folded_back = jbox.panel{
	graphics={ main_node="/root/Panel" },
	widgets = {
		-- Device Name
		jbox.device_name{
			graphics={
				main_node="/root/Device_Name",
			},
		},
	},
	cable_origin = { main_node="/root/Cable_Origin" }
}
