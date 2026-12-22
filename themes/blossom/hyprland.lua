local active_border_color = { colors = { "rgba(d7827eff)", "rgba(56949fff)" }, angle = 45 }
local inactive_border_color = "rgba(dfdad9cc)"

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

-- A soft rose shadow under the focused window, like petals on still water
hl.config({
  decoration = {
    shadow = {
      enabled = true,
      range = 20,
      render_power = 2,
      offset = { 0, 0 },
      color = "rgba(b4637a33)",
      color_inactive = "rgba(00000000)",
    },
  },
})
