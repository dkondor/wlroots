#include <assert.h>
#include <stdlib.h>
#include <wlr/types/wlr_compositor.h>
#include <wlr/types/wlr_ext_foreign_toplevel_state_v1.h>
#include <wlr/types/wlr_seat.h>
#include <wlr/util/log.h>
#include "ext-foreign-toplevel-state-v1-protocol.h"
#include "ext-foreign-toplevel-list-v1-protocol.h"

static const struct ext_foreign_toplevel_state_handle_v1_interface toplevel_handle_impl;
static const struct ext_foreign_toplevel_state_manager_v1_interface toplevel_manager_impl;

struct wlr_ext_foreign_toplevel_state_handle_v1_resource {
	struct wl_resource *resource;
	struct wl_resource *list_handle_resource;
	struct wlr_ext_foreign_toplevel_state_handle_v1 *toplevel;
};

static struct wlr_ext_foreign_toplevel_state_handle_v1 *toplevel_handle_from_resource(
		struct wl_resource *resource) {
	assert(wl_resource_instance_of(resource,
			&ext_foreign_toplevel_state_handle_v1_interface,
			&toplevel_handle_impl));
	return wl_resource_get_user_data(resource);
}

static struct wlr_ext_foreign_toplevel_state_manager_v1 *toplevel_manager_from_resource(
		struct wl_resource *resource) {
	assert(wl_resource_instance_of(resource,
			&ext_foreign_toplevel_state_manager_v1_interface,
			&toplevel_manager_impl));
	return wl_resource_get_user_data(resource);
}

static void foreign_toplevel_handle_close(struct wl_client *client,
		struct wl_resource *resource) {
	struct wlr_ext_foreign_toplevel_state_handle_v1 *toplevel =
		toplevel_handle_from_resource(resource);
	if (!toplevel) {
		return;
	}
	wl_signal_emit_mutable(&toplevel->events.request_close, toplevel);
}

static void foreign_toplevel_handle_activate(struct wl_client *client,
		struct wl_resource *resource, struct wl_resource *seat) {
	struct wlr_ext_foreign_toplevel_state_handle_v1 *toplevel =
		toplevel_handle_from_resource(resource);
	if (!toplevel) {
		return;
	}
	struct wlr_seat_client *seat_client = wlr_seat_client_from_resource(seat);
	if (!seat_client) {
		return;
	}

	struct wlr_ext_foreign_toplevel_state_handle_v1_activated_event event = {
		.seat = seat_client->seat,
	};
	wl_signal_emit_mutable(&toplevel->events.request_activate, &event);
}

static void toplevel_handle_send_maximized_event(struct wl_resource *resource,
		bool state) {
	struct wlr_ext_foreign_toplevel_state_handle_v1 *toplevel =
		toplevel_handle_from_resource(resource);
	if (!toplevel) {
		return;
	}
	struct wlr_ext_foreign_toplevel_state_handle_v1_maximized_event event = {
		.maximized = state,
	};
	wl_signal_emit_mutable(&toplevel->events.request_maximize, &event);
}

static void foreign_toplevel_handle_set_maximized(struct wl_client *client,
		struct wl_resource *resource) {
	toplevel_handle_send_maximized_event(resource, true);
}

static void foreign_toplevel_handle_unset_maximized(struct wl_client *client,
		struct wl_resource *resource) {
	toplevel_handle_send_maximized_event(resource, false);
}

static void toplevel_send_minimized_event(struct wl_resource *resource,
		bool state) {
	struct wlr_ext_foreign_toplevel_state_handle_v1 *toplevel =
		toplevel_handle_from_resource(resource);
	if (!toplevel) {
		return;
	}

	struct wlr_ext_foreign_toplevel_state_handle_v1_minimized_event event = {
		.minimized = state,
	};
	wl_signal_emit_mutable(&toplevel->events.request_minimize, &event);
}

static void foreign_toplevel_handle_set_minimized(struct wl_client *client,
		struct wl_resource *resource) {
	toplevel_send_minimized_event(resource, true);
}

static void foreign_toplevel_handle_unset_minimized(struct wl_client *client,
		struct wl_resource *resource) {
	toplevel_send_minimized_event(resource, false);
}

static void toplevel_send_fullscreen_event(struct wl_resource *resource,
		bool state, struct wl_resource *output_resource) {
	struct wlr_ext_foreign_toplevel_state_handle_v1 *toplevel =
		toplevel_handle_from_resource(resource);
	if (!toplevel) {
		return;
	}

	struct wlr_output *output = NULL;
	if (output_resource) {
		output = wlr_output_from_resource(output_resource);
	}
	struct wlr_ext_foreign_toplevel_state_handle_v1_fullscreen_event event = {
		.fullscreen = state,
		.output = output,
	};
	wl_signal_emit_mutable(&toplevel->events.request_fullscreen, &event);
}

static void foreign_toplevel_handle_set_fullscreen(struct wl_client *client,
		struct wl_resource *resource, struct wl_resource *output) {
	toplevel_send_fullscreen_event(resource, true, output);
}

static void foreign_toplevel_handle_unset_fullscreen(struct wl_client *client,
		struct wl_resource *resource) {
	toplevel_send_fullscreen_event(resource, false, NULL);
}

static void toplevel_send_always_on_top_event(struct wl_resource *resource,
		bool state) {
	struct wlr_ext_foreign_toplevel_state_handle_v1 *toplevel =
		toplevel_handle_from_resource(resource);
	if (!toplevel) {
		return;
	}

	struct wlr_ext_foreign_toplevel_state_handle_v1_always_on_top_event event = {
		.always_on_top = state,
	};
	wl_signal_emit_mutable(&toplevel->events.request_always_on_top, &event);
}

static void foreign_toplevel_handle_set_always_on_top(struct wl_client *client,
		struct wl_resource *resource) {
	toplevel_send_always_on_top_event(resource, true);
}

static void foreign_toplevel_handle_unset_always_on_top(struct wl_client *client,
		struct wl_resource *resource) {
	toplevel_send_always_on_top_event(resource, false);
}

static void toplevel_send_sticky_event(struct wl_resource *resource,
		bool state) {
	struct wlr_ext_foreign_toplevel_state_handle_v1 *toplevel =
		toplevel_handle_from_resource(resource);
	if (!toplevel) {
		return;
	}

	struct wlr_ext_foreign_toplevel_state_handle_v1_sticky_event event = {
		.sticky = state,
	};
	wl_signal_emit_mutable(&toplevel->events.request_sticky, &event);
}

static void foreign_toplevel_handle_set_sticky(struct wl_client *client,
		struct wl_resource *resource) {
	toplevel_send_sticky_event(resource, true);
}

static void foreign_toplevel_handle_unset_sticky(struct wl_client *client,
		struct wl_resource *resource) {
	toplevel_send_sticky_event(resource, false);
}

static void toplevel_send_shaded_event(struct wl_resource *resource,
		bool state) {
	struct wlr_ext_foreign_toplevel_state_handle_v1 *toplevel =
		toplevel_handle_from_resource(resource);
	if (!toplevel) {
		return;
	}

	struct wlr_ext_foreign_toplevel_state_handle_v1_shaded_event event = {
		.shaded = state,
	};
	wl_signal_emit_mutable(&toplevel->events.request_shaded, &event);
}

static void foreign_toplevel_handle_set_shaded(struct wl_client *client,
		struct wl_resource *resource) {
	toplevel_send_shaded_event(resource, true);
}

static void foreign_toplevel_handle_unset_shaded(struct wl_client *client,
		struct wl_resource *resource) {
	toplevel_send_shaded_event(resource, false);
}

static void foreign_toplevel_handle_set_rectangle(struct wl_client *client,
		struct wl_resource *resource, struct wl_resource *surface,
		int32_t x, int32_t y, int32_t width, int32_t height) {
	struct wlr_ext_foreign_toplevel_state_handle_v1 *toplevel =
		toplevel_handle_from_resource(resource);
	if (!toplevel) {
		return;
	}

	if (width < 0 || height < 0) {
		wl_resource_post_error(resource,
			EXT_FOREIGN_TOPLEVEL_STATE_HANDLE_V1_ERROR_INVALID_RECTANGLE,
			"invalid rectangle passed to set_rectangle: width/height < 0");
		return;
	}

	struct wlr_ext_foreign_toplevel_state_handle_v1_set_rectangle_event event = {
		.surface = wlr_surface_from_resource(surface),
		.x = x,
		.y = y,
		.width = width,
		.height = height,
	};
	wl_signal_emit_mutable(&toplevel->events.set_rectangle, &event);
}

static void foreign_toplevel_handle_destroy(struct wl_client *client,
		struct wl_resource *resource) {
	wl_resource_destroy(resource);
}

static const struct ext_foreign_toplevel_state_handle_v1_interface toplevel_handle_impl = {
	.close = foreign_toplevel_handle_close,
	.activate = foreign_toplevel_handle_activate,
	.set_maximized = foreign_toplevel_handle_set_maximized,
	.unset_maximized = foreign_toplevel_handle_unset_maximized,
	.set_minimized = foreign_toplevel_handle_set_minimized,
	.unset_minimized = foreign_toplevel_handle_unset_minimized,
	.set_fullscreen = foreign_toplevel_handle_set_fullscreen,
	.unset_fullscreen = foreign_toplevel_handle_unset_fullscreen,
	.set_always_on_top = foreign_toplevel_handle_set_always_on_top,
	.unset_always_on_top = foreign_toplevel_handle_unset_always_on_top,
	.set_sticky = foreign_toplevel_handle_set_sticky,
	.unset_sticky = foreign_toplevel_handle_unset_sticky,
	.set_shaded = foreign_toplevel_handle_set_shaded,
	.unset_shaded = foreign_toplevel_handle_unset_shaded,
	.set_rectangle = foreign_toplevel_handle_set_rectangle,
	.destroy = foreign_toplevel_handle_destroy,
};

static void toplevel_idle_send_done(void *data) {
	struct wlr_ext_foreign_toplevel_state_handle_v1 *toplevel = data;
	struct wl_resource *resource;
	wl_resource_for_each(resource, &toplevel->list_handle->resources) {
		ext_foreign_toplevel_handle_v1_send_done(resource);
	}

	toplevel->idle_source = NULL;
}

static void toplevel_update_idle_source(
	struct wlr_ext_foreign_toplevel_state_handle_v1 *toplevel) {
	if (toplevel->idle_source) {
		return;
	}

	toplevel->idle_source = wl_event_loop_add_idle(toplevel->manager->event_loop,
		toplevel_idle_send_done, toplevel);
}

static void send_output_to_resource(struct wl_resource *resource,
		struct wlr_output *output, bool enter) {
	struct wl_client *client = wl_resource_get_client(resource);
	struct wl_resource *output_resource;

	wl_resource_for_each(output_resource, &output->resources) {
		if (wl_resource_get_client(output_resource) == client) {
			if (enter) {
				ext_foreign_toplevel_state_handle_v1_send_output_enter(resource,
					output_resource);
			} else {
				ext_foreign_toplevel_state_handle_v1_send_output_leave(resource,
					output_resource);
			}
		}
	}
}

static void toplevel_send_output(struct wlr_ext_foreign_toplevel_state_handle_v1 *toplevel,
		struct wlr_output *output, bool enter) {
	struct wl_resource *resource;
	wl_resource_for_each(resource, &toplevel->resources) {
		send_output_to_resource(resource, output, enter);
	}

	toplevel_update_idle_source(toplevel);
}

static void toplevel_handle_output_bind(struct wl_listener *listener,
		void *data) {
	struct wlr_ext_foreign_toplevel_state_handle_v1_output *toplevel_output =
		wl_container_of(listener, toplevel_output, output_bind);
	struct wlr_output_event_bind *event = data;
	struct wl_client *client = wl_resource_get_client(event->resource);

	struct wl_resource *resource;
	wl_resource_for_each(resource, &toplevel_output->toplevel->resources) {
		if (wl_resource_get_client(resource) == client) {
			send_output_to_resource(resource, toplevel_output->output, true);
		}
	}

	toplevel_update_idle_source(toplevel_output->toplevel);
}

static void toplevel_output_destroy(
		struct wlr_ext_foreign_toplevel_state_handle_v1_output *toplevel_output) {
	wl_list_remove(&toplevel_output->link);
	wl_list_remove(&toplevel_output->output_bind.link);
	wl_list_remove(&toplevel_output->output_destroy.link);
	free(toplevel_output);
}

static void toplevel_output_leave(
		struct wlr_ext_foreign_toplevel_state_handle_v1_output *toplevel_output) {
	struct wlr_ext_foreign_toplevel_state_handle_v1 *toplevel = toplevel_output->toplevel;
	struct wlr_output *output = toplevel_output->output;
	toplevel_send_output(toplevel, output, false);
	toplevel_output_destroy(toplevel_output);
}

static void toplevel_handle_output_destroy(struct wl_listener *listener,
		void *data) {
	struct wlr_ext_foreign_toplevel_state_handle_v1_output *toplevel_output =
		wl_container_of(listener, toplevel_output, output_destroy);
	toplevel_output_leave(toplevel_output);
}

void wlr_ext_foreign_toplevel_state_handle_v1_output_enter(
		struct wlr_ext_foreign_toplevel_state_handle_v1 *toplevel,
		struct wlr_output *output) {
	struct wlr_ext_foreign_toplevel_state_handle_v1_output *toplevel_output;
	wl_list_for_each(toplevel_output, &toplevel->outputs, link) {
		if (toplevel_output->output == output) {
			return; // we have already sent output_enter event
		}
	}

	toplevel_output = calloc(1, sizeof(*toplevel_output));
	if (!toplevel_output) {
		wlr_log(WLR_ERROR, "failed to allocate memory for toplevel output");
		return;
	}

	toplevel_output->output = output;
	toplevel_output->toplevel = toplevel;
	wl_list_insert(&toplevel->outputs, &toplevel_output->link);

	toplevel_output->output_bind.notify = toplevel_handle_output_bind;
	wl_signal_add(&output->events.bind, &toplevel_output->output_bind);

	toplevel_output->output_destroy.notify = toplevel_handle_output_destroy;
	wl_signal_add(&output->events.destroy, &toplevel_output->output_destroy);

	toplevel_send_output(toplevel, output, true);
}

void wlr_ext_foreign_toplevel_state_handle_v1_output_leave(
		struct wlr_ext_foreign_toplevel_state_handle_v1 *toplevel,
		struct wlr_output *output) {
	struct wlr_ext_foreign_toplevel_state_handle_v1_output *toplevel_output;
	wl_list_for_each(toplevel_output, &toplevel->outputs, link) {
		if (toplevel_output->output == output) {
			toplevel_output_leave(toplevel_output);
			return;
		}
	}
}

static void toplevel_send_state(struct wlr_ext_foreign_toplevel_state_handle_v1 *toplevel) {

	struct wl_resource *resource;
	wl_resource_for_each(resource, &toplevel->resources) {
		ext_foreign_toplevel_state_handle_v1_send_state(resource, toplevel->state);
	}
	toplevel_update_idle_source(toplevel);
}

static void set_state(struct wlr_ext_foreign_toplevel_state_handle_v1 *toplevel,
		bool enable, enum ext_foreign_toplevel_state_handle_v1_state state) {
	if (enable == !!(toplevel->state & state)) {
		return;
	}
	if (enable) {
		toplevel->state |= state;
	} else {
		toplevel->state &= ~state;
	}
	toplevel_send_state(toplevel);
}

void wlr_ext_foreign_toplevel_state_handle_v1_set_maximized(
		struct wlr_ext_foreign_toplevel_state_handle_v1 *toplevel, bool maximized) {
	set_state(toplevel, maximized, EXT_FOREIGN_TOPLEVEL_STATE_HANDLE_V1_STATE_MAXIMIZED);
}

void wlr_ext_foreign_toplevel_state_handle_v1_set_minimized(
		struct wlr_ext_foreign_toplevel_state_handle_v1 *toplevel, bool minimized) {
	set_state(toplevel, minimized, EXT_FOREIGN_TOPLEVEL_STATE_HANDLE_V1_STATE_MINIMIZED);
}

void wlr_ext_foreign_toplevel_state_handle_v1_set_activated(
		struct wlr_ext_foreign_toplevel_state_handle_v1 *toplevel, bool activated) {
	set_state(toplevel, activated, EXT_FOREIGN_TOPLEVEL_STATE_HANDLE_V1_STATE_ACTIVATED);
}

void wlr_ext_foreign_toplevel_state_handle_v1_set_fullscreen(
		struct wlr_ext_foreign_toplevel_state_handle_v1 * toplevel, bool fullscreen) {
	set_state(toplevel, fullscreen, EXT_FOREIGN_TOPLEVEL_STATE_HANDLE_V1_STATE_FULLSCREEN);
}

void wlr_ext_foreign_toplevel_state_handle_v1_set_always_on_top(
		struct wlr_ext_foreign_toplevel_state_handle_v1 * toplevel, bool always_on_top) {
	set_state(toplevel, always_on_top, EXT_FOREIGN_TOPLEVEL_STATE_HANDLE_V1_STATE_ALWAYS_ON_TOP);
}

void wlr_ext_foreign_toplevel_state_handle_v1_set_sticky(
		struct wlr_ext_foreign_toplevel_state_handle_v1 * toplevel, bool sticky) {
	set_state(toplevel, sticky, EXT_FOREIGN_TOPLEVEL_STATE_HANDLE_V1_STATE_STICKY);
}

void wlr_ext_foreign_toplevel_state_handle_v1_set_shaded(
		struct wlr_ext_foreign_toplevel_state_handle_v1 * toplevel, bool shaded) {
	set_state(toplevel, shaded, EXT_FOREIGN_TOPLEVEL_STATE_HANDLE_V1_STATE_SHADED);
}

static void toplevel_resource_send_parent(
		struct wl_resource *toplevel_resource,
		struct wlr_ext_foreign_toplevel_state_handle_v1 *parent) {
	struct wl_client *client = wl_resource_get_client(toplevel_resource);
	struct wl_resource *parent_resource = NULL;
	if (parent) {
		parent_resource = wl_resource_find_for_client(&parent->list_handle->resources, client);
		if (!parent_resource) {
			/* don't send an event if this client destroyed the parent handle */
			return;
		}
	}
	ext_foreign_toplevel_state_handle_v1_send_parent(toplevel_resource,
		parent_resource);
}

void wlr_ext_foreign_toplevel_state_handle_v1_set_parent(
		struct wlr_ext_foreign_toplevel_state_handle_v1 *toplevel,
		struct wlr_ext_foreign_toplevel_state_handle_v1 *parent) {
	if (parent == toplevel->parent) {
		/* only send parent event to the clients if there was a change */
		return;
	}
	struct wl_resource *toplevel_resource, *tmp;
	wl_resource_for_each_safe(toplevel_resource, tmp, &toplevel->resources) {
		toplevel_resource_send_parent(toplevel_resource, parent);
	}
	toplevel->parent = parent;
	toplevel_update_idle_source(toplevel);
}

void wlr_ext_foreign_toplevel_state_handle_v1_destroy(
		struct wlr_ext_foreign_toplevel_state_handle_v1 *toplevel) {
	if (!toplevel) {
		return;
	}

	wl_signal_emit_mutable(&toplevel->events.destroy, toplevel);

	assert(wl_list_empty(&toplevel->events.request_maximize.listener_list));
	assert(wl_list_empty(&toplevel->events.request_minimize.listener_list));
	assert(wl_list_empty(&toplevel->events.request_activate.listener_list));
	assert(wl_list_empty(&toplevel->events.request_fullscreen.listener_list));
	assert(wl_list_empty(&toplevel->events.request_close.listener_list));
	assert(wl_list_empty(&toplevel->events.set_rectangle.listener_list));
	assert(wl_list_empty(&toplevel->events.request_always_on_top.listener_list));
	assert(wl_list_empty(&toplevel->events.request_sticky.listener_list));
	assert(wl_list_empty(&toplevel->events.request_shaded.listener_list));
	assert(wl_list_empty(&toplevel->events.destroy.listener_list));

	struct wl_resource *resource, *tmp;
	wl_resource_for_each_safe(resource, tmp, &toplevel->resources) {
		wl_resource_set_user_data(resource, NULL);
		wl_list_remove(wl_resource_get_link(resource));
		wl_list_init(wl_resource_get_link(resource));
	}

	struct wlr_ext_foreign_toplevel_state_handle_v1_output *toplevel_output, *tmp2;
	wl_list_for_each_safe(toplevel_output, tmp2, &toplevel->outputs, link) {
		toplevel_output_destroy(toplevel_output);
	}

	if (toplevel->idle_source) {
		wl_event_source_remove(toplevel->idle_source);
	}

	wl_list_remove(&toplevel->link);
	wl_list_remove(&toplevel->handle_destroy.link);

	/* need to ensure no other toplevels hold a pointer to this one as
	 * a parent, so that a later call to foreign_toplevel_manager_bind()
	 * will not result in a segfault */
	struct wlr_ext_foreign_toplevel_state_handle_v1 *tl, *tmp3;
	wl_list_for_each_safe(tl, tmp3, &toplevel->manager->toplevels, link) {
		if (tl->parent == toplevel) {
			/* Note: we send a parent signal to all clients in this case;
			 * the caller should first destroy the child handles if it
			 * wishes to avoid this behavior. */
			wlr_ext_foreign_toplevel_state_handle_v1_set_parent(tl, NULL);
		}
	}

	free(toplevel);
}

static void foreign_toplevel_resource_destroy(struct wl_resource *resource) {
	wl_list_remove(wl_resource_get_link(resource));
}

static struct wl_resource *create_toplevel_resource_for_resource(
		struct wlr_ext_foreign_toplevel_state_handle_v1 *toplevel,
		struct wl_resource *manager_resource, uint32_t id) {
	struct wl_client *client = wl_resource_get_client(manager_resource);
	struct wl_resource *resource = wl_resource_create(client,
			&ext_foreign_toplevel_state_handle_v1_interface,
			wl_resource_get_version(manager_resource), id);
	if (!resource) {
		wl_client_post_no_memory(client);
		return NULL;
	}

	wl_resource_set_implementation(resource, &toplevel_handle_impl, toplevel,
		foreign_toplevel_resource_destroy);

	wl_list_insert(&toplevel->resources, wl_resource_get_link(resource));
	return resource;
}

static void
handle_handle_destroy(struct wl_listener *listener, void *data) {
	struct wlr_ext_foreign_toplevel_state_handle_v1 *toplevel =
		wl_container_of(listener, toplevel, handle_destroy);
	wlr_ext_foreign_toplevel_state_handle_v1_destroy(toplevel);
}

struct wlr_ext_foreign_toplevel_state_handle_v1 *
wlr_ext_foreign_toplevel_state_handle_v1_create(
		struct wlr_ext_foreign_toplevel_state_manager_v1 *manager,
		struct wlr_ext_foreign_toplevel_handle_v1 *list_handle) {
	struct wlr_ext_foreign_toplevel_state_handle_v1 *toplevel = calloc(1, sizeof(*toplevel));
	if (!toplevel) {
		return NULL;
	}

	wl_list_insert(&manager->toplevels, &toplevel->link);
	toplevel->manager = manager;
	toplevel->list_handle = list_handle;
	toplevel->handle_destroy.notify = handle_handle_destroy;
	wl_signal_add(&list_handle->events.destroy, &toplevel->handle_destroy);
	wl_list_init(&toplevel->resources);
	wl_list_init(&toplevel->outputs);

	wl_signal_init(&toplevel->events.request_maximize);
	wl_signal_init(&toplevel->events.request_minimize);
	wl_signal_init(&toplevel->events.request_activate);
	wl_signal_init(&toplevel->events.request_fullscreen);
	wl_signal_init(&toplevel->events.request_always_on_top);
	wl_signal_init(&toplevel->events.request_sticky);
	wl_signal_init(&toplevel->events.request_shaded);
	wl_signal_init(&toplevel->events.request_close);
	wl_signal_init(&toplevel->events.set_rectangle);
	wl_signal_init(&toplevel->events.destroy);

	return toplevel;
}

static struct wlr_ext_foreign_toplevel_state_handle_v1 *find_toplevel_by_list_handle(
		struct wlr_ext_foreign_toplevel_state_manager_v1 *manager,
		struct wlr_ext_foreign_toplevel_handle_v1 *list_handle) {
	struct wlr_ext_foreign_toplevel_state_handle_v1 *toplevel;
	wl_list_for_each(toplevel, &manager->toplevels, link) {
		if (toplevel->list_handle == list_handle) {
			return toplevel;
		}
	}
	return NULL;
}

static void foreign_toplevel_manager_get_state_handle(struct wl_client *client,
		struct wl_resource *manager_resource,
		struct wl_resource *handle_resource, uint32_t id) {
	struct wlr_ext_foreign_toplevel_state_manager_v1 *manager =
		toplevel_manager_from_resource(manager_resource);
	struct wlr_ext_foreign_toplevel_handle_v1 *list_handle =
		wlr_ext_foreign_toplevel_handle_v1_from_resource(handle_resource);
	struct wlr_ext_foreign_toplevel_state_handle_v1 *toplevel =
		find_toplevel_by_list_handle(manager, list_handle);
	if (!toplevel) {
		wlr_log(WLR_ERROR, "Could not find toplevel state handle for "
			"given toplevel handle. Posting OOM.");
		wl_client_post_no_memory(client);
		return;
	}
	struct wl_resource *toplevel_resource =
		create_toplevel_resource_for_resource(toplevel, manager_resource, id);
	if (!toplevel_resource) {
		wl_client_post_no_memory(client);
		return;
	}
	wl_resource_set_user_data(toplevel_resource, toplevel);

	/* Send initial state */
	struct wlr_ext_foreign_toplevel_state_handle_v1_output *output;
	wl_list_for_each(output, &toplevel->outputs, link) {
		send_output_to_resource(toplevel_resource, output->output, true);
	}
	ext_foreign_toplevel_state_handle_v1_send_state(toplevel_resource, toplevel->state);
	toplevel_resource_send_parent(toplevel_resource, toplevel->parent);
	ext_foreign_toplevel_handle_v1_send_done(handle_resource);
}

static void foreign_toplevel_manager_destroy(struct wl_client *client,
		struct wl_resource *resource){
	wl_resource_destroy(resource);
}

static const struct ext_foreign_toplevel_state_manager_v1_interface
		toplevel_manager_impl = {
	.get_state_handle = foreign_toplevel_manager_get_state_handle,
	.destroy = foreign_toplevel_manager_destroy,
};

static void foreign_toplevel_manager_resource_destroy(
		struct wl_resource *resource) {
	wl_list_remove(wl_resource_get_link(resource));
}

static void foreign_toplevel_manager_bind(struct wl_client *client, void *data,
		uint32_t version, uint32_t id) {
	struct wlr_ext_foreign_toplevel_state_manager_v1 *manager = data;
	struct wl_resource *resource = wl_resource_create(client,
			&ext_foreign_toplevel_state_manager_v1_interface, version, id);
	if (!resource) {
		wl_client_post_no_memory(client);
		return;
	}
	wl_resource_set_implementation(resource, &toplevel_manager_impl,
			manager, foreign_toplevel_manager_resource_destroy);

	wl_list_insert(&manager->resources, wl_resource_get_link(resource));

	ext_foreign_toplevel_state_manager_v1_send_capabilities(resource,
		manager->notification_caps, manager->action_caps);
}

static void handle_display_destroy(struct wl_listener *listener, void *data) {
	struct wlr_ext_foreign_toplevel_state_manager_v1 *manager =
		wl_container_of(listener, manager, display_destroy);
	wl_signal_emit_mutable(&manager->events.destroy, manager);

	assert(wl_list_empty(&manager->events.destroy.listener_list));

	wl_list_remove(&manager->display_destroy.link);
	wl_global_destroy(manager->global);
	free(manager);
}

struct wlr_ext_foreign_toplevel_state_manager_v1 *wlr_ext_foreign_toplevel_state_manager_v1_create(
		struct wl_display *display, uint32_t notification_caps, uint32_t action_caps) {
	struct wlr_ext_foreign_toplevel_state_manager_v1 *manager = calloc(1, sizeof(*manager));
	if (!manager) {
		return NULL;
	}

	manager->notification_caps = notification_caps;
	manager->action_caps = action_caps;
	manager->event_loop = wl_display_get_event_loop(display);
	manager->global = wl_global_create(display,
		&ext_foreign_toplevel_state_manager_v1_interface,
		1, manager, foreign_toplevel_manager_bind);
	if (!manager->global) {
		free(manager);
		return NULL;
	}

	wl_signal_init(&manager->events.destroy);

	wl_list_init(&manager->resources);
	wl_list_init(&manager->toplevels);

	manager->display_destroy.notify = handle_display_destroy;
	wl_display_add_destroy_listener(display, &manager->display_destroy);

	return manager;
}
