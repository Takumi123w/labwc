/* SPDX-License-Identifier: GPL-2.0-only */
#ifndef LABWC_WORKSPACES_H
#define LABWC_WORKSPACES_H

#include <stdbool.h>
#include <wayland-util.h>
#include <wayland-server-core.h>

struct seat;
struct server;
struct output;
struct view;
struct wlr_scene_tree;

/*
 * Workspaces per monitor (sway/xmonad style)
 *
 * There is one global list of workspaces (as configured in rc.xml), but
 * every output shows its own workspace and a workspace is shown on at most
 * one output at a time. With two outputs, the first output starts on
 * workspace 1 and the second one on workspace 2.
 *
 * GoToDesktop acts on the output nearest to the cursor:
 *   - if the target is hidden, it is shown on that output (its windows are
 *     moved over from the output they were last on)
 *   - if the target is already shown on another output, the cursor and
 *     focus jump to that output instead
 */
struct workspace {
	struct wl_list link; /* struct server.workspaces.all */

	char *name;
	struct wlr_scene_tree *tree;
	struct wlr_scene_tree *view_trees[3];

	/* Output currently showing this workspace, NULL if hidden */
	struct output *output;
	/* Output that showed this workspace most recently (may be NULL) */
	struct output *last_output;

	struct wlr_ext_workspace_handle_v1 *ext_workspace;
};

void workspaces_init(void);
void workspaces_destroy(void);
void workspaces_osd_hide(struct seat *seat);
struct workspace *workspaces_find(struct workspace *anchor, const char *name,
	bool wrap);
void workspaces_reconfigure(void);

/*
 * Make @target visible. If it is hidden it is shown on the output it was
 * last shown on (or the output under the cursor). Does nothing if it is
 * already visible. Used e.g. when focusing a view on a hidden workspace.
 */
void workspaces_switch_to(struct workspace *target, bool update_focus);

/*
 * GoToDesktop semantics: show @target on the output under the cursor, or
 * jump to the output that already shows it.
 */
void workspaces_go_to(struct workspace *target);

/*
 * SendToDesktop semantics: move @view to @target. If @target is visible on
 * another output, the view is moved to that output as well.
 */
void workspaces_send_view(struct view *view, struct workspace *target);

/* Workspace shown on the output under the cursor */
struct workspace *workspaces_current(void);

/* True if the workspace is shown on some output */
bool workspace_is_visible(struct workspace *workspace);

/* Called from output.c when an output enters/leaves the layout */
void workspaces_output_add(struct output *output);
void workspaces_output_remove(struct output *output);

/*
 * If @view is visible but on an output that shows another workspace (e.g.
 * it was dragged there), move it to that output's workspace.
 */
void workspaces_view_sync_output(struct view *view);

#endif /* LABWC_WORKSPACES_H */
