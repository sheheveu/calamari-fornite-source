#pragma once

namespace game {
	class c_player_state;

	namespace offsets {
		const auto g_world = 0x1780BA78;
		const auto game_state = 0x1D8;
		const auto game_instance = 0x250;
		const auto actors = 0x40;
		const auto levels = 0x1f0;
		const auto localplayers = 0x38;
		const auto viewport_client = 0x78;
		const auto view_state = 0xD0;
		const auto projection = 0x940;
		const auto field_of_view = 0x740;
		const auto player_controller = 0x30;
		const auto revive_from_dbno_time = 0x4FB0;
		const auto acknowledged_pawn = 0x358;
		const auto player_array = 0x2C8;
		const auto mesh = 0x330;
		const auto bone_array = 0x5f0;
		const auto component_to_world = 0x1e0;
		const auto relative_rotation = 0x158;
		const auto relative_location = 0x140;
		const auto component_velocity = 0x188;
	}

    enum bone {
        root = 0,
        attach,
        pelvis,
        spine_01,
        spine_02,
        spine_03,
        spine_04,
        spine_05,
        clavicle_l,
        upperarm_l,
        lowerarm_l,
        hand_l,
        index_metacarpal_l,
        index_01_l,
        index_02_l,
        index_03_l,
        middle_metacarpal_l,
        middle_01_l,
        middle_02_l,
        middle_03_l,
        pinky_metacarpal_l,
        pinky_01_l,
        pinky_02_l,
        pinky_03_l,
        ring_metacarpal_l,
        ring_01_l,
        ring_02_l,
        ring_03_l,
        thumb_01_l,
        thumb_02_l,
        thumb_03_l,
        weapon_l,
        hand_attach_l,
        lowerarm_twist_01_l,
        lowerarm_twist_02_l,
        upperarm_twist_01_l,
        upperarm_twist_02_l,
        clavicle_r,
        upperarm_r,
        lowerarm_r,
        hand_r,
        index_metacarpal_r,
        index_01_r,
        index_02_r,
        index_03_r,
        middle_metacarpal_r,
        middle_01_r,
        middle_02_r,
        middle_03_r,
        pinky_metacarpal_r,
        pinky_01_r,
        pinky_02_r,
        pinky_03_r,
        ring_metacarpal_r,
        ring_01_r,
        ring_02_r,
        ring_03_r,
        thumb_01_r,
        thumb_02_r,
        thumb_03_r,
        weapon_r,
        hand_attach_r,
        lowerarm_twist_01_r,
        lowerarm_twist_02_r,
        upperarm_twist_01_r,
        upperarm_twist_02_r,
        neck_01,
        neck_02,
        head,
        attach_backpack,
        attach_cape,
        thigh_l,
        calf_l,
        calf_twist_01_l,
        calf_twist_02_l,
        foot_l,
        ball_l,
        thigh_twist_01_l,
        thigh_r,
        calf_r,
        calf_twist_01_r,
        calf_twist_02_r,
        foot_r,
        ball_r,
        thigh_twist_01_r,
        ik_foot_root,
        ik_foot_l,
        ik_foot_r,
        ik_hand_root,
        ik_hand_gun,
        ik_hand_l,
        ik_hand_r,
        attach_emote_01,
        attach_emote_02,
        attach_emote_03,
        warp_point_01,
        warp_point_02,
        warp_point_03,
        root_fp,
        camera_root,
        camera,
        attach_fp,
        vb_spine_05_weapon_r,
        vb_vb_spine_05_weapon_r_ik_hand_gun,
        vb_vb_spine_05_weapon_r_ik_hand_l,
        vb_spine_05_upperarm_r,
        vb_vb_spine_05_upperarm_r_lowerarm_r,
        vb_vb_vb_spine_05_upperarm_r_lowerarm_r_hand_r,
        vb_ik_foot_root_weapon_l,
        vb_root_prop,
        vb_head_fx,
        vb_root_hand_l,
        vb_root_hand_r,
        vb_attach_ik_hand_gun,
        vb_vb_attach_ik_hand_gun_ik_hand_l,
        vb_vb_attach_ik_hand_gun_ik_hand_r,
        vb_spine_05_hand_attach_r,
        vb_vb_spine_05_hand_attach_r_ik_hand_gun,
        vb_vb_spine_05_hand_attach_r_ik_hand_l,
        vb_pelvis_hand_attach_r,
        vb_ik_foot_root_weapon_r,
        vb_ik_hand_root_ik_hand_l,
        vb_attach_ik_foot_l,
        vb_attach_ik_foot_r,
        vb_pelvis_ik_hand_gun,
        vb_pelvis_ik_hand_r,
        vb_pelvis_ik_hand_l,
        vb_pelvis_attach_emote_01,
        vb_pelvis_attach_emote_02,
        vb_pelvis_attach_emote_03,
        vb_ik_foot_root_hand_attach_l,
        vb_ik_foot_root_hand_attach_r
    };
}