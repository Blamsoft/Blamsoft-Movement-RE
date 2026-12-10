-- Movement Display Script
-- Copyright 2013 Blamsoft, Inc.
format_version = "1.0"

local terminal = {}

local function WriteDebug(str, param1, param2, param3)
    terminal[#terminal+1] = string.format(str , param1, param2, param3)
end

local function DisplayDebug(display_properties)
    local width = display_properties.width
    local height = display_properties.height
    local t = #terminal
    local i = 1.0
    while (i > 0) do
        local j = 1.0
        while (j > 0) do
            if terminal[t] then
                jbox_display.draw_text({left=(i-0.2)*width, top=(j-0.2)*height, right=i*width, bottom=j*height}, "left", terminal[t], "Small LCD font", {r=255, g=255, b=255})
            end
            j = j - 0.2
            t = t - 1
        end
        i = i - 0.2
    end
end

local function seconds_gui_value(data_value)
    return 0 + 1*data_value
end

local function seconds_data_value(gui_value)
    return (gui_value - 0)/1
end

local function coarse_trim_gui_value(data_value)
    return math.pow(10, 2*data_value - 1)
end

local function coarse_trim_data_value(gui_value)
    return 0.5*(math.log10(gui_value) + 1)
end

local function coarse_semitones_gui_value(data_value)
    return -36 + 72*data_value
end

local function coarse_semitones_data_value(gui_value)
    return (gui_value - -36)/72
end

local function fine_trim_gui_value(data_value)
    return math.pow(2, 2*data_value - 1)
end

local function fine_trim_data_value(gui_value)
    return 0.5*(math.log10(gui_value)/math.log10(2) + 1)
end

local function fine_seimtones_gui_value(data_value)
    return -0.5 + 1*data_value
end

local function fine_seimtones_data_value(gui_value)
    return (gui_value - -0.5)/1
end

local function note_amount_gui_value(data_value)
    return 0 + 127*data_value
end

local function note_amount_data_value(gui_value)
    return (gui_value - 0)/127
end

local function note_semitones_gui_value(data_value)
    return 0 + 2*data_value
end

local function note_semitones_data_value(gui_value)
    return (gui_value - 0)/2
end

local function amp_trim_gui_value(data_value)
    return 100*data_value*data_value*data_value
end

local function amp_trim_data_value(gui_value)
    return math.pow(0.01*gui_value, 1.0/3.0)
end

local function sustain_gui_value(data_value)
    return 1 + 7*data_value
end

local function sustain_data_value(gui_value)
    return (gui_value - 1)/7
end

local function time_1_gui_value(data_value)
    return math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001
end

local function time_1_data_value(gui_value)
    return 0.24999728582466339409682143297594*(math.log10(gui_value + 0.001) + 3.0)
end

local function curve_1_gui_value(data_value)
    return -64 + 128*data_value
end

local function curve_1_data_value(gui_value)
    return (gui_value - -64)/128
end

local function bend_semitones_gui_value(data_value)
    return 0 + 36*data_value
end

local function bend_semitones_data_value(gui_value)
    return (gui_value - 0)/36
end

local level_1_offset = 1
local level_2_offset = 2
local level_3_offset = 3
local level_4_offset = 4
local level_5_offset = 5
local level_6_offset = 6
local level_7_offset = 7
local level_8_offset = 8
local time_1_offset = 9
local time_2_offset = 10
local time_3_offset = 11
local time_4_offset = 12
local time_5_offset = 13
local time_6_offset = 14
local time_7_offset = 15
local time_8_offset = 16
local time_1_synced_offset = 17
local time_2_synced_offset = 18
local time_3_synced_offset = 19
local time_4_synced_offset = 20
local time_5_synced_offset = 21
local time_6_synced_offset = 22
local time_7_synced_offset = 23
local time_8_synced_offset = 24
local curve_1_offset = 25
local curve_2_offset = 26
local curve_3_offset = 27
local curve_4_offset = 28
local curve_5_offset = 29
local curve_6_offset = 30
local curve_7_offset = 31
local curve_8_offset = 32
local loop_1_offset = 33
local loop_2_offset = 34
local loop_3_offset = 35
local loop_4_offset = 36
local loop_5_offset = 37
local loop_6_offset = 38
local loop_7_offset = 39
local loop_8_offset = 40
local sustain_offset = 41
local mode_offset = 42
local trigger_mode_offset = 43
local attack_mode_offset = 44
local smoothing_offset = 45
local polarity_offset = 46
local seconds_offset = 47

local seconds_min = 0
local seconds_max = 1
local coarse_trim_min = coarse_trim_gui_value(0.0)
local coarse_trim_max = coarse_trim_gui_value(1.0)
local coarse_semitones_min = -36
local coarse_semitones_max = 36
local fine_trim_min = fine_trim_gui_value(0.0)
local fine_trim_max = fine_trim_gui_value(1.0)
local fine_seimtones_min = -0.5
local fine_seimtones_max = 0.5
local note_amount_min = 0
local note_amount_max = 127
local note_semitones_min = 0
local note_semitones_max = 2
local smoothing_min = 0
local smoothing_max = 127
local velocity_amount_min = 0
local velocity_amount_max = 127
local amp_trim_min = amp_trim_gui_value(0.0)
local amp_trim_max = amp_trim_gui_value(1.0)
local sustain_min = 1
local sustain_max = 8
local time_1_min = time_1_gui_value(0.0)
local time_1_max = time_1_gui_value(1.0)
local curve_1_min = -64
local curve_1_max = 64
local curve_2_min = -64
local curve_2_max = 64
local curve_3_min = -64
local curve_3_max = 64
local curve_4_min = -64
local curve_4_max = 64
local curve_5_min = -64
local curve_5_max = 64
local curve_6_min = -64
local curve_6_max = 64
local curve_7_min = -64
local curve_7_max = 64
local curve_8_min = -64
local curve_8_max = 64
local drift_amount_min = 0
local drift_amount_max = 127
local glide_amount_min = 0
local glide_amount_max = 127
local bend_semitones_min = 0
local bend_semitones_max = 36
local audio_out_1_tuning_min = -0.5
local audio_out_1_tuning_max = 0.5
local audio_out_2_tuning_min = -0.5
local audio_out_2_tuning_max = 0.5
local audio_out_3_tuning_min = -0.5
local audio_out_3_tuning_max = 0.5
local audio_out_4_tuning_min = -0.5
local audio_out_4_tuning_max = 0.5
local audio_out_5_tuning_min = -0.5
local audio_out_5_tuning_max = 0.5
local audio_out_6_tuning_min = -0.5
local audio_out_6_tuning_max = 0.5
local audio_out_7_tuning_min = -0.5
local audio_out_7_tuning_max = 0.5
local audio_out_8_tuning_min = -0.5
local audio_out_8_tuning_max = 0.5
local audio_in_fm_trim_min = 0
local audio_in_fm_trim_max = 127

-- user_code
local horiz_border_offset = 4.5
local vert_border_offset = 5
local horiz_border_scale = 0.97
local vert_border_scale = 0.86

function blam_display_point(point)
    local new_point = {}
    new_point.x = (point.x - horiz_border_offset)/horiz_border_scale
    new_point.y = (point.y - vert_border_offset)/vert_border_scale
    return new_point
end

local function blam_display_draw_rect(t_rect, t_color)
    local new_t_rect = {}
    new_t_rect.left = horiz_border_offset + t_rect.left*horiz_border_scale
    new_t_rect.top = vert_border_offset + t_rect.top*vert_border_scale
    new_t_rect.right = horiz_border_offset + t_rect.right*horiz_border_scale
    new_t_rect.bottom = vert_border_offset + t_rect.bottom*vert_border_scale
    jbox_display.draw_rect(new_t_rect, t_color)
end

local function blam_display_draw_line(t_start, t_end, t_color, n_thickness, s_cap_style)
    local new_t_start = {}
    new_t_start.x = horiz_border_offset + t_start.x*horiz_border_scale
    new_t_start.y = vert_border_offset + t_start.y*vert_border_scale
    local new_t_end = {}
    new_t_end.x = horiz_border_offset + t_end.x*horiz_border_scale
    new_t_end.y = vert_border_offset + t_end.y*vert_border_scale
    if (t_start.x == t_end.x) then
        new_t_start.x = math.floor(new_t_start.x) + 0.5
        new_t_end.x = math.floor(new_t_end.x) + 0.5
    elseif (t_start.y == t_end.y) then
        new_t_start.y = math.floor(new_t_start.y) + 0.5
        new_t_end.y = math.floor(new_t_end.y) + 0.5
    end
    if (n_thickness ~= nil) then
        jbox_display.draw_line(new_t_start, new_t_end, t_color, n_thickness, s_cap_style)
    else
        jbox_display.draw_line(new_t_start, new_t_end, t_color)
    end
end

local function blam_display_draw_lines(t_points, t_color, s_shape_closed, n_thickness, s_cap_style, s_join_style)
    local new_t_points = {}
	for i = 1, #t_points do
		new_t_points[#new_t_points+1] = {x = horiz_border_offset + t_points[i].x*horiz_border_scale, y = vert_border_offset + t_points[i].y*vert_border_scale}
	end
    jbox_display.draw_lines(new_t_points, t_color, s_shape_closed, n_thickness, s_cap_style, s_join_style)
end

local function blam_display_draw_text(t_rect, s_alignment, s_text, s_text_style, t_color)
    local new_t_rect = {}
    new_t_rect.left = horiz_border_offset + t_rect.left*horiz_border_scale
    new_t_rect.top = vert_border_offset + t_rect.top*vert_border_scale
    new_t_rect.right = horiz_border_offset + t_rect.right*horiz_border_scale
    new_t_rect.bottom = vert_border_offset + t_rect.bottom*vert_border_scale
    jbox_display.draw_text(new_t_rect, s_alignment, s_text, s_text_style, t_color)
end

local function time_1_synced_gui_value(data_value)
	local time = 0.0
	local tempo = 128
	local bar = 4*60/tempo
	if (data_value == 0) then
		time = 0.0
	elseif (data_value == 1) then
		time = bar/128
	elseif (data_value == 2) then
		time = bar/64
	elseif (data_value == 3) then
		time = bar/32
	elseif (data_value == 4) then
		time = bar/24
	elseif (data_value == 5) then
		time = bar/16
	elseif (data_value == 6) then
		time = bar/12
	elseif (data_value == 7) then
		time = bar/8
	elseif (data_value == 8) then
		time = bar/6
	elseif (data_value == 9) then
		time = 3*bar/16
	elseif (data_value == 10) then
		time = bar/4
	elseif (data_value == 11) then
		time = 3*bar/8
	elseif (data_value == 12) then
		time = bar/2
	elseif (data_value == 13) then
		time = 3*bar/4
	elseif (data_value == 14) then
		time = 4*bar/4
	elseif (data_value == 15) then
		time = 5*bar/4
	elseif (data_value == 16) then
		time = 3*bar/2
	elseif (data_value == 17) then
		time = 7*bar/4
	elseif (data_value == 18) then
		time = 8*bar/4
	elseif (data_value == 19) then
		time = 12*bar/4
	elseif (data_value == 20) then
		time = 16*bar/4
	end
	return time
end

local function time_1_synced_data_value(gui_value)
	local time = gui_value
	local tempo = 128
	local data_value = -1
	local bar = 4*60/tempo
	local window = 0.1
	if (time < bar/128 - 0.5*bar/128) then
		data_value = 0 
	elseif (time > bar/128 - window*bar/128 and time < bar/128 + window*bar/128) then
		data_value = 1
	elseif (time > bar/64 - window*bar/64 and time < bar/64 + window*bar/64) then
		data_value = 2
	elseif (time > bar/32 - window*bar/32 and time < bar/32 + window*bar/32) then
		data_value = 3
	elseif (time > bar/24 - window*bar/24 and time < bar/24 + window*bar/24) then
		data_value = 4
	elseif (time > bar/16 - window*bar/16 and time < bar/16 + window*bar/16) then
		data_value = 5
	elseif (time > bar/12 - window*bar/12 and time < bar/12 + window*bar/12) then
		data_value = 6
	elseif (time > bar/8 - window*bar/8 and time < bar/8 + window*bar/8) then
		data_value = 7
	elseif (time > bar/6 - window*bar/6 and time < bar/6 + window*bar/6) then
		data_value = 8
	elseif (time > 3*bar/16 - window*3*bar/16 and time < 3*bar/16 + window*3*bar/16) then
		data_value = 9
	elseif (time > bar/4 - window*bar/4 and time < bar/4 + window*bar/4) then
		data_value = 10
	elseif (time > 3*bar/8 - window*3*bar/8 and time < 3*bar/8 + window*3*bar/8) then
		data_value = 11
	elseif (time > bar/2 - window*bar/2 and time < bar/2 + window*bar/2) then
		data_value = 12
	elseif (time > 3*bar/4 - window*3*bar/4 and time < 3*bar/4 + window*3*bar/4) then
		data_value = 13
	elseif (time > 4*bar/4 - window*4*bar/4 and time < 4*bar/4 + window*4*bar/4) then
		data_value = 14
	elseif (time > 5*bar/4 - window*5*bar/4 and time < 5*bar/4 + window*5*bar/4) then
		data_value = 15
	elseif (time > 3*bar/2 - window*3*bar/2 and time < 3*bar/2 + window*3*bar/2) then
		data_value = 16
	elseif (time > 7*bar/4 - window*7*bar/4 and time < 7*bar/4 + window*7*bar/4) then
		data_value = 17
	elseif (time > 8*bar/4 - window*8*bar/4 and time < 8*bar/4 + window*8*bar/4) then
		data_value = 18
	elseif (time > 12*bar/4 - window*12*bar/4 and time < 12*bar/4 + window*12*bar/4) then
		data_value = 19
	elseif (time > 16*bar/4 - window*16*bar/4 and time < 16*bar/4 + window*16*bar/4)  then
		data_value = 20
	end
	return data_value
end

function recognize_gesture(property_values, display_properties, gesture_start_point)
    local seconds = property_values[seconds_offset]*1048576/10
    if (seconds < 5) then
        return
    end
	-- use time to choose divider or curve
	-- divider adjusts time and level
	-- right edge moves time of next stage
	local hit_window = 7
	local mode = property_values[mode_offset]
	local attack_mode = property_values[attack_mode_offset]
	local trigger_mode = property_values[trigger_mode_offset]
	local width = display_properties.width-1
	local height = display_properties.height-1
	local loop_display = false
	local sustain_stage = property_values[sustain_offset]+1
	if (mode == 3 or trigger_mode == 2) then
		loop_display = true
		sustain_stage = -1
	else
		width = width - 15
	end 
	local times_offset = time_1_offset - 1
	local times_synced_offset = time_1_synced_offset - 1
	local levels_offset = level_1_offset - 1
	local loops_offset = loop_1_offset - 1
	local curves_offset = curve_1_offset - 1
	local times = {}
	local levels = {}
	local curves = {}
	local total_time = 0.0
	for i = 1,8 do
		if (property_values[loops_offset+i] or loop_display == false) then
			times[#times+1] = {}
			if (mode == 1) then
				times[#times].time = time_1_synced_gui_value(property_values[times_synced_offset+i])
				times[#times].synced = true
			else
				times[#times].time = time_1_gui_value(property_values[times_offset+i])
				times[#times].synced = false
			end
			times[#times].stage = i
			times[#times].start_time = total_time
			total_time = total_time + times[#times].time
			times[#times].end_time = total_time
			curves[#curves+1] = {}
			curves[#curves].curve = curve_1_gui_value(property_values[curves_offset+i])
		end
	end
	for i = 1,8 do
		if (property_values[loops_offset+i] or loop_display == false) then
			levels[#levels+1] = {}
			if (levels[#levels-1]) then
				levels[#levels].start = levels[#levels-1].finish
			else
				levels[#levels].start = 0
			end
			if (i > 1) then
				levels[#levels].orig_start = amp_trim_gui_value(property_values[levels_offset-1+i])
			else
				levels[#levels].orig_start = 0
			end
			levels[#levels].finish = amp_trim_gui_value(property_values[levels_offset+i])
		end
	end
	local test_x = blam_display_point(gesture_start_point).x
	local test_y = blam_display_point(gesture_start_point).y
	local initial_time = 0
	local i = #times
	local right_edge
	local gesture_definition = nil
    local right_edge_num = 0;
    if (gesture_definition == nil) then
	    -- look for a level
	    local right_edge
    	local i = 1
	    while (i <= #times) do
		    times[i].start_pixel = width*times[i].start_time/total_time
		    times[i].end_pixel = width*times[i].end_time/total_time
            if (total_time == 0) then
                times[i].start_pixel = 0
                times[i].end_pixel = 0
                if (times[i].stage > sustain_stage and loop_display == false) then
                    times[i].start_pixel = width
                    times[i].end_pixel = width
                end
            end
	        if (times[i].end_pixel > width-hit_window) then
			    right_edge = true
                right_edge_num = right_edge_num + 1
		    else
			    right_edge = false
		    end
            levels[i].pixel = height-1 - 0.01*levels[i].finish*(height-1)
		    if (times[i].stage > sustain_stage and loop_display == false) then
                times[i].start_pixel = times[i].start_pixel + 15
                times[i].end_pixel = times[i].end_pixel + 15
		    end
		    if (test_x < times[i].end_pixel+hit_window and test_x > times[i].end_pixel-hit_window) then
			    if ((test_y < levels[i].pixel+hit_window and test_y > levels[i].pixel-hit_window) or right_edge_num > 1) then
				    local level = levels[i].finish
			        gesture_definition = {
				        custom_data = {
					        stage = times[i].stage,
					        start_time = times[i].start_time,
					        end_time = times[i].end_time,
					        other_time = total_time - times[i].time,
                            total_time = total_time,
					        init_time = times[i].time,
					        total_time = total_time,
					        synced = times[i].synced,
					        level = level,
					        right_edge = right_edge
				        },
				        handlers = {
					        on_update = "update_divider",
				        }
			        }
                    break
                end
		    end
		    i = i + 1
	    end
    end
    if (gesture_definition == nil) then
	    -- look for a divider
    	local i = 1
	    local right_edge
	    while (i <= #times) do
		    times[i].start_pixel = width*times[i].start_time/total_time
		    times[i].end_pixel = width*times[i].end_time/total_time
            if (total_time == 0) then
                times[i].start_pixel = 0
                times[i].end_pixel = 0
                if (times[i].stage > sustain_stage and loop_display == false) then
                    times[i].start_pixel = width
                    times[i].end_pixel = width
                end
            end
		    if (times[i].end_pixel > width-hit_window) then
			    right_edge = true
		    else
			    right_edge = false
		    end
		    levels[i].pixel = height-1 - 0.01*levels[i].finish*(height-1)
		    if (times[i].stage > sustain_stage and loop_display == false) then
                times[i].start_pixel = times[i].start_pixel + 15
                times[i].end_pixel = times[i].end_pixel + 15
		    end
		    if (test_x < times[i].end_pixel+hit_window and test_x > times[i].end_pixel-hit_window) then
			    local level = -1
                gesture_definition = {
				    custom_data = {
					    stage = times[i].stage,
					    start_time = times[i].start_time,
					    end_time = times[i].end_time,
					    other_time = total_time - times[i].time,
                        total_time = total_time,
					    init_time = times[i].time,
					    total_time = total_time,
					    synced = times[i].synced,
					    level = level,
					    right_edge = right_edge
				    },
				    handlers = {
					    on_update = "update_divider",
				    }
			    }
			    break
		    end
		    i = i + 1
	    end
    end
	if (gesture_definition == nil) then
		-- not a divider, look for curve
		local j = #times
		while (j > 0) do
			if (test_x > times[j].start_pixel and test_x < times[j].end_pixel) then
				local start_level = levels[j].start
				if (loop_display == true and j == 1 and #levels > 1 and attack_mode == 0) then
					start_level = levels[#levels].finish
				elseif (loop_display == true and #levels == 1) then
					start_level = levels[#levels].orig_start
				end
				local finish_level = levels[j].finish 
				gesture_definition = {
					custom_data = {
						curve = curves[j].curve,
						stage = times[j].stage,
						start_level = start_level,
						finish_level = finish_level
					},
					handlers = {
						on_update = "update_curve"
					}
				}
				break
			end
			j = j - 1
		end
	end
	if (gesture_definition == nil and loop_display == false) then
		-- not a curve, look for sutain
		for i = 1,#times do
			if (times[i].stage == sustain_stage) then
				gesture_definition = {
					custom_data = {
						stage = times[i].stage,
						level = levels[i].finish
					},
					handlers = {
						on_update = "update_level"
					}
				}
			end
		end
	end
	return gesture_definition
end

function update_level(property_values, display_properties, gesture_info, custom_data)
	local changes = {}
	-- level changes
	local levels_offset = level_1_offset - 1
	local height = display_properties.height-1
	local new_y = blam_display_point(gesture_info.current_point).y
	local start_y = blam_display_point(gesture_info.start_point).y
	local new_level_gui = custom_data.level + amp_trim_max*(start_y - new_y)/height
	if (new_level_gui > amp_trim_max) then
		new_level_gui = amp_trim_max
	elseif (new_level_gui < amp_trim_min) then
		new_level_gui = amp_trim_min
	end
	local new_level_data = amp_trim_data_value(new_level_gui)
	changes[levels_offset+custom_data.stage] = new_level_data
	local undo_string = string.format("Change Stage %d Level", custom_data.stage)
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

function update_curve(property_values, display_properties, gesture_info, custom_data)
	local changes = {}
	--WriteDebug("%d", custom_data.stage)
	-- level changes
	local curves_offset = curve_1_offset - 1
	local height = display_properties.height-1
	local new_y = blam_display_point(gesture_info.current_point).y
	local start_y = blam_display_point(gesture_info.start_point).y
	local new_curve_gui
	if (custom_data.finish_level > custom_data.start_level) then
		new_curve_gui = custom_data.curve + (curve_1_max - curve_1_min)*(start_y - new_y)/height
	else
		new_curve_gui = custom_data.curve - (curve_1_max - curve_1_min)*(start_y - new_y)/height
	end
	if (new_curve_gui > curve_1_max) then
		new_curve_gui = curve_1_max
	elseif (new_curve_gui < curve_1_min) then
		new_curve_gui = curve_1_min
	end
	local new_curve_data = curve_1_data_value(new_curve_gui)
	changes[curves_offset+custom_data.stage] = new_curve_data
	local undo_string = string.format("Change Stage %d Curve", custom_data.stage)
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

function update_divider(property_values, display_properties, gesture_info, custom_data)
	local changes = {}
	-- time changes
	local mode = property_values[mode_offset]
	local trigger_mode = property_values[trigger_mode_offset]
	local sustain_stage = property_values[sustain_offset]+1
	local loop_display = false
	local width = display_properties.width-1
	local start_x = blam_display_point(gesture_info.start_point).x
	local new_x = blam_display_point(gesture_info.current_point).x
	local undo_string = string.format("Change Stage %d Time", custom_data.stage)
	if (mode == 3 or trigger_mode == 2) then
		loop_display = true
		sustain_stage = -1
	else
		width = width - 15
		if (custom_data.stage > sustain_stage and custom_data.right_edge == false) then
			new_x = new_x - 15
		end
	end 
	local times_offset = time_1_offset - 1
	local times_synced_offset = time_1_synced_offset - 1
	local prev_time_gui
	if (custom_data.synced == false) then
		prev_time_gui = time_1_gui_value(property_values[times_offset+custom_data.stage])
	else
		prev_time_gui = time_1_synced_gui_value(property_values[times_synced_offset+custom_data.stage])
	end
	local new_time_gui
	local delta = 1.0
    local offset = 3*(new_x - start_x)/width
    if (custom_data.other_time <= 0.1*custom_data.init_time) then
        new_time_gui = time_1_gui_value(time_1_data_value(custom_data.init_time) + offset/2)
		if (new_time_gui > time_1_max) then
			new_time_gui = time_1_max
		elseif (new_time_gui < time_1_min) then
			new_time_gui = time_1_min
		end
		custom_data.end_time = custom_data.start_time + new_time_gui
		custom_data.total_time = custom_data.other_time + new_time_gui
    else
	    while (delta > 1e-3) do
		    if (custom_data.right_edge == true) then
                if (offset < 1) then
			        new_time_gui = (custom_data.init_time + custom_data.other_time*offset)/(1 - offset)
                else
           	        new_time_gui = custom_data.init_time + custom_data.total_time*offset
                end
		    else
			    new_time_gui = custom_data.total_time*new_x/width
			    new_time_gui = new_time_gui - custom_data.start_time
		    end
		    if (new_time_gui > time_1_max) then
			    new_time_gui = time_1_max
		    elseif (new_time_gui < time_1_min) then
			    new_time_gui = time_1_min
		    end
            if (custom_data.total_time == 0) then
                delta = new_time_gui - prev_time_gui
            else
                delta = (new_time_gui - prev_time_gui)/custom_data.total_time
            end
            if (delta < 0) then
                delta = -delta
            end
		    prev_time_gui = new_time_gui
		    custom_data.end_time = custom_data.start_time + new_time_gui
		    custom_data.total_time = custom_data.other_time + new_time_gui
	    end
    end
    if (custom_data.synced == false) then
		local new_time_data = time_1_data_value(new_time_gui)
		changes[times_offset+custom_data.stage] = new_time_data
	else
		local new_time_data = time_1_synced_data_value(new_time_gui)
		if (new_time_data >= 0) then	
			changes[times_synced_offset+custom_data.stage] = new_time_data
		else
			custom_data.end_time = custom_data.start_time + time_1_synced_gui_value(property_values[times_synced_offset+custom_data.stage])
			custom_data.total_time = custom_data.other_time + time_1_synced_gui_value(property_values[times_synced_offset+custom_data.stage])
		end
	end
	-- level changes
	if (custom_data.level >= 0) then
		local levels_offset = level_1_offset - 1
		local height = display_properties.height-1
		local new_y = blam_display_point(gesture_info.current_point).y
		local start_y = blam_display_point(gesture_info.start_point).y
		local new_level_gui = custom_data.level + amp_trim_max*(start_y - new_y)/height
		if (new_level_gui > amp_trim_max) then
			new_level_gui = amp_trim_max
		elseif (new_level_gui < amp_trim_min) then
			new_level_gui = amp_trim_min
		end
		local new_level_data = amp_trim_data_value(new_level_gui)
		changes[levels_offset+custom_data.stage] = new_level_data
		undo_string = string.format("Change Stage %d Properties", custom_data.stage)
	end
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end

function display_waveform(property_values, display_properties, dirty_rect)
	local levels_offset = level_1_offset - 1
	local times_offset = time_1_offset - 1
	local times_synced_offset = time_1_synced_offset - 1
	local curves_offset = curve_1_offset - 1
	local loops_offset = loop_1_offset - 1
	local levels = {}
	local times = {}
	local curves = {}
	local sustain_stage = property_values[sustain_offset]+1
	local smoothing = math.pow(property_values[smoothing_offset], 0.1)
	local mode = property_values[mode_offset]
	local trigger_mode = property_values[trigger_mode_offset]
	local attack_mode = property_values[attack_mode_offset]
	local polarity = property_values[polarity_offset]
	local loop_display = false
	if (mode == 3 or trigger_mode == 2) then
		loop_display = true
	end
	local seconds = property_values[seconds_offset]*1048576/10
	if (seconds < 5) then
		splash(seconds)
		return
	end
	local total_time = 0.0
	for i = 1,8 do
		if (property_values[loops_offset+i] or loop_display == false) then
			levels[#levels+1] = {}
			if (levels[#levels-1]) then
				levels[#levels].start = levels[#levels-1].finish
			else
				levels[#levels].start = 0
			end
			if (i > 1) then
				levels[#levels].orig_start = amp_trim_gui_value(property_values[levels_offset-1+i])
			else
				levels[#levels].orig_start = 0
			end
			levels[#levels].finish = amp_trim_gui_value(property_values[levels_offset+i])
		end
	end
	for i = 1,8 do
		if (property_values[loops_offset+i] or loop_display == false) then
			times[#times+1] = {}
			if (times[#times-1]) then
				times[#times].start = total_time
			else
				times[#times].start = 0
			end
			if (mode == 1) then
				times[#times].time = time_1_synced_gui_value(property_values[times_synced_offset+i])
			else
				times[#times].time = time_1_gui_value(property_values[times_offset+i])
			end
			times[#times].finish = times[#times].start + times[#times].time
			times[#times].name = tostring(i)
			times[#times].loop = property_values[loops_offset+i] 
			total_time = total_time + times[#times].time
		end
	end
	for i = 1,8 do
		if (property_values[loops_offset+i] or loop_display == false) then
			curves[#curves+1] = curve_1_gui_value(property_values[curves_offset+i])
		end
	end
	local width = display_properties.width-1 -- last pixel
	local height = display_properties.height-1 -- last pixel
	if (loop_display == false) then
		total_time = total_time*(1 + 15/width)
	end
	-- tick marks
	if total_time > 0 then
		for t = 0, total_time, 0.25 do
			local x = width*t/total_time
			blam_display_draw_line({x=x, y=0}, {x=x, y=2}, {r=100, g=100, b=100})
		end
	end
	-- zero line
	if ((polarity == 1 and trigger_mode == 2) or mode == 3) then
    	local looped_stages = 0
        for i = 1, 8 do
            if (property_values[loops_offset+i]) then
                looped_stages = looped_stages + 1
            end
        end
        if (looped_stages > 0 and total_time > 0) then
            local middle = height/2
            blam_display_draw_line({x=0, y=middle}, {x=width, y=middle}, {r=80, g=80, b=80})
        end
    elseif (polarity == 1) then
		local middle = height/2
		blam_display_draw_line({x=0, y=middle}, {x=width, y=middle}, {r=80, g=80, b=80})
    end
	local r = 255
	local g = 25
	local b = 25
	local pts = {}
	local sustain_start_pixel = 0
	local sustain_end_pixel = 0
	blam_display_draw_line({x=0.5, y=0}, {x=0.5, y=height}, {r=100, g=100, b=100})
    if (total_time > 0) then
        for i = 1,#times do
            local finish_level = levels[i].finish 
			local start_time = times[i].start/total_time 
			local finish_time = times[i].finish/total_time
            if (total_time == 0) then
                start_time = 0
                finish_time = 0
            end
			local start_pixel = width*start_time
			local finish_pixel = width*finish_time
			local pixel_offset = 0
			if (loop_display == false) then
				if (i > sustain_stage) then
					pixel_offset = 15
				end
			end
			if (times[i].loop) then
				blam_display_draw_line({x=start_pixel+pixel_offset, y=height+1.0}, {x=finish_pixel+pixel_offset, y=height+1.0}, {r=200, g=200, b=200})
			end
		end
		for i = 1,#times do
			local start_level = levels[i].start
			if (loop_display == true and i == 1 and #levels > 1 and attack_mode == 0) then
				start_level = levels[#levels].finish
			elseif (loop_display == true and #levels == 1 and attack_mode == 0) then
				start_level = levels[#levels].orig_start
			elseif (loop_display == true and #levels == 1) then
				start_level = 0
			end
			local finish_level = levels[i].finish 
			local start_time = times[i].start/total_time 
			local finish_time = times[i].finish/total_time
            if (total_time == 0) then
                start_time = 0
                finish_time = 0
            end
			local start_pixel = width*start_time
			local finish_pixel = width*finish_time
			local j = start_pixel
			local incr = 1
			local pixel_offset = 0
			if (loop_display == false) then
				if (i > sustain_stage) then
					pixel_offset = 15
				end
			end
			local divider_pixel = finish_pixel+pixel_offset
			blam_display_draw_line({x=divider_pixel, y=0}, {x=divider_pixel, y=height}, {r=100, g=100, b=100})
			if (finish_pixel - start_pixel > 10 and total_time > 0) then
				blam_display_draw_text({left=start_pixel+pixel_offset, top=0, right=finish_pixel+pixel_offset, bottom=15}, "center", times[i].name, "Small LCD font", {r=200, g=200, b=200})
			end
            local end_needed = false
			while (j < finish_pixel) do
                end_needed = true
				local t1 = j/width
				local l1
				if (curves[i] == 0) then
					l1 = start_level + (finish_level - start_level)*(t1 - start_time)/(finish_time-start_time)
				elseif (curves[i] > 0) then
					local c = curves[i]/8.0
					local finish_val = math.exp(-c);
					l1 = finish_level + (start_level - finish_level)*(math.exp(-(t1 - start_time)*c/(finish_time - start_time)) - finish_val)/(1 - finish_val)
				else
					local c = -curves[i]/8.0
					l1 = start_level + (finish_level - start_level)*(math.exp((t1 - start_time)*c/(finish_time - start_time)) - 1)/(math.exp(c) - 1.0)
				end
				pts[#pts+1] = {j+pixel_offset, height-1 - 0.01*l1*(height-1)}
				--WriteDebug("%d: %.4g, %.4g", #pts, pts[#pts][1], pts[#pts][2])
				j = j + incr
			end
			local level_x_pixel = finish_pixel+pixel_offset;
			local level_y_pixel = height-1 - 0.01*finish_level*(height-1)
            if (end_needed) then
                pts[#pts+1] = {level_x_pixel, level_y_pixel}
            end
			if (loop_display == false) then
				if (i == sustain_stage) then
					sustain_start_pixel = finish_pixel
					sustain_end_pixel = finish_pixel+15
					local divider_pixel = sustain_end_pixel
					blam_display_draw_line({x=divider_pixel, y=0}, {x=divider_pixel, y=height}, {r=100, g=100, b=100})
					local h = height - 0.01*finish_level*height 
					blam_display_draw_text({left=finish_pixel+1, top=0, right=finish_pixel+15, bottom=15}, "center", "S", "Small LCD font", {r=200, g=200, b=200})
                    j = finish_pixel
					while (j < finish_pixel+15) do
						pts[#pts+1] = {j, level_y_pixel}
						j = j + incr
					end
				end
			end
			--local t1 = finish_pixel/width
			--local l1 = start_level + (finish_level - start_level)*(t1 - start_time)/(finish_time-start_time)
			--pts[#pts+1] = {math.floor(finish_pixel + 0.5), math.floor(height - 0.01*l1*height + 0.5)} -- round
			--pts[#pts+1] = {finish_pixel+pixel_offset, height - 0.01*l1*height} -- don't round
			--WriteDebug("%d: %.4g, %.4g", #pts, pts[#pts][1], pts[#pts][2])
		end
	end
	if (#pts > 1) then
		-- Smoothing Filter
		local pre_smoothed_pts = {}
		local post_smoothed_pts = {}
		local only_smoothed_pts = {}
		local sustain_pts = {}
		local new_y = pts[1][2]
		if (loop_display == false) then
			for i = 1,#pts do
				local x = pts[i][1]
				local y = pts[i][2]
				new_y = (1 - 0.97*smoothing)*y + 0.97*smoothing*new_y
				if (x <= sustain_start_pixel) then
					pre_smoothed_pts[#pre_smoothed_pts+1] = {x=x, y=new_y}
				elseif (x >= sustain_end_pixel) then
					post_smoothed_pts[#post_smoothed_pts+1] = {x=x, y=new_y}
				else
					sustain_pts[#sustain_pts+1] = {x=x, y=new_y}
				end
			end
		else
			-- Double length
			local long_pts = {}
			for i = 1, #pts do
				long_pts[#long_pts+1] = pts[i]
			end
			for i = 1, #pts do
				long_pts[#long_pts+1] = pts[i]
			end
			for i = 1,#long_pts do
				local x = long_pts[i][1]
				local y = long_pts[i][2]
				new_y = (1 - 0.97*smoothing)*y + 0.97*smoothing*new_y
				if (i > #pts) then
					only_smoothed_pts[#only_smoothed_pts+1] = {x=x, y=new_y}
				end
			end
		end
		--WriteDebug("pts in %d: %.4g", i, #pts)
		--jbox_display.draw_catmull_rom(pts, 2, r, g, b)
		if (loop_display == false) then
			if (#pre_smoothed_pts > 1) then
                --[[
				for i = 1, #pre_smoothed_pts do
					local x = math.floor(pre_smoothed_pts[i].x) + 0.5
					local y1 = pre_smoothed_pts[i].y
					local y2
					if (i == #pre_smoothed_pts) then
						y2 = sustain_pts[1].y 
					else
						y2 = pre_smoothed_pts[i+1].y
					end
					y1 = math.floor(y1 + 0.5)
					y2 = math.floor(y2 + 0.5)
					if (y1 == y2) then
						y2 = y1 + 1
					end
					blam_display_draw_line({x=x, y=y1}, {x=x, y=y2}, {r=r, g=g, b=b})
				end
                --]]
				blam_display_draw_lines(pre_smoothed_pts, {r=r, g=g, b=b}, "open", 1.5, "square", "miter")
				--WriteDebug("1: %.1f %.1f", pre_smoothed_pts[1].x, pre_smoothed_pts[1].y)
			end
			if (#post_smoothed_pts > 1) then
                --[[
				for i = 1, #post_smoothed_pts-1 do
					local x = math.floor(post_smoothed_pts[i].x) + 0.5
					local y1 = post_smoothed_pts[i].y
					local y2 = post_smoothed_pts[i+1].y
					y1 = math.floor(y1 + 0.5)
					y2 = math.floor(y2 + 0.5)
					if (y1 == y2) then
						y2 = y1 + 1
					end
					blam_display_draw_line({x=x, y=y1}, {x=x, y=y2}, {r=r, g=g, b=b})
				end
                --]]
				blam_display_draw_lines(post_smoothed_pts, {r=r, g=g, b=b}, "open", 1.5, "square", "miter")
			end
			if (#sustain_pts > 1) then
                --[[
				for i = 1, #sustain_pts do
					local x = math.floor(sustain_pts[i].x) + 0.5
					local y1 = sustain_pts[i].y
					local y2
					if (i == #sustain_pts) then
						if (#post_smoothed_pts > 1) then
							y2 = post_smoothed_pts[1].y
						else
							y2 = y1
						end
					else
						y2 = sustain_pts[i+1].y
					end
					y1 = math.floor(y1 + 0.5)
					y2 = math.floor(y2 + 0.5)
					if (y1 == y2) then
						y2 = y1 + 1
					end
					blam_display_draw_line({x=x, y=y1}, {x=x, y=y2}, {r=125, g=125, b=125})
				end
                --]]
				blam_display_draw_lines(sustain_pts, {r=150, g=150, b=150}, "open", 1.5, "square", "miter")
			end
		else
            --[[
			for i = 1, #only_smoothed_pts-1 do
				local x = math.floor(only_smoothed_pts[i].x) + 0.5
				local y1 = only_smoothed_pts[i].y
				local y2 = only_smoothed_pts[i+1].y
				y1 = math.floor(y1 + 0.5)
				y2 = math.floor(y2 + 0.5)
				if (y1 == y2) then
					y2 = y1 + 1
				end
				blam_display_draw_line({x=x, y=y1}, {x=x, y=y2}, {r=r, g=g, b=b})
			end
            --]]
			blam_display_draw_lines(only_smoothed_pts, {r=r, g=g, b=b}, "open", 1.5, "square", "miter")
		end
	else
		if (loop_display == true) then
			local looped_stages = 0
			for i = 1, 8 do
				if (property_values[loops_offset+i]) then
					looped_stages = looped_stages + 1
				end
			end
			if (looped_stages > 0) then
				blam_display_draw_text({left=0, top=0, right=width, bottom=height}, "center", "Loop time is zero", "Small LCD font", {r=120, g=120, b=120})
			else
				blam_display_draw_text({left=0, top=0, right=width, bottom=height}, "center", "No looped segments", "Small LCD font", {r=120, g=120, b=120})
			end
		else
			local y = height - height*0.01*levels[sustain_stage].finish
			blam_display_draw_line({x=0, y=y}, {x=width, y=y}, {r=150, g=150, b=150})
			blam_display_draw_text({left=0, top=0, right=width, bottom=15}, "center", "S", "Small LCD font", {r=200, g=200, b=200})
		end
	end
    local right_edge = false
    for i = 1,#times do
        local start_level = levels[i].start
        if (loop_display == true and i == 1 and #levels > 1 and attack_mode == 0) then
            start_level = levels[#levels].finish
        elseif (loop_display == true and #levels == 1 and attack_mode == 0) then
            start_level = levels[#levels].orig_start
        elseif (loop_display == true and #levels == 1) then
            start_level = 0
        end
        local finish_level = levels[i].finish 
        local start_time = times[i].start/total_time 
        local finish_time = times[i].finish/total_time
        if (total_time == 0) then
            start_time = 0
            finish_time = 0
        end
        local start_pixel = width*start_time
        local finish_pixel = width*finish_time
        local pixel_offset = 0
        if (loop_display == false) then
            if (i > sustain_stage) then
                pixel_offset = 15
            end
        end
        local level_x_pixel = finish_pixel+pixel_offset;
        local level_y_pixel = height-1 - 0.01*finish_level*(height-1)
        if (right_edge == false and total_time > 0) then
            local i = 100
            blam_display_draw_line({x=level_x_pixel-2.5/horiz_border_scale, y=level_y_pixel-1.5/vert_border_scale}, {x=level_x_pixel+2.5/horiz_border_scale, y=level_y_pixel-1.5/vert_border_scale}, {r=200, g=g, b=b})
            blam_display_draw_line({x=level_x_pixel-2.5/horiz_border_scale, y=level_y_pixel-0.5/vert_border_scale}, {x=level_x_pixel+2.5/horiz_border_scale, y=level_y_pixel-0.5/vert_border_scale}, {r=200, g=g, b=b})
            blam_display_draw_line({x=level_x_pixel-2.5/horiz_border_scale, y=level_y_pixel+0.5/vert_border_scale}, {x=level_x_pixel+2.5/horiz_border_scale, y=level_y_pixel+0.5/vert_border_scale}, {r=200, g=g, b=b})
            blam_display_draw_line({x=level_x_pixel-2.5/horiz_border_scale, y=level_y_pixel+1.5/vert_border_scale}, {x=level_x_pixel+2.5/horiz_border_scale, y=level_y_pixel+1.5/vert_border_scale}, {r=200, g=g, b=b})
            blam_display_draw_line({x=level_x_pixel-2.5/horiz_border_scale, y=level_y_pixel+2.5/vert_border_scale}, {x=level_x_pixel+2.5/horiz_border_scale, y=level_y_pixel+2.5/vert_border_scale}, {r=200, g=g, b=b})
        end
        pixel_offset = 0
        if (loop_display == false) then
            if (i >= sustain_stage) then
                pixel_offset = 15
            end
        end
        level_x_pixel = finish_pixel+pixel_offset;
        if (level_x_pixel > width - 2) then
            right_edge = true
        end
    end
	DisplayDebug(display_properties)
end

-- splash
function splash(seconds)
    local r = 255
    local g = 25
    local b = 25
    if seconds > 0 and seconds < 2.5 then
    end
    if seconds > 0.05 and seconds < 2.55 then
    end
    if seconds > 0.1 and seconds < 2.6 then
    end
    if seconds > 0.15 and seconds < 2.65 then
    end
    if seconds > 0.2 and seconds < 2.7 then
    end
    if seconds > 0.25 and seconds < 2.75 then
    end
    if seconds > 0.3 and seconds < 2.8 then
    end
    if seconds > 0.35 and seconds < 2.85 then
    end
    if seconds > 0.4 and seconds < 2.9 then
    end
    if seconds > 0.45 and seconds < 2.95 then
    end
    if seconds > 0.5 and seconds < 3 then
    end
    if seconds > 0.55 and seconds < 3.05 then
    end
    if seconds > 0.6 and seconds < 3.1 then
    end
    if seconds > 0.65 and seconds < 3.15 then
    end
    if seconds > 0.7 and seconds < 3.2 then
    end
    if seconds > 0.75 and seconds < 3.25 then
    end
    if seconds > 0.8 and seconds < 3.3 then
        jbox_display.draw_line({x=16, y=44.5}, {x=17, y=44.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=40, y=44.5}, {x=41, y=44.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=61, y=44.5}, {x=62, y=44.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=74, y=44.5}, {x=81, y=44.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=93, y=44.5}, {x=109, y=44.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=129, y=44.5}, {x=139, y=44.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=143, y=44.5}, {x=144, y=44.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=167, y=44.5}, {x=168, y=44.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=188, y=44.5}, {x=189, y=44.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=200, y=44.5}, {x=210, y=44.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=214, y=44.5}, {x=215, y=44.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=238, y=44.5}, {x=239, y=44.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=250, y=44.5}, {x=260, y=44.5}, {r=r, g=g, b=b})
    end
    if seconds > 0.85 and seconds < 3.35 then
        jbox_display.draw_line({x=16, y=43.5}, {x=19, y=43.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=39, y=43.5}, {x=41, y=43.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=60, y=43.5}, {x=62, y=43.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=72, y=43.5}, {x=83, y=43.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=93, y=43.5}, {x=111, y=43.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=127, y=43.5}, {x=139, y=43.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=143, y=43.5}, {x=146, y=43.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=166, y=43.5}, {x=168, y=43.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=187, y=43.5}, {x=189, y=43.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=198, y=43.5}, {x=210, y=43.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=214, y=43.5}, {x=216, y=43.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=237, y=43.5}, {x=239, y=43.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=248, y=43.5}, {x=260, y=43.5}, {r=r, g=g, b=b})
    end
    if seconds > 0.9 and seconds < 3.4 then
        jbox_display.draw_line({x=16, y=42.5}, {x=19, y=42.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=38, y=42.5}, {x=41, y=42.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=59, y=42.5}, {x=62, y=42.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=70, y=42.5}, {x=85, y=42.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=93, y=42.5}, {x=113, y=42.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=125, y=42.5}, {x=139, y=42.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=143, y=42.5}, {x=146, y=42.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=165, y=42.5}, {x=168, y=42.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=186, y=42.5}, {x=189, y=42.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=196, y=42.5}, {x=210, y=42.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=214, y=42.5}, {x=217, y=42.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=236, y=42.5}, {x=239, y=42.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=246, y=42.5}, {x=260, y=42.5}, {r=r, g=g, b=b})
    end
    if seconds > 0.95 and seconds < 3.45 then
        jbox_display.draw_line({x=16, y=41.5}, {x=20, y=41.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=37, y=41.5}, {x=41, y=41.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=58, y=41.5}, {x=62, y=41.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=69, y=41.5}, {x=86, y=41.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=93, y=41.5}, {x=114, y=41.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=124, y=41.5}, {x=138, y=41.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=143, y=41.5}, {x=147, y=41.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=164, y=41.5}, {x=168, y=41.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=185, y=41.5}, {x=189, y=41.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=195, y=41.5}, {x=209, y=41.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=214, y=41.5}, {x=218, y=41.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=235, y=41.5}, {x=239, y=41.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=245, y=41.5}, {x=259, y=41.5}, {r=r, g=g, b=b})
    end
    if seconds > 1 and seconds < 3.5 then
        jbox_display.draw_line({x=16, y=40.5}, {x=20, y=40.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=37, y=40.5}, {x=41, y=40.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=58, y=40.5}, {x=62, y=40.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=68, y=40.5}, {x=87, y=40.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=93, y=40.5}, {x=115, y=40.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=123, y=40.5}, {x=137, y=40.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=143, y=40.5}, {x=147, y=40.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=164, y=40.5}, {x=168, y=40.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=185, y=40.5}, {x=189, y=40.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=194, y=40.5}, {x=208, y=40.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=214, y=40.5}, {x=218, y=40.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=235, y=40.5}, {x=239, y=40.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=244, y=40.5}, {x=258, y=40.5}, {r=r, g=g, b=b})
    end
    if seconds > 1.05 and seconds < 3.55 then
        jbox_display.draw_line({x=16, y=39.5}, {x=20, y=39.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=37, y=39.5}, {x=41, y=39.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=58, y=39.5}, {x=62, y=39.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=67, y=39.5}, {x=74, y=39.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=81, y=39.5}, {x=88, y=39.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=93, y=39.5}, {x=97, y=39.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=108, y=39.5}, {x=116, y=39.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=122, y=39.5}, {x=129, y=39.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=143, y=39.5}, {x=147, y=39.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=164, y=39.5}, {x=168, y=39.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=185, y=39.5}, {x=189, y=39.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=193, y=39.5}, {x=200, y=39.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=214, y=39.5}, {x=218, y=39.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=235, y=39.5}, {x=239, y=39.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=243, y=39.5}, {x=250, y=39.5}, {r=r, g=g, b=b})
    end
    if seconds > 1.1 and seconds < 3.6 then
        jbox_display.draw_line({x=16, y=38.5}, {x=20, y=38.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=37, y=38.5}, {x=41, y=38.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=58, y=38.5}, {x=62, y=38.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=67, y=38.5}, {x=72, y=38.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=83, y=38.5}, {x=88, y=38.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=93, y=38.5}, {x=97, y=38.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=110, y=38.5}, {x=116, y=38.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=122, y=38.5}, {x=127, y=38.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=143, y=38.5}, {x=147, y=38.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=164, y=38.5}, {x=168, y=38.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=185, y=38.5}, {x=189, y=38.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=193, y=38.5}, {x=198, y=38.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=214, y=38.5}, {x=218, y=38.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=235, y=38.5}, {x=239, y=38.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=243, y=38.5}, {x=249, y=38.5}, {r=r, g=g, b=b})
    end
    if seconds > 1.15 and seconds < 3.65 then
        jbox_display.draw_line({x=16, y=37.5}, {x=20, y=37.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=37, y=37.5}, {x=41, y=37.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=58, y=37.5}, {x=62, y=37.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=66, y=37.5}, {x=71, y=37.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=84, y=37.5}, {x=89, y=37.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=93, y=37.5}, {x=97, y=37.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=111, y=37.5}, {x=117, y=37.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=121, y=37.5}, {x=126, y=37.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=143, y=37.5}, {x=147, y=37.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=164, y=37.5}, {x=168, y=37.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=185, y=37.5}, {x=189, y=37.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=192, y=37.5}, {x=197, y=37.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=214, y=37.5}, {x=218, y=37.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=235, y=37.5}, {x=239, y=37.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=242, y=37.5}, {x=247, y=37.5}, {r=r, g=g, b=b})
    end
    if seconds > 1.2 and seconds < 3.7 then
        jbox_display.draw_line({x=16, y=36.5}, {x=20, y=36.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=37, y=36.5}, {x=41, y=36.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=58, y=36.5}, {x=62, y=36.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=66, y=36.5}, {x=70, y=36.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=85, y=36.5}, {x=89, y=36.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=93, y=36.5}, {x=97, y=36.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=112, y=36.5}, {x=117, y=36.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=121, y=36.5}, {x=125, y=36.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=143, y=36.5}, {x=147, y=36.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=164, y=36.5}, {x=168, y=36.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=185, y=36.5}, {x=189, y=36.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=192, y=36.5}, {x=196, y=36.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=214, y=36.5}, {x=218, y=36.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=235, y=36.5}, {x=239, y=36.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=242, y=36.5}, {x=247, y=36.5}, {r=r, g=g, b=b})
    end
    if seconds > 1.25 and seconds < 3.75 then
        jbox_display.draw_line({x=16, y=35.5}, {x=20, y=35.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=37, y=35.5}, {x=41, y=35.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=58, y=35.5}, {x=62, y=35.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=65, y=35.5}, {x=70, y=35.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=85, y=35.5}, {x=90, y=35.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=93, y=35.5}, {x=97, y=35.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=113, y=35.5}, {x=117, y=35.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=120, y=35.5}, {x=125, y=35.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=143, y=35.5}, {x=147, y=35.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=164, y=35.5}, {x=168, y=35.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=185, y=35.5}, {x=189, y=35.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=191, y=35.5}, {x=196, y=35.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=214, y=35.5}, {x=218, y=35.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=235, y=35.5}, {x=239, y=35.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=241, y=35.5}, {x=246, y=35.5}, {r=r, g=g, b=b})
    end
    if seconds > 1.3 and seconds < 3.8 then
        jbox_display.draw_line({x=16, y=34.5}, {x=20, y=34.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=37, y=34.5}, {x=41, y=34.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=58, y=34.5}, {x=62, y=34.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=65, y=34.5}, {x=69, y=34.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=86, y=34.5}, {x=90, y=34.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=93, y=34.5}, {x=97, y=34.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=113, y=34.5}, {x=118, y=34.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=120, y=34.5}, {x=124, y=34.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=130, y=34.5}, {x=137, y=34.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=143, y=34.5}, {x=147, y=34.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=164, y=34.5}, {x=168, y=34.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=185, y=34.5}, {x=189, y=34.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=191, y=34.5}, {x=195, y=34.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=201, y=34.5}, {x=208, y=34.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=214, y=34.5}, {x=218, y=34.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=235, y=34.5}, {x=239, y=34.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=241, y=34.5}, {x=246, y=34.5}, {r=r, g=g, b=b})
    end
    if seconds > 1.35 and seconds < 3.85 then
        jbox_display.draw_line({x=16, y=33.5}, {x=20, y=33.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=37, y=33.5}, {x=41, y=33.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=58, y=33.5}, {x=62, y=33.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=65, y=33.5}, {x=69, y=33.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=86, y=33.5}, {x=90, y=33.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=93, y=33.5}, {x=97, y=33.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=113, y=33.5}, {x=118, y=33.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=120, y=33.5}, {x=124, y=33.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=129, y=33.5}, {x=138, y=33.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=143, y=33.5}, {x=147, y=33.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=164, y=33.5}, {x=168, y=33.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=185, y=33.5}, {x=189, y=33.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=191, y=33.5}, {x=195, y=33.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=200, y=33.5}, {x=209, y=33.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=214, y=33.5}, {x=218, y=33.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=235, y=33.5}, {x=239, y=33.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=241, y=33.5}, {x=245, y=33.5}, {r=r, g=g, b=b})
    end
    if seconds > 1.4 and seconds < 3.9 then
        jbox_display.draw_line({x=16, y=32.5}, {x=20, y=32.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=37, y=32.5}, {x=41, y=32.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=58, y=32.5}, {x=62, y=32.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=65, y=32.5}, {x=69, y=32.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=86, y=32.5}, {x=90, y=32.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=93, y=32.5}, {x=97, y=32.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=114, y=32.5}, {x=118, y=32.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=120, y=32.5}, {x=124, y=32.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=129, y=32.5}, {x=139, y=32.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=143, y=32.5}, {x=147, y=32.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=164, y=32.5}, {x=168, y=32.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=185, y=32.5}, {x=189, y=32.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=191, y=32.5}, {x=195, y=32.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=200, y=32.5}, {x=210, y=32.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=214, y=32.5}, {x=218, y=32.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=235, y=32.5}, {x=239, y=32.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=241, y=32.5}, {x=245, y=32.5}, {r=r, g=g, b=b})
    end
    if seconds > 1.45 and seconds < 3.95 then
        jbox_display.draw_line({x=16, y=31.5}, {x=20, y=31.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=37, y=31.5}, {x=41, y=31.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=58, y=31.5}, {x=62, y=31.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=65, y=31.5}, {x=69, y=31.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=86, y=31.5}, {x=90, y=31.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=93, y=31.5}, {x=97, y=31.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=114, y=31.5}, {x=118, y=31.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=120, y=31.5}, {x=124, y=31.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=129, y=31.5}, {x=139, y=31.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=143, y=31.5}, {x=147, y=31.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=164, y=31.5}, {x=168, y=31.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=185, y=31.5}, {x=189, y=31.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=191, y=31.5}, {x=195, y=31.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=200, y=31.5}, {x=210, y=31.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=214, y=31.5}, {x=218, y=31.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=235, y=31.5}, {x=239, y=31.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=241, y=31.5}, {x=245, y=31.5}, {r=r, g=g, b=b})
    end
    if seconds > 1.5 and seconds < 4 then
        jbox_display.draw_line({x=16, y=30.5}, {x=20, y=30.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=37, y=30.5}, {x=41, y=30.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=58, y=30.5}, {x=62, y=30.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=65, y=30.5}, {x=69, y=30.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=86, y=30.5}, {x=90, y=30.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=93, y=30.5}, {x=97, y=30.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=114, y=30.5}, {x=118, y=30.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=120, y=30.5}, {x=124, y=30.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=130, y=30.5}, {x=139, y=30.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=143, y=30.5}, {x=147, y=30.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=164, y=30.5}, {x=168, y=30.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=185, y=30.5}, {x=189, y=30.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=191, y=30.5}, {x=195, y=30.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=201, y=30.5}, {x=210, y=30.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=214, y=30.5}, {x=218, y=30.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=235, y=30.5}, {x=239, y=30.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=241, y=30.5}, {x=245, y=30.5}, {r=r, g=g, b=b})
    end
    if seconds > 1.55 and seconds < 4.05 then
        jbox_display.draw_line({x=16, y=29.5}, {x=21, y=29.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=36, y=29.5}, {x=42, y=29.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=57, y=29.5}, {x=62, y=29.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=65, y=29.5}, {x=70, y=29.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=85, y=29.5}, {x=90, y=29.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=93, y=29.5}, {x=97, y=29.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=114, y=29.5}, {x=118, y=29.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=120, y=29.5}, {x=125, y=29.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=143, y=29.5}, {x=148, y=29.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=163, y=29.5}, {x=169, y=29.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=184, y=29.5}, {x=189, y=29.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=191, y=29.5}, {x=196, y=29.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=214, y=29.5}, {x=219, y=29.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=234, y=29.5}, {x=239, y=29.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=241, y=29.5}, {x=245, y=29.5}, {r=r, g=g, b=b})
    end
    if seconds > 1.6 and seconds < 4.1 then
        jbox_display.draw_line({x=17, y=28.5}, {x=21, y=28.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=36, y=28.5}, {x=42, y=28.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=57, y=28.5}, {x=61, y=28.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=66, y=28.5}, {x=70, y=28.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=85, y=28.5}, {x=89, y=28.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=93, y=28.5}, {x=97, y=28.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=114, y=28.5}, {x=118, y=28.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=121, y=28.5}, {x=125, y=28.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=144, y=28.5}, {x=148, y=28.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=163, y=28.5}, {x=169, y=28.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=184, y=28.5}, {x=188, y=28.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=192, y=28.5}, {x=196, y=28.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=215, y=28.5}, {x=219, y=28.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=234, y=28.5}, {x=238, y=28.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=241, y=28.5}, {x=245, y=28.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=251, y=28.5}, {x=255, y=28.5}, {r=r, g=g, b=b})
    end
    if seconds > 1.65 and seconds < 4.15 then
        jbox_display.draw_line({x=17, y=27.5}, {x=22, y=27.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=35, y=27.5}, {x=43, y=27.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=56, y=27.5}, {x=61, y=27.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=66, y=27.5}, {x=71, y=27.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=84, y=27.5}, {x=89, y=27.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=93, y=27.5}, {x=97, y=27.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=114, y=27.5}, {x=118, y=27.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=121, y=27.5}, {x=126, y=27.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=144, y=27.5}, {x=149, y=27.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=162, y=27.5}, {x=170, y=27.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=183, y=27.5}, {x=188, y=27.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=192, y=27.5}, {x=197, y=27.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=215, y=27.5}, {x=220, y=27.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=233, y=27.5}, {x=238, y=27.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=241, y=27.5}, {x=245, y=27.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=250, y=27.5}, {x=256, y=27.5}, {r=r, g=g, b=b})
    end
    if seconds > 1.7 and seconds < 4.2 then
        jbox_display.draw_line({x=18, y=26.5}, {x=23, y=26.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=34, y=26.5}, {x=44, y=26.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=55, y=26.5}, {x=60, y=26.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=67, y=26.5}, {x=72, y=26.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=83, y=26.5}, {x=88, y=26.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=93, y=26.5}, {x=97, y=26.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=114, y=26.5}, {x=118, y=26.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=122, y=26.5}, {x=127, y=26.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=145, y=26.5}, {x=150, y=26.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=161, y=26.5}, {x=171, y=26.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=182, y=26.5}, {x=187, y=26.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=193, y=26.5}, {x=198, y=26.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=216, y=26.5}, {x=221, y=26.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=232, y=26.5}, {x=237, y=26.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=241, y=26.5}, {x=245, y=26.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=250, y=26.5}, {x=257, y=26.5}, {r=r, g=g, b=b})
    end
    if seconds > 1.75 and seconds < 4.25 then
        jbox_display.draw_line({x=18, y=25.5}, {x=25, y=25.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=32, y=25.5}, {x=46, y=25.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=53, y=25.5}, {x=60, y=25.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=67, y=25.5}, {x=74, y=25.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=81, y=25.5}, {x=88, y=25.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=93, y=25.5}, {x=97, y=25.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=114, y=25.5}, {x=118, y=25.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=122, y=25.5}, {x=129, y=25.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=145, y=25.5}, {x=152, y=25.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=159, y=25.5}, {x=173, y=25.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=180, y=25.5}, {x=187, y=25.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=193, y=25.5}, {x=200, y=25.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=216, y=25.5}, {x=223, y=25.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=230, y=25.5}, {x=237, y=25.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=241, y=25.5}, {x=245, y=25.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=250, y=25.5}, {x=257, y=25.5}, {r=r, g=g, b=b})
    end
    if seconds > 1.8 and seconds < 4.3 then
        jbox_display.draw_line({x=19, y=24.5}, {x=59, y=24.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=68, y=24.5}, {x=87, y=24.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=93, y=24.5}, {x=97, y=24.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=114, y=24.5}, {x=118, y=24.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=123, y=24.5}, {x=137, y=24.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=146, y=24.5}, {x=186, y=24.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=194, y=24.5}, {x=208, y=24.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=217, y=24.5}, {x=236, y=24.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=241, y=24.5}, {x=245, y=24.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=251, y=24.5}, {x=257, y=24.5}, {r=r, g=g, b=b})
    end
    if seconds > 1.85 and seconds < 4.35 then
        jbox_display.draw_line({x=20, y=23.5}, {x=38, y=23.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=40, y=23.5}, {x=58, y=23.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=69, y=23.5}, {x=86, y=23.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=93, y=23.5}, {x=97, y=23.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=114, y=23.5}, {x=118, y=23.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=124, y=23.5}, {x=138, y=23.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=147, y=23.5}, {x=165, y=23.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=167, y=23.5}, {x=185, y=23.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=195, y=23.5}, {x=209, y=23.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=218, y=23.5}, {x=235, y=23.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=241, y=23.5}, {x=245, y=23.5}, {r=r, g=g, b=b})
    end
    if seconds > 1.9 and seconds < 4.4 then
        jbox_display.draw_line({x=21, y=22.5}, {x=36, y=22.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=42, y=22.5}, {x=57, y=22.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=70, y=22.5}, {x=85, y=22.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=93, y=22.5}, {x=97, y=22.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=114, y=22.5}, {x=118, y=22.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=125, y=22.5}, {x=139, y=22.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=148, y=22.5}, {x=163, y=22.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=169, y=22.5}, {x=184, y=22.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=196, y=22.5}, {x=210, y=22.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=219, y=22.5}, {x=234, y=22.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=241, y=22.5}, {x=245, y=22.5}, {r=r, g=g, b=b})
    end
    if seconds > 1.95 and seconds < 4.45 then
        jbox_display.draw_line({x=23, y=21.5}, {x=35, y=21.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=43, y=21.5}, {x=55, y=21.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=72, y=21.5}, {x=83, y=21.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=93, y=21.5}, {x=97, y=21.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=114, y=21.5}, {x=118, y=21.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=127, y=21.5}, {x=139, y=21.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=150, y=21.5}, {x=162, y=21.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=170, y=21.5}, {x=182, y=21.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=198, y=21.5}, {x=210, y=21.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=221, y=21.5}, {x=232, y=21.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=241, y=21.5}, {x=245, y=21.5}, {r=r, g=g, b=b})
    end
    if seconds > 2 and seconds < 4.5 then
        jbox_display.draw_line({x=25, y=20.5}, {x=32, y=20.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=46, y=20.5}, {x=53, y=20.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=74, y=20.5}, {x=81, y=20.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=93, y=20.5}, {x=96, y=20.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=115, y=20.5}, {x=118, y=20.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=129, y=20.5}, {x=139, y=20.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=152, y=20.5}, {x=159, y=20.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=173, y=20.5}, {x=180, y=20.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=200, y=20.5}, {x=210, y=20.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=223, y=20.5}, {x=230, y=20.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=241, y=20.5}, {x=245, y=20.5}, {r=r, g=g, b=b})
    end
    if seconds > 2.05 and seconds < 4.55 then
        jbox_display.draw_line({x=93, y=19.5}, {x=94, y=19.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=117, y=19.5}, {x=118, y=19.5}, {r=r, g=g, b=b})
        jbox_display.draw_line({x=241, y=19.5}, {x=245, y=19.5}, {r=r, g=g, b=b})
    end
    if seconds > 2.1 and seconds < 4.6 then
        jbox_display.draw_line({x=241, y=18.5}, {x=245, y=18.5}, {r=r, g=g, b=b})
    end
    if seconds > 2.15 and seconds < 4.65 then
        jbox_display.draw_line({x=241, y=17.5}, {x=245, y=17.5}, {r=r, g=g, b=b})
    end
    if seconds > 2.2 and seconds < 4.7 then
        jbox_display.draw_line({x=241, y=16.5}, {x=245, y=16.5}, {r=r, g=g, b=b})
    end
    if seconds > 2.25 and seconds < 4.75 then
        jbox_display.draw_line({x=241, y=15.5}, {x=245, y=15.5}, {r=r, g=g, b=b})
    end
    if seconds > 2.3 and seconds < 4.8 then
        jbox_display.draw_line({x=241, y=14.5}, {x=244, y=14.5}, {r=r, g=g, b=b})
    end
    if seconds > 2.35 and seconds < 4.85 then
        jbox_display.draw_line({x=241, y=13.5}, {x=242, y=13.5}, {r=r, g=g, b=b})
    end
    if seconds > 2.4 and seconds < 4.9 then
    end
    if seconds > 2.45 and seconds < 4.95 then
    end
    if seconds > 2.5 and seconds < 5 then
    end
    if seconds > 2.55 and seconds < 5.05 then
    end
    if seconds > 2.6 and seconds < 5.1 then
    end
    if seconds > 2.65 and seconds < 5.15 then
    end
    if seconds > 2.7 and seconds < 5.2 then
    end
    if seconds > 2.75 and seconds < 5.25 then
    end
    if seconds > 2.8 and seconds < 5.3 then
    end
    if seconds > 2.85 and seconds < 5.35 then
    end
    if seconds > 2.9 and seconds < 5.4 then
    end
    if seconds > 2.95 and seconds < 5.45 then
    end
    if seconds > 3 and seconds < 5.5 then
    end
    if seconds > 3.05 and seconds < 5.55 then
    end
end
