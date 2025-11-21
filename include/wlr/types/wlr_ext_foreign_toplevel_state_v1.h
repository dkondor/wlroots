/*
 * This an unstable interface of wlroots. No guarantees are made regarding the
 * future consistency of this API.
 */
#ifndef WLR_USE_UNSTABLE
#error "Add -DWLR_USE_UNSTABLE to enable unstable wlroots features"
#endif

#ifndef WLR_TYPES_EXT_FOREIGN_TOPLEVEL_STATE_V1_H
#define WLR_TYPES_EXT_FOREIGN_TOPLEVEL_STATE_V1_H

#include <wayland-server-core.h>
#include <wlr/types/wlr_output.h>
#include <wlr/types/wlr_ext_foreign_toplevel_list_v1.h>

struct wlr_ext_foreign_toplevel_state_manager_v1 {
	struct wl_event_loop *event_loop;
	struct wl_global *global;
	struct wl_list resources; // wl_resource_get_link()
	struct wl_list toplevels; // wlr_ext_foreign_toplevel_state_handle_v1.link
	uint32_t notification_caps;
	uint32_t action_caps;

	struct {
		struct wl_signal destroy;
	} events;

	void *data;

	struct {
		struct wl_listener display_destroy;
	} WLR_PRIVATE;
};

struct wlr_ext_foreign_toplevel_state_handle_v1_output {
	struct wl_list link; // wlr_ext_foreign_toplevel_state_handle_v1.outputs
	struct wlr_output *output;
	struct wlr_ext_foreign_toplevel_state_handle_v1 *toplevel;

	struct {
		struct wl_listener output_bind;
		struct wl_listener output_destroy;
	} WLR_PRIVATE;
};

struct wlr_ext_foreign_toplevel_state_handle_v1 {
	struct wlr_ext_foreign_toplevel_state_manager_v1 *manager;
	struct wl_list resources;

	struct wlr_ext_foreign_toplevel_handle_v1 *list_handle;
	struct wlr_ext_foreign_toplevel_state_handle_v1 *parent;
	struct wl_list outputs; // wlr_ext_foreign_toplevel_state_handle_v1_output.link
	uint32_t state; // enum wlr_ext_foreign_toplevel_state_handle_v1_state

	struct {
		// struct wlr_ext_foreign_toplevel_state_handle_v1_maximized_event
		struct wl_signal request_maximize;
		// struct wlr_ext_foreign_toplevel_state_handle_v1_minimized_event
		struct wl_signal request_minimize;
		// struct wlr_ext_foreign_toplevel_state_handle_v1_activated_event
		struct wl_signal request_activate;
		// struct wlr_ext_foreign_toplevel_state_handle_v1_fullscreen_event
		struct wl_signal request_fullscreen;
		// struct wlr_ext_foreign_toplevel_state_handle_v1_always_on_top_event
		struct wl_signal request_always_on_top;
		// struct wlr_ext_foreign_toplevel_state_handle_v1_sticky_event
		struct wl_signal request_sticky;
		// struct wlr_ext_foreign_toplevel_state_handle_v1_shaded_event
		struct wl_signal request_shaded;
		struct wl_signal request_close;

		// struct wlr_ext_foreign_toplevel_state_handle_v1_set_rectangle_event
		struct wl_signal set_rectangle;
		struct wl_signal destroy;
	} events;

	void *data;

	struct {
		struct wl_event_source *idle_source;
		struct wl_list link;
		struct wl_listener handle_destroy;
	} WLR_PRIVATE;
};

struct wlr_ext_foreign_toplevel_state_handle_v1_maximized_event {
	bool maximized;
};

struct wlr_ext_foreign_toplevel_state_handle_v1_minimized_event {
	bool minimized;
};

struct wlr_ext_foreign_toplevel_state_handle_v1_activated_event {
	struct wlr_seat *seat;
};

struct wlr_ext_foreign_toplevel_state_handle_v1_fullscreen_event {
	bool fullscreen;
	struct wlr_output *output;
};

struct wlr_ext_foreign_toplevel_state_handle_v1_always_on_top_event {
	bool always_on_top;
};

struct wlr_ext_foreign_toplevel_state_handle_v1_sticky_event {
	bool sticky;
};

struct wlr_ext_foreign_toplevel_state_handle_v1_shaded_event {
	bool shaded;
};

struct wlr_ext_foreign_toplevel_state_handle_v1_set_rectangle_event {
	struct wlr_surface *surface;
	int32_t x, y, width, height;
};

struct wlr_ext_foreign_toplevel_state_manager_v1 *wlr_ext_foreign_toplevel_state_manager_v1_create(
	struct wl_display *display, uint32_t notification_caps, uint32_t action_caps);

struct wlr_ext_foreign_toplevel_state_handle_v1 *wlr_ext_foreign_toplevel_state_handle_v1_create(
	struct wlr_ext_foreign_toplevel_state_manager_v1 *manager,
	struct wlr_ext_foreign_toplevel_handle_v1 *list_handle);
/**
 * Destroy the given toplevel handle, sending the closed event to any
 * client. Also, if the destroyed toplevel is set as a parent of any
 * other valid toplevel, clients still holding a handle to both are
 * sent a parent signal with NULL parent. If this is not desired, the
 * caller should ensure that any child toplevels are destroyed before
 * the parent.
 */
void wlr_ext_foreign_toplevel_state_handle_v1_destroy(
	struct wlr_ext_foreign_toplevel_state_handle_v1 *toplevel);

void wlr_ext_foreign_toplevel_state_handle_v1_output_enter(
	struct wlr_ext_foreign_toplevel_state_handle_v1 *toplevel, struct wlr_output *output);
void wlr_ext_foreign_toplevel_state_handle_v1_output_leave(
	struct wlr_ext_foreign_toplevel_state_handle_v1 *toplevel, struct wlr_output *output);

void wlr_ext_foreign_toplevel_state_handle_v1_set_maximized(
	struct wlr_ext_foreign_toplevel_state_handle_v1 *toplevel, bool maximized);
void wlr_ext_foreign_toplevel_state_handle_v1_set_minimized(
	struct wlr_ext_foreign_toplevel_state_handle_v1 *toplevel, bool minimized);
void wlr_ext_foreign_toplevel_state_handle_v1_set_activated(
	struct wlr_ext_foreign_toplevel_state_handle_v1 *toplevel, bool activated);
void wlr_ext_foreign_toplevel_state_handle_v1_set_fullscreen(
	struct wlr_ext_foreign_toplevel_state_handle_v1* toplevel, bool fullscreen);
void wlr_ext_foreign_toplevel_state_handle_v1_set_always_on_top(
	struct wlr_ext_foreign_toplevel_state_handle_v1 * toplevel, bool always_on_top);
void wlr_ext_foreign_toplevel_state_handle_v1_set_sticky(
	struct wlr_ext_foreign_toplevel_state_handle_v1 * toplevel, bool sticky);
void wlr_ext_foreign_toplevel_state_handle_v1_set_shaded(
	struct wlr_ext_foreign_toplevel_state_handle_v1 * toplevel, bool shaded);
/**
 * Set the parent of a toplevel. If the parent changed from its previous
 * value, also sends a parent event to all clients that hold handles to
 * both toplevel and parent (no message is sent to clients that have
 * previously destroyed their parent handle). NULL is allowed as the
 * parent, meaning no parent exists.
 */
void wlr_ext_foreign_toplevel_state_handle_v1_set_parent(
	struct wlr_ext_foreign_toplevel_state_handle_v1 *toplevel,
	struct wlr_ext_foreign_toplevel_state_handle_v1 *parent);


#endif
