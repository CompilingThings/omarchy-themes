local active_border_color = { colors = { "rgba(f2b320ff)", "rgba(8edcc4ff)" }, angle = 45 }
local inactive_border_color = "rgba(191b15cc)"

hl.config({
  general = {
    col = {
      active_border = active_border_color,
      inactive_border = inactive_border_color,
    },
  },

  group = {
    col = {
      border_active = active_border_color,
      border_inactive = inactive_border_color,
    },
  },
})

-- A faint gold glow around the focused window
hl.config({
  decoration = {
    shadow = {
      enabled = true,
      range = 20,
      render_power = 2,
      offset = { 0, 0 },
      color = "rgba(f2b32033)",
      color_inactive = "rgba(00000000)",
    },
  },
})
