local active_border_color = { colors = { "rgba(8fd3ffff)", "rgba(f2efe8ff)" }, angle = 45 }
local inactive_border_color = "rgba(161d23cc)"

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

-- A blue halo like the plated rim of an open via
hl.config({
  decoration = {
    shadow = {
      enabled = true,
      range = 20,
      render_power = 2,
      offset = { 0, 0 },
      color = "rgba(8fd3ff33)",
      color_inactive = "rgba(00000000)",
    },
  },
})
