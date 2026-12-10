-- Movement Properties Script
-- Copyright 2013 Blamsoft, Inc.
format_version = "1.0"

custom_properties = jbox.property_set{
    document_owner = {
        properties = {
            pitch_bend = jbox.performance_pitchbend{
                property_tag = 200,
            },
            trigger_mode = jbox.number{
                property_tag = 201,
                default = 0,
                steps = 3,
                ui_name = jbox.ui_text("Trigger Mode"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Legato"),
                    jbox.ui_text("Retrigger"),
                    jbox.ui_text("Hold"),
                },
            },
            mode = jbox.number{
                property_tag = 202,
                default = 0,
                steps = 4,
                ui_name = jbox.ui_text("Main Mode"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Low Frequency"),
                    jbox.ui_text("Sync"),
                    jbox.ui_text("Fit"),
                    jbox.ui_text("High Frequency"),
                },
            },
            coarse_trim = jbox.number{
                property_tag = 203,
                default = 0.5,
                ui_name = jbox.ui_text("Coarse Trim"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return math.pow(10, 2*data_value - 1);
                    end,
                    gui_to_data = function(gui_value)
                        return 0.5*(math.log10(gui_value) + 1);
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0"), base=1, default=true}, decimals=1}
                    },
                })
            },
            coarse_trim_synced = jbox.number{
                property_tag = 204,
                default = 9,
                steps = 19,
                ui_name = jbox.ui_text("Coarse Multiplier"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("1/10"),
                    jbox.ui_text("1/9"),
                    jbox.ui_text("1/8"),
                    jbox.ui_text("1/7"),
                    jbox.ui_text("1/6"),
                    jbox.ui_text("1/5"),
                    jbox.ui_text("1/4"),
                    jbox.ui_text("1/3"),
                    jbox.ui_text("1/2"),
                    jbox.ui_text("1"),
                    jbox.ui_text("2"),
                    jbox.ui_text("3"),
                    jbox.ui_text("4"),
                    jbox.ui_text("5"),
                    jbox.ui_text("6"),
                    jbox.ui_text("7"),
                    jbox.ui_text("8"),
                    jbox.ui_text("9"),
                    jbox.ui_text("10"),
                },
            },
            coarse_trim_fit = jbox.number{
                property_tag = 205,
                default = 9,
                steps = 20,
                ui_name = jbox.ui_text("Time Fit"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("1/128"),
                    jbox.ui_text("1/64"),
                    jbox.ui_text("1/32"),
                    jbox.ui_text("1/32T"),
                    jbox.ui_text("1/16"),
                    jbox.ui_text("1/16T"),
                    jbox.ui_text("1/8"),
                    jbox.ui_text("1/8T"),
                    jbox.ui_text("3/16"),
                    jbox.ui_text("1/4"),
                    jbox.ui_text("3/8"),
                    jbox.ui_text("1/2"),
                    jbox.ui_text("3/4"),
                    jbox.ui_text("4/4"),
                    jbox.ui_text("5/4"),
                    jbox.ui_text("3/2"),
                    jbox.ui_text("7/4"),
                    jbox.ui_text("8/4"),
                    jbox.ui_text("12/4"),
                    jbox.ui_text("16/4"),
                },
            },
            coarse_semitones = jbox.number{
                property_tag = 206,
                default = 36,
                ui_name = jbox.ui_text("Coarse Semitones"),
                steps = 73,
                ui_type = jbox.ui_linear{
                    min = -36,
                    max = 36,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            fine_trim = jbox.number{
                property_tag = 207,
                default = 0.5,
                ui_name = jbox.ui_text("Fine Trim"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return math.pow(2, 2*data_value - 1);
                    end,
                    gui_to_data = function(gui_value)
                        return 0.5*(math.log10(gui_value)/math.log10(2) + 1);
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0"), base=1, default=true}, decimals=2}
                    },
                })
            },
            fine_seimtones = jbox.number{
                property_tag = 208,
                default = 0.5,
                ui_name = jbox.ui_text("Fine Semitones"),
                ui_type = jbox.ui_linear{
                    min = -0.5,
                    max = 0.5,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=3},
                    },
                },
            },
            note_amount = jbox.number{
                property_tag = 209,
                default = 0,
                ui_name = jbox.ui_text("Note Amount"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 127,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            note_semitones = jbox.number{
                property_tag = 210,
                default = 0.5,
                ui_name = jbox.ui_text("Note Semitones"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 2,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
            },
            attack_mode = jbox.number{
                property_tag = 211,
                default = 0,
                steps = 2,
                ui_name = jbox.ui_text("Attack Mode"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Adaptive"),
                    jbox.ui_text("Reset"),
                },
            },
            smoothing = jbox.number{
                property_tag = 212,
                default = 0,
                ui_name = jbox.ui_text("Smoothing"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 127,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            velocity_amount = jbox.number{
                property_tag = 213,
                default = 0,
                ui_name = jbox.ui_text("Velocity Amount"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 127,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            amp_trim = jbox.number{
                property_tag = 214,
                default = 0.75,
                ui_name = jbox.ui_text("Amp Level"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return 100*data_value*data_value*data_value;
                    end,
                    gui_to_data = function(gui_value)
                        return math.pow(0.01*gui_value, 1.0/3.0);
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 %"), base=1, default=true}, decimals=1}
                    },
                })
            },
            sustain = jbox.number{
                property_tag = 215,
                default = 0,
                ui_name = jbox.ui_text("Sustain Stage"),
                steps = 8,
                ui_type = jbox.ui_linear{
                    min = 1,
                    max = 8,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            level_1 = jbox.number{
                property_tag = 216,
                default = 0,
                ui_name = jbox.ui_text("Stage 1 Level"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return 100*data_value*data_value*data_value;
                    end,
                    gui_to_data = function(gui_value)
                        return math.pow(0.01*gui_value, 1.0/3.0);
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 %"), base=1, default=true}, decimals=1}
                    },
                })
            },
            level_2 = jbox.number{
                property_tag = 217,
                default = 0,
                ui_name = jbox.ui_text("Stage 2 Level"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return 100*data_value*data_value*data_value;
                    end,
                    gui_to_data = function(gui_value)
                        return math.pow(0.01*gui_value, 1.0/3.0);
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 %"), base=1, default=true}, decimals=1}
                    },
                })
            },
            level_3 = jbox.number{
                property_tag = 218,
                default = 0,
                ui_name = jbox.ui_text("Stage 3 Level"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return 100*data_value*data_value*data_value;
                    end,
                    gui_to_data = function(gui_value)
                        return math.pow(0.01*gui_value, 1.0/3.0);
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 %"), base=1, default=true}, decimals=1}
                    },
                })
            },
            level_4 = jbox.number{
                property_tag = 219,
                default = 0,
                ui_name = jbox.ui_text("Stage 4 Level"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return 100*data_value*data_value*data_value;
                    end,
                    gui_to_data = function(gui_value)
                        return math.pow(0.01*gui_value, 1.0/3.0);
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 %"), base=1, default=true}, decimals=1}
                    },
                })
            },
            level_5 = jbox.number{
                property_tag = 220,
                default = 0,
                ui_name = jbox.ui_text("Stage 5 Level"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return 100*data_value*data_value*data_value;
                    end,
                    gui_to_data = function(gui_value)
                        return math.pow(0.01*gui_value, 1.0/3.0);
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 %"), base=1, default=true}, decimals=1}
                    },
                })
            },
            level_6 = jbox.number{
                property_tag = 221,
                default = 0,
                ui_name = jbox.ui_text("Stage 6 Level"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return 100*data_value*data_value*data_value;
                    end,
                    gui_to_data = function(gui_value)
                        return math.pow(0.01*gui_value, 1.0/3.0);
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 %"), base=1, default=true}, decimals=1}
                    },
                })
            },
            level_7 = jbox.number{
                property_tag = 222,
                default = 0,
                ui_name = jbox.ui_text("Stage 7 Level"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return 100*data_value*data_value*data_value;
                    end,
                    gui_to_data = function(gui_value)
                        return math.pow(0.01*gui_value, 1.0/3.0);
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 %"), base=1, default=true}, decimals=1}
                    },
                })
            },
            level_8 = jbox.number{
                property_tag = 223,
                default = 0,
                ui_name = jbox.ui_text("Stage 8 Level"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return 100*data_value*data_value*data_value;
                    end,
                    gui_to_data = function(gui_value)
                        return math.pow(0.01*gui_value, 1.0/3.0);
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 %"), base=1, default=true}, decimals=1}
                    },
                })
            },
            time_1 = jbox.number{
                property_tag = 224,
                default = 0.675,
                ui_name = jbox.ui_text("Stage 1 Time"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001;
                    end,
                    gui_to_data = function(gui_value)
                        return 0.24999728582466339409682143297594*(math.log10(gui_value + 0.001) + 3.0);
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 s"), base=1, default=true}, decimals=4}
                    },
                })
            },
            time_1_synced = jbox.number{
                property_tag = 225,
                default = 10,
                steps = 21,
                ui_name = jbox.ui_text("Stage 1 Time Synced"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("0"),
                    jbox.ui_text("1/128"),
                    jbox.ui_text("1/64"),
                    jbox.ui_text("1/32"),
                    jbox.ui_text("1/32T"),
                    jbox.ui_text("1/16"),
                    jbox.ui_text("1/16T"),
                    jbox.ui_text("1/8"),
                    jbox.ui_text("1/8T"),
                    jbox.ui_text("3/16"),
                    jbox.ui_text("1/4"),
                    jbox.ui_text("3/8"),
                    jbox.ui_text("1/2"),
                    jbox.ui_text("3/4"),
                    jbox.ui_text("4/4"),
                    jbox.ui_text("5/4"),
                    jbox.ui_text("3/2"),
                    jbox.ui_text("7/4"),
                    jbox.ui_text("8/4"),
                    jbox.ui_text("12/4"),
                    jbox.ui_text("16/4"),
                },
            },
            time_2 = jbox.number{
                property_tag = 226,
                default = 0.675,
                ui_name = jbox.ui_text("Stage 2 Time"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001;
                    end,
                    gui_to_data = function(gui_value)
                        return 0.24999728582466339409682143297594*(math.log10(gui_value + 0.001) + 3.0);
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 s"), base=1, default=true}, decimals=4}
                    },
                })
            },
            time_2_synced = jbox.number{
                property_tag = 227,
                default = 10,
                steps = 21,
                ui_name = jbox.ui_text("Stage 2 Time Synced"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("0"),
                    jbox.ui_text("1/128"),
                    jbox.ui_text("1/64"),
                    jbox.ui_text("1/32"),
                    jbox.ui_text("1/32T"),
                    jbox.ui_text("1/16"),
                    jbox.ui_text("1/16T"),
                    jbox.ui_text("1/8"),
                    jbox.ui_text("1/8T"),
                    jbox.ui_text("3/16"),
                    jbox.ui_text("1/4"),
                    jbox.ui_text("3/8"),
                    jbox.ui_text("1/2"),
                    jbox.ui_text("3/4"),
                    jbox.ui_text("4/4"),
                    jbox.ui_text("5/4"),
                    jbox.ui_text("3/2"),
                    jbox.ui_text("7/4"),
                    jbox.ui_text("8/4"),
                    jbox.ui_text("12/4"),
                    jbox.ui_text("16/4"),
                },
            },
            time_3 = jbox.number{
                property_tag = 228,
                default = 0.675,
                ui_name = jbox.ui_text("Stage 3 Time"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001;
                    end,
                    gui_to_data = function(gui_value)
                        return 0.24999728582466339409682143297594*(math.log10(gui_value + 0.001) + 3.0);
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 s"), base=1, default=true}, decimals=4}
                    },
                })
            },
            time_3_synced = jbox.number{
                property_tag = 229,
                default = 10,
                steps = 21,
                ui_name = jbox.ui_text("Stage 3 Time Synced"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("0"),
                    jbox.ui_text("1/128"),
                    jbox.ui_text("1/64"),
                    jbox.ui_text("1/32"),
                    jbox.ui_text("1/32T"),
                    jbox.ui_text("1/16"),
                    jbox.ui_text("1/16T"),
                    jbox.ui_text("1/8"),
                    jbox.ui_text("1/8T"),
                    jbox.ui_text("3/16"),
                    jbox.ui_text("1/4"),
                    jbox.ui_text("3/8"),
                    jbox.ui_text("1/2"),
                    jbox.ui_text("3/4"),
                    jbox.ui_text("4/4"),
                    jbox.ui_text("5/4"),
                    jbox.ui_text("3/2"),
                    jbox.ui_text("7/4"),
                    jbox.ui_text("8/4"),
                    jbox.ui_text("12/4"),
                    jbox.ui_text("16/4"),
                },
            },
            time_4 = jbox.number{
                property_tag = 230,
                default = 0.675,
                ui_name = jbox.ui_text("Stage 4 Time"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001;
                    end,
                    gui_to_data = function(gui_value)
                        return 0.24999728582466339409682143297594*(math.log10(gui_value + 0.001) + 3.0);
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 s"), base=1, default=true}, decimals=4}
                    },
                })
            },
            time_4_synced = jbox.number{
                property_tag = 231,
                default = 10,
                steps = 21,
                ui_name = jbox.ui_text("Stage 4 Time Synced"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("0"),
                    jbox.ui_text("1/128"),
                    jbox.ui_text("1/64"),
                    jbox.ui_text("1/32"),
                    jbox.ui_text("1/32T"),
                    jbox.ui_text("1/16"),
                    jbox.ui_text("1/16T"),
                    jbox.ui_text("1/8"),
                    jbox.ui_text("1/8T"),
                    jbox.ui_text("3/16"),
                    jbox.ui_text("1/4"),
                    jbox.ui_text("3/8"),
                    jbox.ui_text("1/2"),
                    jbox.ui_text("3/4"),
                    jbox.ui_text("4/4"),
                    jbox.ui_text("5/4"),
                    jbox.ui_text("3/2"),
                    jbox.ui_text("7/4"),
                    jbox.ui_text("8/4"),
                    jbox.ui_text("12/4"),
                    jbox.ui_text("16/4"),
                },
            },
            time_5 = jbox.number{
                property_tag = 232,
                default = 0.675,
                ui_name = jbox.ui_text("Stage 5 Time"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001;
                    end,
                    gui_to_data = function(gui_value)
                        return 0.24999728582466339409682143297594*(math.log10(gui_value + 0.001) + 3.0);
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 s"), base=1, default=true}, decimals=4}
                    },
                })
            },
            time_5_synced = jbox.number{
                property_tag = 233,
                default = 10,
                steps = 21,
                ui_name = jbox.ui_text("Stage 5 Time Synced"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("0"),
                    jbox.ui_text("1/128"),
                    jbox.ui_text("1/64"),
                    jbox.ui_text("1/32"),
                    jbox.ui_text("1/32T"),
                    jbox.ui_text("1/16"),
                    jbox.ui_text("1/16T"),
                    jbox.ui_text("1/8"),
                    jbox.ui_text("1/8T"),
                    jbox.ui_text("3/16"),
                    jbox.ui_text("1/4"),
                    jbox.ui_text("3/8"),
                    jbox.ui_text("1/2"),
                    jbox.ui_text("3/4"),
                    jbox.ui_text("4/4"),
                    jbox.ui_text("5/4"),
                    jbox.ui_text("3/2"),
                    jbox.ui_text("7/4"),
                    jbox.ui_text("8/4"),
                    jbox.ui_text("12/4"),
                    jbox.ui_text("16/4"),
                },
            },
            time_6 = jbox.number{
                property_tag = 234,
                default = 0.675,
                ui_name = jbox.ui_text("Stage 6 Time"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001;
                    end,
                    gui_to_data = function(gui_value)
                        return 0.24999728582466339409682143297594*(math.log10(gui_value + 0.001) + 3.0);
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 s"), base=1, default=true}, decimals=4}
                    },
                })
            },
            time_6_synced = jbox.number{
                property_tag = 235,
                default = 10,
                steps = 21,
                ui_name = jbox.ui_text("Stage 6 Time Synced"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("0"),
                    jbox.ui_text("1/128"),
                    jbox.ui_text("1/64"),
                    jbox.ui_text("1/32"),
                    jbox.ui_text("1/32T"),
                    jbox.ui_text("1/16"),
                    jbox.ui_text("1/16T"),
                    jbox.ui_text("1/8"),
                    jbox.ui_text("1/8T"),
                    jbox.ui_text("3/16"),
                    jbox.ui_text("1/4"),
                    jbox.ui_text("3/8"),
                    jbox.ui_text("1/2"),
                    jbox.ui_text("3/4"),
                    jbox.ui_text("4/4"),
                    jbox.ui_text("5/4"),
                    jbox.ui_text("3/2"),
                    jbox.ui_text("7/4"),
                    jbox.ui_text("8/4"),
                    jbox.ui_text("12/4"),
                    jbox.ui_text("16/4"),
                },
            },
            time_7 = jbox.number{
                property_tag = 236,
                default = 0.675,
                ui_name = jbox.ui_text("Stage 7 Time"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001;
                    end,
                    gui_to_data = function(gui_value)
                        return 0.24999728582466339409682143297594*(math.log10(gui_value + 0.001) + 3.0);
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 s"), base=1, default=true}, decimals=4}
                    },
                })
            },
            time_7_synced = jbox.number{
                property_tag = 237,
                default = 10,
                steps = 21,
                ui_name = jbox.ui_text("Stage 7 Time Synced"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("0"),
                    jbox.ui_text("1/128"),
                    jbox.ui_text("1/64"),
                    jbox.ui_text("1/32"),
                    jbox.ui_text("1/32T"),
                    jbox.ui_text("1/16"),
                    jbox.ui_text("1/16T"),
                    jbox.ui_text("1/8"),
                    jbox.ui_text("1/8T"),
                    jbox.ui_text("3/16"),
                    jbox.ui_text("1/4"),
                    jbox.ui_text("3/8"),
                    jbox.ui_text("1/2"),
                    jbox.ui_text("3/4"),
                    jbox.ui_text("4/4"),
                    jbox.ui_text("5/4"),
                    jbox.ui_text("3/2"),
                    jbox.ui_text("7/4"),
                    jbox.ui_text("8/4"),
                    jbox.ui_text("12/4"),
                    jbox.ui_text("16/4"),
                },
            },
            time_8 = jbox.number{
                property_tag = 238,
                default = 0.675,
                ui_name = jbox.ui_text("Stage 8 Time"),
                ui_type = jbox.ui_nonlinear({
                    data_to_gui = function(data_value)
                        return math.pow(10, -3.0 + 4.0000434272768626696373135275851*data_value) - 0.001;
                    end,
                    gui_to_data = function(gui_value)
                        return 0.24999728582466339409682143297594*(math.log10(gui_value + 0.001) + 3.0);
                    end,
                    units = {
                        {unit = {template = jbox.ui_text("^0 s"), base=1, default=true}, decimals=4}
                    },
                })
            },
            time_8_synced = jbox.number{
                property_tag = 239,
                default = 10,
                steps = 21,
                ui_name = jbox.ui_text("Stage 8 Time Synced"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("0"),
                    jbox.ui_text("1/128"),
                    jbox.ui_text("1/64"),
                    jbox.ui_text("1/32"),
                    jbox.ui_text("1/32T"),
                    jbox.ui_text("1/16"),
                    jbox.ui_text("1/16T"),
                    jbox.ui_text("1/8"),
                    jbox.ui_text("1/8T"),
                    jbox.ui_text("3/16"),
                    jbox.ui_text("1/4"),
                    jbox.ui_text("3/8"),
                    jbox.ui_text("1/2"),
                    jbox.ui_text("3/4"),
                    jbox.ui_text("4/4"),
                    jbox.ui_text("5/4"),
                    jbox.ui_text("3/2"),
                    jbox.ui_text("7/4"),
                    jbox.ui_text("8/4"),
                    jbox.ui_text("12/4"),
                    jbox.ui_text("16/4"),
                },
            },
            curve_1 = jbox.number{
                property_tag = 240,
                default = 0.5,
                ui_name = jbox.ui_text("Stage 1 Curve"),
                ui_type = jbox.ui_linear{
                    min = -64,
                    max = 64,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            curve_2 = jbox.number{
                property_tag = 241,
                default = 0.5,
                ui_name = jbox.ui_text("Stage 2 Curve"),
                ui_type = jbox.ui_linear{
                    min = -64,
                    max = 64,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            curve_3 = jbox.number{
                property_tag = 242,
                default = 0.5,
                ui_name = jbox.ui_text("Stage 3 Curve"),
                ui_type = jbox.ui_linear{
                    min = -64,
                    max = 64,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            curve_4 = jbox.number{
                property_tag = 243,
                default = 0.5,
                ui_name = jbox.ui_text("Stage 4 Curve"),
                ui_type = jbox.ui_linear{
                    min = -64,
                    max = 64,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            curve_5 = jbox.number{
                property_tag = 244,
                default = 0.5,
                ui_name = jbox.ui_text("Stage 5 Curve"),
                ui_type = jbox.ui_linear{
                    min = -64,
                    max = 64,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            curve_6 = jbox.number{
                property_tag = 245,
                default = 0.5,
                ui_name = jbox.ui_text("Stage 6 Curve"),
                ui_type = jbox.ui_linear{
                    min = -64,
                    max = 64,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            curve_7 = jbox.number{
                property_tag = 246,
                default = 0.5,
                ui_name = jbox.ui_text("Stage 7 Curve"),
                ui_type = jbox.ui_linear{
                    min = -64,
                    max = 64,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            curve_8 = jbox.number{
                property_tag = 247,
                default = 0.5,
                ui_name = jbox.ui_text("Stage 8 Curve"),
                ui_type = jbox.ui_linear{
                    min = -64,
                    max = 64,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            loop_1 = jbox.boolean{
                property_tag = 248,
                default = false,
                ui_name = jbox.ui_text("Stage 1 Loop"),
                ui_type = jbox.ui_selector{jbox.ui_text("Off"), jbox.ui_text("On")},
            },
            loop_2 = jbox.boolean{
                property_tag = 249,
                default = false,
                ui_name = jbox.ui_text("Stage 2 Loop"),
                ui_type = jbox.ui_selector{jbox.ui_text("Off"), jbox.ui_text("On")},
            },
            loop_3 = jbox.boolean{
                property_tag = 250,
                default = false,
                ui_name = jbox.ui_text("Stage 3 Loop"),
                ui_type = jbox.ui_selector{jbox.ui_text("Off"), jbox.ui_text("On")},
            },
            loop_4 = jbox.boolean{
                property_tag = 251,
                default = false,
                ui_name = jbox.ui_text("Stage 4 Loop"),
                ui_type = jbox.ui_selector{jbox.ui_text("Off"), jbox.ui_text("On")},
            },
            loop_5 = jbox.boolean{
                property_tag = 252,
                default = false,
                ui_name = jbox.ui_text("Stage 5 Loop"),
                ui_type = jbox.ui_selector{jbox.ui_text("Off"), jbox.ui_text("On")},
            },
            loop_6 = jbox.boolean{
                property_tag = 253,
                default = false,
                ui_name = jbox.ui_text("Stage 6 Loop"),
                ui_type = jbox.ui_selector{jbox.ui_text("Off"), jbox.ui_text("On")},
            },
            loop_7 = jbox.boolean{
                property_tag = 254,
                default = false,
                ui_name = jbox.ui_text("Stage 7 Loop"),
                ui_type = jbox.ui_selector{jbox.ui_text("Off"), jbox.ui_text("On")},
            },
            loop_8 = jbox.boolean{
                property_tag = 255,
                default = false,
                ui_name = jbox.ui_text("Stage 8 Loop"),
                ui_type = jbox.ui_selector{jbox.ui_text("Off"), jbox.ui_text("On")},
            },
            drift_amount = jbox.number{
                property_tag = 256,
                default = 0.503937007874016,
                ui_name = jbox.ui_text("HF Drift Amount"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 127,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            glide_amount = jbox.number{
                property_tag = 257,
                default = 0,
                ui_name = jbox.ui_text("HF Glide Amount"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 127,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            polarity = jbox.number{
                property_tag = 258,
                default = 0,
                steps = 2,
                ui_name = jbox.ui_text("CV Output Polarity"),
                ui_type = jbox.ui_selector{
                    jbox.ui_text("Unipolar"),
                    jbox.ui_text("Bipolar"),
                },
            },
            bend_semitones = jbox.number{
                property_tag = 259,
                default = 12,
                ui_name = jbox.ui_text("Bend Semitones"),
                steps = 37,
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 36,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
            audio_out_1_tuning = jbox.number{
                property_tag = 260,
                default = 0.5,
                ui_name = jbox.ui_text("Audio Out 1 Tuning"),
                ui_type = jbox.ui_linear{
                    min = -0.5,
                    max = 0.5,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
            },
            audio_out_2_tuning = jbox.number{
                property_tag = 261,
                default = 0.5,
                ui_name = jbox.ui_text("Audio Out 2 Tuning"),
                ui_type = jbox.ui_linear{
                    min = -0.5,
                    max = 0.5,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
            },
            audio_out_3_tuning = jbox.number{
                property_tag = 262,
                default = 0.5,
                ui_name = jbox.ui_text("Audio Out 3 Tuning"),
                ui_type = jbox.ui_linear{
                    min = -0.5,
                    max = 0.5,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
            },
            audio_out_4_tuning = jbox.number{
                property_tag = 263,
                default = 0.5,
                ui_name = jbox.ui_text("Audio Out 4 Tuning"),
                ui_type = jbox.ui_linear{
                    min = -0.5,
                    max = 0.5,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
            },
            audio_out_5_tuning = jbox.number{
                property_tag = 264,
                default = 0.5,
                ui_name = jbox.ui_text("Audio Out 5 Tuning"),
                ui_type = jbox.ui_linear{
                    min = -0.5,
                    max = 0.5,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
            },
            audio_out_6_tuning = jbox.number{
                property_tag = 265,
                default = 0.5,
                ui_name = jbox.ui_text("Audio Out 6 Tuning"),
                ui_type = jbox.ui_linear{
                    min = -0.5,
                    max = 0.5,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
            },
            audio_out_7_tuning = jbox.number{
                property_tag = 266,
                default = 0.5,
                ui_name = jbox.ui_text("Audio Out 7 Tuning"),
                ui_type = jbox.ui_linear{
                    min = -0.5,
                    max = 0.5,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
            },
            audio_out_8_tuning = jbox.number{
                property_tag = 267,
                default = 0.5,
                ui_name = jbox.ui_text("Audio Out 8 Tuning"),
                ui_type = jbox.ui_linear{
                    min = -0.5,
                    max = 0.5,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=2},
                    },
                },
            },
            audio_in_fm_trim = jbox.number{
                property_tag = 268,
                default = 1,
                ui_name = jbox.ui_text("FM Trim"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 127,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
        },
    },
    rtc_owner = {
        properties = {
            instance = jbox.native_object{
                property_tag = 269,
                default = {"Instance", {}}
            },
        }
    },
    rt_owner = {
        properties = {
            seconds = jbox.number{
                property_tag = 270,
                default = 0,
                ui_name = jbox.ui_text("Seconds"),
                ui_type = jbox.ui_linear{
                    min = 0,
                    max = 1,
                    units = {
                        {min_value=0, unit = {template=jbox.ui_text("^0"), base=1, default=true}, decimals=0},
                    },
                },
            },
        }
    }
}

midi_implementation_chart = {
    midi_cc_chart = {
        [4]  = "/custom_properties/trigger_mode",
        [5]  = "/custom_properties/mode",
        [7]  = "/custom_properties/coarse_trim",
        [8]  = "/custom_properties/coarse_trim_synced",
        [10]  = "/custom_properties/coarse_trim_fit",
        [12]  = "/custom_properties/coarse_semitones",
        [13]  = "/custom_properties/fine_trim",
        [14]  = "/custom_properties/fine_seimtones",
        [15]  = "/custom_properties/note_amount",
        [16]  = "/custom_properties/note_semitones",
        [17]  = "/custom_properties/attack_mode",
        [18]  = "/custom_properties/smoothing",
        [19]  = "/custom_properties/velocity_amount",
        [20]  = "/custom_properties/amp_trim",
        [21]  = "/custom_properties/sustain",
        [22]  = "/custom_properties/level_1",
        [23]  = "/custom_properties/level_2",
        [24]  = "/custom_properties/level_3",
        [25]  = "/custom_properties/level_4",
        [26]  = "/custom_properties/level_5",
        [27]  = "/custom_properties/level_6",
        [28]  = "/custom_properties/level_7",
        [29]  = "/custom_properties/level_8",
        [30]  = "/custom_properties/time_1",
        [31]  = "/custom_properties/time_1_synced",
        [33]  = "/custom_properties/time_2",
        [34]  = "/custom_properties/time_2_synced",
        [35]  = "/custom_properties/time_3",
        [36]  = "/custom_properties/time_3_synced",
        [37]  = "/custom_properties/time_4",
        [39]  = "/custom_properties/time_4_synced",
        [40]  = "/custom_properties/time_5",
        [41]  = "/custom_properties/time_5_synced",
        [42]  = "/custom_properties/time_6",
        [43]  = "/custom_properties/time_6_synced",
        [44]  = "/custom_properties/time_7",
        [45]  = "/custom_properties/time_7_synced",
        [46]  = "/custom_properties/time_8",
        [47]  = "/custom_properties/time_8_synced",
        [48]  = "/custom_properties/curve_1",
        [49]  = "/custom_properties/curve_2",
        [50]  = "/custom_properties/curve_3",
        [51]  = "/custom_properties/curve_4",
        [52]  = "/custom_properties/curve_5",
        [53]  = "/custom_properties/curve_6",
        [54]  = "/custom_properties/curve_7",
        [55]  = "/custom_properties/curve_8",
        [56]  = "/custom_properties/loop_1",
        [57]  = "/custom_properties/loop_2",
        [58]  = "/custom_properties/loop_3",
        [59]  = "/custom_properties/loop_4",
        [60]  = "/custom_properties/loop_5",
        [61]  = "/custom_properties/loop_6",
        [62]  = "/custom_properties/loop_7",
        [63]  = "/custom_properties/loop_8",
    }
}

remote_implementation_chart = {
    ["/custom_properties/trigger_mode"] = { internal_name = "Trigger Mode", short_ui_name = jbox.ui_text("Trig"), shortest_ui_name = jbox.ui_text("Trig")},
    ["/custom_properties/mode"] = { internal_name = "Main Mode", short_ui_name = jbox.ui_text("Mode"), shortest_ui_name = jbox.ui_text("Mode")},
    ["/custom_properties/coarse_trim"] = { internal_name = "Coarse Trim", short_ui_name = jbox.ui_text("TLF"), shortest_ui_name = jbox.ui_text("TLF")},
    ["/custom_properties/coarse_trim_synced"] = { internal_name = "Coarse Multiplier", short_ui_name = jbox.ui_text("TSyn"), shortest_ui_name = jbox.ui_text("TSyn")},
    ["/custom_properties/coarse_trim_fit"] = { internal_name = "Time Fit", short_ui_name = jbox.ui_text("TFit"), shortest_ui_name = jbox.ui_text("TFit")},
    ["/custom_properties/coarse_semitones"] = { internal_name = "Coarse Semitones", short_ui_name = jbox.ui_text("Semi"), shortest_ui_name = jbox.ui_text("Semi")},
    ["/custom_properties/fine_trim"] = { internal_name = "Fine Trim", short_ui_name = jbox.ui_text("Fine"), shortest_ui_name = jbox.ui_text("Fine")},
    ["/custom_properties/fine_seimtones"] = { internal_name = "Fine Semitones", short_ui_name = jbox.ui_text("Fine Sem"), shortest_ui_name = jbox.ui_text("FSem")},
    ["/custom_properties/note_amount"] = { internal_name = "Note Amount", short_ui_name = jbox.ui_text("Note"), shortest_ui_name = jbox.ui_text("Note")},
    ["/custom_properties/note_semitones"] = { internal_name = "Note Semitones", short_ui_name = jbox.ui_text("NSem"), shortest_ui_name = jbox.ui_text("NSem")},
    ["/custom_properties/attack_mode"] = { internal_name = "Attack Mode", short_ui_name = jbox.ui_text("Attack"), shortest_ui_name = jbox.ui_text("Atck")},
    ["/custom_properties/smoothing"] = { internal_name = "Smoothing", short_ui_name = jbox.ui_text("Smooth"), shortest_ui_name = jbox.ui_text("Smth")},
    ["/custom_properties/velocity_amount"] = { internal_name = "Velocity Amount", short_ui_name = jbox.ui_text("Vel Amt"), shortest_ui_name = jbox.ui_text("Vel")},
    ["/custom_properties/amp_trim"] = { internal_name = "Amp Level", short_ui_name = jbox.ui_text("Amp"), shortest_ui_name = jbox.ui_text("Amp")},
    ["/custom_properties/sustain"] = { internal_name = "Sustain Stage", short_ui_name = jbox.ui_text("Sustain"), shortest_ui_name = jbox.ui_text("Sust")},
    ["/custom_properties/level_1"] = { internal_name = "Stage 1 Level", short_ui_name = jbox.ui_text("Level 1"), shortest_ui_name = jbox.ui_text("Lev1")},
    ["/custom_properties/level_2"] = { internal_name = "Stage 2 Level", short_ui_name = jbox.ui_text("Level 2"), shortest_ui_name = jbox.ui_text("Lev2")},
    ["/custom_properties/level_3"] = { internal_name = "Stage 3 Level", short_ui_name = jbox.ui_text("Level 3"), shortest_ui_name = jbox.ui_text("Lev3")},
    ["/custom_properties/level_4"] = { internal_name = "Stage 4 Level", short_ui_name = jbox.ui_text("Level 4"), shortest_ui_name = jbox.ui_text("Lev4")},
    ["/custom_properties/level_5"] = { internal_name = "Stage 5 Level", short_ui_name = jbox.ui_text("Level 5"), shortest_ui_name = jbox.ui_text("Lev5")},
    ["/custom_properties/level_6"] = { internal_name = "Stage 6 Level", short_ui_name = jbox.ui_text("Level 6"), shortest_ui_name = jbox.ui_text("Lev6")},
    ["/custom_properties/level_7"] = { internal_name = "Stage 7 Level", short_ui_name = jbox.ui_text("Level 7"), shortest_ui_name = jbox.ui_text("Lev7")},
    ["/custom_properties/level_8"] = { internal_name = "Stage 8 Level", short_ui_name = jbox.ui_text("Level 8"), shortest_ui_name = jbox.ui_text("Lev8")},
    ["/custom_properties/time_1"] = { internal_name = "Stage 1 Time", short_ui_name = jbox.ui_text("Time 1"), shortest_ui_name = jbox.ui_text("Tim1")},
    ["/custom_properties/time_1_synced"] = { internal_name = "Stage 1 Time Synced", short_ui_name = jbox.ui_text("T1Synced"), shortest_ui_name = jbox.ui_text("T1Sy")},
    ["/custom_properties/time_2"] = { internal_name = "Stage 2 Time", short_ui_name = jbox.ui_text("Time 2"), shortest_ui_name = jbox.ui_text("Tim2")},
    ["/custom_properties/time_2_synced"] = { internal_name = "Stage 2 Time Synced", short_ui_name = jbox.ui_text("T2Synced"), shortest_ui_name = jbox.ui_text("T2Sy")},
    ["/custom_properties/time_3"] = { internal_name = "Stage 3 Time", short_ui_name = jbox.ui_text("Time 3"), shortest_ui_name = jbox.ui_text("Tim3")},
    ["/custom_properties/time_3_synced"] = { internal_name = "Stage 3 Time Synced", short_ui_name = jbox.ui_text("T3Synced"), shortest_ui_name = jbox.ui_text("T3Sy")},
    ["/custom_properties/time_4"] = { internal_name = "Stage 4 Time", short_ui_name = jbox.ui_text("Time 4"), shortest_ui_name = jbox.ui_text("Tim4")},
    ["/custom_properties/time_4_synced"] = { internal_name = "Stage 4 Time Synced", short_ui_name = jbox.ui_text("T4Synced"), shortest_ui_name = jbox.ui_text("T4Sy")},
    ["/custom_properties/time_5"] = { internal_name = "Stage 5 Time", short_ui_name = jbox.ui_text("Time 5"), shortest_ui_name = jbox.ui_text("Tim5")},
    ["/custom_properties/time_5_synced"] = { internal_name = "Stage 5 Time Synced", short_ui_name = jbox.ui_text("T5Synced"), shortest_ui_name = jbox.ui_text("T5Sy")},
    ["/custom_properties/time_6"] = { internal_name = "Stage 6 Time", short_ui_name = jbox.ui_text("Time 6"), shortest_ui_name = jbox.ui_text("Tim6")},
    ["/custom_properties/time_6_synced"] = { internal_name = "Stage 6 Time Synced", short_ui_name = jbox.ui_text("T6Synced"), shortest_ui_name = jbox.ui_text("T6Sy")},
    ["/custom_properties/time_7"] = { internal_name = "Stage 7 Time", short_ui_name = jbox.ui_text("Time 7"), shortest_ui_name = jbox.ui_text("Tim7")},
    ["/custom_properties/time_7_synced"] = { internal_name = "Stage 7 Time Synced", short_ui_name = jbox.ui_text("T7Synced"), shortest_ui_name = jbox.ui_text("T7Sy")},
    ["/custom_properties/time_8"] = { internal_name = "Stage 8 Time", short_ui_name = jbox.ui_text("Time 8"), shortest_ui_name = jbox.ui_text("Tim8")},
    ["/custom_properties/time_8_synced"] = { internal_name = "Stage 8 Time Synced", short_ui_name = jbox.ui_text("T8Synced"), shortest_ui_name = jbox.ui_text("T8Sy")},
    ["/custom_properties/curve_1"] = { internal_name = "Stage 1 Curve", short_ui_name = jbox.ui_text("Curve 1"), shortest_ui_name = jbox.ui_text("Crv1")},
    ["/custom_properties/curve_2"] = { internal_name = "Stage 2 Curve", short_ui_name = jbox.ui_text("Curve 2"), shortest_ui_name = jbox.ui_text("Crv2")},
    ["/custom_properties/curve_3"] = { internal_name = "Stage 3 Curve", short_ui_name = jbox.ui_text("Curve 3"), shortest_ui_name = jbox.ui_text("Crv3")},
    ["/custom_properties/curve_4"] = { internal_name = "Stage 4 Curve", short_ui_name = jbox.ui_text("Curve 4"), shortest_ui_name = jbox.ui_text("Crv4")},
    ["/custom_properties/curve_5"] = { internal_name = "Stage 5 Curve", short_ui_name = jbox.ui_text("Curve 5"), shortest_ui_name = jbox.ui_text("Crv5")},
    ["/custom_properties/curve_6"] = { internal_name = "Stage 6 Curve", short_ui_name = jbox.ui_text("Curve 6"), shortest_ui_name = jbox.ui_text("Crv6")},
    ["/custom_properties/curve_7"] = { internal_name = "Stage 7 Curve", short_ui_name = jbox.ui_text("Curve 7"), shortest_ui_name = jbox.ui_text("Crv7")},
    ["/custom_properties/curve_8"] = { internal_name = "Stage 8 Curve", short_ui_name = jbox.ui_text("Curve 8"), shortest_ui_name = jbox.ui_text("Crv8")},
    ["/custom_properties/loop_1"] = { internal_name = "Stage 1 Loop", short_ui_name = jbox.ui_text("Loop 1"), shortest_ui_name = jbox.ui_text("Lp1")},
    ["/custom_properties/loop_2"] = { internal_name = "Stage 2 Loop", short_ui_name = jbox.ui_text("Loop 2"), shortest_ui_name = jbox.ui_text("Lp2")},
    ["/custom_properties/loop_3"] = { internal_name = "Stage 3 Loop", short_ui_name = jbox.ui_text("Loop 3"), shortest_ui_name = jbox.ui_text("Lp3")},
    ["/custom_properties/loop_4"] = { internal_name = "Stage 4 Loop", short_ui_name = jbox.ui_text("Loop 4"), shortest_ui_name = jbox.ui_text("Lp4")},
    ["/custom_properties/loop_5"] = { internal_name = "Stage 5 Loop", short_ui_name = jbox.ui_text("Loop 5"), shortest_ui_name = jbox.ui_text("Lp5")},
    ["/custom_properties/loop_6"] = { internal_name = "Stage 6 Loop", short_ui_name = jbox.ui_text("Loop 6"), shortest_ui_name = jbox.ui_text("Lp6")},
    ["/custom_properties/loop_7"] = { internal_name = "Stage 7 Loop", short_ui_name = jbox.ui_text("Loop 7"), shortest_ui_name = jbox.ui_text("Lp7")},
    ["/custom_properties/loop_8"] = { internal_name = "Stage 8 Loop", short_ui_name = jbox.ui_text("Loop 8"), shortest_ui_name = jbox.ui_text("Lp8")},
}

ui_groups = {
    {
        ui_name = jbox.ui_text("Main Controls"),
        properties = {
            "/custom_properties/trigger_mode",
            "/custom_properties/mode",
            "/custom_properties/coarse_trim",
            "/custom_properties/coarse_trim_synced",
            "/custom_properties/coarse_trim_fit",
            "/custom_properties/coarse_semitones",
            "/custom_properties/fine_trim",
            "/custom_properties/fine_seimtones",
            "/custom_properties/note_amount",
            "/custom_properties/note_semitones",
            "/custom_properties/attack_mode",
            "/custom_properties/smoothing",
            "/custom_properties/velocity_amount",
            "/custom_properties/amp_trim",
            "/custom_properties/sustain",
        }
    },
    {
        ui_name = jbox.ui_text("Stage Levels"),
        properties = {
            "/custom_properties/level_1",
            "/custom_properties/level_2",
            "/custom_properties/level_3",
            "/custom_properties/level_4",
            "/custom_properties/level_5",
            "/custom_properties/level_6",
            "/custom_properties/level_7",
            "/custom_properties/level_8",
        }
    },
    {
        ui_name = jbox.ui_text("Stage Times"),
        properties = {
            "/custom_properties/time_1",
            "/custom_properties/time_1_synced",
            "/custom_properties/time_2",
            "/custom_properties/time_2_synced",
            "/custom_properties/time_3",
            "/custom_properties/time_3_synced",
            "/custom_properties/time_4",
            "/custom_properties/time_4_synced",
            "/custom_properties/time_5",
            "/custom_properties/time_5_synced",
            "/custom_properties/time_6",
            "/custom_properties/time_6_synced",
            "/custom_properties/time_7",
            "/custom_properties/time_7_synced",
            "/custom_properties/time_8",
            "/custom_properties/time_8_synced",
        }
    },
    {
        ui_name = jbox.ui_text("Stage Curves"),
        properties = {
            "/custom_properties/curve_1",
            "/custom_properties/curve_2",
            "/custom_properties/curve_3",
            "/custom_properties/curve_4",
            "/custom_properties/curve_5",
            "/custom_properties/curve_6",
            "/custom_properties/curve_7",
            "/custom_properties/curve_8",
        }
    },
    {
        ui_name = jbox.ui_text("Stage Loops"),
        properties = {
            "/custom_properties/loop_1",
            "/custom_properties/loop_2",
            "/custom_properties/loop_3",
            "/custom_properties/loop_4",
            "/custom_properties/loop_5",
            "/custom_properties/loop_6",
            "/custom_properties/loop_7",
            "/custom_properties/loop_8",
        }
    },
}

audio_inputs = {
    audio_in_fm = jbox.audio_input{
        ui_name = jbox.ui_text("Audio Input FM")
    },
}

audio_outputs = {
    audio_out_1 = jbox.audio_output{
        ui_name = jbox.ui_text("Audio Output 1")
    },
    audio_out_2 = jbox.audio_output{
        ui_name = jbox.ui_text("Audio Output 2")
    },
    audio_out_3 = jbox.audio_output{
        ui_name = jbox.ui_text("Audio Output 3")
    },
    audio_out_4 = jbox.audio_output{
        ui_name = jbox.ui_text("Audio Output 4")
    },
    audio_out_5 = jbox.audio_output{
        ui_name = jbox.ui_text("Audio Output 5")
    },
    audio_out_6 = jbox.audio_output{
        ui_name = jbox.ui_text("Audio Output 6")
    },
    audio_out_7 = jbox.audio_output{
        ui_name = jbox.ui_text("Audio Output 7")
    },
    audio_out_8 = jbox.audio_output{
        ui_name = jbox.ui_text("Audio Output 8")
    },
    audio_out_mono = jbox.audio_output{
        ui_name = jbox.ui_text("Audio Output Mono")
    },
}

cv_inputs = {
    cv_in_coarse = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Coarse")
    },
    cv_in_bend = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Bend")
    },
    cv_in_fine = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Fine")
    },
    cv_in_amp = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Amp")
    },
    cv_in_gate = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Gate")
    },
    cv_in_note = jbox.cv_input{
        ui_name = jbox.ui_text("CV Input Note")
    },
}

cv_outputs = {
    cv_out_1 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output 1")
    },
    cv_out_2 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output 2")
    },
    cv_out_3 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output 3")
    },
    cv_out_4 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output 4")
    },
    cv_out_5 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output 5")
    },
    cv_out_6 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output 6")
    },
    cv_out_7 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output 7")
    },
    cv_out_8 = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output 8")
    },
    cv_out_mono = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Mono")
    },
    cv_out_gate_thru = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Gate Thru")
    },
    cv_out_note_thru = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Note Thru")
    },
    cv_out_gate_out = jbox.cv_output{
        ui_name = jbox.ui_text("CV Output Gate Out")
    },
}

jbox.add_stereo_audio_routing_pair{
    left = "/audio_outputs/audio_out_1",
    right = "/audio_outputs/audio_out_2",
}

jbox.add_stereo_audio_routing_pair{
    left = "/audio_outputs/audio_out_3",
    right = "/audio_outputs/audio_out_4",
}

jbox.add_stereo_audio_routing_pair{
    left = "/audio_outputs/audio_out_5",
    right = "/audio_outputs/audio_out_6",
}

jbox.add_stereo_audio_routing_pair{
    left = "/audio_outputs/audio_out_7",
    right = "/audio_outputs/audio_out_8",
}

jbox.add_mono_instrument_routing_hint{
    mono_output = "/audio_outputs/audio_out_mono",
}

jbox.add_stereo_audio_routing_target{
    signal_type = "normal",
    left = "/audio_outputs/audio_out_1",
    right = "/audio_outputs/audio_out_2",
    auto_route_enable = true,
}

jbox.add_stereo_audio_routing_target{
    signal_type = "normal",
    left = "/audio_outputs/audio_out_3",
    right = "/audio_outputs/audio_out_4",
    auto_route_enable = true,
}

jbox.add_stereo_audio_routing_target{
    signal_type = "normal",
    left = "/audio_outputs/audio_out_5",
    right = "/audio_outputs/audio_out_6",
    auto_route_enable = true,
}

jbox.add_stereo_audio_routing_target{
    signal_type = "normal",
    left = "/audio_outputs/audio_out_7",
    right = "/audio_outputs/audio_out_8",
    auto_route_enable = true,
}

jbox.add_cv_routing_target{
    signal_type = "gate",
    path = "/cv_inputs/cv_in_gate",
    auto_route_enable = true
}
jbox.add_cv_routing_target{
    signal_type = "pitch",
    path = "/cv_inputs/cv_in_note",
    auto_route_enable = true
}
jbox.add_cv_routing_target{
    signal_type = "gate",
    path = "/cv_outputs/cv_out_gate_thru",
    auto_route_enable = true
}
jbox.add_cv_routing_target{
    signal_type = "pitch",
    path = "/cv_outputs/cv_out_note_thru",
    auto_route_enable = true
}
jbox.add_cv_routing_target{
    signal_type = "gate",
    path = "/cv_outputs/cv_out_gate_out",
    auto_route_enable = true
}

