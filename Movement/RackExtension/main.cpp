// Movement Main
// Copyright 2013 Blamsoft, Inc.
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "Jukebox.h"
#include "debug.h"
#include "properties.h"
#include "outputs.h"
#include "dsp.h"

enum tagIndex {
    // custom_properties
    instance,
    pitch_bend,
    seconds,
    trigger_mode,
    mode,
    coarse_trim,
    coarse_trim_synced,
    coarse_trim_fit,
    coarse_semitones,
    fine_trim,
    fine_seimtones,
    note_amount,
    note_semitones,
    attack_mode,
    smoothing,
    velocity_amount,
    amp_trim,
    sustain,
    level_1,
    level_2,
    level_3,
    level_4,
    level_5,
    level_6,
    level_7,
    level_8,
    time_1,
    time_1_synced,
    time_2,
    time_2_synced,
    time_3,
    time_3_synced,
    time_4,
    time_4_synced,
    time_5,
    time_5_synced,
    time_6,
    time_6_synced,
    time_7,
    time_7_synced,
    time_8,
    time_8_synced,
    curve_1,
    curve_2,
    curve_3,
    curve_4,
    curve_5,
    curve_6,
    curve_7,
    curve_8,
    loop_1,
    loop_2,
    loop_3,
    loop_4,
    loop_5,
    loop_6,
    loop_7,
    loop_8,
    drift_amount,
    glide_amount,
    polarity,
    bend_semitones,
    audio_out_1_tuning,
    audio_out_2_tuning,
    audio_out_3_tuning,
    audio_out_4_tuning,
    audio_out_5_tuning,
    audio_out_6_tuning,
    audio_out_7_tuning,
    audio_out_8_tuning,
    audio_in_fm_trim,
    sizeofTags,
};

static void CreateTagTable(int *tags) {
    // Custom Properties
    TJBox_ObjectRef customPropertiesRef = JBox_GetMotherboardObjectRef("/custom_properties");
    // Instance
    TJBox_PropertyRef propertyRef = JBox_MakePropertyRef(customPropertiesRef, "instance");
    TJBox_Tag propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[instance] = (int)propertyTag;
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "pitch_bend");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[pitch_bend] = (int)propertyTag;
    // Seconds
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "seconds");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[seconds] = (int)propertyTag;
    // Trigger Mode
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "trigger_mode");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[trigger_mode] = (int)propertyTag;
    // Main Mode
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "mode");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[mode] = (int)propertyTag;
    // Coarse Trim
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "coarse_trim");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[coarse_trim] = (int)propertyTag;
    // Coarse Multiplier
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "coarse_trim_synced");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[coarse_trim_synced] = (int)propertyTag;
    // Time Fit
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "coarse_trim_fit");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[coarse_trim_fit] = (int)propertyTag;
    // Coarse Semitones
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "coarse_semitones");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[coarse_semitones] = (int)propertyTag;
    // Fine Trim
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fine_trim");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fine_trim] = (int)propertyTag;
    // Fine Semitones
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "fine_seimtones");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[fine_seimtones] = (int)propertyTag;
    // Note Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "note_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[note_amount] = (int)propertyTag;
    // Note Semitones
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "note_semitones");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[note_semitones] = (int)propertyTag;
    // Attack Mode
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "attack_mode");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[attack_mode] = (int)propertyTag;
    // Smoothing
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "smoothing");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[smoothing] = (int)propertyTag;
    // Velocity Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "velocity_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[velocity_amount] = (int)propertyTag;
    // Amp Level
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "amp_trim");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[amp_trim] = (int)propertyTag;
    // Sustain Stage
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "sustain");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[sustain] = (int)propertyTag;
    // Stage 1 Level
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "level_1");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[level_1] = (int)propertyTag;
    // Stage 2 Level
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "level_2");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[level_2] = (int)propertyTag;
    // Stage 3 Level
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "level_3");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[level_3] = (int)propertyTag;
    // Stage 4 Level
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "level_4");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[level_4] = (int)propertyTag;
    // Stage 5 Level
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "level_5");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[level_5] = (int)propertyTag;
    // Stage 6 Level
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "level_6");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[level_6] = (int)propertyTag;
    // Stage 7 Level
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "level_7");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[level_7] = (int)propertyTag;
    // Stage 8 Level
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "level_8");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[level_8] = (int)propertyTag;
    // Stage 1 Time
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "time_1");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[time_1] = (int)propertyTag;
    // Stage 1 Time Synced
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "time_1_synced");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[time_1_synced] = (int)propertyTag;
    // Stage 2 Time
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "time_2");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[time_2] = (int)propertyTag;
    // Stage 2 Time Synced
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "time_2_synced");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[time_2_synced] = (int)propertyTag;
    // Stage 3 Time
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "time_3");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[time_3] = (int)propertyTag;
    // Stage 3 Time Synced
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "time_3_synced");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[time_3_synced] = (int)propertyTag;
    // Stage 4 Time
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "time_4");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[time_4] = (int)propertyTag;
    // Stage 4 Time Synced
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "time_4_synced");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[time_4_synced] = (int)propertyTag;
    // Stage 5 Time
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "time_5");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[time_5] = (int)propertyTag;
    // Stage 5 Time Synced
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "time_5_synced");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[time_5_synced] = (int)propertyTag;
    // Stage 6 Time
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "time_6");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[time_6] = (int)propertyTag;
    // Stage 6 Time Synced
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "time_6_synced");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[time_6_synced] = (int)propertyTag;
    // Stage 7 Time
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "time_7");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[time_7] = (int)propertyTag;
    // Stage 7 Time Synced
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "time_7_synced");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[time_7_synced] = (int)propertyTag;
    // Stage 8 Time
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "time_8");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[time_8] = (int)propertyTag;
    // Stage 8 Time Synced
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "time_8_synced");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[time_8_synced] = (int)propertyTag;
    // Stage 1 Curve
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "curve_1");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[curve_1] = (int)propertyTag;
    // Stage 2 Curve
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "curve_2");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[curve_2] = (int)propertyTag;
    // Stage 3 Curve
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "curve_3");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[curve_3] = (int)propertyTag;
    // Stage 4 Curve
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "curve_4");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[curve_4] = (int)propertyTag;
    // Stage 5 Curve
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "curve_5");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[curve_5] = (int)propertyTag;
    // Stage 6 Curve
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "curve_6");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[curve_6] = (int)propertyTag;
    // Stage 7 Curve
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "curve_7");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[curve_7] = (int)propertyTag;
    // Stage 8 Curve
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "curve_8");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[curve_8] = (int)propertyTag;
    // Stage 1 Loop
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "loop_1");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[loop_1] = (int)propertyTag;
    // Stage 2 Loop
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "loop_2");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[loop_2] = (int)propertyTag;
    // Stage 3 Loop
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "loop_3");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[loop_3] = (int)propertyTag;
    // Stage 4 Loop
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "loop_4");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[loop_4] = (int)propertyTag;
    // Stage 5 Loop
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "loop_5");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[loop_5] = (int)propertyTag;
    // Stage 6 Loop
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "loop_6");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[loop_6] = (int)propertyTag;
    // Stage 7 Loop
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "loop_7");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[loop_7] = (int)propertyTag;
    // Stage 8 Loop
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "loop_8");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[loop_8] = (int)propertyTag;
    // HF Drift Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "drift_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[drift_amount] = (int)propertyTag;
    // HF Glide Amount
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "glide_amount");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[glide_amount] = (int)propertyTag;
    // CV Output Polarity
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "polarity");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[polarity] = (int)propertyTag;
    // Bend Semitones
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "bend_semitones");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[bend_semitones] = (int)propertyTag;
    // Audio Out 1 Tuning
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "audio_out_1_tuning");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[audio_out_1_tuning] = (int)propertyTag;
    // Audio Out 2 Tuning
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "audio_out_2_tuning");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[audio_out_2_tuning] = (int)propertyTag;
    // Audio Out 3 Tuning
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "audio_out_3_tuning");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[audio_out_3_tuning] = (int)propertyTag;
    // Audio Out 4 Tuning
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "audio_out_4_tuning");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[audio_out_4_tuning] = (int)propertyTag;
    // Audio Out 5 Tuning
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "audio_out_5_tuning");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[audio_out_5_tuning] = (int)propertyTag;
    // Audio Out 6 Tuning
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "audio_out_6_tuning");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[audio_out_6_tuning] = (int)propertyTag;
    // Audio Out 7 Tuning
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "audio_out_7_tuning");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[audio_out_7_tuning] = (int)propertyTag;
    // Audio Out 8 Tuning
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "audio_out_8_tuning");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[audio_out_8_tuning] = (int)propertyTag;
    // FM Trim
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "audio_in_fm_trim");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[audio_in_fm_trim] = (int)propertyTag;
}

typedef struct buffers {
    // buffers
    TJBox_AudioSample *audio_in_fm_samples;
    TJBox_AudioSample *audio_in_fm_samples_prev;
    TJBox_AudioSample *audio_out_1_samples;
    TJBox_AudioSample *audio_out_1_samples_prev;
    TJBox_AudioSample *audio_out_2_samples;
    TJBox_AudioSample *audio_out_2_samples_prev;
    TJBox_AudioSample *audio_out_3_samples;
    TJBox_AudioSample *audio_out_3_samples_prev;
    TJBox_AudioSample *audio_out_4_samples;
    TJBox_AudioSample *audio_out_4_samples_prev;
    TJBox_AudioSample *audio_out_5_samples;
    TJBox_AudioSample *audio_out_5_samples_prev;
    TJBox_AudioSample *audio_out_6_samples;
    TJBox_AudioSample *audio_out_6_samples_prev;
    TJBox_AudioSample *audio_out_7_samples;
    TJBox_AudioSample *audio_out_7_samples_prev;
    TJBox_AudioSample *audio_out_8_samples;
    TJBox_AudioSample *audio_out_8_samples_prev;
    TJBox_AudioSample *audio_out_mono_samples;
    TJBox_AudioSample *audio_out_mono_samples_prev;
    TJBox_Value audio_in_fm_buffer;
    TJBox_Value audio_out_1_buffer;
    TJBox_Value audio_out_2_buffer;
    TJBox_Value audio_out_3_buffer;
    TJBox_Value audio_out_4_buffer;
    TJBox_Value audio_out_5_buffer;
    TJBox_Value audio_out_6_buffer;
    TJBox_Value audio_out_7_buffer;
    TJBox_Value audio_out_8_buffer;
    TJBox_Value audio_out_mono_buffer;
    int audio_in_fm_sample_count;
    int audio_out_1_sample_count;
    int audio_out_2_sample_count;
    int audio_out_3_sample_count;
    int audio_out_4_sample_count;
    int audio_out_5_sample_count;
    int audio_out_6_sample_count;
    int audio_out_7_sample_count;
    int audio_out_8_sample_count;
    int audio_out_mono_sample_count;
} buffers_t;

typedef struct instance {
    int tags[sizeofTags];
    data_t *data_cur;
    data_t *data_prev;
    outputs_t *outputs_cur;
    outputs_t *outputs_prev;
    buffers_t *buffers;
    dsp_t *dsp_cur;
    dsp_t *dsp_prev;
    bool crossfade;
    double crossfade_counter;
    double crossfade_increment;
} instance_t;

void *JBox_Export_CreateNativeObject(const char iOperation[], const TJBox_Value iParams[], TJBox_UInt32 iParamCount) {
    if (iParams) {} // unused
    SetupDebug();
    WriteDebug("CreateNativeObject: %s\n", iOperation);
    instance_t *myInstance = NULL;
    if (*iOperation == 'I' && iParamCount == 0) {
        // instance
        myInstance = new instance_t;
        CreateTagTable(myInstance->tags);
        myInstance->data_cur = new data_t();
        myInstance->data_prev = new data_t();
        myInstance->outputs_cur = new outputs_t();
        myInstance->outputs_prev = new outputs_t();
        myInstance->buffers = new buffers_t;
        #if BLAM_MALLOC
        int alignment = JBox_GetMemoryAlignment();
        #endif
        myInstance->buffers->audio_in_fm_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_fm_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_in_fm_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_in_fm_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_1_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_1_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_1_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_1_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_2_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_2_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_2_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_2_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_3_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_3_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_3_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_3_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_4_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_4_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_4_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_4_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_5_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_5_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_5_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_5_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_6_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_6_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_6_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_6_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_7_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_7_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_7_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_7_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_8_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_8_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_8_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_8_samples_prev, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_mono_samples = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_mono_samples, 0, BATCH_SIZE);
        myInstance->buffers->audio_out_mono_samples_prev = (TJBox_AudioSample *)MALLOC(sizeof(TJBox_AudioSample)*BATCH_SIZE);
        memset(myInstance->buffers->audio_out_mono_samples_prev, 0, BATCH_SIZE);
        myInstance->dsp_cur = new dsp_t(myInstance->data_cur, myInstance->outputs_cur);
        myInstance->dsp_prev = new dsp_t(myInstance->data_prev, myInstance->outputs_cur);
        myInstance->crossfade = false;
        WriteDebug("Created instance! myInstance @ %x\n", myInstance);
    }
    else {
        WriteDebug("CreateNativeObject: iOperation = %s, iParamCount = %d\n", iOperation, iParamCount);
    }
    return myInstance;
}

/*
const char *const bool_names[] = {
    "False",
    "True",
};

const char* const trigger_mode_names[] = {
    "Legato",
    "Retrigger",
    "Hold",
};

const char* const mode_names[] = {
    "Low Frequency",
    "Sync",
    "Fit",
    "High Frequency",
};

const char* const coarse_trim_synced_names[] = {
    "1/10",
    "1/9",
    "1/8",
    "1/7",
    "1/6",
    "1/5",
    "1/4",
    "1/3",
    "1/2",
    "1",
    "2",
    "3",
    "4",
    "5",
    "6",
    "7",
    "8",
    "9",
    "10",
};

const char* const coarse_trim_fit_names[] = {
    "1/128",
    "1/64",
    "1/32",
    "1/32T",
    "1/16",
    "1/16T",
    "1/8",
    "1/8T",
    "3/16",
    "1/4",
    "3/8",
    "1/2",
    "3/4",
    "4/4",
    "5/4",
    "3/2",
    "7/4",
    "8/4",
    "12/4",
    "16/4",
};

const char* const attack_mode_names[] = {
    "Adaptive",
    "Reset",
};

const char* const time_1_synced_names[] = {
    "0",
    "1/128",
    "1/64",
    "1/32",
    "1/32T",
    "1/16",
    "1/16T",
    "1/8",
    "1/8T",
    "3/16",
    "1/4",
    "3/8",
    "1/2",
    "3/4",
    "4/4",
    "5/4",
    "3/2",
    "7/4",
    "8/4",
    "12/4",
    "16/4",
};

const char* const time_2_synced_names[] = {
    "0",
    "1/128",
    "1/64",
    "1/32",
    "1/32T",
    "1/16",
    "1/16T",
    "1/8",
    "1/8T",
    "3/16",
    "1/4",
    "3/8",
    "1/2",
    "3/4",
    "4/4",
    "5/4",
    "3/2",
    "7/4",
    "8/4",
    "12/4",
    "16/4",
};

const char* const time_3_synced_names[] = {
    "0",
    "1/128",
    "1/64",
    "1/32",
    "1/32T",
    "1/16",
    "1/16T",
    "1/8",
    "1/8T",
    "3/16",
    "1/4",
    "3/8",
    "1/2",
    "3/4",
    "4/4",
    "5/4",
    "3/2",
    "7/4",
    "8/4",
    "12/4",
    "16/4",
};

const char* const time_4_synced_names[] = {
    "0",
    "1/128",
    "1/64",
    "1/32",
    "1/32T",
    "1/16",
    "1/16T",
    "1/8",
    "1/8T",
    "3/16",
    "1/4",
    "3/8",
    "1/2",
    "3/4",
    "4/4",
    "5/4",
    "3/2",
    "7/4",
    "8/4",
    "12/4",
    "16/4",
};

const char* const time_5_synced_names[] = {
    "0",
    "1/128",
    "1/64",
    "1/32",
    "1/32T",
    "1/16",
    "1/16T",
    "1/8",
    "1/8T",
    "3/16",
    "1/4",
    "3/8",
    "1/2",
    "3/4",
    "4/4",
    "5/4",
    "3/2",
    "7/4",
    "8/4",
    "12/4",
    "16/4",
};

const char* const time_6_synced_names[] = {
    "0",
    "1/128",
    "1/64",
    "1/32",
    "1/32T",
    "1/16",
    "1/16T",
    "1/8",
    "1/8T",
    "3/16",
    "1/4",
    "3/8",
    "1/2",
    "3/4",
    "4/4",
    "5/4",
    "3/2",
    "7/4",
    "8/4",
    "12/4",
    "16/4",
};

const char* const time_7_synced_names[] = {
    "0",
    "1/128",
    "1/64",
    "1/32",
    "1/32T",
    "1/16",
    "1/16T",
    "1/8",
    "1/8T",
    "3/16",
    "1/4",
    "3/8",
    "1/2",
    "3/4",
    "4/4",
    "5/4",
    "3/2",
    "7/4",
    "8/4",
    "12/4",
    "16/4",
};

const char* const time_8_synced_names[] = {
    "0",
    "1/128",
    "1/64",
    "1/32",
    "1/32T",
    "1/16",
    "1/16T",
    "1/8",
    "1/8T",
    "3/16",
    "1/4",
    "3/8",
    "1/2",
    "3/4",
    "4/4",
    "5/4",
    "3/2",
    "7/4",
    "8/4",
    "12/4",
    "16/4",
};

const char* const polarity_names[] = {
    "Unipolar",
    "Bipolar",
};
*/

void JBox_Export_RenderRealtime(void *iInstanceData, const TJBox_PropertyDiff iPropertyDiffs[], TJBox_UInt32 iDiffCount) {
    // receive the instance struct
    instance_t *myInstance = (instance_t*)iInstanceData;
    if (!myInstance) {
        WriteDebug("myInstance @ NULL\n");
        return;
    }
    data_t *curData = myInstance->data_cur;
    data_t *prevData = myInstance->data_prev;
    outputs_t *curOutputs = myInstance->outputs_cur;
    outputs_t *prevOutputs = myInstance->outputs_prev;
    buffers_t *myBuffers = myInstance->buffers;
    dsp_t *curDSP = myInstance->dsp_cur;
    dsp_t *prevDSP = myInstance->dsp_prev;
    // process incoming property changes
    if (iDiffCount > 0) {
        for (int i = 0; i < (int)iDiffCount; i++) {
            // update note states
            if (iPropertyDiffs[i].fPropertyRef.fObject == JBox_GetMotherboardObjectRef("/note_states")) {
                TJBox_Value value = iPropertyDiffs[i].fCurrentValue;
                int velocity = (int)JBox_GetNumber(value);
                curDSP->note(iPropertyDiffs[i].fAtFrameIndex, (int)iPropertyDiffs[i].fPropertyTag, velocity);
                WriteDebug("Note %d, Velocity %d\n", (int)iPropertyDiffs[i].fPropertyTag, velocity);
                continue;
            }
            // update curData
            if (myInstance->tags[instance] == (int)iPropertyDiffs[i].fPropertyTag) {
                WriteDebug("Instance! myInstance @ %x\n", myInstance);
            }
            else if (kJBox_EnvironmentMasterTune == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value master_tune = iPropertyDiffs[i].fCurrentValue;
                curData->master_tune = (int)JBox_GetNumber(master_tune);
                curData->master_tune_value = 440*(double)pow(2, curData->master_tune/1200.0);
                WriteDebug("Master Tune Value: %f\n", curData->master_tune_value);
            }
            else if (kJBox_EnvironmentSystemSampleRate == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value system_sample_rate = iPropertyDiffs[i].fCurrentValue;
                curData->system_sample_rate = (int)JBox_GetNumber(system_sample_rate);
                WriteDebug("System Sample Rate: %d\n", curData->system_sample_rate);
            }
            else if (kJBox_EnvironmentInstanceID == (int)iPropertyDiffs[i].fPropertyTag) {
                WriteDebug("Instance ID!\n");
            }
            else if (kJBox_TransportPlayPos == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value value = iPropertyDiffs[i].fCurrentValue;
                double play_pos = (double)JBox_GetNumber(value);
                curDSP->transport(play_pos);
            }
            else if (kJBox_TransportTempo == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value tempo = iPropertyDiffs[i].fCurrentValue;
                curData->tempo = (double)JBox_GetNumber(tempo);
                WriteDebug("Tempo: %f\n", curData->tempo);
            }
            else if (kJBox_TransportRequestResetAudio == (int)iPropertyDiffs[i].fPropertyTag) {
                curDSP->reset();
            }
            else if (myInstance->tags[pitch_bend] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value pitch_bend = iPropertyDiffs[i].fCurrentValue;
                curData->pitch_bend = (double)JBox_GetNumber(pitch_bend);
                WriteDebug("Pitch_bend: %f\n", curData->pitch_bend);
            }
            else if (myInstance->tags[seconds] == (int)iPropertyDiffs[i].fPropertyTag) {
                // ignore
            }
            else if (myInstance->tags[trigger_mode] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value trigger_mode = iPropertyDiffs[i].fCurrentValue;
                curData->trigger_mode = (int)JBox_GetNumber(trigger_mode);
                WriteDebug("Trigger Mode: %s\n", trigger_mode_names[curData->trigger_mode]);
            }
            else if (myInstance->tags[mode] == (int)iPropertyDiffs[i].fPropertyTag) {
                if (!myInstance->crossfade) {
                    // Swap Data
                    data_t *swapData = prevData;
                    prevData = curData;
                    curData = swapData;
                    // Swap DSP
                    dsp_t *swapDSP = prevDSP;
                    prevDSP = curDSP;
                    curDSP = swapDSP;
                    // Initialize
                    curData->copy(prevData);
                    curDSP->init(prevDSP);
                    // Start cross fade
                    myInstance->crossfade = true;
                    myInstance->crossfade_counter = 0.0;
                    myInstance->crossfade_increment = (double)100;
                }
                TJBox_Value mode = iPropertyDiffs[i].fCurrentValue;
                curData->mode = (int)JBox_GetNumber(mode);
                WriteDebug("Main Mode: %s\n", mode_names[curData->mode]);
            }
            else if (myInstance->tags[coarse_trim] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value coarse_trim = iPropertyDiffs[i].fCurrentValue;
                curData->coarse_trim = (double)JBox_GetNumber(coarse_trim);
                WriteDebug("Coarse Trim: %f\n", curData->coarse_trim);
            }
            else if (myInstance->tags[coarse_trim_synced] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value coarse_trim_synced = iPropertyDiffs[i].fCurrentValue;
                curData->coarse_trim_synced = (int)JBox_GetNumber(coarse_trim_synced);
                WriteDebug("Coarse Multiplier: %s\n", coarse_trim_synced_names[curData->coarse_trim_synced]);
            }
            else if (myInstance->tags[coarse_trim_fit] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value coarse_trim_fit = iPropertyDiffs[i].fCurrentValue;
                curData->coarse_trim_fit = (int)JBox_GetNumber(coarse_trim_fit);
                WriteDebug("Time Fit: %s\n", coarse_trim_fit_names[curData->coarse_trim_fit]);
            }
            else if (myInstance->tags[coarse_semitones] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value coarse_semitones = iPropertyDiffs[i].fCurrentValue;
                curData->coarse_semitones = (int)JBox_GetNumber(coarse_semitones);
                WriteDebug("Coarse Semitones: %d\n", curData->coarse_semitones);
            }
            else if (myInstance->tags[fine_trim] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value fine_trim = iPropertyDiffs[i].fCurrentValue;
                curData->fine_trim = (double)JBox_GetNumber(fine_trim);
                WriteDebug("Fine Trim: %f\n", curData->fine_trim);
            }
            else if (myInstance->tags[fine_seimtones] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value fine_seimtones = iPropertyDiffs[i].fCurrentValue;
                curData->fine_seimtones = (double)JBox_GetNumber(fine_seimtones);
                WriteDebug("Fine Semitones: %f\n", curData->fine_seimtones);
            }
            else if (myInstance->tags[note_amount] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value note_amount = iPropertyDiffs[i].fCurrentValue;
                curData->note_amount = (double)JBox_GetNumber(note_amount);
                WriteDebug("Note Amount: %f\n", curData->note_amount);
            }
            else if (myInstance->tags[note_semitones] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value note_semitones = iPropertyDiffs[i].fCurrentValue;
                curData->note_semitones = (double)JBox_GetNumber(note_semitones);
                WriteDebug("Note Semitones: %f\n", curData->note_semitones);
            }
            else if (myInstance->tags[attack_mode] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value attack_mode = iPropertyDiffs[i].fCurrentValue;
                curData->attack_mode = (int)JBox_GetNumber(attack_mode);
                WriteDebug("Attack Mode: %s\n", attack_mode_names[curData->attack_mode]);
            }
            else if (myInstance->tags[smoothing] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value smoothing = iPropertyDiffs[i].fCurrentValue;
                curData->smoothing = (double)JBox_GetNumber(smoothing);
                WriteDebug("Smoothing: %f\n", curData->smoothing);
            }
            else if (myInstance->tags[velocity_amount] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value velocity_amount = iPropertyDiffs[i].fCurrentValue;
                curData->velocity_amount = (double)JBox_GetNumber(velocity_amount);
                WriteDebug("Velocity Amount: %f\n", curData->velocity_amount);
            }
            else if (myInstance->tags[amp_trim] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value amp_trim = iPropertyDiffs[i].fCurrentValue;
                curData->amp_trim = (double)JBox_GetNumber(amp_trim);
                WriteDebug("Amp Level: %f\n", curData->amp_trim);
            }
            else if (myInstance->tags[sustain] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value sustain = iPropertyDiffs[i].fCurrentValue;
                curData->sustain = (int)JBox_GetNumber(sustain);
                WriteDebug("Sustain Stage: %d\n", curData->sustain);
            }
            else if (myInstance->tags[level_1] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value level_1 = iPropertyDiffs[i].fCurrentValue;
                curData->level_1 = (double)JBox_GetNumber(level_1);
                WriteDebug("Stage 1 Level: %f\n", curData->level_1);
            }
            else if (myInstance->tags[level_2] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value level_2 = iPropertyDiffs[i].fCurrentValue;
                curData->level_2 = (double)JBox_GetNumber(level_2);
                WriteDebug("Stage 2 Level: %f\n", curData->level_2);
            }
            else if (myInstance->tags[level_3] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value level_3 = iPropertyDiffs[i].fCurrentValue;
                curData->level_3 = (double)JBox_GetNumber(level_3);
                WriteDebug("Stage 3 Level: %f\n", curData->level_3);
            }
            else if (myInstance->tags[level_4] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value level_4 = iPropertyDiffs[i].fCurrentValue;
                curData->level_4 = (double)JBox_GetNumber(level_4);
                WriteDebug("Stage 4 Level: %f\n", curData->level_4);
            }
            else if (myInstance->tags[level_5] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value level_5 = iPropertyDiffs[i].fCurrentValue;
                curData->level_5 = (double)JBox_GetNumber(level_5);
                WriteDebug("Stage 5 Level: %f\n", curData->level_5);
            }
            else if (myInstance->tags[level_6] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value level_6 = iPropertyDiffs[i].fCurrentValue;
                curData->level_6 = (double)JBox_GetNumber(level_6);
                WriteDebug("Stage 6 Level: %f\n", curData->level_6);
            }
            else if (myInstance->tags[level_7] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value level_7 = iPropertyDiffs[i].fCurrentValue;
                curData->level_7 = (double)JBox_GetNumber(level_7);
                WriteDebug("Stage 7 Level: %f\n", curData->level_7);
            }
            else if (myInstance->tags[level_8] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value level_8 = iPropertyDiffs[i].fCurrentValue;
                curData->level_8 = (double)JBox_GetNumber(level_8);
                WriteDebug("Stage 8 Level: %f\n", curData->level_8);
            }
            else if (myInstance->tags[time_1] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value time_1 = iPropertyDiffs[i].fCurrentValue;
                curData->time_1 = (double)JBox_GetNumber(time_1);
                WriteDebug("Stage 1 Time: %f\n", curData->time_1);
            }
            else if (myInstance->tags[time_1_synced] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value time_1_synced = iPropertyDiffs[i].fCurrentValue;
                curData->time_1_synced = (int)JBox_GetNumber(time_1_synced);
                WriteDebug("Stage 1 Time Synced: %s\n", time_1_synced_names[curData->time_1_synced]);
            }
            else if (myInstance->tags[time_2] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value time_2 = iPropertyDiffs[i].fCurrentValue;
                curData->time_2 = (double)JBox_GetNumber(time_2);
                WriteDebug("Stage 2 Time: %f\n", curData->time_2);
            }
            else if (myInstance->tags[time_2_synced] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value time_2_synced = iPropertyDiffs[i].fCurrentValue;
                curData->time_2_synced = (int)JBox_GetNumber(time_2_synced);
                WriteDebug("Stage 2 Time Synced: %s\n", time_2_synced_names[curData->time_2_synced]);
            }
            else if (myInstance->tags[time_3] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value time_3 = iPropertyDiffs[i].fCurrentValue;
                curData->time_3 = (double)JBox_GetNumber(time_3);
                WriteDebug("Stage 3 Time: %f\n", curData->time_3);
            }
            else if (myInstance->tags[time_3_synced] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value time_3_synced = iPropertyDiffs[i].fCurrentValue;
                curData->time_3_synced = (int)JBox_GetNumber(time_3_synced);
                WriteDebug("Stage 3 Time Synced: %s\n", time_3_synced_names[curData->time_3_synced]);
            }
            else if (myInstance->tags[time_4] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value time_4 = iPropertyDiffs[i].fCurrentValue;
                curData->time_4 = (double)JBox_GetNumber(time_4);
                WriteDebug("Stage 4 Time: %f\n", curData->time_4);
            }
            else if (myInstance->tags[time_4_synced] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value time_4_synced = iPropertyDiffs[i].fCurrentValue;
                curData->time_4_synced = (int)JBox_GetNumber(time_4_synced);
                WriteDebug("Stage 4 Time Synced: %s\n", time_4_synced_names[curData->time_4_synced]);
            }
            else if (myInstance->tags[time_5] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value time_5 = iPropertyDiffs[i].fCurrentValue;
                curData->time_5 = (double)JBox_GetNumber(time_5);
                WriteDebug("Stage 5 Time: %f\n", curData->time_5);
            }
            else if (myInstance->tags[time_5_synced] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value time_5_synced = iPropertyDiffs[i].fCurrentValue;
                curData->time_5_synced = (int)JBox_GetNumber(time_5_synced);
                WriteDebug("Stage 5 Time Synced: %s\n", time_5_synced_names[curData->time_5_synced]);
            }
            else if (myInstance->tags[time_6] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value time_6 = iPropertyDiffs[i].fCurrentValue;
                curData->time_6 = (double)JBox_GetNumber(time_6);
                WriteDebug("Stage 6 Time: %f\n", curData->time_6);
            }
            else if (myInstance->tags[time_6_synced] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value time_6_synced = iPropertyDiffs[i].fCurrentValue;
                curData->time_6_synced = (int)JBox_GetNumber(time_6_synced);
                WriteDebug("Stage 6 Time Synced: %s\n", time_6_synced_names[curData->time_6_synced]);
            }
            else if (myInstance->tags[time_7] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value time_7 = iPropertyDiffs[i].fCurrentValue;
                curData->time_7 = (double)JBox_GetNumber(time_7);
                WriteDebug("Stage 7 Time: %f\n", curData->time_7);
            }
            else if (myInstance->tags[time_7_synced] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value time_7_synced = iPropertyDiffs[i].fCurrentValue;
                curData->time_7_synced = (int)JBox_GetNumber(time_7_synced);
                WriteDebug("Stage 7 Time Synced: %s\n", time_7_synced_names[curData->time_7_synced]);
            }
            else if (myInstance->tags[time_8] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value time_8 = iPropertyDiffs[i].fCurrentValue;
                curData->time_8 = (double)JBox_GetNumber(time_8);
                WriteDebug("Stage 8 Time: %f\n", curData->time_8);
            }
            else if (myInstance->tags[time_8_synced] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value time_8_synced = iPropertyDiffs[i].fCurrentValue;
                curData->time_8_synced = (int)JBox_GetNumber(time_8_synced);
                WriteDebug("Stage 8 Time Synced: %s\n", time_8_synced_names[curData->time_8_synced]);
            }
            else if (myInstance->tags[curve_1] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value curve_1 = iPropertyDiffs[i].fCurrentValue;
                curData->curve_1 = (double)JBox_GetNumber(curve_1);
                WriteDebug("Stage 1 Curve: %f\n", curData->curve_1);
            }
            else if (myInstance->tags[curve_2] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value curve_2 = iPropertyDiffs[i].fCurrentValue;
                curData->curve_2 = (double)JBox_GetNumber(curve_2);
                WriteDebug("Stage 2 Curve: %f\n", curData->curve_2);
            }
            else if (myInstance->tags[curve_3] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value curve_3 = iPropertyDiffs[i].fCurrentValue;
                curData->curve_3 = (double)JBox_GetNumber(curve_3);
                WriteDebug("Stage 3 Curve: %f\n", curData->curve_3);
            }
            else if (myInstance->tags[curve_4] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value curve_4 = iPropertyDiffs[i].fCurrentValue;
                curData->curve_4 = (double)JBox_GetNumber(curve_4);
                WriteDebug("Stage 4 Curve: %f\n", curData->curve_4);
            }
            else if (myInstance->tags[curve_5] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value curve_5 = iPropertyDiffs[i].fCurrentValue;
                curData->curve_5 = (double)JBox_GetNumber(curve_5);
                WriteDebug("Stage 5 Curve: %f\n", curData->curve_5);
            }
            else if (myInstance->tags[curve_6] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value curve_6 = iPropertyDiffs[i].fCurrentValue;
                curData->curve_6 = (double)JBox_GetNumber(curve_6);
                WriteDebug("Stage 6 Curve: %f\n", curData->curve_6);
            }
            else if (myInstance->tags[curve_7] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value curve_7 = iPropertyDiffs[i].fCurrentValue;
                curData->curve_7 = (double)JBox_GetNumber(curve_7);
                WriteDebug("Stage 7 Curve: %f\n", curData->curve_7);
            }
            else if (myInstance->tags[curve_8] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value curve_8 = iPropertyDiffs[i].fCurrentValue;
                curData->curve_8 = (double)JBox_GetNumber(curve_8);
                WriteDebug("Stage 8 Curve: %f\n", curData->curve_8);
            }
            else if (myInstance->tags[loop_1] == (int)iPropertyDiffs[i].fPropertyTag) {
                if (!myInstance->crossfade) {
                    // Swap Data
                    data_t *swapData = prevData;
                    prevData = curData;
                    curData = swapData;
                    // Swap DSP
                    dsp_t *swapDSP = prevDSP;
                    prevDSP = curDSP;
                    curDSP = swapDSP;
                    // Initialize
                    curData->copy(prevData);
                    curDSP->init(prevDSP);
                    // Start cross fade
                    myInstance->crossfade = true;
                    myInstance->crossfade_counter = 0.0;
                    myInstance->crossfade_increment = (double)100;
                }
                TJBox_Value loop_1 = iPropertyDiffs[i].fCurrentValue;
                curData->loop_1 = JBox_GetBoolean(loop_1) != 0;
                WriteDebug("Stage 1 Loop: %s\n", bool_names[curData->loop_1]);
            }
            else if (myInstance->tags[loop_2] == (int)iPropertyDiffs[i].fPropertyTag) {
                if (!myInstance->crossfade) {
                    // Swap Data
                    data_t *swapData = prevData;
                    prevData = curData;
                    curData = swapData;
                    // Swap DSP
                    dsp_t *swapDSP = prevDSP;
                    prevDSP = curDSP;
                    curDSP = swapDSP;
                    // Initialize
                    curData->copy(prevData);
                    curDSP->init(prevDSP);
                    // Start cross fade
                    myInstance->crossfade = true;
                    myInstance->crossfade_counter = 0.0;
                    myInstance->crossfade_increment = (double)100;
                }
                TJBox_Value loop_2 = iPropertyDiffs[i].fCurrentValue;
                curData->loop_2 = JBox_GetBoolean(loop_2) != 0;
                WriteDebug("Stage 2 Loop: %s\n", bool_names[curData->loop_2]);
            }
            else if (myInstance->tags[loop_3] == (int)iPropertyDiffs[i].fPropertyTag) {
                if (!myInstance->crossfade) {
                    // Swap Data
                    data_t *swapData = prevData;
                    prevData = curData;
                    curData = swapData;
                    // Swap DSP
                    dsp_t *swapDSP = prevDSP;
                    prevDSP = curDSP;
                    curDSP = swapDSP;
                    // Initialize
                    curData->copy(prevData);
                    curDSP->init(prevDSP);
                    // Start cross fade
                    myInstance->crossfade = true;
                    myInstance->crossfade_counter = 0.0;
                    myInstance->crossfade_increment = (double)100;
                }
                TJBox_Value loop_3 = iPropertyDiffs[i].fCurrentValue;
                curData->loop_3 = JBox_GetBoolean(loop_3) != 0;
                WriteDebug("Stage 3 Loop: %s\n", bool_names[curData->loop_3]);
            }
            else if (myInstance->tags[loop_4] == (int)iPropertyDiffs[i].fPropertyTag) {
                if (!myInstance->crossfade) {
                    // Swap Data
                    data_t *swapData = prevData;
                    prevData = curData;
                    curData = swapData;
                    // Swap DSP
                    dsp_t *swapDSP = prevDSP;
                    prevDSP = curDSP;
                    curDSP = swapDSP;
                    // Initialize
                    curData->copy(prevData);
                    curDSP->init(prevDSP);
                    // Start cross fade
                    myInstance->crossfade = true;
                    myInstance->crossfade_counter = 0.0;
                    myInstance->crossfade_increment = (double)100;
                }
                TJBox_Value loop_4 = iPropertyDiffs[i].fCurrentValue;
                curData->loop_4 = JBox_GetBoolean(loop_4) != 0;
                WriteDebug("Stage 4 Loop: %s\n", bool_names[curData->loop_4]);
            }
            else if (myInstance->tags[loop_5] == (int)iPropertyDiffs[i].fPropertyTag) {
                if (!myInstance->crossfade) {
                    // Swap Data
                    data_t *swapData = prevData;
                    prevData = curData;
                    curData = swapData;
                    // Swap DSP
                    dsp_t *swapDSP = prevDSP;
                    prevDSP = curDSP;
                    curDSP = swapDSP;
                    // Initialize
                    curData->copy(prevData);
                    curDSP->init(prevDSP);
                    // Start cross fade
                    myInstance->crossfade = true;
                    myInstance->crossfade_counter = 0.0;
                    myInstance->crossfade_increment = (double)100;
                }
                TJBox_Value loop_5 = iPropertyDiffs[i].fCurrentValue;
                curData->loop_5 = JBox_GetBoolean(loop_5) != 0;
                WriteDebug("Stage 5 Loop: %s\n", bool_names[curData->loop_5]);
            }
            else if (myInstance->tags[loop_6] == (int)iPropertyDiffs[i].fPropertyTag) {
                if (!myInstance->crossfade) {
                    // Swap Data
                    data_t *swapData = prevData;
                    prevData = curData;
                    curData = swapData;
                    // Swap DSP
                    dsp_t *swapDSP = prevDSP;
                    prevDSP = curDSP;
                    curDSP = swapDSP;
                    // Initialize
                    curData->copy(prevData);
                    curDSP->init(prevDSP);
                    // Start cross fade
                    myInstance->crossfade = true;
                    myInstance->crossfade_counter = 0.0;
                    myInstance->crossfade_increment = (double)100;
                }
                TJBox_Value loop_6 = iPropertyDiffs[i].fCurrentValue;
                curData->loop_6 = JBox_GetBoolean(loop_6) != 0;
                WriteDebug("Stage 6 Loop: %s\n", bool_names[curData->loop_6]);
            }
            else if (myInstance->tags[loop_7] == (int)iPropertyDiffs[i].fPropertyTag) {
                if (!myInstance->crossfade) {
                    // Swap Data
                    data_t *swapData = prevData;
                    prevData = curData;
                    curData = swapData;
                    // Swap DSP
                    dsp_t *swapDSP = prevDSP;
                    prevDSP = curDSP;
                    curDSP = swapDSP;
                    // Initialize
                    curData->copy(prevData);
                    curDSP->init(prevDSP);
                    // Start cross fade
                    myInstance->crossfade = true;
                    myInstance->crossfade_counter = 0.0;
                    myInstance->crossfade_increment = (double)100;
                }
                TJBox_Value loop_7 = iPropertyDiffs[i].fCurrentValue;
                curData->loop_7 = JBox_GetBoolean(loop_7) != 0;
                WriteDebug("Stage 7 Loop: %s\n", bool_names[curData->loop_7]);
            }
            else if (myInstance->tags[loop_8] == (int)iPropertyDiffs[i].fPropertyTag) {
                if (!myInstance->crossfade) {
                    // Swap Data
                    data_t *swapData = prevData;
                    prevData = curData;
                    curData = swapData;
                    // Swap DSP
                    dsp_t *swapDSP = prevDSP;
                    prevDSP = curDSP;
                    curDSP = swapDSP;
                    // Initialize
                    curData->copy(prevData);
                    curDSP->init(prevDSP);
                    // Start cross fade
                    myInstance->crossfade = true;
                    myInstance->crossfade_counter = 0.0;
                    myInstance->crossfade_increment = (double)100;
                }
                TJBox_Value loop_8 = iPropertyDiffs[i].fCurrentValue;
                curData->loop_8 = JBox_GetBoolean(loop_8) != 0;
                WriteDebug("Stage 8 Loop: %s\n", bool_names[curData->loop_8]);
            }
            else if (myInstance->tags[drift_amount] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value drift_amount = iPropertyDiffs[i].fCurrentValue;
                curData->drift_amount = (double)JBox_GetNumber(drift_amount);
                WriteDebug("HF Drift Amount: %f\n", curData->drift_amount);
            }
            else if (myInstance->tags[glide_amount] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value glide_amount = iPropertyDiffs[i].fCurrentValue;
                curData->glide_amount = (double)JBox_GetNumber(glide_amount);
                WriteDebug("HF Glide Amount: %f\n", curData->glide_amount);
            }
            else if (myInstance->tags[polarity] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value polarity = iPropertyDiffs[i].fCurrentValue;
                curData->polarity = (int)JBox_GetNumber(polarity);
                WriteDebug("CV Output Polarity: %s\n", polarity_names[curData->polarity]);
            }
            else if (myInstance->tags[bend_semitones] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value bend_semitones = iPropertyDiffs[i].fCurrentValue;
                curData->bend_semitones = (int)JBox_GetNumber(bend_semitones);
                WriteDebug("Bend Semitones: %d\n", curData->bend_semitones);
            }
            else if (myInstance->tags[audio_out_1_tuning] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value audio_out_1_tuning = iPropertyDiffs[i].fCurrentValue;
                curData->audio_out_1_tuning = (double)JBox_GetNumber(audio_out_1_tuning);
                WriteDebug("Audio Out 1 Tuning: %f\n", curData->audio_out_1_tuning);
            }
            else if (myInstance->tags[audio_out_2_tuning] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value audio_out_2_tuning = iPropertyDiffs[i].fCurrentValue;
                curData->audio_out_2_tuning = (double)JBox_GetNumber(audio_out_2_tuning);
                WriteDebug("Audio Out 2 Tuning: %f\n", curData->audio_out_2_tuning);
            }
            else if (myInstance->tags[audio_out_3_tuning] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value audio_out_3_tuning = iPropertyDiffs[i].fCurrentValue;
                curData->audio_out_3_tuning = (double)JBox_GetNumber(audio_out_3_tuning);
                WriteDebug("Audio Out 3 Tuning: %f\n", curData->audio_out_3_tuning);
            }
            else if (myInstance->tags[audio_out_4_tuning] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value audio_out_4_tuning = iPropertyDiffs[i].fCurrentValue;
                curData->audio_out_4_tuning = (double)JBox_GetNumber(audio_out_4_tuning);
                WriteDebug("Audio Out 4 Tuning: %f\n", curData->audio_out_4_tuning);
            }
            else if (myInstance->tags[audio_out_5_tuning] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value audio_out_5_tuning = iPropertyDiffs[i].fCurrentValue;
                curData->audio_out_5_tuning = (double)JBox_GetNumber(audio_out_5_tuning);
                WriteDebug("Audio Out 5 Tuning: %f\n", curData->audio_out_5_tuning);
            }
            else if (myInstance->tags[audio_out_6_tuning] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value audio_out_6_tuning = iPropertyDiffs[i].fCurrentValue;
                curData->audio_out_6_tuning = (double)JBox_GetNumber(audio_out_6_tuning);
                WriteDebug("Audio Out 6 Tuning: %f\n", curData->audio_out_6_tuning);
            }
            else if (myInstance->tags[audio_out_7_tuning] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value audio_out_7_tuning = iPropertyDiffs[i].fCurrentValue;
                curData->audio_out_7_tuning = (double)JBox_GetNumber(audio_out_7_tuning);
                WriteDebug("Audio Out 7 Tuning: %f\n", curData->audio_out_7_tuning);
            }
            else if (myInstance->tags[audio_out_8_tuning] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value audio_out_8_tuning = iPropertyDiffs[i].fCurrentValue;
                curData->audio_out_8_tuning = (double)JBox_GetNumber(audio_out_8_tuning);
                WriteDebug("Audio Out 8 Tuning: %f\n", curData->audio_out_8_tuning);
            }
            else if (myInstance->tags[audio_in_fm_trim] == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value audio_in_fm_trim = iPropertyDiffs[i].fCurrentValue;
                curData->audio_in_fm_trim = (double)JBox_GetNumber(audio_in_fm_trim);
                WriteDebug("FM Trim: %f\n", curData->audio_in_fm_trim);
            }
            else if (kJBox_AudioInputBuffer == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_fm");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Input FM Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_in_fm_buffer = value;
                    myBuffers->audio_in_fm_sample_count = (int)info.fSampleCount;
                    continue;
                }
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (kJBox_AudioInputConnected == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/audio_inputs/audio_in_fm");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_in_fm_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_in_fm_connected = JBox_GetBoolean(audio_in_fm_connected) != 0;
                    WriteDebug("Audio Input FM Connected: %s\n", bool_names[curData->audio_in_fm_connected]);
                    continue;
                }
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (kJBox_AudioOutputBuffer == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output 1 Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_1_buffer = value;
                    myBuffers->audio_out_1_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output 2 Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_2_buffer = value;
                    myBuffers->audio_out_2_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output 3 Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_3_buffer = value;
                    myBuffers->audio_out_3_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_4");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output 4 Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_4_buffer = value;
                    myBuffers->audio_out_4_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_5");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output 5 Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_5_buffer = value;
                    myBuffers->audio_out_5_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_6");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output 6 Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_6_buffer = value;
                    myBuffers->audio_out_6_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_7");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output 7 Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_7_buffer = value;
                    myBuffers->audio_out_7_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_8");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output 8 Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_8_buffer = value;
                    myBuffers->audio_out_8_sample_count = (int)info.fSampleCount;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_mono");
                propertyRef = JBox_MakePropertyRef(objectRef, "buffer");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value value = JBox_LoadMOMProperty(propertyRef);
                    TJBox_DSPBufferInfo info = JBox_GetDSPBufferInfo(value);
                    WriteDebug("Audio Output Mono Buffer! %d samples\n", info.fSampleCount);
                    myBuffers->audio_out_mono_buffer = value;
                    myBuffers->audio_out_mono_sample_count = (int)info.fSampleCount;
                    continue;
                }
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (kJBox_AudioOutputConnected == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_1_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_1_connected = JBox_GetBoolean(audio_out_1_connected) != 0;
                    WriteDebug("Audio Output 1 Connected: %s\n", bool_names[curData->audio_out_1_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_2_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_2_connected = JBox_GetBoolean(audio_out_2_connected) != 0;
                    WriteDebug("Audio Output 2 Connected: %s\n", bool_names[curData->audio_out_2_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_3_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_3_connected = JBox_GetBoolean(audio_out_3_connected) != 0;
                    WriteDebug("Audio Output 3 Connected: %s\n", bool_names[curData->audio_out_3_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_4");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_4_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_4_connected = JBox_GetBoolean(audio_out_4_connected) != 0;
                    WriteDebug("Audio Output 4 Connected: %s\n", bool_names[curData->audio_out_4_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_5");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_5_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_5_connected = JBox_GetBoolean(audio_out_5_connected) != 0;
                    WriteDebug("Audio Output 5 Connected: %s\n", bool_names[curData->audio_out_5_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_6");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_6_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_6_connected = JBox_GetBoolean(audio_out_6_connected) != 0;
                    WriteDebug("Audio Output 6 Connected: %s\n", bool_names[curData->audio_out_6_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_7");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_7_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_7_connected = JBox_GetBoolean(audio_out_7_connected) != 0;
                    WriteDebug("Audio Output 7 Connected: %s\n", bool_names[curData->audio_out_7_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_8");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_8_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_8_connected = JBox_GetBoolean(audio_out_8_connected) != 0;
                    WriteDebug("Audio Output 8 Connected: %s\n", bool_names[curData->audio_out_8_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_mono");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value audio_out_mono_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->audio_out_mono_connected = JBox_GetBoolean(audio_out_mono_connected) != 0;
                    WriteDebug("Audio Output Mono Connected: %s\n", bool_names[curData->audio_out_mono_connected]);
                    continue;
                }
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (kJBox_AudioOutputDSPLatency == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output 1 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output 2 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output 3 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_4");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output 4 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_5");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output 5 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_6");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output 6 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_7");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output 7 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_8");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output 8 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/audio_outputs/audio_out_mono");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("Audio Output Mono DSP Latency!\n");
                    continue;
                }
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (kJBox_CVInputValue == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_coarse");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_coarse_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_coarse_value = (double)JBox_GetNumber(cv_in_coarse_value);
                    if (curData->cv_in_coarse_value > 1.0) curData->cv_in_coarse_value = 1.0;
                    if (curData->cv_in_coarse_value < -1.0) curData->cv_in_coarse_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_bend");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_bend_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_bend_value = (double)JBox_GetNumber(cv_in_bend_value);
                    if (curData->cv_in_bend_value > 1.0) curData->cv_in_bend_value = 1.0;
                    if (curData->cv_in_bend_value < -1.0) curData->cv_in_bend_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_fine");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_fine_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_fine_value = (double)JBox_GetNumber(cv_in_fine_value);
                    if (curData->cv_in_fine_value > 1.0) curData->cv_in_fine_value = 1.0;
                    if (curData->cv_in_fine_value < -1.0) curData->cv_in_fine_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_amp");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_amp_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_amp_value = (double)JBox_GetNumber(cv_in_amp_value);
                    if (curData->cv_in_amp_value > 1.0) curData->cv_in_amp_value = 1.0;
                    if (curData->cv_in_amp_value < -1.0) curData->cv_in_amp_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_gate");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_gate_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_gate_value = (double)JBox_GetNumber(cv_in_gate_value);
                    if (curData->cv_in_gate_value > 1.0) curData->cv_in_gate_value = 1.0;
                    if (curData->cv_in_gate_value < -1.0) curData->cv_in_gate_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_note");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_note_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_note_value = (double)JBox_GetNumber(cv_in_note_value);
                    if (curData->cv_in_note_value > 1.0) curData->cv_in_note_value = 1.0;
                    if (curData->cv_in_note_value < -1.0) curData->cv_in_note_value = -1.0;
                    continue;
                }
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (kJBox_CVInputConnected == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_coarse");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_coarse_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_coarse_connected = JBox_GetBoolean(cv_in_coarse_connected) != 0;
                    WriteDebug("CV Input Coarse Connected: %s\n", bool_names[curData->cv_in_coarse_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_bend");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_bend_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_bend_connected = JBox_GetBoolean(cv_in_bend_connected) != 0;
                    WriteDebug("CV Input Bend Connected: %s\n", bool_names[curData->cv_in_bend_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_fine");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_fine_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_fine_connected = JBox_GetBoolean(cv_in_fine_connected) != 0;
                    WriteDebug("CV Input Fine Connected: %s\n", bool_names[curData->cv_in_fine_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_amp");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_amp_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_amp_connected = JBox_GetBoolean(cv_in_amp_connected) != 0;
                    WriteDebug("CV Input Amp Connected: %s\n", bool_names[curData->cv_in_amp_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_gate");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_gate_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_gate_connected = JBox_GetBoolean(cv_in_gate_connected) != 0;
                    WriteDebug("CV Input Gate Connected: %s\n", bool_names[curData->cv_in_gate_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_note");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_note_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_note_connected = JBox_GetBoolean(cv_in_note_connected) != 0;
                    WriteDebug("CV Input Note Connected: %s\n", bool_names[curData->cv_in_note_connected]);
                    continue;
                }
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (kJBox_CVOutputValue == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output 1 Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output 2 Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output 3 Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_4");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output 4 Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_5");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output 5 Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_6");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output 6 Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_7");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output 7 Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_8");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output 8 Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mono");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Mono Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_thru");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Gate Thru Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_thru");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Note Thru Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_out");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Gate Out Value!\n");
                    continue;
                }
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (kJBox_CVOutputConnected == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_1_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_1_connected = JBox_GetBoolean(cv_out_1_connected) != 0;
                    WriteDebug("CV Output 1 Connected: %s\n", bool_names[curData->cv_out_1_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_2_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_2_connected = JBox_GetBoolean(cv_out_2_connected) != 0;
                    WriteDebug("CV Output 2 Connected: %s\n", bool_names[curData->cv_out_2_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_3_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_3_connected = JBox_GetBoolean(cv_out_3_connected) != 0;
                    WriteDebug("CV Output 3 Connected: %s\n", bool_names[curData->cv_out_3_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_4");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_4_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_4_connected = JBox_GetBoolean(cv_out_4_connected) != 0;
                    WriteDebug("CV Output 4 Connected: %s\n", bool_names[curData->cv_out_4_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_5");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_5_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_5_connected = JBox_GetBoolean(cv_out_5_connected) != 0;
                    WriteDebug("CV Output 5 Connected: %s\n", bool_names[curData->cv_out_5_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_6");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_6_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_6_connected = JBox_GetBoolean(cv_out_6_connected) != 0;
                    WriteDebug("CV Output 6 Connected: %s\n", bool_names[curData->cv_out_6_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_7");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_7_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_7_connected = JBox_GetBoolean(cv_out_7_connected) != 0;
                    WriteDebug("CV Output 7 Connected: %s\n", bool_names[curData->cv_out_7_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_8");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_8_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_8_connected = JBox_GetBoolean(cv_out_8_connected) != 0;
                    WriteDebug("CV Output 8 Connected: %s\n", bool_names[curData->cv_out_8_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mono");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_mono_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_mono_connected = JBox_GetBoolean(cv_out_mono_connected) != 0;
                    WriteDebug("CV Output Mono Connected: %s\n", bool_names[curData->cv_out_mono_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_thru");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_gate_thru_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_gate_thru_connected = JBox_GetBoolean(cv_out_gate_thru_connected) != 0;
                    WriteDebug("CV Output Gate Thru Connected: %s\n", bool_names[curData->cv_out_gate_thru_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_thru");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_note_thru_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_note_thru_connected = JBox_GetBoolean(cv_out_note_thru_connected) != 0;
                    WriteDebug("CV Output Note Thru Connected: %s\n", bool_names[curData->cv_out_note_thru_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_out");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_gate_out_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_gate_out_connected = JBox_GetBoolean(cv_out_gate_out_connected) != 0;
                    WriteDebug("CV Output Gate Out Connected: %s\n", bool_names[curData->cv_out_gate_out_connected]);
                    continue;
                }
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (kJBox_CVOutputDSPLatency == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output 1 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output 2 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output 3 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_4");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output 4 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_5");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output 5 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_6");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output 6 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_7");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output 7 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_8");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output 8 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mono");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Mono DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_thru");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Gate Thru DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_thru");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Note Thru DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_out");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Gate Out DSP Latency!\n");
                    continue;
                }
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else {
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
        }
    }
    curData->coarse_trim_with_cv = curData->coarse_trim;
    curData->coarse_trim_synced_with_cv = curData->coarse_trim_synced;
    curData->coarse_trim_fit_with_cv = curData->coarse_trim_fit;
    curData->fine_trim_with_cv = curData->fine_trim;
    curData->fine_seimtones_with_cv = curData->fine_seimtones;
    curData->amp_trim_with_cv = curData->amp_trim;
    // Apply CV In
    if (curData->cv_in_coarse_connected) {
        if (curData->cv_in_coarse_value > 0) {
            curData->coarse_trim_with_cv += curData->cv_in_coarse_value*(1 - curData->coarse_trim_with_cv);
        }
        else {
            curData->coarse_trim_with_cv += curData->cv_in_coarse_value*curData->coarse_trim_with_cv;
        }
    }
    if (curData->cv_in_coarse_connected) {
        if (curData->cv_in_coarse_value > 0) {
            curData->coarse_trim_synced_with_cv += (int)(curData->cv_in_coarse_value*(COARSE_TRIM_SYNCED_MAX - COARSE_TRIM_SYNCED_MIN - curData->coarse_trim_synced_with_cv) + 0.5);
        }
        else {
            curData->coarse_trim_synced_with_cv += (int)(curData->cv_in_coarse_value*curData->coarse_trim_synced_with_cv + 0.5);
        }
    }
    if (curData->cv_in_coarse_connected) {
        if (curData->cv_in_coarse_value > 0) {
            curData->coarse_trim_fit_with_cv += (int)(curData->cv_in_coarse_value*(COARSE_TRIM_FIT_MAX - COARSE_TRIM_FIT_MIN - curData->coarse_trim_fit_with_cv) + 0.5);
        }
        else {
            curData->coarse_trim_fit_with_cv += (int)(curData->cv_in_coarse_value*curData->coarse_trim_fit_with_cv + 0.5);
        }
    }
    if (curData->cv_in_fine_connected) {
        if (curData->cv_in_fine_value > 0) {
            curData->fine_trim_with_cv += curData->cv_in_fine_value*(1 - curData->fine_trim_with_cv);
        }
        else {
            curData->fine_trim_with_cv += curData->cv_in_fine_value*curData->fine_trim_with_cv;
        }
    }
    if (curData->cv_in_fine_connected) {
        if (curData->cv_in_fine_value > 0) {
            curData->fine_seimtones_with_cv += curData->cv_in_fine_value*(1 - curData->fine_seimtones_with_cv);
        }
        else {
            curData->fine_seimtones_with_cv += curData->cv_in_fine_value*curData->fine_seimtones_with_cv;
        }
    }
    if (curData->cv_in_amp_connected) {
        if (curData->cv_in_amp_value > 0) {
            curData->amp_trim_with_cv += curData->cv_in_amp_value*(1 - curData->amp_trim_with_cv);
        }
        else {
            curData->amp_trim_with_cv += curData->cv_in_amp_value*curData->amp_trim_with_cv;
        }
    }
    // Unfiltered Values
    if (curData->coarse_trim_with_cv != curData->coarse_trim_with_cv_prev) {
        curData->coarse_trim_with_cv_value = (double)(pow(10, 2*curData->coarse_trim_with_cv - 1));
        curData->coarse_trim_with_cv_prev = curData->coarse_trim_with_cv;
    }
    curData->coarse_semitones_value = curData->coarse_semitones + -36;
    if (curData->fine_trim_with_cv != curData->fine_trim_with_cv_prev) {
        curData->fine_trim_with_cv_value = (double)(pow(2, 2*curData->fine_trim_with_cv - 1));
        curData->fine_trim_with_cv_prev = curData->fine_trim_with_cv;
    }
    curData->fine_seimtones_with_cv_value = (double)(-(double)0.5 + 1*curData->fine_seimtones_with_cv);
    curData->note_amount_value = (double)(0 + 127*curData->note_amount);
    curData->note_semitones_value = (double)(0 + 2*curData->note_semitones);
    curData->sustain_value = curData->sustain + 1;
    curData->drift_amount_value = (double)(0 + 127*curData->drift_amount);
    curData->glide_amount_value = (double)(0 + 127*curData->glide_amount);
    curData->bend_semitones_value = curData->bend_semitones + 0;
    curData->audio_out_1_tuning_value = (double)(-(double)0.5 + 1*curData->audio_out_1_tuning);
    curData->audio_out_2_tuning_value = (double)(-(double)0.5 + 1*curData->audio_out_2_tuning);
    curData->audio_out_3_tuning_value = (double)(-(double)0.5 + 1*curData->audio_out_3_tuning);
    curData->audio_out_4_tuning_value = (double)(-(double)0.5 + 1*curData->audio_out_4_tuning);
    curData->audio_out_5_tuning_value = (double)(-(double)0.5 + 1*curData->audio_out_5_tuning);
    curData->audio_out_6_tuning_value = (double)(-(double)0.5 + 1*curData->audio_out_6_tuning);
    curData->audio_out_7_tuning_value = (double)(-(double)0.5 + 1*curData->audio_out_7_tuning);
    curData->audio_out_8_tuning_value = (double)(-(double)0.5 + 1*curData->audio_out_8_tuning);
    curData->audio_in_fm_trim_value = (double)(0 + 127*curData->audio_in_fm_trim);
    // Get Buffer Data
    if (curData->audio_in_fm_connected) {
        JBox_GetDSPBufferData(myBuffers->audio_in_fm_buffer, 0, myBuffers->audio_in_fm_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_fm_samples);
        if (myInstance->crossfade) {
            JBox_GetDSPBufferData(myBuffers->audio_in_fm_buffer, 0, myBuffers->audio_in_fm_sample_count, (TJBox_AudioSample *)myBuffers->audio_in_fm_samples_prev);
        }
    }
    // DSP Processing
    TJBox_AudioSample *in_samples[] = {
        myBuffers->audio_in_fm_samples,
    };
    TJBox_AudioSample *out_samples[] = {
        myBuffers->audio_out_1_samples,
        myBuffers->audio_out_2_samples,
        myBuffers->audio_out_3_samples,
        myBuffers->audio_out_4_samples,
        myBuffers->audio_out_5_samples,
        myBuffers->audio_out_6_samples,
        myBuffers->audio_out_7_samples,
        myBuffers->audio_out_8_samples,
        myBuffers->audio_out_mono_samples,
    };
    curDSP->process(in_samples, out_samples, BATCH_SIZE);
    if (myInstance->crossfade) {
        // cross fade
        TJBox_AudioSample *in_samples_prev[] = {
            myBuffers->audio_in_fm_samples_prev,
        };
        TJBox_AudioSample *out_samples_prev[] = {
            myBuffers->audio_out_1_samples_prev,
            myBuffers->audio_out_2_samples_prev,
            myBuffers->audio_out_3_samples_prev,
            myBuffers->audio_out_4_samples_prev,
            myBuffers->audio_out_5_samples_prev,
            myBuffers->audio_out_6_samples_prev,
            myBuffers->audio_out_7_samples_prev,
            myBuffers->audio_out_8_samples_prev,
            myBuffers->audio_out_mono_samples_prev,
        };
        prevDSP->process(in_samples_prev, out_samples_prev, BATCH_SIZE);
        for (int i = 0; i < BATCH_SIZE; i++) {
            double cross_fader = (double)myInstance->crossfade_counter/curData->system_sample_rate;
            myBuffers->audio_out_1_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_out_1_samples[i] + (1.0-cross_fader)*myBuffers->audio_out_1_samples_prev[i]);
            myBuffers->audio_out_2_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_out_2_samples[i] + (1.0-cross_fader)*myBuffers->audio_out_2_samples_prev[i]);
            myBuffers->audio_out_3_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_out_3_samples[i] + (1.0-cross_fader)*myBuffers->audio_out_3_samples_prev[i]);
            myBuffers->audio_out_4_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_out_4_samples[i] + (1.0-cross_fader)*myBuffers->audio_out_4_samples_prev[i]);
            myBuffers->audio_out_5_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_out_5_samples[i] + (1.0-cross_fader)*myBuffers->audio_out_5_samples_prev[i]);
            myBuffers->audio_out_6_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_out_6_samples[i] + (1.0-cross_fader)*myBuffers->audio_out_6_samples_prev[i]);
            myBuffers->audio_out_7_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_out_7_samples[i] + (1.0-cross_fader)*myBuffers->audio_out_7_samples_prev[i]);
            myBuffers->audio_out_8_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_out_8_samples[i] + (1.0-cross_fader)*myBuffers->audio_out_8_samples_prev[i]);
            myBuffers->audio_out_mono_samples[i] = (TJBox_AudioSample)(cross_fader*myBuffers->audio_out_mono_samples[i] + (1.0-cross_fader)*myBuffers->audio_out_mono_samples_prev[i]);
            if (myInstance->crossfade_counter < curData->system_sample_rate) {
                myInstance->crossfade_counter += myInstance->crossfade_increment;
            }
        }
        if (myInstance->crossfade_counter >= curData->system_sample_rate) {
            myInstance->crossfade = false;
        }
    }
    // Silence Detection
    bool audio_out_1_silent = true;
    for (int i = 0; i < myBuffers->audio_out_1_sample_count; i++) {
        if (myBuffers->audio_out_1_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_1_samples[i] > kJBox_SilentThreshold) {
            audio_out_1_silent = false;
            break;
        }
    }
    if (!audio_out_1_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_1_buffer, 0, myBuffers->audio_out_1_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_1_samples);
    }
    bool audio_out_2_silent = true;
    for (int i = 0; i < myBuffers->audio_out_2_sample_count; i++) {
        if (myBuffers->audio_out_2_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_2_samples[i] > kJBox_SilentThreshold) {
            audio_out_2_silent = false;
            break;
        }
    }
    if (!audio_out_2_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_2_buffer, 0, myBuffers->audio_out_2_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_2_samples);
    }
    bool audio_out_3_silent = true;
    for (int i = 0; i < myBuffers->audio_out_3_sample_count; i++) {
        if (myBuffers->audio_out_3_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_3_samples[i] > kJBox_SilentThreshold) {
            audio_out_3_silent = false;
            break;
        }
    }
    if (!audio_out_3_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_3_buffer, 0, myBuffers->audio_out_3_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_3_samples);
    }
    bool audio_out_4_silent = true;
    for (int i = 0; i < myBuffers->audio_out_4_sample_count; i++) {
        if (myBuffers->audio_out_4_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_4_samples[i] > kJBox_SilentThreshold) {
            audio_out_4_silent = false;
            break;
        }
    }
    if (!audio_out_4_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_4_buffer, 0, myBuffers->audio_out_4_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_4_samples);
    }
    bool audio_out_5_silent = true;
    for (int i = 0; i < myBuffers->audio_out_5_sample_count; i++) {
        if (myBuffers->audio_out_5_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_5_samples[i] > kJBox_SilentThreshold) {
            audio_out_5_silent = false;
            break;
        }
    }
    if (!audio_out_5_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_5_buffer, 0, myBuffers->audio_out_5_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_5_samples);
    }
    bool audio_out_6_silent = true;
    for (int i = 0; i < myBuffers->audio_out_6_sample_count; i++) {
        if (myBuffers->audio_out_6_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_6_samples[i] > kJBox_SilentThreshold) {
            audio_out_6_silent = false;
            break;
        }
    }
    if (!audio_out_6_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_6_buffer, 0, myBuffers->audio_out_6_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_6_samples);
    }
    bool audio_out_7_silent = true;
    for (int i = 0; i < myBuffers->audio_out_7_sample_count; i++) {
        if (myBuffers->audio_out_7_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_7_samples[i] > kJBox_SilentThreshold) {
            audio_out_7_silent = false;
            break;
        }
    }
    if (!audio_out_7_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_7_buffer, 0, myBuffers->audio_out_7_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_7_samples);
    }
    bool audio_out_8_silent = true;
    for (int i = 0; i < myBuffers->audio_out_8_sample_count; i++) {
        if (myBuffers->audio_out_8_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_8_samples[i] > kJBox_SilentThreshold) {
            audio_out_8_silent = false;
            break;
        }
    }
    if (!audio_out_8_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_8_buffer, 0, myBuffers->audio_out_8_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_8_samples);
    }
    bool audio_out_mono_silent = true;
    for (int i = 0; i < myBuffers->audio_out_mono_sample_count; i++) {
        if (myBuffers->audio_out_mono_samples[i] > kJBox_SilentThreshold || -myBuffers->audio_out_mono_samples[i] > kJBox_SilentThreshold) {
            audio_out_mono_silent = false;
            break;
        }
    }
    if (!audio_out_mono_silent) {
        JBox_SetDSPBufferData(myBuffers->audio_out_mono_buffer, 0, myBuffers->audio_out_mono_sample_count, (TJBox_AudioSample *)myBuffers->audio_out_mono_samples);
    }
    bool outDiff = false;
    // Write RT Owner
    if (curOutputs->seconds != prevOutputs->seconds) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        if (curOutputs->seconds > 1) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[seconds], 1);
        }
        else if (curOutputs->seconds < 0) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[seconds], 0);
        }
        else {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[seconds], curOutputs->seconds);
        }
        outDiff = true;
    }
    // Write CV Output
    if (curData->cv_out_1_connected) {
        if (curOutputs->cv_out_1 != prevOutputs->cv_out_1) {
            TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_1");
            JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_1);
            outDiff = true;
        }
    }
    if (curData->cv_out_2_connected) {
        if (curOutputs->cv_out_2 != prevOutputs->cv_out_2) {
            TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_2");
            JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_2);
            outDiff = true;
        }
    }
    if (curData->cv_out_3_connected) {
        if (curOutputs->cv_out_3 != prevOutputs->cv_out_3) {
            TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_3");
            JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_3);
            outDiff = true;
        }
    }
    if (curData->cv_out_4_connected) {
        if (curOutputs->cv_out_4 != prevOutputs->cv_out_4) {
            TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_4");
            JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_4);
            outDiff = true;
        }
    }
    if (curData->cv_out_5_connected) {
        if (curOutputs->cv_out_5 != prevOutputs->cv_out_5) {
            TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_5");
            JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_5);
            outDiff = true;
        }
    }
    if (curData->cv_out_6_connected) {
        if (curOutputs->cv_out_6 != prevOutputs->cv_out_6) {
            TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_6");
            JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_6);
            outDiff = true;
        }
    }
    if (curData->cv_out_7_connected) {
        if (curOutputs->cv_out_7 != prevOutputs->cv_out_7) {
            TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_7");
            JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_7);
            outDiff = true;
        }
    }
    if (curData->cv_out_8_connected) {
        if (curOutputs->cv_out_8 != prevOutputs->cv_out_8) {
            TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_8");
            JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_8);
            outDiff = true;
        }
    }
    if (curData->cv_out_mono_connected) {
        if (curOutputs->cv_out_mono != prevOutputs->cv_out_mono) {
            TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_mono");
            JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_mono);
            outDiff = true;
        }
    }
    if (curData->cv_out_gate_thru_connected) {
        if (curOutputs->cv_out_gate_thru != prevOutputs->cv_out_gate_thru) {
            TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_thru");
            JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_gate_thru);
            outDiff = true;
        }
    }
    if (curData->cv_out_note_thru_connected) {
        if (curOutputs->cv_out_note_thru != prevOutputs->cv_out_note_thru) {
            TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_thru");
            JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_note_thru);
            outDiff = true;
        }
    }
    if (curData->cv_out_gate_out_connected) {
        if (curOutputs->cv_out_gate_out != prevOutputs->cv_out_gate_out) {
            TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_out");
            JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_gate_out);
            outDiff = true;
        }
    }
    if (outDiff) {
        // Update previous outputs
        prevOutputs->copy(curOutputs);
    }
    // Store Data pointers
    myInstance->data_cur = curData;
    myInstance->data_prev = prevData;
    myInstance->outputs_cur = curOutputs;
    myInstance->outputs_prev = prevOutputs;
    // Store DSP pointers
    myInstance->dsp_cur = curDSP;
    myInstance->dsp_prev = prevDSP;
}


